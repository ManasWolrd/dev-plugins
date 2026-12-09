# VitalReverb FDN scatter benchmark

Configure with `-DBUILD_VITAL_REVERB_BENCHMARKS=ON` and build the benchmark targets in RelWithDebInfo. These commands use an existing multi-config build directory on Windows.

```powershell
cmake -S . -B build -DBUILD_VITAL_REVERB_BENCHMARKS=ON
cmake --build build --config RelWithDebInfo --target vital_reverb_scatter_benchmarks
build/plugins/vital_reverb/bench/RelWithDebInfo/vital_reverb_scatter_avx.exe --benchmark_min_time=0.20s --benchmark_repetitions=11 --benchmark_enable_random_interleaving=true --benchmark_report_aggregates_only=true
```

Run only the executables for ISAs supported by the CPU. The available suffixes are `sse2`, `sse4` (SSE4.1), `avx`, `avx2`, and `avx2_fma` on x86-64, and `neon` on ARM64.

Each executable checks both matrices on all 16 basis vectors before timing. One dependent chain measures scatter latency. Two independent chains show how much the processor can overlap their work. Each benchmark iteration runs 32 scatters per chain. Divide the reported Time by 32 or 64 to get wall-clock nanoseconds per scatter. The benchmark measures the matrix kernel in isolation.
