#if defined(__aarch64__) || defined(_M_ARM64)

#define SIMD_USE_NEON
#define INST_NAME "neon"

#include "dsp_impl.hpp"

namespace sttr::dsp_detail {

std::unique_ptr<Idsp> CreateNeonDsp() {
    return std::make_unique<DspImpl<simd::kSelectedInst, simd::SelectedFloat>>();
}

} // namespace sttr::dsp_detail

#endif
