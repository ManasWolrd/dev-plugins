#pragma once

#if defined(__aarch64__) || defined(_M_ARM64)
#define PLUGINSHARED_ARCH_ARM64 1
#else
#define PLUGINSHARED_ARCH_ARM64 0
#endif

#if defined(__x86_64__) || defined(_M_X64)
#define PLUGINSHARED_ARCH_X86_64 1
#else
#define PLUGINSHARED_ARCH_X86_64 0
#endif

// The plugin build currently enables ARM64 DSP on macOS, Linux and Windows.
#if PLUGINSHARED_ARCH_ARM64 && (defined(__APPLE__) || defined(__linux__) || defined(_WIN32))
#define PLUGINSHARED_SUPPORTED_ARM64 1
#else
#define PLUGINSHARED_SUPPORTED_ARM64 0
#endif
