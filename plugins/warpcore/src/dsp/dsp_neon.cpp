#include "pluginshared/simd/platform.hpp"

#if PLUGINSHARED_SUPPORTED_ARM64

#define SIMD_USE_NEON
#define INST_NAME "NEON"

#include "dsp_impl.hpp"

namespace warpcore::dsp_detail {

std::unique_ptr<Idsp> CreateNeonDsp() {
    return std::make_unique<DspImpl<simd::kSelectedInst, simd::SelectedFloat>>();
}

} // namespace warpcore::dsp_detail

#endif
