"""Toy one-block transformer runtime; weights are supplied as Python/JSON data."""
from .math_ops import matvec,add,norm,softmax,dot

def _linear(w,x): return matvec(w,x)
def _attention(x,w):
 q=_linear(w["q"],x); k=_linear(w["k"],x); v=_linear(w["v"],x)
 score=dot(q,k)/(len(q)**0.5); return [z*p for z in v for p in [softmax([score])[0]]]
def forward(token_id,weights):
 emb=weights["embedding"][token_id]
 x=list(emb); x=norm(x)
 # single-vector self-attention reference; this is not full sequence attention
 a=_attention(x,weights["attention"]); x=norm(add(x,a))
 h=norm(_linear(weights["ff1"],x)); h=[max(0.0,z) for z in h]
 y=_linear(weights["ff2"],h); x=norm(add(x,y))
 logits=_linear(weights["lm_head"],x)
 return logits

def greedy(logits):
 if not logits: raise ValueError("empty logits")
 return max(range(len(logits)),key=lambda i:logits[i])
