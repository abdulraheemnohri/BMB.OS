"""Small causal, single-head transformer reference runtime with an explicit KV cache."""
try: from .math_ops import matvec,add,norm,softmax,dot
except ImportError: from math_ops import matvec,add,norm,softmax,dot

class KVCache:
 def __init__(self,max_tokens=2048):
  if not isinstance(max_tokens,int) or max_tokens<1: raise ValueError("max_tokens must be positive")
  self.max_tokens=max_tokens; self.keys=[]; self.values=[]
 def append(self,key,value):
  if len(self.keys)>=self.max_tokens: raise ValueError("KV cache capacity exceeded")
  if self.keys and (len(key)!=len(self.keys[0]) or len(value)!=len(self.values[0])): raise ValueError("KV shape mismatch")
  self.keys.append(list(key)); self.values.append(list(value))

def _linear(w,x): return matvec(w,x)
def _attention(x,w,cache):
 q=_linear(w["q"],x); k=_linear(w["k"],x); v=_linear(w["v"],x); cache.append(k,v)
 scores=[dot(q,key)/(len(q)**0.5) for key in cache.keys]; probs=softmax(scores)
 out=[0.0]*len(v)
 for p,value in zip(probs,cache.values):
  if len(value)!=len(out): raise ValueError("attention value shape mismatch")
  for i,z in enumerate(value): out[i]+=p*z
 return out

def forward_sequence(token_ids,weights,max_tokens=2048):
 if not token_ids: return []
 cache=KVCache(max_tokens); outputs=[]
 for token_id in token_ids:
  if not isinstance(token_id,int) or token_id<0 or token_id>=len(weights["embedding"]): raise ValueError("token ID outside embedding table")
  x=norm(list(weights["embedding"][token_id])); a=_attention(x,weights["attention"],cache); x=norm(add(x,a))
  h=norm(_linear(weights["ff1"],x)); h=[max(0.0,z) for z in h]
  y=_linear(weights["ff2"],h); x=norm(add(x,y)); outputs.append(_linear(weights["lm_head"],x))
 return outputs

def forward(token_id,weights): return forward_sequence([token_id],weights)[0]
def greedy(logits):
 if not logits: raise ValueError("empty logits")
 return max(range(len(logits)),key=lambda i:logits[i])
def generate(prompt_ids,weights,max_new_tokens=32,eos_token_id=None,context_limit=2048):
 if max_new_tokens<0 or max_new_tokens>4096: raise ValueError("max_new_tokens outside safe range")
 if not prompt_ids: raise ValueError("prompt must contain at least one token")
 if len(prompt_ids)>context_limit: raise ValueError("prompt exceeds context limit")
 logits=forward_sequence(prompt_ids,weights,context_limit)[-1]; generated=[]
 for _ in range(max_new_tokens):
  token=greedy(logits)
  if eos_token_id is not None and token==eos_token_id: break
  generated.append(token)
  # Feed only the newly generated token through a fresh full-prefix evaluation for a simple correct reference path.
  logits=forward_sequence(prompt_ids+generated,weights,context_limit)[-1]
 return generated
