# Simkern

A collection of numerical kernels implemented in Fortran, C++20, AVX2, and AVX-512 intrinsics meant for experimenting with SIMD, multithreading, and CUDA. Each kernel is individually documented under docs/

# Building and Benchmarking 


# Currently Implemented

| Kernel | Fortran | C++ | AVX2 | AVX-512 | CUDA |
|:-------|:-------:|:---:|:----:|:-------:|-----:|
| heat3d | ✓      | ✓   | ✓  |✓       |      |



# External Dependencies

- **[Google Benchmark](https://github.com/google/benchmark)** 

Google Benchmark is linked into the benchmark executables through CMake.


# License

Licensed under the [MIT License](LICENSE).

