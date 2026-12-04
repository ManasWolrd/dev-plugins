#include "pluginshared/simd/platform.hpp"

#if PLUGINSHARED_ARCH_X86_64

#define SIMD_USE_AVX
#define INST_NAME "AVX"

#include "dsp_impl.hpp"

namespace vital_reverb::dsp_detail {

std::unique_ptr<Idsp> CreateAvxDsp() {
    return std::make_unique<DspImpl<simd::kSelectedInst, simd::SelectedFloat>>();
}

} // namespace vital_reverb::dsp_detail

#endif
