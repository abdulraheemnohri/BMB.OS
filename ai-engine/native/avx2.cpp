#include <immintrin.h>
#include <cstddef>
void avx2_add(float*a,const float*b,std::size_t n){std::size_t i=0;for(;i+8<=n;i+=8){__m256 x=_mm256_loadu_ps(a+i),y=_mm256_loadu_ps(b+i);_mm256_storeu_ps(a+i,_mm256_add_ps(x,y));}for(;i<n;++i)a[i]+=b[i];}
