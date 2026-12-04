#if defined(__aarch64__) || defined(_M_ARM64)

#define SIMD_USE_NEON
#define INST_NAME "NEON"

#include "dsp_impl.hpp"

namespace vital_reverb::dsp_detail {

std::unique_ptr<Idsp> CreateNeonDsp() {
    return std::make_unique<DspImpl<simd::kSelectedInst, simd::SelectedFloat>>();
}

} // namespace vital_reverb::dsp_detail

#endif
