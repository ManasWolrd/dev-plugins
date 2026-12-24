#pragma once
#include <array>
#include <cmath>
#include <complex>
#include <cstddef>
#include <numbers>
#include <span>

#include "../global.hpp"

// ------------------------------------------------------------
// Pole/zero design → parallel resonator residuals (partial fractions).
// The mode's upper-half-plane poles/zeros are expanded into the full conjugate
// set, then every pole gets its residue from the partial-fraction expansion, so
// Σ R_k/(1 - p_k q) is exactly num(q)/den(q). Poles must not repeat or sit too
// close together, otherwise the denominator → 0 and the residues blow up.
//
// Everything is fixed-capacity: mode generators and this expansion run on the
// audio thread when a parameter changes, so nothing here may allocate.
// ------------------------------------------------------------
namespace deepphaser {

static constexpr size_t kMaxExpandedSections = global::kMaxSections * 2;

// Fallback guard for designs that do not need a tighter (or looser) one.
static constexpr float kDefaultPoleSeparation = 0.04f;

// Prototype filter: poles in the upper half plane (their conjugates are
// implied), plus the full explicit zero list. `zero_count` must equal the
// expanded pole count (2 × `count`) so numerator and denominator stay the same
// degree, which is what the constant term of the expansion assumes.
struct PrototypeDesign {
    std::array<std::complex<float>, global::kMaxSections> poles{};
    std::array<std::complex<float>, kMaxExpandedSections> zeros{};
    size_t count{0};
    size_t zero_count{0};
    // How close poles may sit. A mode (and its current parameters) owns this:
    // tighter clusters track a repeated pole better but blow the residues up, so
    // each design picks the value its numeric headroom allows.
    float min_pole_separation{kDefaultPoleSeparation};
};

// One resonator: pole plus its residual (residuals use the full conjugate set).
struct SectionCoeff {
    std::complex<float> pole;
    std::complex<float> residual;
};

struct DesignResult {
    // Conjugate symmetric sections: each upper-half pole yields two entries.
    std::array<SectionCoeff, kMaxExpandedSections> sections{};
    size_t count{0};
    // Feedforward gain (constant term K)
    std::complex<float> fir_k{1.0f, 0.0f};
    bool valid{false};

    void Reset() {
        count = 0;
        fir_k = {1.0f, 0.0f};
        valid = false;
    }
};

// Rejects repeated / too-close / unstable poles. `min_sep` is supplied by the
// design; see PrototypeDesign::min_pole_separation.
inline bool ValidatePoles(std::span<std::complex<float> const> poles, float min_sep) noexcept {
    if (poles.empty()) {
        return false;
    }
    for (auto const& p : poles) {
        if (!std::isfinite(p.real()) || !std::isfinite(p.imag()) || std::abs(p) >= 0.999f) {
            return false;
        }
    }
    for (size_t i = 0; i < poles.size(); ++i) {
        for (size_t j = i + 1; j < poles.size(); ++j) {
            if (std::abs(poles[i] - poles[j]) < min_sep) {
                return false;
            }
        }
    }
    return true;
}

// Partial fractions: H(q) = K + Σ_k R_k/(1 - p_k q) is exactly
//   g ∏_z (1 - z_j q) / ∏_p (1 - p_k q)   (#zeros == #poles)
// with R_k = g ∏_z (1 - z_j / p_k) / ∏_{j≠k} (1 - p_j / p_k).
inline void ComputeResidues(PrototypeDesign const& pz, DesignResult& out) {
    out.Reset();
    if (pz.count == 0) {
        return;
    }

    std::array<std::complex<float>, kMaxExpandedSections> poles{};
    size_t n = 0;
    for (size_t i = 0; i < pz.count; ++i) {
        poles[n] = pz.poles[i];
        ++n;
        poles[n] = std::conj(pz.poles[i]);
        ++n;
    }

    if (pz.zero_count != n) {
        return;
    }
    if (!ValidatePoles(std::span{poles}.first(n), pz.min_pole_separation)) {
        return;
    }

    constexpr float kGain = 1.0f;
    std::array<std::complex<float>, kMaxExpandedSections> residuals{};
    for (size_t k = 0; k < n; ++k) {
        std::complex<float> num = kGain;
        for (size_t z = 0; z < n; ++z) {
            num *= (1.0f - pz.zeros[z] / poles[k]);
        }
        std::complex<float> den{1.0f, 0.0f};
        for (size_t j = 0; j < n; ++j) {
            if (j == k) {
                continue;
            }
            den *= (1.0f - poles[j] / poles[k]);
        }
        residuals[k] = num / den;
    }

    // Constant term: H(0) = g, and H(0) = K + Σ R_k.
    std::complex<float> k = kGain;
    for (size_t i = 0; i < n; ++i) {
        k -= residuals[i];
    }

    for (size_t i = 0; i < n; ++i) {
        out.sections[i] = {poles[i], residuals[i]};
    }
    out.count = n;
    out.fir_k = k;
    out.valid = true;
}

// Evaluates |H| on the unit circle of q = e^{-j w · base_delay} and returns the
// peak, used to normalise the gain. base_delay (= state) of 1 must be evaluated
// too, otherwise state=1 would keep the raw gain of a peaky layout.
inline float EvaluatePeak(DesignResult const& d, float base_delay, int num_bins = 4096) noexcept {
    if (!d.valid || d.count == 0 || base_delay <= 0.0f) {
        return 1.0f;
    }
    float peak = 0.0f;
    for (int b = 0; b < num_bins; ++b) {
        float const w = static_cast<float>(b) * std::numbers::pi_v<float> / static_cast<float>(num_bins - 1);
        std::complex<float> const q = std::polar(1.0f, -w * base_delay);
        std::complex<float> h = d.fir_k;
        for (size_t s = 0; s < d.count; ++s) {
            h += d.sections[s].residual / (1.0f - d.sections[s].pole * q);
        }
        float const mag = std::abs(h);
        if (mag > peak) {
            peak = mag;
        }
    }
    return peak;
}

} // namespace deepphaser
