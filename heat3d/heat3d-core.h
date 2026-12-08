#ifndef HEAT3D_CORE_H
#define HEAT3D_CORE_H

#ifdef __cplusplus
extern "C"
{
#include <cstddef>

#else
#include <stddef.h>
#endif


extern double *current;
extern double *next;

extern size_t nx, ny, nz;


void heat3d_swap(void);


#ifdef __cplusplus
}
#endif

#endif
