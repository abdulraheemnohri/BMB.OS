"""Safe pure-Python matrix/vector primitives."""
import math
def matvec(matrix,vec):
 if not matrix or any(len(row)!=len(vec) for row in matrix): raise ValueError("shape mismatch")
 return [sum(a*b for a,b in zip(row,vec)) for row in matrix]
def add(a,b):
 if len(a)!=len(b): raise ValueError("shape mismatch")
 return [x+y for x,y in zip(a,b)]
def norm(x,eps=1e-6):
 if not x: raise ValueError("empty vector")
 m=sum(x)/len(x); v=sum((z-m)**2 for z in x)/len(x)
 return [(z-m)/math.sqrt(v+eps) for z in x]
def softmax(x):
 if not x: raise ValueError("empty vector")
 m=max(x); ex=[math.exp(z-m) for z in x]; s=sum(ex)
 return [z/s for z in ex]
def dot(a,b):
 if len(a)!=len(b): raise ValueError("shape mismatch")
 return sum(x*y for x,y in zip(a,b))
