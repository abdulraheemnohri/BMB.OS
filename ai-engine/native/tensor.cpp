#include "tensor.hpp"
#include <stdexcept>
#include <cmath>
#include <algorithm>
namespace bmb {
Tensor::Tensor(std::vector<std::size_t> s,std::vector<float> d):shape(std::move(s)),data(std::move(d)) {if(shape.empty())throw std::invalid_argument("empty shape"); std::size_t n=1;for(auto x:shape){if(!x)throw std::invalid_argument("zero dimension");if(n>SIZE_MAX/x)throw std::overflow_error("shape overflow");n*=x;}if(n!=data.size())throw std::invalid_argument("shape/data mismatch");}
Tensor add(const Tensor&a,const Tensor&b){if(a.shape!=b.shape)throw std::invalid_argument("shape mismatch");Tensor o(a.shape,std::vector<float>(a.data.size()));add_inplace(o.data.data(),a.data.data(),0);for(size_t i=0;i<o.data.size();++i)o.data[i]=a.data[i]+b.data[i];return o;}
Tensor matmul(const Tensor&a,const Tensor&b){if(a.shape.size()!=2||b.shape.size()!=2||a.shape[1]!=b.shape[0])throw std::invalid_argument("matmul dimensions");size_t m=a.shape[0],k=a.shape[1],n=b.shape[1];Tensor o({m,n},std::vector<float>(m*n,0));for(size_t i=0;i<m;++i)for(size_t p=0;p<k;++p)for(size_t j=0;j<n;++j)o.data[i*n+j]+=a.data[i*k+p]*b.data[p*n+j];return o;}
Tensor relu(const Tensor&a){Tensor o(a.shape,a.data);for(auto&x:o.data)x=std::max(0.0f,x);return o;}
Tensor softmax(const Tensor&a){if(a.shape.size()!=1)throw std::invalid_argument("rank-1 softmax");Tensor o(a.shape,a.data);if(o.data.empty())return o;float mx=*std::max_element(o.data.begin(),o.data.end());float sum=0;for(auto&x:o.data){x=std::exp(x-mx);sum+=x;}if(!std::isfinite(sum)||sum<=0)throw std::runtime_error("softmax invalid");for(auto&x:o.data)x/=sum;return o;}
}
