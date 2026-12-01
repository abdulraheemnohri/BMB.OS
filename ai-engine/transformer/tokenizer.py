"""Greedy longest-piece tokenizer with optional ranked BPE merges; not GPT-2 byte-level."""
class Tokenizer:
 def __init__(self,vocab,merges=None,unk_token="<unk>"):
  if not isinstance(vocab,dict) or not vocab: raise ValueError("vocab required")
  if any(not isinstance(k,str) or not isinstance(v,int) or v<0 for k,v in vocab.items()) or len(set(vocab.values()))!=len(vocab): raise ValueError("invalid vocabulary")
  self.vocab=dict(vocab); self.reverse={v:k for k,v in vocab.items()}; self.unk=self.vocab.get(unk_token)
  self.ranks={tuple(pair):i for i,pair in enumerate(merges or [])}
 def _bpe(self,word):
  pieces=list(word)
  while len(pieces)>1:
   candidates=[(self.ranks[(pieces[i],pieces[i+1])],i) for i in range(len(pieces)-1) if (pieces[i],pieces[i+1]) in self.ranks]
   if not candidates: break
   _,i=min(candidates); pieces[i:i+2]=[pieces[i]+pieces[i+1]]
  return pieces
 def encode(self,text):
  out=[]
  for word in text.split():
   if word in self.vocab: out.append(self.vocab[word]); continue
   pieces=self._bpe(word)
   if all(p in self.vocab for p in pieces): out.extend(self.vocab[p] for p in pieces)
   elif self.unk is not None: out.append(self.unk)
   else: raise KeyError(word)
  return out
 def decode(self,ids): return " ".join(self.reverse.get(i,"<unk>") for i in ids)
