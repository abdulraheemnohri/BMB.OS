# x86 discovery primitives (host-testable)

This milestone implements read-only PCI configuration mechanism #1 enumeration and bounded ACPI validation/discovery helpers.

## PCI
- Dependency-injected port-I/O callbacks; host tests never execute privileged IN/OUT instructions.
- Validates B/D/F and aligned configuration offsets; enumeration honors the multifunction bit.
- Decodes already-read I/O, 32-bit, below-1MiB and 64-bit BAR descriptors, including prefetchability.
- BAR decoding is strictly non-destructive: it does not write all-ones, size BARs, enable decode/bus mastering, allocate resources or map MMIO.
- No production driver binding.

## ACPI
- Validates RSDP legacy and extended checksums and SDT length/checksum.
- find_rsdp_in_region scans a caller-supplied, already-mapped region at 16-byte physical alignment and returns the physical address only.
- The bounded RSDT/XSDT parser validates payload alignment, rejects zero/duplicate entries and decodes 32/64-bit physical addresses explicitly as little-endian.
- MADT parsing reports enabled Local APIC processors, I/O APIC descriptors and representable Local APIC address overrides.
- Parsers do not map physical memory or dereference returned physical addresses. The kernel must supply a validated mapped region.

## Multiboot 1 memory map
- Parses variable-sized Multiboot 1 memory-map records from a caller-supplied bounded byte span.
- Validates record sizes, truncation and base+length overflow; preserves unknown firmware region types and extension bytes are safely skipped.
- Parsing is transactional: output remains unchanged on failure. The parser does not dereference physical addresses or establish that the input span is mapped.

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

These are host-testable foundations, not full kernel integration. The NASM kernel already has a minimal 32-vector exception IDT and its own PIT/RDTSC timing path, but this C++ library is not linked into that kernel. The C++ PIC/PIT helpers do not install IDT IRQ stubs, issue EOI from live interrupt handlers, or enable interrupts. Do not unmask IRQs until IDT, stack discipline, EOI handling, routing and device handlers are integrated.

A parsed PCI identity or BAR base is not proof that a device can be driven. BAR sizing/allocation, MMIO mapping, DMA/IOMMU, firmware, interrupt routing and teardown remain separate engineering work.
