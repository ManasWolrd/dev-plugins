#include "pluginshared/simd/platform.hpp"

#if PLUGINSHARED_SUPPORTED_ARM64

#define SIMD_USE_NEON
#define INST_NAME "neon"

#include "dsp_impl.hpp"

namespace sttr::dsp_detail {

std::unique_ptr<Idsp> CreateNeonDsp() {
    return std::make_unique<DspImpl<simd::kSelectedInst, simd::SelectedFloat>>();
}

} // namespace sttr::dsp_detail

#endif
