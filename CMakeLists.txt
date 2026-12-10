################################################################################
#                                   LICENSE                                    #
################################################################################
#   This file is part of libtmpl.                                              #
#                                                                              #
#   libtmpl is free software: you can redistribute it and/or modify            #
#   it under the terms of the GNU General Public License as published by       #
#   the Free Software Foundation, either version 3 of the License, or          #
#   (at your option) any later version.                                        #
#                                                                              #
#   libtmpl is distributed in the hope that it will be useful,                 #
#   but WITHOUT ANY WARRANTY; without even the implied warranty of             #
#   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the              #
#   GNU General Public License for more details.                               #
#                                                                              #
#   You should have received a copy of the GNU General Public License          #
#   along with libtmpl.  If not, see <https://www.gnu.org/licenses/>.          #
################################################################################
#   Author:     Ryan Maguire                                                   #
#   Date:       January 23, 2026                                               #
################################################################################
cmake_minimum_required(VERSION 3.14)

# libtmpl is written entirely in C and some assembly.
project(libtmpl C ASM)

# Choose release mode by default if the user does not specify a build type.
get_property(TMPL_MULTI_CONFIG GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)
if (NOT TMPL_MULTI_CONFIG AND NOT CMAKE_BUILD_TYPE)
    set(
        CMAKE_BUILD_TYPE Release CACHE STRING
        "Build type: Debug, Release, RelWithDebInfo, or MinSizeRel" FORCE
    )
endif()

# Default build options for libtmpl.
option(BUILD_SHARED_LIBS "Build shared library" OFF)

# OpenMP support, useful for parallel processing. Disabled by default
# since OpenMP is not a required dependency for libtmpl.
option(OMP "Enable OpenMP support" OFF)

# Whether or not to use libtmpl's implementation of libm, or the one that
# comes with your C compiler. If you disable this, then your compiler must
# support the C99 standard (or higher). The original C89 standard lacks many
# useful math functions that libtmpl requires (and implements).
option(NO_MATH "Do not use libtmpl's implementation of libm" OFF)

# Whether or not to compile long long functions. On some platforms, like
# 64-bit GNU/Linux, long and long long are the same type, so compiling the
# long long versions is redundant.
option(NO_LONGLONG "Do not build long long functions" OFF)

# Whether small functions should be inlined. If you want the symbols for
# all libtmpl functions available in the generated library file, then you
# should enable this. This is useful if you are using something like the
# D programming languages interface to C functions. But note, benchmarks
# show that inlining small functions produces a significant speed boost
# (2x in some cases).
option(NO_INLINE "Disable inlining" OFF)

# Enable the always_inline attribute for small functions on supported compilers
# (enabled by default). config.c falls back to plain inline if unsupported.
option(ALWAYS_INLINE "Force always_inline attributes if supported" ON)

# Enable native CPU instructions (-march=native or -mcpu=native) if the compiler
# supports them (enabled by default). SIMD_FAST_MATH always enables this.
option(NATIVE "Enable native CPU instructions if supported" ON)

# Do not use type punning for any functions. Most compilers support
# type punning, disabling this can produce a serious performance hit
# (10x or worse in some cases).
option(NO_IEEE "Disable IEEE-754 optimization (use portable code)" OFF)

# Do not attempt to use fixed-width integers. Enabling this may
# harm performance.
option(NO_INT "Disable fixed-width integer probing" OFF)

# Do not use any assembly code, C code only. Not recommended, this file will
# detect your architecture and select the correct assembly code if possible,
# and fall back to C code if the architecture is not supported. Many of the
# assembly functions are significantly faster than their C counterparts.
option(NO_ASM "Disable all assembly code" OFF)

# Some functions in src/assembly/ have both a .S file and a .c file written with
# GNU inline assembly. If the compiler supports GNU inline assembly, the .c
# files are used, since with LTO they can be inlined across translation units.
# Enable this to use the .S files instead. SIMD_FAST_MATH always uses .S files.
option(NO_INLINE_ASM "Use .S files instead of GNU inline assembly .c files" OFF)

# Use the Flat Assembly (FASM) instead of the GNU Assembly language (GAS).
# Benchmarks show FASM is just as fast as GAS, it is worth experiment with.
option(FASM "Use FASM instead of GAS (Requires fasm installed)" OFF)

# Use the standard library function memcpy instead of for-loops.
option(USE_MEMCPY "Use memcpy instead of for-loops" OFF)

# Enable very aggressive optimizations and use OpenMP to create SIMD versions of
# several of libtmpl's functions. Only supported by a few compilers (GCC 15+).
# It enables -ffast-math, -march=native, and -fopenmp-simd, and requires C23
# attributes to protect functions like 2Sum and 2Prod from these optimizations.
# With appropriate hardware this can double the speed of some functions, at the
# cost of slightly larger error (roughly 1-4 ULP instead of 1-2 ULP).
option(SIMD_FAST_MATH "Enable aggressive SIMD fast-math vectorization" OFF)

# Disable the -flto flag (link-time optimization). Some compilers do not support
# it. NVIDIA's nvc is detected automatically by check_ipo_supported() below.
option(NO_LTO "Disable link-time optimization (-flto)" OFF)

# Manually override the detected architecture. The Makefile uses uname -m, CMake
# uses CMAKE_SYSTEM_PROCESSOR. When emulating (e.g. running i386 binaries on an
# x86_64 host) the detected value may be wrong Set this to pick the correct
# assembly code. This has no effect when NO_ASM is enabled.
set(ARCH "" CACHE STRING "Override detected architecture (e.g. i386)")

# Any extra flags to pass to the C compiler.
set(EXTRA_FLAGS "" CACHE STRING "Extra flags passed to the C compiler")

# Detect the architecture. Honor the manual ARCH override if given, otherwise
# fall back to what CMake probed for the target processor.
if (ARCH)
    string(TOLOWER "${ARCH}" TMPL_ARCH)
else()
    string(TOLOWER "${CMAKE_SYSTEM_PROCESSOR}" TMPL_ARCH)
endif()

if(TMPL_ARCH MATCHES "amd64|x86_64")
    set(TMPL_ARCH "x86_64")
elseif(TMPL_ARCH MATCHES "i386|i686|x86")
    set(TMPL_ARCH "i386")
elseif(TMPL_ARCH MATCHES "aarch64|arm64")
    set(TMPL_ARCH "aarch64")
elseif(TMPL_ARCH MATCHES "armv7.*")
    set(TMPL_ARCH "armv7l")
elseif(TMPL_ARCH MATCHES "ppc64|powerpc|chrp")
    set(TMPL_ARCH "ppc64")
endif()

message(STATUS "libtmpl detected architecture: ${TMPL_ARCH}")

# Grab all of the C sources. Files in src/assembly/ are selected further below.
file(GLOB_RECURSE SOURCES RELATIVE "${CMAKE_CURRENT_SOURCE_DIR}" "src/*.c")
list(FILTER SOURCES EXCLUDE REGEX "^src/assembly/")

set(CONFIG_FLAGS "")

# Remove libm files if the user does not want libtmpl's implementation.
if (NO_MATH)
    list(FILTER SOURCES EXCLUDE REGEX ".*_math_.*\\.c$")

# Otherwise, add USE_MATH to the config flags.
else()
    list(APPEND CONFIG_FLAGS TMPL_SET_USE_MATH_TRUE)
endif()

# If inline support is available, remove the non-inline versions.
if (NOT NO_INLINE)
    list(APPEND CONFIG_FLAGS TMPL_SET_INLINE_TRUE)
    list(FILTER SOURCES EXCLUDE REGEX ".*_no_inline_.*\\.c$")
endif()

# Users may wish to force inlining functions. config.c only does this if the
# corresponding macro is set.
if (ALWAYS_INLINE)
    list(APPEND CONFIG_FLAGS TMPL_SET_ALWAYS_INLINE_TRUE)
endif()

# Remove long long files if long long support is not requested or available.
if (NO_LONGLONG)
    list(APPEND CONFIG_FLAGS TMPL_SET_LONGLONG_FALSE)
    list(FILTER SOURCES EXCLUDE REGEX ".*llong\\.c$")
endif()

# Disable IEEE-754 type-punning if requested (not recommended).
if (NO_IEEE)
    list(APPEND CONFIG_FLAGS TMPL_SET_TMPL_USE_IEEE_FALSE)
endif()

# Disable use of memcpy if requested.
if (USE_MEMCPY)
    list(APPEND CONFIG_FLAGS TMPL_SET_USE_MEMCPY_TRUE)
endif()

# Disable fixed-width integers if not requested (not recommended).
if (NO_INT)
    list(APPEND CONFIG_FLAGS TMPL_SET_NO_INT)
endif()

# Set the SIMD fast-math config macro. The matching compile and link flags
# (-ffast-math, -march=native, -fopenmp-simd) are added later in the
# compiler-flags section, since they belong to the targets, not to config.c.
if (SIMD_FAST_MATH)
    list(APPEND CONFIG_FLAGS TMPL_SET_USE_SIMD_FAST_MATH_TRUE)
endif()

# The files tmpl_config.h, tmpl_float.h, and more, are all created by the
# config.c file which probes the compiler and runs before the main build.
add_executable(tmpl_config_generate config.c)

# Add the config flags for config.c.
target_compile_definitions(tmpl_config_generate PRIVATE ${CONFIG_FLAGS})

add_custom_command(
    OUTPUT ${CMAKE_CURRENT_SOURCE_DIR}/include/tmpl_config.h
    BYPRODUCTS
        ${CMAKE_CURRENT_SOURCE_DIR}/include/tmpl_inttype.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/tmpl_limits.h
        ${CMAKE_CURRENT_SOURCE_DIR}/include/tmpl_float.h
    COMMAND tmpl_config_generate
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    DEPENDS tmpl_config_generate
    COMMENT "Generating tmpl_config.h with flags: ${CONFIG_FLAGS}"
)

add_custom_target(
    generate_config DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/include/tmpl_config.h
)

# Add the assembly sources next.
set(ASM_SOURCES "")

# Small test program used to check if GNU inline assembly is supported.
set(INLINE_ASM_FILE config/tmpl_config_determine_inline_assembly_support.c)

# Assembly code is enabled by default.
if (NOT NO_ASM)

    # Check if MSVC (Visual Studio) is used.
    # MSVC cannot compile GAS (.S) files directly.
    if (MSVC)

        # Pick the assembler using the compiler's target.
        set(MSVC_ASM_DIR "")

        # Create lists of valid strings for architectures with MSVC.
        set(X86_ARCHS x86 X86 i386 I386 i686 I686)
        set(X64_ARCHS x64 X64 x86_64 X86_64 amd64)
        set(ARM_ARCHS arm64 ARM64)

        if (CMAKE_C_COMPILER_ARCHITECTURE_ID IN_LIST X64_ARCHS)
            set(MSVC_ASM_DIR "x86_64_msvc")
            set(MSVC_ASM_LANG ASM_MASM)
            message(STATUS "libtmpl using MSVC x64 assembly")

        elseif (CMAKE_C_COMPILER_ARCHITECTURE_ID IN_LIST X86_ARCHS)
            set(MSVC_ASM_DIR "i386_msvc")
            set(MSVC_ASM_LANG ASM_MASM)
            message(STATUS "libtmpl using MSVC x86 assembly")

        # The MSVC ARM assembler (armasm64) requires CMake 3.26 or later.
        elseif (CMAKE_C_COMPILER_ARCHITECTURE_ID IN_LIST ARM_ARCHS)

            # The MSVC ARM assembler (armasm64) requires CMake 3.26 or later.
            if (CMAKE_VERSION VERSION_GREATER_EQUAL 3.26)
                set(MSVC_ASM_DIR "aarch64_msvc")
                set(MSVC_ASM_LANG ASM_MARMASM)
                message(STATUS "libtmpl using MSVC arm64 assembly")
            endif()
        endif()

        if (MSVC_ASM_DIR)
            enable_language(${MSVC_ASM_LANG})

            file(GLOB ASM_SOURCES "src/assembly/${MSVC_ASM_DIR}/*.i")

            # Exclude corresponding C files.
            foreach(f ${ASM_SOURCES})
                get_filename_component(fname ${f} NAME_WE)
                string(REPLACE "_${MSVC_ASM_DIR}" "" pure_name ${fname})
                list(FILTER SOURCES EXCLUDE REGEX ".*${pure_name}\\.c$")
            endforeach()

            set_source_files_properties(
                ${ASM_SOURCES} PROPERTIES LANGUAGE ${MSVC_ASM_LANG}
            )
        endif()
    else()
        if (FASM AND TMPL_ARCH STREQUAL "x86_64")
            find_program(FASM_EXECUTABLE fasm)

            if (NOT FASM_EXECUTABLE)
                message(
                    FATAL_ERROR
                    "FASM enabled but 'fasm' executable not found."
                )
            else()
                message(STATUS "Using FASM for x86-64 assembly code.")
            endif()

            # Location of all of the FASM file.
            file(GLOB ASM_FILES "src/assembly/fasm/*.fasm")

            foreach(f ${ASM_FILES})
                get_filename_component(fname ${f} NAME_WE)
                set(f_out "${CMAKE_CURRENT_BINARY_DIR}/${fname}.o")

                add_custom_command(
                    OUTPUT ${f_out}
                    COMMAND ${FASM_EXECUTABLE} ${f} ${f_out} > fasm.log
                    DEPENDS ${f}
                    COMMENT "Building ASM object ${f}"
                    COMMAND rm -f fasm.log
                )

                list(APPEND ASM_SOURCES ${f_out})
            endforeach()
        else()
            file(GLOB ASM_SOURCES "src/assembly/${TMPL_ARCH}/*.S")

            # SIMD_FAST_MATH adds the SIMD clones and always uses the .S files.
            # Otherwise, if GNU inline assembly is supported, the .c files in
            # src/assembly/ replace their .S counterparts (see NO_INLINE_ASM).
            if (SIMD_FAST_MATH)
                file(GLOB SIMD_ASM_SOURCES "src/assembly/${TMPL_ARCH}/simd/*.S")
            elseif (NOT NO_INLINE_ASM)
                try_compile(
                    TMPL_HAVE_GNU_ASM ${CMAKE_CURRENT_BINARY_DIR}
                    ${CMAKE_CURRENT_SOURCE_DIR}/${INLINE_ASM_FILE}
                )

                if (TMPL_HAVE_GNU_ASM)
                    file(
                        GLOB INLINE_ASM_SOURCES "src/assembly/${TMPL_ARCH}/*.c"
                    )

                    foreach(f ${INLINE_ASM_SOURCES})
                        string(REGEX REPLACE "\\.c$" ".S" f_asm ${f})
                        list(REMOVE_ITEM ASM_SOURCES ${f_asm})
                    endforeach()

                    list(APPEND ASM_SOURCES ${INLINE_ASM_SOURCES})
                endif()
            endif()
        endif()

        # Exclude corresponding C files.
        foreach(f ${ASM_SOURCES})
            get_filename_component(fname ${f} NAME_WE)
            string(REPLACE "_${TMPL_ARCH}" "" pure_name ${fname})
            list(FILTER SOURCES EXCLUDE REGEX ".*${pure_name}\\.c$")
        endforeach()

        # The SIMD clones do not replace any C files, add them after the loop.
        list(APPEND ASM_SOURCES ${SIMD_ASM_SOURCES})
    endif()

    # Remove the assembly libm files if libtmpl's algorithms are not requested.
    if (NO_MATH)
        list(FILTER ASM_SOURCES EXCLUDE REGEX "_math_[^/]*$")
    endif()

    # Remove the long long assembly files if long long is not requested.
    if (NO_LONGLONG)
        list(FILTER ASM_SOURCES EXCLUDE REGEX "llong_${TMPL_ARCH}[^/]*$")
    endif()
endif()

# Needed to get libtmpl to compile when using MinGW or MSYS2 on Windows.
if (MINGW OR MSYS)
    set(CMAKE_C_USE_RESPONSE_FILE_FOR_OBJECTS 1)
    set(CMAKE_ASM_USE_RESPONSE_FILE_FOR_OBJECTS 1)
    set(CMAKE_C_RESPONSE_FILE_LINK_FLAG "@")
    message(STATUS "Building in MinGW / MSYS environment.")
endif()

# Add sources for libtmpl (C and assembly).
add_library(tmpl ${SOURCES} ${ASM_SOURCES})

# Ensure config is generated before building library
add_dependencies(tmpl generate_config)

# Add libtmpl to the include path.
target_include_directories(
    tmpl PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>
)

# Check for OMP support.
if (OMP)
    find_package(OpenMP)
    if (OpenMP_C_FOUND)
        message(STATUS "libtmpl compiling with OpenMP support.")
    else()
        message(WARNING "OpenMP support requested but not found.")
    endif()
endif()

# Add compiler and linker flags.
if (NOT MSVC)

    # GCC and Clang support -march=native. Since binaries of libtmpl are
    # not provided (the user compiles from source), it is beneficial to
    # enable this flag. It provides a speed boost in many applications
    # (rss_ringoccs can see up to 23% speed boosts simply by enabling).
    include(CheckCCompilerFlag)
    check_c_compiler_flag("-march=native" COMPILER_SUPPORTS_MARCH_NATIVE)
    check_c_compiler_flag("-mcpu=native" COMPILER_SUPPORTS_MCPU_NATIVE)

    # Default flags for building libtmpl.
    target_compile_options(tmpl PRIVATE -Wall -Wextra -Wpedantic -fPIC)

    # Check if we can enable -march=native. Some architectures use -mcpu=native.
    if(NATIVE AND COMPILER_SUPPORTS_MARCH_NATIVE)
        target_compile_options(tmpl PRIVATE -march=native)
        target_compile_options(tmpl_config_generate PRIVATE -march=native)
    elseif(NATIVE AND COMPILER_SUPPORTS_MCPU_NATIVE)
        target_compile_options(tmpl PRIVATE -mcpu=native)
        target_compile_options(tmpl_config_generate PRIVATE -mcpu=native)
    endif()

    # If libtmpl's implementation of libm is not used, we need to link to libm.
    if (NO_MATH)
        target_link_libraries(tmpl PRIVATE m)
    endif()

    # Add OMP flags if necessary.
    if (OpenMP_C_FOUND)

        target_link_libraries(tmpl PRIVATE OpenMP::OpenMP_C)
    endif()
else()

    # Flags for MSVC on Windows. Warning C4146 complains about negating
    # unsigned ints. This is valid well-defined behavior in C, it is
    # equivalent to computing 2^N - n where N is the number of bits in n.
    # Turn this warning off when using MSVC.
    target_compile_options(
        tmpl PRIVATE $<$<COMPILE_LANGUAGE:C>:/W4 /wd4146>
    )

    # MSVC does not support -march=native / -mcpu=native like GCC and Clang do.
    # Instead we need to probe the architecture the compiler is targeting.
    # This is only done if NATIVE support is enabled.
    if (NATIVE AND NOT CMAKE_CROSSCOMPILING)
        include(CheckCCompilerFlag)

        # There is a test file in the config folder that probes support.
        try_run(
            TMPL_MSVC_ARCH_RUN
            TMPL_MSVC_ARCH_COMPILE
            ${CMAKE_CURRENT_BINARY_DIR}
            ${CMAKE_CURRENT_SOURCE_DIR}/config/tmpl_config_determine_msvc_arch.c
            RUN_OUTPUT_VARIABLE
            TMPL_MSVC_ARCH
        )

        string(STRIP "${TMPL_MSVC_ARCH}" TMPL_MSVC_ARCH)

        # List the supported x86-64 extensions in descending order from AVX10.2
        # (2026) all the way down to SSE4 (2007).
        set(TMPL_MSVC_ARCH_LEVELS AVX10.2 AVX10.1 AVX512 AVX2 AVX SSE4.2)
        list(FIND TMPL_MSVC_ARCH_LEVELS "${TMPL_MSVC_ARCH}" TMPL_MSVC_ARCH_IDX)

        # The probe returns -1 on failure. Fallback to SSE2 in this case.
        if (TMPL_MSVC_ARCH_COMPILE AND TMPL_MSVC_ARCH_IDX GREATER -1)
            list(
                SUBLIST TMPL_MSVC_ARCH_LEVELS ${TMPL_MSVC_ARCH_IDX} -1
                TMPL_MSVC_ARCH_LEVELS
            )

            # Older MSVC versions may lack support for newer architectures.
            # Decrement until we find one that is supported. MSVC requires SSE2
            # support as a minimum. If nothing is found, SSE2 will be used.
            foreach(level ${TMPL_MSVC_ARCH_LEVELS})
                string(MAKE_C_IDENTIFIER "TMPL_MSVC_HAS_${level}" probe)
                check_c_compiler_flag("/arch:${level}" ${probe})

                # Check if we found a supported architecture.
                if (${probe})
                    message(STATUS "libtmpl compiling with /arch:${level}")
                    target_compile_options(
                        tmpl PRIVATE $<$<COMPILE_LANGUAGE:C>:/arch:${level}>
                    )
                    target_compile_options(
                        tmpl_config_generate PRIVATE /arch:${level}
                    )
                    break()
                endif()
            endforeach()
        endif()
    endif()

    if (OpenMP_C_FOUND)
        target_compile_options(tmpl PRIVATE $<$<COMPILE_LANGUAGE:C>:/openmp>)
        target_link_libraries(tmpl PRIVATE OpenMP::OpenMP_C)
    endif()
endif()

# SIMD_FAST_MATH: aggressive fast-math vectorization (GCC 15+, clang 22+).
if (SIMD_FAST_MATH)
    include(CheckCCompilerFlag)

    # Apply a compile (and link) flag only if the active compiler accepts it.
    # check_c_compiler_flag compiles a probe, so it is both compiler and
    # architecture aware.
    function(tmpl_add_supported_flag tgt flag)
        string(MAKE_C_IDENTIFIER "TMPL_CC_HAS_${flag}" probe)
        check_c_compiler_flag("${flag}" ${probe})
        if (${probe})
            target_compile_options(${tgt} PRIVATE "${flag}")
            target_link_options(${tgt} PRIVATE "${flag}")
        endif()
    endfunction()

    if (MSVC)

        # MSVC equivalent of -ffast-math and -fopenmp-simd.
        target_compile_options(tmpl PRIVATE /fp:fast /openmp:experimental)

        # Use the conforming preprocessor to avoid legacy warnings.
        target_compile_options(
            tmpl PRIVATE $<$<COMPILE_LANGUAGE:C>:/Zc:preprocessor>
        )
    else()

        # Fast math.
        check_c_compiler_flag("-ffast-math" TMPL_CC_HAS_FFAST_MATH)
        if (TMPL_CC_HAS_FFAST_MATH)
            target_compile_options(tmpl PRIVATE -ffast-math)
        endif()

        # Tune for the build machine. GCC uses use -march=native for some
        # architectures and -mcpu=native for others.
        check_c_compiler_flag("-march=native" TMPL_CC_HAS_MARCH_NATIVE)

        if (TMPL_CC_HAS_MARCH_NATIVE)
            target_compile_options(tmpl PRIVATE -march=native)
            target_link_options(tmpl PRIVATE -march=native)
            target_compile_options(tmpl_config_generate PRIVATE -march=native)
            target_link_options(tmpl_config_generate PRIVATE -march=native)
        else()
            tmpl_add_supported_flag(tmpl -mcpu=native)
            tmpl_add_supported_flag(tmpl_config_generate -mcpu=native)
        endif()

        # OpenMP SIMD vectorizer only, the full OpemMP runtime is not needed.
        tmpl_add_supported_flag(tmpl -fopenmp-simd)
    endif()
endif()

# Extra user-supplied compiler flags.
if (EXTRA_FLAGS)
    separate_arguments(EXTRA_FLAGS_LIST NATIVE_COMMAND "${EXTRA_FLAGS}")
    target_compile_options(tmpl PRIVATE ${EXTRA_FLAGS_LIST})
    target_compile_options(tmpl_config_generate PRIVATE ${EXTRA_FLAGS_LIST})
endif()

# Check for support for link-time optimization.
include(CheckIPOSupported)
check_ipo_supported(RESULT result)

# Add LTO if possible.
if (result AND NOT NO_LTO)
    message(STATUS "libtmpl compiling with LTO enabled.")
    set_property(TARGET tmpl PROPERTY INTERPROCEDURAL_OPTIMIZATION TRUE)
    set_property(TARGET tmpl PROPERTY INTERPROCEDURAL_OPTIMIZATION_DEBUG FALSE)
endif()

# Install binary files (.so, .lib, .dll, or .a).
install(
    TARGETS tmpl
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

# Install header files.
install(DIRECTORY include/ DESTINATION include/libtmpl/include)
