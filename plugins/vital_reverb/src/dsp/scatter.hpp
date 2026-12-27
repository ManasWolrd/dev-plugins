#pragma once

#include "pluginshared/simd/selected.hpp"

#if defined(__GNUC__) && !defined(__clang__) && PLUGINSHARED_ARCH_X86_64 && !defined(__AVX__)
// Only AVX profiles call these internal helpers with 256-bit vectors.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpsabi"
#endif

namespace vital_reverb::dsp_detail {

// The scatter is H * X * H, where H = I - J / 2 and J is the 4-by-4 all-ones matrix.
using ScatterBlock128 = simd::Array<simd::Float128, 4, 16>;
using ScatterBlock256 = simd::Array<simd::Float256, 2, 32>;

static inline ScatterBlock128 ScatterBaseline(const ScatterBlock128& x) noexcept {
    auto columns = x[0] + x[1] + x[2] + x[3];
    auto common = columns * -0.5f + simd::ReduceAdd(columns) * 0.25f;
    auto [a, b, c, d] = simd::Transpose(x[0], x[1], x[2], x[3]);
    auto rows = (a + b + c + d) * -0.5f;
    return {{common + x[0] + rows[0], common + x[1] + rows[1],
             common + x[2] + rows[2], common + x[3] + rows[3]}};
}

static inline ScatterBlock128 ScatterCandidate(const ScatterBlock128& x) noexcept {
    auto columns = (x[0] + x[1]) + (x[2] + x[3]);
    auto swapped = simd::Shuffle<simd::Float128, 2, 3, 0, 1>(columns, columns);
    auto pairs = columns + swapped;
    // Each common term is one quarter of the grand sum minus half its column sum.
    auto common = ((swapped - columns) + simd::Shuffle<simd::Float128, 1, 0, 3, 2>(pairs, pairs)) * 0.25f;
#if defined(SIMD_USE_SSE4)
    auto rows = _mm_hadd_ps(_mm_hadd_ps(x[0], x[1]), _mm_hadd_ps(x[2], x[3])) * -0.5f;
#elif defined(SIMD_USE_NEON)
    auto rows = simd::Float128(vpaddq_f32(vpaddq_f32(x[0], x[1]), vpaddq_f32(x[2], x[3]))) * -0.5f;
#else
    auto [a, b, c, d] = simd::Transpose(x[0], x[1], x[2], x[3]);
    auto rows = ((a + b) + (c + d)) * -0.5f;
#endif
    return {{x[0] + (common + rows[0]), x[1] + (common + rows[1]),
             x[2] + (common + rows[2]), x[3] + (common + rows[3])}};
}

static inline ScatterBlock128 Scatter(const ScatterBlock128& x) noexcept {
#if defined(SIMD_USE_SSE4)
    return ScatterCandidate(x);
#else
    return ScatterBaseline(x);
#endif
}

static inline simd::Float256 SumRows(simd::Float256 x) noexcept {
    auto pairs = x + simd::Shuffle<simd::Float256, 1, 0, 3, 2, 5, 4, 7, 6>(x, x);
    return pairs + simd::Shuffle<simd::Float256, 2, 3, 0, 1, 6, 7, 4, 5>(pairs, pairs);
}

static inline simd::Float256 BaselineSumRows(simd::Float256 x) noexcept {
#ifdef SIMD_HAS_AVX2
    return SumRows(x);
#else
    float lo = x[0] + x[1] + x[2] + x[3];
    float hi = x[4] + x[5] + x[6] + x[7];
    return simd::Float256{lo, lo, lo, lo, hi, hi, hi, hi};
#endif
}

static inline ScatterBlock256 ScatterBaseline(const ScatterBlock256& x) noexcept {
    auto [a, b] = simd::Break(x[0]);
    auto [c, d] = simd::Break(x[1]);
    auto columns = a + b + c + d;
    auto column_sum = simd::Combine(columns, columns);
    auto common = 0.25f * simd::ReduceAdd(x[0] + x[1]);
    return {{common + x[0] - 0.5f * (BaselineSumRows(x[0]) + column_sum),
             common + x[1] - 0.5f * (BaselineSumRows(x[1]) + column_sum)}};
}

static inline ScatterBlock256 ScatterCandidate(const ScatterBlock256& x) noexcept {
    auto sum = x[0] + x[1];
    // Fold the two 128-bit halves into one column sum, replicated in both halves.
    auto columns = sum + simd::Shuffle<simd::Float256, 4, 5, 6, 7, 0, 1, 2, 3>(sum, sum);
    auto common = 0.25f * SumRows(columns) - 0.5f * columns;
    return {{x[0] + (common - 0.5f * SumRows(x[0])),
             x[1] + (common - 0.5f * SumRows(x[1]))}};
}

static inline ScatterBlock256 Scatter(const ScatterBlock256& x) noexcept {
#if defined(SIMD_USE_AVX) || defined(SIMD_USE_FMA)
    return ScatterCandidate(x);
#else
    return ScatterBaseline(x);
#endif
}

} // namespace vital_reverb::dsp_detail

#if defined(__GNUC__) && !defined(__clang__) && PLUGINSHARED_ARCH_X86_64 && !defined(__AVX__)
#pragma GCC diagnostic pop
#endif
