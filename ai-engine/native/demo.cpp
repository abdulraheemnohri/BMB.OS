#include "tensor.hpp"
#include <iostream>
int main(){bmb::Tensor a({2,2},{1,2,3,4}),b({2,2},{5,6,7,8});auto c=bmb::matmul(a,b);std::cout<<"AVX2 available: "<<bmb::avx2_available()<<"\n";for(float x:c.data)std::cout<<x<<" ";std::cout<<"\n";}
