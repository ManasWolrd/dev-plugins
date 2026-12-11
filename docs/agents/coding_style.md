# Naming

| Category | Style | Examples |
|------|------|------|
| Namespaces | `lower_snake_case` | `qwqdsp_cephes`, `qwqdsp_oscillator` |
| Structs and classes | `PascalCase` | `struct Bessel`, `class EllipticSineOsc` |
| Functions and methods | `PascalCase` | `GetWorkDir()`, `OutputFile()`, `i0()` |
| Ordinary variables | `snake_case` | `bf_i0`, `total_errs` |
| Member variables | `snake_case_` | `sample_rate_`, `phase_` |
| Compile-time constants | `k` prefix followed by `PascalCase` | `kNum`, `kA`, `kPIO2`, `kTableSize` |
| Macros | `UPPER_SNAKE_CASE` | `QWQDSP_WORK_DIR`, `QWQDSP_HAVE_IPP` |

# Code

- C++20
- Use `static constexpr` for coefficient arrays.
- Use `#pragma once` in header files.
- When using `plugins\pluginshared\include\pluginshared\simd` types, you should use simd::Array, otherwise an unalign access exception will happen
- Default to `Debug` for development and code verification. Use `RelWithDebInfo` only when measuring performance or when compiler optimizations are explicitly required.

# Comments

When edit or create file, write new comments in English.

Default to no comments. Comment only information that cannot be readily inferred from the code: rationale, invariants, constraints, non-obvious algorithms, and subtle correctness requirements.

Explain why, not what. Prefer self-explanatory code. Never narrate control flow, restate identifiers, add decorative section headers, or document the history of the current task. Do not invent rationale.

Existing comment density is not a style precedent.

A comment is justified only if removing it would cause a competent maintainer to lose important information.

# clang-format

Agents should run `clang-format` only when asked. Strict adherence to its formatting is optional for agents. Human maintainers run it periodically.
