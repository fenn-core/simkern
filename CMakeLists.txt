cmake_minimum_required(VERSION 3.25)

project(simkern LANGUAGES C CXX Fortran)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

include("${PROJECT_SOURCE_DIR}/cmake/simkern.cmake")


simkern_add_problem(heat3d)

simkern_add_backend(heat3d cpp cpp/heat3d.cpp)
simkern_add_backend(heat3d f90 fortran/heat3d.f90)