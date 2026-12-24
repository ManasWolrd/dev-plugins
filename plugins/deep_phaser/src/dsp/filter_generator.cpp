#include "filter_generator.hpp"

#include <algorithm>
#include <cmath>
#include <complex>
#include <iterator>
#include <numbers>
#include <span>

namespace deepphaser {
namespace {

// ω0/π for the RBJ prototypes. Kept away from DC and Nyquist so the pole pair
// stays clear of the real axis: the conjugate pair must be more than 0.04 apart
// for the partial-fraction decomposition, i.e. |Im p| > 0.02.
juce::NormalisableRange<float> const kPoleAngleRange{0.06f, 0.94f};

juce::NormalisableRange<float> const kPoleQRange{0.6f, 8.0f};

ParamDescriptor const kClassicPhaserParams[]{
    {"freq", kPoleAngleRange, 0.5f},
    {"q", kPoleQRange, 3.5f},
};

ParamDescriptor const kClassicPhaser2Params[]{
    {"cutoff", kPoleAngleRange, 0.25f},
    {"q", kPoleQRange, 0.9f},
};

// Cascade count for the stacked prototypes. The parallel engine cannot express a
// repeated pole, so the copies only fold into the design numerically (see
// SplitPoles); 8 uses every parallel section the engine has.
juce::NormalisableRange<float> const kStackNumRange{1.0f, 8.0f, 1.0f};

ParamDescriptor const kStackBandpassParams[]{
    {"freq", kPoleAngleRange, 0.25f},
    {"num", kStackNumRange, 2.0f},
};

juce::NormalisableRange<float> const kBrickwallOrderRange{0.0f, 1.0f, 1.0f};

ParamDescriptor const kBrickwallParams[]{
    {"freq", kPoleAngleRange, 0.25f},
    {"16th", kBrickwallOrderRange, 0.0f},
};

// Pole pair shared by every RBJ prototype:
//   r = sqrt((1 - a) / (1 + a)),  θ = acos(cos(w0) / sqrt(1 - a²)),  a = sin(w0) / (2Q)
// (the pole angle only approaches w0 as Q grows — RBJ couples the two through a).
std::complex<float> RbjPole(float w0, float q) {
    float const alpha = std::sin(w0) / (2.0f * q);
    float const radius = std::sqrt((1.0f - alpha) / (1.0f + alpha));
    float const cos_angle = std::cos(w0) / std::sqrt(1.0f - alpha * alpha);
    return std::polar(radius, std::acos(std::clamp(cos_angle, -1.0f, 1.0f)));
}

// RBJ low-pass: double zero at Nyquist.
void DesignRbjLowpass(float w0, float q, PrototypeDesign& out) {
    out.poles[0] = RbjPole(w0, q);
    out.zeros[0] = {-1.0f, 0.0f};
    out.zeros[1] = {-1.0f, 0.0f};
    out.count = 1;
    out.zero_count = 2;
}

// RBJ band-pass: one zero at DC and one at Nyquist.
void DesignRbjBandpass(float w0, float q, PrototypeDesign& out) {
    out.poles[0] = RbjPole(w0, q);
    out.zeros[0] = {1.0f, 0.0f};
    out.zeros[1] = {-1.0f, 0.0f};
    out.count = 1;
    out.zero_count = 2;
}

// A single band-pass in the prototype domain; the allpass warping replicates it
// `state` times across the spectrum, which is what makes it a phaser.
void DesignClassicPhaser(ModeDescriptor const& mode, DesignParams const& params, PrototypeDesign& out) {
    float const w0 = std::numbers::pi_v<float> * mode.params[0].range.convertFrom0to1(params.knobs[0]);
    DesignRbjBandpass(w0, mode.params[1].range.convertFrom0to1(params.knobs[1]), out);
}

// Low-pass prototype: the warping stretches its passband and stopband across
// the spectrum instead of repeating a band-pass band.
void DesignClassicPhaser2(ModeDescriptor const& mode, DesignParams const& params, PrototypeDesign& out) {
    float const w0 = std::numbers::pi_v<float> * mode.params[0].range.convertFrom0to1(params.knobs[0]);
    DesignRbjLowpass(w0, mode.params[1].range.convertFrom0to1(params.knobs[1]), out);
}

// `num` cascaded copies of one RBJ band-pass. The k-fold pole is emulated by k
// poles spread around it, which reproduces |H|^k within a fraction of a dB; the
// zeros duplicate exactly, so the numerator is (1 - q²)^k for any count.
constexpr float kStackBandpassQ = 1.0f;
constexpr float kStackMaxPoleRadius = 0.995f;

// Cluster spacing per copy count. Tighter clusters track the repeated pole
// better, but the residues grow like separation^-(num-1), so each count gets the
// tightest spacing that keeps |R| / peak near 1e3 — about 1e-4 of relative
// headroom in float. From ~6 copies up the cluster is wide enough that the result
// behaves like a bank of detuned band-passes rather than an exact |H|^num, but it
// does spend every parallel section.
constexpr float kStackSeparation[] = {0.0f, 0.0f, 0.020f, 0.020f, 0.035f, 0.050f, 0.065f, 0.072f, 0.078f};

void SplitPoles(std::complex<float> pole, size_t count, PrototypeDesign& out) {
    if (count == 1) {
        out.poles[0] = pole;
        return;
    }

    float const separation = kStackSeparation[count];
    float const radius = separation / (2.0f * std::sin(std::numbers::pi_v<float> / static_cast<float>(count)));
    float max_radius = 0.0f;
    for (size_t i = 0; i < count; ++i) {
        float const phase = std::numbers::pi_v<float> * 0.5f
            + 2.0f * std::numbers::pi_v<float> * static_cast<float>(i) / static_cast<float>(count);
        out.poles[i] = pole + radius * std::polar(1.0f, phase);
        max_radius = std::max(max_radius, std::abs(out.poles[i]));
    }

    // Keep the cluster inside the stability bound. Contracting uniformly
    // preserves the spacing, so the design's guard scales with it.
    float const scale = max_radius > kStackMaxPoleRadius ? kStackMaxPoleRadius / max_radius : 1.0f;
    for (size_t i = 0; i < count; ++i) {
        out.poles[i] *= scale;
    }
    out.min_pole_separation = separation * scale * 0.9f;
}

void DesignStackBandpass(ModeDescriptor const& mode, DesignParams const& params, PrototypeDesign& out) {
    float const w0 = std::numbers::pi_v<float> * mode.params[0].range.convertFrom0to1(params.knobs[0]);
    auto const requested = std::lround(mode.params[1].range.convertFrom0to1(params.knobs[1]));
    auto const count = std::clamp<size_t>(static_cast<size_t>(std::max(requested, 0L)), 1, global::kMaxSections);

    // One band-pass copy defines the pole and the zero pattern; the remaining
    // copies only split that pole (zeros duplicate exactly, so the numerator is
    // (1 - q²)^count for any count).
    DesignRbjBandpass(w0, kStackBandpassQ, out);
    auto const base_pole = out.poles[0];
    SplitPoles(base_pole, count, out);

    for (size_t i = 1; i < count; ++i) {
        out.zeros[2 * i] = {1.0f, 0.0f};
        out.zeros[2 * i + 1] = {-1.0f, 0.0f};
    }
    out.zero_count = count * 2;
    out.count = count;
}

// Fixed 8th-order Butterworth low-pass — steep enough to read as a brickwall once
// the warping replicates it. `16th` doubles the order: it spends all 8 pole pairs
// but packs the poles tighter (down to ~0.031) and spreads the residues ~100x
// more, so the float noise floor goes from ~-120 dB to ~-70 dB.
constexpr size_t kBrickwallOrder = 8;
constexpr size_t kBrickwallOrderHigh = 16;

void DesignBrickwall(ModeDescriptor const& mode, DesignParams const& params, PrototypeDesign& out) {
    float const w0 = std::numbers::pi_v<float> * mode.params[0].range.convertFrom0to1(params.knobs[0]);
    bool const high_order = std::lround(mode.params[1].range.convertFrom0to1(params.knobs[1])) != 0;
    auto const order = std::min(high_order ? kBrickwallOrderHigh : kBrickwallOrder, kMaxExpandedSections);

    // Prewarped bilinear: analog cutoff tan(w0/2), z = (1 + s) / (1 - s).
    float const cutoff = std::tan(w0 * 0.5f);
    size_t pairs = 0;
    for (size_t k = 0; k < order / 2; ++k) {
        float const angle = std::numbers::pi_v<float> * 0.5f
            + std::numbers::pi_v<float> * static_cast<float>(2 * k + 1) / static_cast<float>(2 * order);
        std::complex<float> const s = cutoff * std::polar(1.0f, angle);
        out.poles[pairs] = (1.0f + s) / (1.0f - s);
        ++pairs;
    }

    for (size_t i = 0; i < order; ++i) {
        out.zeros[i] = {-1.0f, 0.0f};
    }

    out.count = pairs;
    out.zero_count = order;
    if (order > kBrickwallOrder) {
        out.min_pole_separation = 0.028f;
    }
}

// Offline least-squares fit (mean 0.04 dB, max 0.30 dB) of a full-band tent in
// the *log gain* domain: 0 dB at π/2 falling linearly to -60 dB at DC and Nyquist.
// Four pole pairs and four zero pairs are stored; the mirror about π/2
// (θ → π - θ) completes the 8 poles / 16 zeros. No parameters — the shape is the
// shape.
constexpr float kTrianglePoles[][2]{
    {0.647206f, 0.030000f},
    {0.723891f, 0.397846f},
    {0.846079f, 0.490647f},
    {0.959909f, 0.492317f},
};

constexpr float kTriangleZeros[][2]{
    {0.661470f, 0.500000f},
    {0.721810f, 0.105220f},
    {0.959423f, 0.490020f},
    {0.835519f, 0.000000f},
};

void DesignTriangle(ModeDescriptor const&, DesignParams const&, PrototypeDesign& out) {
    size_t poles = 0;
    for (auto const& entry : kTrianglePoles) {
        out.poles[poles] = std::polar(entry[0], std::numbers::pi_v<float> * entry[1]);
        ++poles;
        out.poles[poles] = std::polar(entry[0], std::numbers::pi_v<float> * (1.0f - entry[1]));
        ++poles;
    }

    size_t zeros = 0;
    for (auto const& entry : kTriangleZeros) {
        std::complex<float> const z = std::polar(entry[0], std::numbers::pi_v<float> * entry[1]);
        std::complex<float> const mirror = std::polar(entry[0], std::numbers::pi_v<float> * (1.0f - entry[1]));
        out.zeros[zeros++] = z;
        out.zeros[zeros++] = std::conj(z);
        out.zeros[zeros++] = mirror;
        out.zeros[zeros++] = std::conj(mirror);
    }

    out.count = poles;
    out.zero_count = zeros;
    out.min_pole_separation = 0.042f;
}

ModeDescriptor const kModes[]{
    {"classic phaser", std::span{kClassicPhaserParams}, &DesignClassicPhaser},
    {"classic phaser2", std::span{kClassicPhaser2Params}, &DesignClassicPhaser2},
    {"stack bandpass", std::span{kStackBandpassParams}, &DesignStackBandpass},
    {"brickwall", std::span{kBrickwallParams}, &DesignBrickwall},
    {"triangle", {}, &DesignTriangle},
};

} // namespace

size_t NumModes() {
    return std::size(kModes);
}

ModeDescriptor const& GetMode(size_t index) {
    jassert(index < std::size(kModes));
    return kModes[std::min(index, std::size(kModes) - 1)];
}

juce::StringArray MakeModeNames() {
    juce::StringArray names;
    for (auto const& mode : kModes) {
        names.add(mode.name);
    }
    return names;
}

void DesignPrototype(int mode_index, DesignParams const& params, PrototypeDesign& out) {
    out.count = 0;
    out.zero_count = 0;
    out.min_pole_separation = kDefaultPoleSeparation;
    if (mode_index < 0 || static_cast<size_t>(mode_index) >= std::size(kModes)) {
        return;
    }
    auto const& mode = kModes[static_cast<size_t>(mode_index)];
    mode.design(mode, params, out);
}

} // namespace deepphaser
