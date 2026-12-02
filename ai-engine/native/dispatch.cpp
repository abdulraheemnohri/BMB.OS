#include "tensor.hpp"
#include <algorithm>
#if defined(__GNUC__) && (defined(__x86_64__) || defined(__i386__))
#include <cpuid.h>
#endif
namespace bmb {
#ifdef BMB_X86_AVX2_OBJECT
void avx2_add(float*,const float*,std::size_t);
#endif
bool avx2_available(){
#if defined(__GNUC__) && (defined(__x86_64__) || defined(__i386__))
 unsigned a,b,c,d;if(!__get_cpuid(1,&a,&b,&c,&d))return false;if(!(c&(1u<<27))||!(c&(1u<<28)))return false; unsigned long long xcr0; __asm__ volatile("xgetbv" : "=a"(a), "=d"(d) : "c"(0)); xcr0=((unsigned long long)d<<32)|a; if((xcr0&0x6)!=0x6)return false;unsigned x,y,z,w;__cpuid_count(7,0,x,y,z,w);return (x&(1u<<5))!=0;
#elif defined(_MSC_VER) && defined(_M_X64)
 return false; // conservative scalar fallback until MSVC CPUID/XGETBV implementation is added
#else
 return false;
#endif
}
void add_inplace(float*a,const float*b,std::size_t n){
#ifdef BMB_X86_AVX2_OBJECT
 if(avx2_available()){avx2_add(a,b,n);return;}
#endif
 for(size_t i=0;i<n;++i)a[i]+=b[i];
}
}
