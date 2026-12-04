#if defined(__x86_64__) || defined(_M_X64)

#define SIMD_USE_AVX2
#define INST_NAME "avx2"

#include "dsp_impl.hpp"

namespace sttr::dsp_detail {

std::unique_ptr<Idsp> CreateAvx2Dsp() {
    return std::make_unique<DspImpl<simd::kSelectedInst, simd::SelectedFloat>>();
}

} // namespace sttr::dsp_detail

#endif
