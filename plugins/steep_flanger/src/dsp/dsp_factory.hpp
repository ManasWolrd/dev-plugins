#pragma once

#include "idsp.hpp"

namespace steep_flanger::dsp_detail {

std::unique_ptr<Idsp> CreateSse2Dsp();
std::unique_ptr<Idsp> CreateSse4Dsp();
std::unique_ptr<Idsp> CreateAvxDsp();
std::unique_ptr<Idsp> CreateAvx2Dsp();
std::unique_ptr<Idsp> CreateAvx2FmaDsp();
std::unique_ptr<Idsp> CreateNeonDsp();

} // namespace steep_flanger::dsp_detail
