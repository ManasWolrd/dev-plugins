#pragma once

#include "inst.hpp"
#include "simd.hpp"

namespace simd {

// Used by DSP implementations included from an ISA-specific source file.
#if defined(SIMD_USE_SSE2)
static constexpr auto kSelectedInst = Inst::SSE2;
using SelectedFloat = Float128;
#elif defined(SIMD_USE_SSE4)
static constexpr auto kSelectedInst = Inst::SSE4;
using SelectedFloat = Float128;
#elif defined(SIMD_USE_AVX)
static constexpr auto kSelectedInst = Inst::AVX;
using SelectedFloat = Float256;
#elif defined(SIMD_USE_AVX2)
static constexpr auto kSelectedInst = Inst::AVX2;
using SelectedFloat = Float256;
#elif defined(SIMD_USE_FMA)
static constexpr auto kSelectedInst = Inst::AVX2_FMA;
using SelectedFloat = Float256;
#elif defined(SIMD_USE_NEON)
static constexpr auto kSelectedInst = Inst::NEON;
using SelectedFloat = Float128;
#else
#error "Select an ISA before including selected.hpp"
#endif

} // namespace simd
