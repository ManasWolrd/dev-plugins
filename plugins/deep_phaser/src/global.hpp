#pragma once
#include <cstddef>

namespace global {

// Maximum number of parallel first-order sections a mode may generate
// (each upper-half-plane pole expands into a conjugate pair).
static constexpr size_t kMaxSections = 8;

// 一阶全通重复级数 N 上限（H(z) 被 A(z)^N 拉伸的次数），即旧版 deep_phaser 的 "state"
// N 越大，并行滤波器被 A(z)^N 重复/拉伸的份数越多（高 N 主要靠编译器/SIMD 优化摊平成本）
static constexpr size_t kMaxStages = 128;

} // namespace global
