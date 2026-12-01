# x86 discovery primitives (host-testable)

This milestone implements PCI configuration mechanism #1 read-only enumeration primitives and bounded ACPI validation.

## PCI
- Dependency-injected port-I/O callbacks; host tests never execute privileged IN/OUT instructions.
- Validates B/D/F and aligned configuration offsets.
- Reads vendor/device, command/status, class/revision and header type; enumeration honors the multifunction bit.
- No bus mastering, BAR allocation, MMIO mapping or production driver binding.

## ACPI
- Validates RSDP legacy and extended checksums and SDT length/checksum.
- The bounded RSDT/XSDT parser validates payload alignment, rejects zero/duplicate entries and decodes 32/64-bit physical addresses explicitly as little-endian.
- MADT parsing reports enabled Local APIC processors, I/O APIC descriptors and representable Local APIC address overrides.
- All parsers consume already-mapped bounded byte spans. They do not discover/map physical memory or dereference returned physical addresses.

## Interrupt and timer primitives
- PIC 8259 remapping and mask updates use injected port-I/O callbacks. Callers must serialize accesses.
- PIT channel-0 divisor calculation and mode-2 programming use an injected port writer.
- Host tests validate parsing and I/O write sequences without privileged instructions.

## Build
```sh
cmake -S drivers -B build/drivers
cmake --build build/drivers
ctest --test-dir build/drivers --output-on-failure
```

These are host-testable foundations, not kernel integration. The NASM kernel does not yet discover/map ACPI physical memory, traverse firmware tables in its own address space, program APIC/IOAPIC MMIO, install IRQ stubs, issue PIC/APIC EOI, or run a PIT interrupt handler. Do not unmask interrupts until IDT, stack discipline, EOI path, routing and device handlers are integrated.

A parsed PCI identity is not proof that a device can be driven. BAR sizing/allocation, MMIO mapping, DMA/IOMMU, firmware, interrupt routing and teardown remain separate engineering work.
