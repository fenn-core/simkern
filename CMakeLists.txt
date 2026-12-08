cmake_minimum_required(VERSION 3.21)

project(simkern LANGUAGES C CXX Fortran)

get_property(multi_config GLOBAL PROPERTY GENERATOR_IS_MULTI_CONFIG)

if(multi_config)
    message(FATAL_ERROR "SimKern requires a single-config generator")
endif()

set(CMAKE_BUILD_TYPE "" CACHE STRING "" FORCE)

set(CMAKE_C_FLAGS "" CACHE STRING "" FORCE)
set(CMAKE_CXX_FLAGS "" CACHE STRING "" FORCE)
set(CMAKE_Fortran_FLAGS "" CACHE STRING "" FORCE)
set(CMAKE_EXE_LINKER_FLAGS "" CACHE STRING "" FORCE)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SIMKERN_OUTPUT_DIR "${PROJECT_SOURCE_DIR}/output")

file(MAKE_DIRECTORY
        "${SIMKERN_OUTPUT_DIR}/heat3d"
)

include(cmake/simkern.cmake)

find_package(benchmark CONFIG REQUIRED)


simkern_add_problem(heat3d)

simkern_add_cpp_backend(
        heat3d
        gcc_scalar
        SIMKERN_GCC_SCALAR
)

simkern_add_cpp_backend(
        heat3d
        gcc_vector
        SIMKERN_GCC_VECTOR
)

simkern_add_clang_backend(
        heat3d
        clang_scalar
        SIMKERN_CLANG_SCALAR
)

simkern_add_clang_backend(
        heat3d
        clang_vector
        SIMKERN_CLANG_VECTOR
)

simkern_add_backend(
        heat3d
        avx2
        avx2/heat3d.cpp
        SIMKERN_AVX2
)

simkern_add_backend(
        heat3d
        avx_512
        avx_512/heat3d.cpp
        SIMKERN_AVX_512
)

simkern_add_backend(
        heat3d
        fortran
        fortran/heat3d.f90
        SIMKERN_FORTRAN
)

simkern_add_benchmark(
        heat3d
        experiments/heat3d/benchmark.cpp
)