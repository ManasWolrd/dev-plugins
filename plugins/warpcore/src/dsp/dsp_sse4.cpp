#include "pluginshared/simd/platform.hpp"

#if PLUGINSHARED_ARCH_X86_64

#define SIMD_USE_SSE4
#define INST_NAME "SSE4"

#include "dsp_impl.hpp"

namespace warpcore::dsp_detail {

std::unique_ptr<Idsp> CreateSse4Dsp() {
    return std::make_unique<DspImpl<simd::kSelectedInst, simd::SelectedFloat>>();
}

} // namespace warpcore::dsp_detail

#endif
