#if defined(__x86_64__) || defined(_M_X64)

#define SIMD_USE_FMA
#define INST_NAME "FMA"

#include "dsp_impl.hpp"

namespace vital_chorus::dsp_detail {

std::unique_ptr<Idsp> CreateAvx2FmaDsp() {
    return std::make_unique<DspImpl<simd::kSelectedInst, simd::SelectedFloat>>();
}

} // namespace vital_chorus::dsp_detail

#endif
