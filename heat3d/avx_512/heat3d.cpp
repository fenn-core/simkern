#include <cstddef>
#include <cstdint>
#include <immintrin.h>
#include "heat3d-core.h"

#ifdef SIMKERN_OUTPUT
#include <cstdio>
#endif


extern "C" void heat3d_avx_512(double r)
{
    std::size_t nx_ny = nx * ny;
    double center_w = 1.0 - 6.0 * r;

    __m512d v_cw = _mm512_set1_pd(center_w);
    __m512d v_r = _mm512_set1_pd(r);

    for (std::size_t k = 1; k < nz - 1; ++k)
    {
        for (std::size_t j = 1; j < ny - 1; ++j)
        {
            std::size_t i = 1;
            std::size_t row = j * nx + k * nx_ny;

            for (; i + 7 < nx - 1; i += 8)
            {
                std::size_t idx = row + i;

                __m512d v_c = _mm512_loadu_pd(&current[idx]);
                __m512d v_xm = _mm512_loadu_pd(&current[idx - 1]);
                __m512d v_xp = _mm512_loadu_pd(&current[idx + 1]);
                __m512d v_ym = _mm512_loadu_pd(&current[idx - nx]);
                __m512d v_yp = _mm512_loadu_pd(&current[idx + nx]);
                __m512d v_zm = _mm512_loadu_pd(&current[idx - nx_ny]);
                __m512d v_zp = _mm512_loadu_pd(&current[idx + nx_ny]);

                __m512d v_sum_xy =
                    _mm512_add_pd(_mm512_add_pd(v_xm, v_xp), _mm512_add_pd(v_ym, v_yp));

                __m512d v_sum_all = _mm512_add_pd(v_sum_xy, _mm512_add_pd(v_zm, v_zp));

                v_c = _mm512_mul_pd(v_c, v_cw);
                __m512d v_adj = _mm512_mul_pd(v_sum_all, v_r);

                _mm512_storeu_pd(&next[idx], _mm512_add_pd(v_c, v_adj));
            }
            if (i < nx - 1)
            {
                std::size_t idx = row + i;

                std::size_t n_tail = nx - 1 - i;
                std::uint8_t mask = (1U << n_tail) - 1;

                __m512d v_c = _mm512_maskz_loadu_pd(mask, &current[idx]);
                __m512d v_xm = _mm512_maskz_loadu_pd(mask, &current[idx - 1]);
                __m512d v_xp = _mm512_maskz_loadu_pd(mask, &current[idx + 1]);
                __m512d v_ym = _mm512_maskz_loadu_pd(mask, &current[idx - nx]);
                __m512d v_yp = _mm512_maskz_loadu_pd(mask, &current[idx + nx]);
                __m512d v_zm = _mm512_maskz_loadu_pd(mask, &current[idx - nx_ny]);
                __m512d v_zp = _mm512_maskz_loadu_pd(mask, &current[idx + nx_ny]);

                __m512d v_sum_xy =
                    _mm512_add_pd(_mm512_add_pd(v_xm, v_xp), _mm512_add_pd(v_ym, v_yp));

                __m512d v_sum_all = _mm512_add_pd(v_sum_xy, _mm512_add_pd(v_zm, v_zp));

                v_c = _mm512_mul_pd(v_c, v_cw);
                __m512d v_adj = _mm512_mul_pd(v_sum_all, v_r);

                _mm512_mask_storeu_pd(&next[idx], mask, _mm512_add_pd(v_c, v_adj));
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