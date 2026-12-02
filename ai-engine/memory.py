"""Bounded, explicitly managed reference allocation arena."""
class MemoryArena:
    def __init__(self,limit_bytes):
        if limit_bytes<=0: raise ValueError("limit must be positive")
        self.limit=limit_bytes; self.used=0; self._items={}; self._next=1
    def allocate(self,size):
        if size<=0: raise ValueError("size must be positive")
        if self.used+size>self.limit: raise MemoryError("arena limit exceeded")
        ident=self._next; self._next+=1; self._items[ident]=size; self.used+=size; return ident
    def release(self,ident):
        if ident not in self._items: raise KeyError("unknown allocation")
        self.used-=self._items.pop(ident)
    def reset(self): self._items.clear(); self.used=0
