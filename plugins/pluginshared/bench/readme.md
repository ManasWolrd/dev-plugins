# Transpose256 benchmark

Configure and build with an existing multi-config build directory.

```powershell
cmake -S . -B build -DBUILD_PLUGINSHARED_BENCHMARKS=ON
cmake --build build --config RelWithDebInfo --target transpose256_benchmarks
build/plugins/pluginshared/bench/RelWithDebInfo/transpose256_avx.exe --benchmark_min_time=0.20s --benchmark_repetitions=11 --benchmark_enable_random_interleaving=true --benchmark_report_aggregates_only=true
```

The executable suffixes are `avx`, `avx2`, and `avx2_fma`. Run the profiles supported by the CPU.

The benchmark checks all 32 output lanes against the scalar transpose before timing. It compares the shared implementation, two 128-bit transposes followed by combines, and explicit AVX unpack and shuffle instructions. One or two dependent chains feed the low and high output halves back into the next iteration. The batch benchmark reads 32 independent inputs and stores all outputs. Divide the reported wall time by 32 for one chain or a batch, or by 64 for two chains, to get nanoseconds per transpose including the corresponding feedback or memory work.
