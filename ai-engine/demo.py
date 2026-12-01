try:
    from .tensor import Tensor
    from .memory import MemoryArena
except ImportError:
    from tensor import Tensor
    from memory import MemoryArena
if __name__=="__main__":
    a=Tensor.from_rows([[1,2],[3,4]]); b=Tensor.from_rows([[5,6],[7,8]])
    print("Matmul:",a.matmul(b))
    print("Softmax:",Tensor((3,),[1,2,3]).softmax())
    arena=MemoryArena(1024); token=arena.allocate(128); print("arena bytes:",arena.used); arena.release(token)
