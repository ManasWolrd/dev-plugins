#include <benchmark/benchmark.h>
#include <cstdio>

#include "../src/dsp/scatter.hpp"

namespace {

using vital_reverb::dsp_detail::ScatterBaseline;
using vital_reverb::dsp_detail::ScatterCandidate;
using Vector = simd::SelectedFloat;
using Block = simd::Array<Vector, 16 / simd::LaneSize<Vector>, sizeof(Vector)>;

constexpr int kLanes = simd::LaneSize<Vector>;

bool CheckMatrix() {
    for (int input = 0; input < 16; ++input) {
        Block basis{};
        basis[input / kLanes][input % kLanes] = 1.0f;
        auto baseline = ScatterBaseline(basis);
        auto candidate = ScatterCandidate(basis);
        for (int output = 0; output < 16; ++output) {
            const float expected = (input / 4 == output / 4 ? 0.5f : -0.5f)
                                 * (input % 4 == output % 4 ? 0.5f : -0.5f);
            if (baseline[output / kLanes][output % kLanes] != expected
                || candidate[output / kLanes][output % kLanes] != expected) {
                return false;
            }
        }
    }
    return true;
}

template <Block (*Scatter)(const Block&) noexcept, int Chains>
void Measure(benchmark::State& state) {
    Block blocks[Chains]{};
    for (int chain = 0; chain < Chains; ++chain) {
        for (int i = 0; i < 16; ++i) {
            blocks[chain][i / kLanes][i % kLanes] = float((i + chain * 5) % 13 - 6) / 16.0f;
        }
    }
    for (auto iteration : state) {
        for (auto& block : blocks) {
            for (auto& row : block) {
                benchmark::DoNotOptimize(row);
            }
        }
        for (int step = 0; step < 32; ++step) {
            for (auto& block : blocks) {
                block = Scatter(block);
            }
        }
    }
    for (auto& block : blocks) {
        for (auto& row : block) {
            benchmark::DoNotOptimize(row);
        }
    }
    state.SetItemsProcessed(state.iterations() * 32 * Chains);
}

BENCHMARK_TEMPLATE(Measure, ScatterBaseline, 1);
BENCHMARK_TEMPLATE(Measure, ScatterCandidate, 1);
BENCHMARK_TEMPLATE(Measure, ScatterBaseline, 2);
BENCHMARK_TEMPLATE(Measure, ScatterCandidate, 2);
}

int main(int argc, char** argv) {
    if (!CheckMatrix()) {
        std::fputs("Scatter matrix verification failed.\n", stderr);
        return 1;
    }
    benchmark::Initialize(&argc, argv);
    if (benchmark::ReportUnrecognizedArguments(argc, argv)) {
        return 1;
    }
    benchmark::RunSpecifiedBenchmarks();
    benchmark::Shutdown();
}
