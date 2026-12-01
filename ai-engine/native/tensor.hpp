#pragma once
#include <cstddef>
#include <vector>
namespace bmb {
struct Tensor { std::vector<std::size_t> shape; std::vector<float> data; Tensor(std::vector<std::size_t>,std::vector<float>); };
Tensor add(const Tensor&,const Tensor&);
Tensor matmul(const Tensor&,const Tensor&);
Tensor relu(const Tensor&);
Tensor softmax(const Tensor&);
void add_inplace(float* a,const float* b,std::size_t n);
bool avx2_available();
}
