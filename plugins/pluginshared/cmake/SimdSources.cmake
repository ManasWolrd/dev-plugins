function(plugin_add_simd_sources target dsp_dir)
    target_link_libraries(${target} PUBLIC cpp_simd_detector)

    get_target_property(architectures ${target} OSX_ARCHITECTURES)
    if(NOT APPLE OR NOT architectures)
        if(CMAKE_CXX_COMPILER_ARCHITECTURE_ID)
            set(architectures "${CMAKE_CXX_COMPILER_ARCHITECTURE_ID}")
        else()
            set(architectures "${CMAKE_SYSTEM_PROCESSOR}")
        endif()
    endif()

    set(has_x86 FALSE)
    set(has_arm FALSE)
    foreach(architecture IN LISTS architectures)
        string(TOLOWER "${architecture}" architecture)
        if(architecture MATCHES "^(x86_64|amd64|x64)$")
            set(has_x86 TRUE)
        elseif(architecture MATCHES "^(aarch64|arm64)$")
            if(NOT CMAKE_SYSTEM_NAME MATCHES "^(Darwin|Linux|Windows)$")
                message(FATAL_ERROR "ARM64 SIMD requires macOS, Linux or Windows for ${target}")
            endif()
            set(has_arm TRUE)
        else()
            message(FATAL_ERROR "Unsupported SIMD architecture for ${target}: ${architecture}")
        endif()
    endforeach()

    set(dispatcher "${dsp_dir}/dispatch.cpp")
    target_sources(${target} PRIVATE "${dispatcher}")
    set_source_files_properties("${dispatcher}" PROPERTIES SKIP_UNITY_BUILD_INCLUSION ON)

    set(dsp_flags "-ffast-math")
    if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
        string(APPEND dsp_flags " -Wno-nan-infinity-disabled")
    endif()
    if(has_arm)
        set(neon "${dsp_dir}/dsp_neon.cpp")
        target_sources(${target} PRIVATE "${neon}")
        set_source_files_properties("${neon}" PROPERTIES
            COMPILE_FLAGS "${dsp_flags}"
            SKIP_UNITY_BUILD_INCLUSION ON
        )
    endif()

    if(has_x86)
        foreach(profile IN ITEMS
            "sse2|-msse2"
            "sse4|-msse4.1"
            "avx|-mavx"
            "avx2|-mavx2"
            "avx2_fma|-mavx2 -mfma"
        )
            string(REPLACE "|" ";" fields "${profile}")
            list(GET fields 0 isa)
            list(GET fields 1 flags)
            if(APPLE AND has_arm)
                # The ARM slice compiles an empty translation unit for x86 sources.
                string(REPLACE " " " -Xarch_x86_64 " flags "${flags}")
                set(flags "-Xarch_x86_64 ${flags}")
            endif()
            set(source "${dsp_dir}/dsp_${isa}.cpp")
            target_sources(${target} PRIVATE "${source}")
            set_source_files_properties("${source}" PROPERTIES
                COMPILE_FLAGS "${flags} ${dsp_flags}"
                SKIP_UNITY_BUILD_INCLUSION ON
            )
        endforeach()
    endif()
endfunction()
