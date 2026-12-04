#include "pluginshared/simd/platform.hpp"

#if PLUGINSHARED_ARCH_X86_64

#define SIMD_USE_AVX2
#define INST_NAME "AVX2"

#include "../dsp_impl.hpp"

namespace steep_flanger::dsp_detail {

std::unique_ptr<Idsp> CreateAvx2Dsp() {
    return std::make_unique<DspImpl<simd::kSelectedInst, simd::SelectedFloat>>();
}

} // namespace steep_flanger::dsp_detail

#endif
