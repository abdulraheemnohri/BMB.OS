# BMB.OS AI Engine (reference implementation)

This milestone is a safe, dependency-free Python reference engine: tensors, bounded memory arena, inference graph, model metadata validation and benchmark CLI. It is not yet native SIMD/Vulkan/NPU acceleration.

## Quick start

Python 3.10+:

```sh
python3 -m unittest discover -s ai-engine/tests -v
python3 ai-engine/demo.py
python3 ai-engine/benchmark.py
```

The model descriptor is JSON only. No executable model code is loaded. Execution is limited to explicitly registered operators and a small reference graph.
