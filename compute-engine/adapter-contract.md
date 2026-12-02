# Adapter contract

Adapters implement a backend descriptor equivalent to `Backend` and must:
1. Probe without changing device state.
2. Report supported operations, precision formats, memory and availability.
3. Return an explicit failure if an operation is unsupported.
4. Respect workload resource and user policy limits.
5. Never load kernel drivers, flash firmware, or elevate privileges automatically.
6. Validate external model/artifact signatures before loading signed package content.

Suggested adapter roadmap:
- GPU: Vulkan first; then OpenCL, CUDA, ROCm, Level Zero.
- AI accelerators: QNN/QAIRT, OpenVINO, LiteRT delegates, ONNX Runtime providers.
- CPU: generic portable baseline, then architecture-specific SIMD adapters (SSE/AVX, NEON, SVE, RVV).
