#if defined(__x86_64__) || defined(_M_X64)

#define SIMD_USE_SSE4
#define INST_NAME "SSE4"

#include "../dsp_impl.hpp"

namespace steep_flanger::dsp_detail {

std::unique_ptr<Idsp> CreateSse4Dsp() {
    return std::make_unique<DspImpl<simd::kSelectedInst, simd::SelectedFloat>>();
}

} // namespace steep_flanger::dsp_detail

#endif
