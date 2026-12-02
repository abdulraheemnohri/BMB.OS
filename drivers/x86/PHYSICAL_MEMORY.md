# Physical Memory Range Planning

The host-testable range planner converts validated Multiboot 1 memory-map entries into allocatable candidates:

1. Only firmware entries with type 1 (available RAM) are considered.
2. Every range is checked for base-plus-length overflow and clipped to the configured exclusive physical-address limit.
3. Overlapping or adjacent usable entries are normalized.
4. Kernel/boot structures/modules/framebuffer/firmware reservations are subtracted.
5. The result is sorted, non-overlapping, half-open ranges. Invalid arithmetic leaves the caller's output unchanged.

Example reservation set for future kernel integration:

- Kernel image and BSS range.
- Multiboot information structure and memory-map payload.
- Module descriptor table and every module payload (including the model).
- Active framebuffer memory, if it overlaps usable RAM.
- Low-memory/firmware-owned ranges and explicitly reserved platform memory.
- Allocator metadata and page-table storage after those are allocated.

## Important boundary

This is a planning and validation primitive, not a live kernel allocator. It does not map physical addresses, prove that firmware data is trustworthy, discover ACPI tables, reserve MMIO windows automatically, or integrate with the NASM bump allocator. The caller must supply already-validated memory-map entries and complete reservation ranges. Kernel integration must be a separate change with linker-symbol and boot-layout tests; until then the existing NASM allocator remains independent.

## Build and test

    cmake -S drivers -B build/drivers
    cmake --build build/drivers
    ctest --test-dir build/drivers --output-on-failure
