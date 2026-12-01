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


## ACPI MADT, legacy PIC and PIT additions

- `madt.cpp` parses bounded MADT entries after validating the ACPI SDT checksum and length. It reports enabled Local APIC processors, I/O APIC descriptors and the 64-bit Local APIC address override when representable by this 32-bit physical-address descriptor.
- `pic.cpp` implements 8259 remapping and mask updates through injected port-I/O callbacks. The caller must serialize accesses and install matching IDT handlers before unmasking IRQs.
- `pit.cpp` computes a channel-0 divisor from the nominal 1,193,182 Hz input and emits mode-2 low/high-byte programming through an injected port writer.
- Host tests validate parsing and I/O write sequences without executing privileged instructions.

These are driver primitives, not kernel integration. No PIC EOI/interrupt stub, APIC MMIO programming, IOAPIC redirection routing, physical ACPI discovery, PIT interrupt handler, or calibrated clocksource is wired into the NASM kernel yet. Do not unmask interrupts until the kernel IDT, stack discipline, EOI path and device handlers are ready.
