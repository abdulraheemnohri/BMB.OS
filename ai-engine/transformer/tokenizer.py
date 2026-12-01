"""Tiny deterministic tokenizer, illustrative only (not BPE/SentencePiece)."""
class Tokenizer:
    def __init__(self,vocab):
        if not isinstance(vocab,dict) or not vocab: raise ValueError("vocab required")
        if len(set(vocab.values()))!=len(vocab) or any(not isinstance(i,int) or i<0 for i in vocab.values()): raise ValueError("invalid IDs")
        self.vocab=dict(vocab); self.reverse={v:k for k,v in vocab.items()}; self.unk=self.vocab.get("<unk>")
    def encode(self,text):
        ids=[]
        for token in text.split():
            if token not in self.vocab:
                if self.unk is None: raise KeyError(token)
                ids.append(self.unk)
            else: ids.append(self.vocab[token])
        return ids
    def decode(self,ids):
        return " ".join(self.reverse.get(i,"<unk>") for i in ids)
