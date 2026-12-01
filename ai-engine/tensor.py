"""Small dependency-free tensor reference implementation."""
from math import exp
from typing import Iterable

class Tensor:
    def __init__(self, shape, data):
        self.shape = tuple(int(x) for x in shape)
        if not self.shape or any(x <= 0 for x in self.shape): raise ValueError("shape dimensions must be positive")
        self.data = list(data)
        size = 1
        for d in self.shape: size *= d
        if len(self.data) != size: raise ValueError("data length does not match shape")
        if any(not isinstance(x,(int,float)) for x in self.data): raise TypeError("numeric data required")
    @classmethod
    def from_rows(cls, rows):
        if not rows or not rows[0]: raise ValueError("empty matrix")
        if any(len(r)!=len(rows[0]) for r in rows): raise ValueError("ragged rows")
        return cls((len(rows),len(rows[0])),[x for r in rows for x in r])
    def __repr__(self): return f"Tensor(shape={self.shape}, data={self.data})"
    def _binary(self, other, fn):
        if not isinstance(other,Tensor) or self.shape!=other.shape: raise ValueError("shape mismatch")
        return Tensor(self.shape,[fn(a,b) for a,b in zip(self.data,other.data)])
    def add(self,other): return self._binary(other,lambda a,b:a+b)
    def mul(self,other): return self._binary(other,lambda a,b:a*b)
    def map(self,fn): return Tensor(self.shape,[fn(x) for x in self.data])
    def matmul(self,other):
        if len(self.shape)!=2 or len(other.shape)!=2 or self.shape[1]!=other.shape[0]: raise ValueError("matmul requires compatible rank-2 tensors")
        m,k=self.shape; k2,n=other.shape
        out=[sum(self.data[i*k+p]*other.data[p*n+j] for p in range(k)) for i in range(m) for j in range(n)]
        return Tensor((m,n),out)
    def softmax(self):
        if len(self.shape)!=1: raise ValueError("softmax supports rank-1 tensors")
        mx=max(self.data); vals=[exp(x-mx) for x in self.data]; total=sum(vals)
        return Tensor(self.shape,[x/total for x in vals])
    def normalize(self,epsilon=1e-8):
        mean=sum(self.data)/len(self.data); variance=sum((x-mean)**2 for x in self.data)/len(self.data)
        return self.map(lambda x:(x-mean)/((variance+epsilon)**0.5))
    def quantize_int8(self):
        peak=max((abs(x) for x in self.data),default=0); scale=peak/127 if peak else 1.0
        q=[max(-127,min(127,round(x/scale))) for x in self.data]
        return {"shape":self.shape,"scale":scale,"values":q}
