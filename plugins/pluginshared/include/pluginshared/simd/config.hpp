#pragma once

// Select one profile before including simd.hpp in an ISA-specific translation unit.
// SIMD_USE_* selects the profile. SIMD_HAS_* describes its available operations.
// The default profile uses compiler vectors without explicit ISA intrinsics.
#if (defined(SIMD_USE_SCALAR) + defined(SIMD_USE_SSE2) + defined(SIMD_USE_SSE4) + \
     defined(SIMD_USE_AVX) + defined(SIMD_USE_AVX2) + defined(SIMD_USE_FMA) + defined(SIMD_USE_NEON)) > 1
#error "Select only one SIMD profile"
#endif

#if defined(SIMD_USE_SSE2)
#include "sse2.hpp"
#elif defined(SIMD_USE_SSE4)
#include "sse4_1.hpp"
#elif defined(SIMD_USE_AVX)
#include "avx.hpp"
#elif defined(SIMD_USE_AVX2)
#include "avx2.hpp"
#elif defined(SIMD_USE_FMA)
#include "avx2_fma.hpp"
#elif defined(SIMD_USE_NEON)
#include "neon.hpp"
#else
#include "scalar.hpp"
#endif
