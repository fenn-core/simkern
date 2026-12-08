#include <benchmark/benchmark.h>
#include <cmath>
#include "heat3d.h"


extern "C" void heat3d_gcc_scalar(double r);
extern "C" void heat3d_gcc_vector(double r);
extern "C" void heat3d_clang_scalar(double r);
extern "C" void heat3d_clang_vector(double r);
extern "C" void heat3d_avx2(double r);
extern "C" void heat3d_avx_512(double r);
extern "C" void heat3d_fortran(double r);


static double sin3d(double x, double y, double z)
{
    return std::sin(x) + std::sin(y) + std::sin(z);
}


static void BM_Heat3D_GCC_Scalar(benchmark::State& state)
{
    heat3d_alloc(100, 100, 100);
    heat3d_init(sin3d, 0.1);
    double r = 0.1;

    for (auto _ : state) {
        heat3d_gcc_scalar(r);
    }

    heat3d_destroy();
}


static void BM_Heat3D_GCC_Vector(benchmark::State& state)
{
    heat3d_alloc(100, 100, 100);
    heat3d_init(sin3d, 0.1);
    double r = 0.1;

    for (auto _ : state) {
        heat3d_gcc_vector(r);
    }

    heat3d_destroy();
}


static void BM_Heat3D_CLANG_Scalar(benchmark::State& state)
{
    heat3d_alloc(100, 100, 100);
    heat3d_init(sin3d, 0.1);
    double r = 0.1;

    for (auto _ : state) {
        heat3d_clang_scalar(r);
    }

    heat3d_destroy();
}


static void BM_Heat3D_CLANG_Vector(benchmark::State& state)
{
    heat3d_alloc(100, 100, 100);
    heat3d_init(sin3d, 0.1);
    double r = 0.1;

    for (auto _ : state) {
        heat3d_clang_vector(r);
    }

    heat3d_destroy();
}


static void BM_Heat3D_AVX2(benchmark::State& state)
{
    heat3d_alloc(100, 100, 100);
    heat3d_init(sin3d, 0.1);
    double r = 0.1;

    for (auto _ : state) {
        heat3d_avx2(r);
    }

    heat3d_destroy();
}


static void BM_Heat3D_AVX_512(benchmark::State& state)
{
    heat3d_alloc(100, 100, 100);
    heat3d_init(sin3d, 0.1);
    double r = 0.1;

    for (auto _ : state) {
        heat3d_avx_512(r);
    }

    heat3d_destroy();
}


static void BM_Heat3D_Fortran(benchmark::State& state)
{
    heat3d_alloc(100, 100, 100);
    heat3d_init(sin3d, 0.1);
    double r = 0.1;

    for (auto _ : state) {
        heat3d_fortran(r);
    }

    heat3d_destroy();
}


BENCHMARK(BM_Heat3D_GCC_Scalar);
BENCHMARK(BM_Heat3D_GCC_Vector);
BENCHMARK(BM_Heat3D_CLANG_Scalar);
BENCHMARK(BM_Heat3D_CLANG_Vector);
BENCHMARK(BM_Heat3D_AVX2);
BENCHMARK(BM_Heat3D_AVX_512);
BENCHMARK(BM_Heat3D_Fortran);
BENCHMARK_MAIN();



