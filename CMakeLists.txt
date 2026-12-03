cmake_minimum_required(VERSION 3.25)

project(simkern LANGUAGES C CXX Fortran)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(heat3d_core OBJECT
    heat3d/heat3d-core.c
)

target_include_directories(heat3d_core PUBLIC
    ${PROJECT_SOURCE_DIR}/heat3d
)

target_compile_options(heat3d_core PRIVATE
    "$<$<COMPILE_LANGUAGE:C,CXX>:-Wall;-Wextra;-Wpedantic;-Werror=return-type>"
)

add_executable(heat3d_cpp
    heat3d/cpp/heat3d.cpp
)
target_include_directories(heat3d_cpp PRIVATE ${PROJECT_SOURCE_DIR}/heat3d/cpp)

target_link_libraries(heat3d_cpp PRIVATE heat3d_core)

add_executable(heat3d_f90
    heat3d/fortran/heat3d.f90
)
target_include_directories(heat3d_f90 PRIVATE ${PROJECT_SOURCE_DIR}/heat3d/fortran)
target_link_libraries(heat3d_f90 PRIVATE heat3d_core)

set_target_properties(heat3d_f90 PROPERTIES LINKER_LANGUAGE Fortran)
