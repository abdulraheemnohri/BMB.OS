# BMB Native Runtime Layer (prototype)

This layer establishes a safe, inspectable runtime interface and host CPU baseline. It is not kernel code and does not execute arbitrary downloaded binaries.

- CPU capabilities collected via OS-provided CPU flags and platform APIs.
- Runtime backend discovery is optional and read-only.
- No automatic driver installation or firmware operations.
- Backend adapters must implement the interface and must be independently tested.

Run `python3 -m unittest discover -s tests -v`.
