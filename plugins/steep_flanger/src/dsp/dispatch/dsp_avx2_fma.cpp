#include "pluginshared/simd/platform.hpp"

#if PLUGINSHARED_ARCH_X86_64

#define SIMD_USE_FMA
#define INST_NAME "FMA"

#include "../dsp_impl.hpp"

namespace steep_flanger::dsp_detail {

std::unique_ptr<Idsp> CreateAvx2FmaDsp() {
    return std::make_unique<DspImpl<simd::kSelectedInst, simd::SelectedFloat>>();
}

} // namespace steep_flanger::dsp_detail

#endif
