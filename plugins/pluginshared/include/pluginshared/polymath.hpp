#pragma once
#include <algorithm>
#include <cmath>
#include <numbers>

// Polynomial sine/cosine approximations. They used to live in
// qwqdsp::polymath and were dropped there, so the plugins keep their own copy.
namespace pluginshared::polymath {

/**
 * @brief polynomial sin(x)
 * @param x [0, pi]
 */
inline constexpr float SinPi(float x) noexcept {
    float const x2 = x * x;
    float u = 1.3528548e-10f;
    u = u * x2 + -2.4703144e-08f;
    u = u * x2 + 2.7532926e-06f;
    u = u * x2 + -0.00019840381f;
    u = u * x2 + 0.0083333179f;
    float f = u * x2 + -0.16666666f;
    return x * x2 * f + x;
}

/**
 * @brief odd-symmetric sin(x)
 * @param x [-pi, pi]
 */
inline constexpr float SinCycle(float x) noexcept {
    return std::copysign(SinPi(std::abs(x)), x);
}

/**
 * @brief polynomial sin(x) over a full cycle
 * @param x [0, 2pi]
 */
inline constexpr float Sin2Pi(float x) noexcept {
    return -SinCycle(x - std::numbers::pi_v<float>);
}

/**
 * @brief polynomial cos(x)
 * @param x [0, pi]
 */
inline constexpr float CosPi(float x) noexcept {
    float const x2 = x * x;
    float u = 1.7290616e-09f;
    u = u * x2 + -2.7093486e-07f;
    u = u * x2 + 2.4771643e-05f;
    u = u * x2 + -0.0013887906f;
    u = u * x2 + 0.041666519f;
    float const f = u * x2 + -0.49999991f;
    return 1.0f + x2 * f;
}

} // namespace pluginshared::polymath
