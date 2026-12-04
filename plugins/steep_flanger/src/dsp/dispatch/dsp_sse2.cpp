#if defined(__x86_64__) || defined(_M_X64)

#define SIMD_USE_SSE2
#define INST_NAME "SSE2"

#include "../dsp_impl.hpp"

namespace steep_flanger::dsp_detail {

std::unique_ptr<Idsp> CreateSse2Dsp() {
    return std::make_unique<DspImpl<simd::kSelectedInst, simd::SelectedFloat>>();
}

} // namespace steep_flanger::dsp_detail

#endif
