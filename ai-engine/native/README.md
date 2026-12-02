# Native AI Engine (C++20)

Portable scalar tensor kernel library with runtime AVX2 dispatch for float32 vector add. Other operators use validated scalar reference paths. No third-party dependencies.

Build (Linux, Windows with CMake):
```sh
cmake -S ai-engine/native -B ai-engine/native/build
cmake --build ai-engine/native/build
ctest --test-dir ai-engine/native/build --output-on-failure
```

AVX2 is compiled as a separate translation unit on x86 compilers and selected only if CPUID indicates support. Unsupported CPUs retain scalar execution. This prototype is not a model-format or GPU/NPU runtime.
