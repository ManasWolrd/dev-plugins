#include "../dsp_factory.hpp"
#include "pluginshared/simd/platform.hpp"

#include <simd_detector.h>

namespace steep_flanger {

std::unique_ptr<Idsp> CreateDsp() {
#if PLUGINSHARED_SUPPORTED_ARM64
    return dsp_detail::CreateNeonDsp();
#elif PLUGINSHARED_ARCH_X86_64
    using IS = simd_detector::InstructionSet;

    if (simd_detector::is_supported(IS::AVX2)) {
        if (simd_detector::is_supported(IS::FMA3)) {
            return dsp_detail::CreateAvx2FmaDsp();
        }
        else {
            return dsp_detail::CreateAvx2Dsp();
        }
    }
    if (simd_detector::is_supported(IS::AVX)) {
        return dsp_detail::CreateAvxDsp();
    }
    if (simd_detector::is_supported(IS::SSE4_1)) {
        return dsp_detail::CreateSse4Dsp();
    }
    return dsp_detail::CreateSse2Dsp();
#else
#error "unsupported platform"
#endif
}

} // namespace steep_flanger
