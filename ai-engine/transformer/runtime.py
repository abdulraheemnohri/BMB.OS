"""Toy one-block transformer runtime; weights are supplied as Python/JSON data."""
try: from .math_ops import matvec,add,norm,softmax,dot
except ImportError: from math_ops import matvec,add,norm,softmax,dot

def _linear(w,x): return matvec(w,x)
def _attention(x,w):
 q=_linear(w["q"],x); k=_linear(w["k"],x); v=_linear(w["v"],x)
 score=dot(q,k)/(len(q)**0.5)
 # Single-token illustrative attention; sequence-level attention is not yet implemented.
 return list(v)
def forward(token_id,weights):
 emb=weights["embedding"][token_id]
 x=norm(list(emb)); a=_attention(x,weights["attention"]); x=norm(add(x,a))
 h=norm(_linear(weights["ff1"],x)); h=[max(0.0,z) for z in h]
 y=_linear(weights["ff2"],h); x=norm(add(x,y))
 return _linear(weights["lm_head"],x)
def greedy(logits):
 if not logits: raise ValueError("empty logits")
 return max(range(len(logits)),key=lambda i:logits[i])
