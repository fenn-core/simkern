#include <cstddef>
#include <immintrin.h>
#include "heat3d-core.h"


extern "C" void heat3d_avx2(double r)
{
    std::size_t nx_ny = nx * ny;
    double center_w = 1.0 - 6.0 * r;

    __m256d v_cw = _mm256_set1_pd(center_w);
    __m256d v_r = _mm256_set1_pd(r);

    for (std::size_t k = 1; k < nz - 1; ++k)
    {
        for (std::size_t j = 1; j < ny - 1; ++j)
        {
            std::size_t i = 1;
            std::size_t row = j * nx + k * nx_ny;

            for (; i + 3 < nx - 1; i += 4)
            {
                std::size_t idx = row + i;

                __m256d v_c = _mm256_loadu_pd(&current[idx]);
                __m256d v_xm = _mm256_loadu_pd(&current[idx - 1]);
                __m256d v_xp = _mm256_loadu_pd(&current[idx + 1]);
                __m256d v_ym = _mm256_loadu_pd(&current[idx - nx]);
                __m256d v_yp = _mm256_loadu_pd(&current[idx + nx]);
                __m256d v_zm = _mm256_loadu_pd(&current[idx - nx_ny]);
                __m256d v_zp = _mm256_loadu_pd(&current[idx + nx_ny]);

                __m256d v_sum_xy =
                    _mm256_add_pd(_mm256_add_pd(v_xm, v_xp), _mm256_add_pd(v_ym, v_yp));

                __m256d v_sum_all = _mm256_add_pd(v_sum_xy, _mm256_add_pd(v_zm, v_zp));

                v_c = _mm256_mul_pd(v_c, v_cw);
                __m256d v_adj = _mm256_mul_pd(v_sum_all, v_r);

                _mm256_storeu_pd(&next[idx], _mm256_add_pd(v_c, v_adj));
            }
            for (; i < nx - 1; ++i)
            {
                std::size_t idx = row + i;

                next[idx] = center_w * current[idx] +
                    r *
                        (current[idx - 1] + current[idx + 1] + current[idx - nx] +
                         current[idx + nx] + current[idx - nx_ny] + current[idx + nx_ny]);
            }
        }
    }

    heat3d_swap();

}
