#include <benchmark/benchmark.h>
#include <cstdio>

#include "pluginshared/simd/simd.hpp"

namespace {

using simd::Float128;
using simd::Float256;
using Input = simd::Array<Float128, 8, 16>;
using Output = simd::Array<Float256, 4, 32>;

Output Baseline(const Input& x) {
    alignas(32) auto [a, b, c, d] = simd::Transpose256(x[0], x[1], x[2], x[3], x[4], x[5], x[6], x[7]);
    return {{a, b, c, d}};
}

Output TransposeHalves(const Input& x) {
    alignas(16) auto [a, b, c, d] = simd::Transpose(x[0], x[1], x[2], x[3]);
    alignas(16) auto [e, f, g, h] = simd::Transpose(x[4], x[5], x[6], x[7]);
    return {{simd::Combine(a, e), simd::Combine(b, f), simd::Combine(c, g), simd::Combine(d, h)}};
}

Output UnpackAvx(const Input& x) {
    auto a = simd::Combine(x[0], x[4]);
    auto b = simd::Combine(x[1], x[5]);
    auto c = simd::Combine(x[2], x[6]);
    auto d = simd::Combine(x[3], x[7]);
    auto ab_lo = _mm256_unpacklo_ps(a, b);
    auto ab_hi = _mm256_unpackhi_ps(a, b);
    auto cd_lo = _mm256_unpacklo_ps(c, d);
    auto cd_hi = _mm256_unpackhi_ps(c, d);
    return {{_mm256_shuffle_ps(ab_lo, cd_lo, _MM_SHUFFLE(1, 0, 1, 0)),
             _mm256_shuffle_ps(ab_lo, cd_lo, _MM_SHUFFLE(3, 2, 3, 2)),
             _mm256_shuffle_ps(ab_hi, cd_hi, _MM_SHUFFLE(1, 0, 1, 0)),
             _mm256_shuffle_ps(ab_hi, cd_hi, _MM_SHUFFLE(3, 2, 3, 2))}};
}

Input MakeInput(int offset) {
    Input x{};
    for (int row = 0; row < 8; ++row) {
        for (int column = 0; column < 4; ++column) {
            x[row][column] = static_cast<float>(row * 4 + column + offset);
        }
    }
    return x;
}

template <auto Transpose>
bool Check() {
    const auto x = MakeInput(0);
    const auto out = Transpose(x);
    for (int column = 0; column < 4; ++column) {
        for (int row = 0; row < 8; ++row) {
            if (out[column][row] != x[row][column]) {
                return false;
            }
        }
    }
    return true;
}

template <auto Transpose, int Chains>
void Measure(benchmark::State& state) {
    Input inputs[Chains]{};
    for (int i = 0; i < Chains; ++i) {
        inputs[i] = MakeInput(i * 32);
    }
    for (auto iteration : state) {
        for (auto& input : inputs) {
            for (auto& row : input) {
                benchmark::DoNotOptimize(row);
            }
        }
        for (int step = 0; step < 32; ++step) {
            for (auto& input : inputs) {
                const auto out = Transpose(input);
                for (int column = 0; column < 4; ++column) {
                    alignas(16) auto [lo, hi] = simd::Break(out[column]);
                    input[column] = lo;
                    input[column + 4] = hi;
                }
            }
        }
    }
    for (auto& input : inputs) {
        for (auto& row : input) {
            benchmark::DoNotOptimize(row);
        }
    }
    state.SetItemsProcessed(state.iterations() * 32 * Chains);
}

BENCHMARK_TEMPLATE(Measure, Baseline, 1);
BENCHMARK_TEMPLATE(Measure, TransposeHalves, 1);
BENCHMARK_TEMPLATE(Measure, UnpackAvx, 1);
BENCHMARK_TEMPLATE(Measure, Baseline, 2);
BENCHMARK_TEMPLATE(Measure, TransposeHalves, 2);
BENCHMARK_TEMPLATE(Measure, UnpackAvx, 2);

template <auto Transpose>
void MeasureBatch(benchmark::State& state) {
    constexpr int kBatchSize = 32;
    Input inputs[kBatchSize]{};
    Output outputs[kBatchSize]{};
    for (int i = 0; i < kBatchSize; ++i) {
        inputs[i] = MakeInput(i * 32);
    }
    benchmark::DoNotOptimize(inputs[0].data());
    benchmark::DoNotOptimize(outputs[0].data());
    for (auto iteration : state) {
        for (int i = 0; i < kBatchSize; ++i) {
            outputs[i] = Transpose(inputs[i]);
        }
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(state.iterations() * kBatchSize);
}

BENCHMARK_TEMPLATE(MeasureBatch, Baseline);
BENCHMARK_TEMPLATE(MeasureBatch, TransposeHalves);
BENCHMARK_TEMPLATE(MeasureBatch, UnpackAvx);

} // namespace

int main(int argc, char** argv) {
    if (!Check<Baseline>() || !Check<TransposeHalves>() || !Check<UnpackAvx>()) {
        std::fputs("Transpose256 lane verification failed.\n", stderr);
        return 1;
    }
    benchmark::Initialize(&argc, argv);
    if (benchmark::ReportUnrecognizedArguments(argc, argv)) {
        return 1;
    }
    benchmark::RunSpecifiedBenchmarks();
    benchmark::Shutdown();
}
