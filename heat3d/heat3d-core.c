#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include "heat3d-core.h"
#include "heat3d.h"


double *current;
double *next;

size_t nx, ny, nz;


void heat3d_alloc(const size_t nx_, const size_t ny_, const size_t nz_)
{
    if (nx_ == 0 || ny_ == 0 || nz_ == 0 || nz_ > SIZE_MAX / nx_ / ny_ / sizeof(*current))
    {
        fprintf(stderr, "invalid nx, ny, nz");
        exit(1);
    }

    nx = nx_;
    ny = ny_;
    nz = nz_;

    current = malloc(sizeof(*current) * nx * ny * nz);
    next = malloc(sizeof(*next) * nx * ny * nz);

    if (current == NULL || next == NULL)
    {
        fprintf(stderr, "allocation failure");
        exit(1);
    }
}


void heat3d_init(heat3d_init_fn func, double h)
{
    if (h <= 0)
    {
        fprintf(stderr, "invalid h");
        exit(1);
    }

    for (size_t i = 0; i < nx; ++i)
    {
        for (size_t j = 0; j < ny; ++j)
        {
            for (size_t k = 0; k < nz; ++k)
            {
                const size_t idx = i + nx * j + k * nx * ny;
                const double t = func((double)i * h, (double)j * h, (double)k * h);
                current[idx] = t;
                next[idx] = t;
            }
        }
    }
}


void heat3d_swap(void)
{
    double *swap = current;

    current = next;
    next = swap;
}


void heat3d_destroy(void)
{
    free(current);
    free(next);
}
