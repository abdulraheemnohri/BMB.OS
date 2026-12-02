# BMB.OS Driver Architecture

This milestone adds a portable, host-testable driver core and a conservative device-match catalog. It is **not** a claim that every listed device has a working hardware driver. A driver is supported only when a concrete implementation, hardware validation and lifecycle tests exist.

## Safety model
- Probe and match are separate from device activation.
- No automatic firmware download, module loading, DMA mapping or MMIO access occurs in this core.
- Drivers must declare architecture, bus and vendor/device IDs.
- Unknown devices remain unbound; boot must continue.
- Real hardware drivers require bus-specific resource validation, interrupt handling, DMA/IOMMU policy, teardown and hardware tests.

## Layout
- `core/`: driver contract, ID matching, registry and lifecycle.
- `catalog/`: machine-readable known device families; entries are discovery hints, not driver implementations.
- `tests/`: host tests for matching and lifecycle.

## Build
```sh
cmake -S drivers -B build/drivers
cmake --build build/drivers
ctest --test-dir build/drivers --output-on-failure
```


- `x86/boot_memory.*`: explicit reservation builder for low memory, kernel image, Multiboot info/map, module descriptors/payloads and framebuffer. It is host-testable and not yet wired into the live allocator; see `x86/BOOT_MEMORY.md`.

- `x86/physical_memory.*`: host-testable usable-RAM normalization and reservation subtraction. It handles overflow, clipping, overlap/adjacency merging, and leaves output unchanged on invalid input. It is not yet connected to the NASM kernel allocator; see `x86/PHYSICAL_MEMORY.md`.
- `x86/page_frame_allocator.*`: host-testable 4 KiB physical frame allocator with contiguous/aligned allocation, exact-release checks, double-free protection and coalescing. Metadata only; no virtual mapping or live-kernel integration yet. See `x86/PAGE_FRAME_ALLOCATOR.md`.
- `x86/paging.*`: host-testable x86-64 canonical-address/index helpers and validated 4 KiB PTE, 2 MiB PDE and CR3 encoders. No live page-table writes, TLB changes or control-register updates; see `x86/PAGING.md`.

## Driver roadmap
1. PCI configuration-space access and resource enumeration in the x86-64 kernel.
2. Interrupt controller and timer drivers (PIC compatibility, APIC, HPET/TSC).
3. UART serial console, framebuffer/GOP display and keyboard input.
4. PCI virtio-blk, virtio-net and virtio-gpu for QEMU first.
5. NVMe, AHCI, USB xHCI, HID, Ethernet and Wi-Fi after memory/IOMMU and interrupt infrastructure.
6. Separate AArch64 and RISC-V platform drivers; x86 PCI drivers do not port automatically.

Vendor-specific Wi-Fi, GPU and NPU drivers often require firmware, signed vendor SDKs and substantial hardware-specific code. They cannot be safely generated as generic stubs and advertised as functional.
