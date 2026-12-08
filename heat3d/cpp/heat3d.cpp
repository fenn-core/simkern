#include <cstddef>
#include "heat3d-core.h"

#ifdef SIMKERN_OUTPUT
#include <cstdio>
#endif


extern "C" void SIMKERN_KERNEL(double r)
{
    double center_w = 1.0 - 6.0 * r;
    std::size_t nx_ny = nx * ny;

    for (std::size_t k = 1; k < nz - 1; ++k)
    {
        for (std::size_t j = 1; j < ny - 1; ++j)
        {
            for (std::size_t i = 1; i < nx - 1; ++i)
            {
                std::size_t idx = i + j * nx + k * nx_ny;
                next[idx] = center_w * current[idx] +
                    r *
                        (current[idx - 1] + current[idx + 1] + current[idx - nx] +
                         current[idx + nx] + current[idx - nx_ny] + current[idx + nx_ny]);
            }
        }
    }

    heat3d_swap();

#ifdef SIMKERN_OUTPUT
    FILE* file = std::fopen("output/heat3d/snapshot.bin", "wb");

    if (file) {
        std::fwrite(current, sizeof(double), nx * ny * nz, file);
        std::fclose(file);
    }
#endif
}