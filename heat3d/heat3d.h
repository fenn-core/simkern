#ifndef HEAT3D_H
#define HEAT3D_H

#ifdef __cplusplus
extern "C"
{
#include <cstddef>

#else
#include <stddef.h>
#endif


typedef double (*heat3d_init_fn)(double x, double y, double z);


void heat3d_alloc(size_t nx, size_t ny, size_t _nz);


void heat3d_init(heat3d_init_fn func, double h);


void heat3d_destroy(void);


extern double *current;
extern double *next;

extern size_t nx, ny, nz;


#ifdef __cplusplus
}
#endif


#endif