#include "pluginshared/simd/platform.hpp"

#if PLUGINSHARED_ARCH_X86_64

#define SIMD_USE_AVX
#define INST_NAME "AVX"

#include "dsp_impl.hpp"

namespace warpcore::dsp_detail {

std::unique_ptr<Idsp> CreateAvxDsp() {
    return std::make_unique<DspImpl<simd::kSelectedInst, simd::SelectedFloat>>();
}

} // namespace warpcore::dsp_detail

#endif
