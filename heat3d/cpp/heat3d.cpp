#include <cstddef>
#include "heat3d-core.h"


extern "C" void heat3d_cpp_scalar(double r)
{
    double center_w = 1 - 6 * r;
    std::size_t nx_ny = nx * ny;

    for (std::size_t i = 1; i < nx - 1; ++i)
    {
        for (std::size_t j = 1; i < ny - 1; ++j)
        {
            for (std::size_t k = 1; i < nz - 1; ++k)
            {
                std::size_t idx = i + j * nx + k * nx_ny;
                next[idx] = center_w * current[idx] +
                    r *
                        (current[idx - 1] + current[idx + 1] + current[idx - nx] +
                         current[idx + nx] + current[idx - nx_ny] + current[idx + nx_ny]);
            }
        }
    }
}