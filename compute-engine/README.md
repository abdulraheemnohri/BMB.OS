# BMB Universal Compute Engine (UCE)

UCE v2 foundation: portable workload routing and backend capability contracts. This is a host-side reference implementation, not kernel driver code.

## Design
- Registry-based backend adapters (CPU required, optional GPU/NPU).
- Capability matching and deterministic ranking.
- Workload constraints (minimum memory, precision, device type).
- CPU fallback and explicit failure when fallback is disabled.
- Backend plugins must self-report capabilities; no driver installation or firmware mutation.
- Adapter interfaces can bridge Vulkan, OpenCL, CUDA, ROCm, Level Zero, QNN, OpenVINO, LiteRT, ONNX Runtime, or vendor SDKs later.

Run:
```bash
python3 -m unittest discover -s tests -v
python3 scheduler.py --demo
```
