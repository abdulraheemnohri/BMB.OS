# x86 discovery primitives (host-testable)

This milestone implements **PCI configuration mechanism #1 read-only enumeration primitives** and bounded ACPI checksum/header validation.

## PCI
- Uses dependency-injected port-I/O callbacks; host tests never execute privileged IN/OUT instructions.
- Validates B/D/F and aligned configuration offsets.
- Reads vendor/device, command/status, class/revision and header type.
- Enumerates functions while honoring the multifunction bit.
- The kernel must provide a serialized port-I/O implementation and decide when probing is safe. This library does not enable bus mastering, allocate BARs, map MMIO or bind drivers.

## ACPI
- Validates RSDP legacy and extended checksums.
- Validates System Description Table length and checksum before exposing the signature.
- Input is an already-mapped bounded byte span. Physical address discovery, page mapping, XSDT/RSDT traversal and MADT/APIC initialization are not implemented here.

## Build
```sh
cmake -S drivers -B build/drivers
cmake --build build/drivers
ctest --test-dir build/drivers --output-on-failure
```

Do not treat a parsed PCI identity as proof that a device can be driven. Resource assignment, interrupt routing, DMA/IOMMU, firmware and teardown remain separate engineering work.
