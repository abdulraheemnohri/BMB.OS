#include "tensor.hpp"
#include <cassert>
#include <stdexcept>
int main(){using namespace bmb;Tensor a({2,2},{1,2,3,4}),b({2,2},{5,6,7,8});auto c=matmul(a,b);assert(c.data[0]==19&&c.data[3]==50);auto r=relu(Tensor({3},{-1,2,-3}));assert(r.data[1]==2&&r.data[0]==0);auto s=softmax(Tensor({2},{0,0}));assert(s.data[0]>.49f&&s.data[0]<.51f);float x[]={1,2,3,4,5,6,7,8,9};float y[]={9,8,7,6,5,4,3,2,1};add_inplace(x,y,9);for(float v:x)assert(v==10);bool caught=false;try{Tensor bad({2},{1});}catch(const std::invalid_argument&){caught=true;}assert(caught);}
