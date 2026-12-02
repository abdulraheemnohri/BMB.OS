#include <immintrin.h>
#include <cstddef>
namespace bmb {
void avx2_add(float* a, const float* b, std::size_t n) {
    std::size_t i = 0;
    for (; i + 8 <= n; i += 8) {
        const __m256 x = _mm256_loadu_ps(a + i);
        const __m256 y = _mm256_loadu_ps(b + i);
        _mm256_storeu_ps(a + i, _mm256_add_ps(x, y));
    }
    for (; i < n; ++i) a[i] += b[i];
}
}
