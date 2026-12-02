# Boot Memory Reservation Builder

`build_boot_memory_reservations` converts explicit boot metadata into a reservation list suitable for `build_usable_physical_ranges`.

It reserves:
- The first MiB for legacy firmware/real-mode compatibility.
- The complete kernel image range, including BSS (the caller supplies linker-derived bounds).
- The Multiboot information structure and mmap payload.
- The Multiboot module descriptor table and each module payload.
- The active framebuffer range.

Non-empty ranges are overflow-checked and clipped to the caller's exclusive physical limit. Optional zero-length fields are ignored. The kernel image range is mandatory. Output is transactional: malformed arithmetic does not partially replace the caller's list.

## Caller obligations

The caller must derive every address and length from validated Multiboot fields and linker symbols. In particular, module payload ranges must be read only after validating the module descriptor table; framebuffer size must be computed with checked pitch × height arithmetic. The builder does not inspect pointers, map physical memory, identify firmware-reserved ACPI/NVS memory, or discover PCI MMIO windows.

## Build

```sh
cmake -S drivers -B build/drivers
cmake --build build/drivers
ctest --test-dir build/drivers --output-on-failure
```

This is a host-testable boot metadata utility. It is not wired into the NASM allocator yet; do not allocate from its output until the live kernel path supplies complete, validated reservations.
