"""Tiny illustrative benchmark; results are not hardware-comparative."""
import time
try: from .tensor import Tensor
except ImportError: from tensor import Tensor
if __name__=="__main__":
    n=32; a=Tensor.from_rows([[1.0]*n for _ in range(n)]); b=Tensor.from_rows([[1.0]*n for _ in range(n)])
    start=time.perf_counter(); a.matmul(b); elapsed=time.perf_counter()-start
    print(f"reference {n}x{n} matmul: {elapsed:.6f}s (Python; illustrative)")
