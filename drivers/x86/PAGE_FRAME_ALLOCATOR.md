# x86-64 Page-Frame Allocator (metadata stage)

This is a host-testable physical page-frame allocator built on validated, page-aligned usable ranges.

## Contract
- Uses 4 KiB frames and half-open physical ranges.
- Initialization rejects unaligned, overflowing, empty/reversed, or overlapping ranges.
- Allocation supports contiguous page counts and power-of-two alignment in pages.
- Release accepts only an exact outstanding allocation; partial and double frees fail.
- Adjacent free extents coalesce after release.
- Failed initialization leaves the prior allocator state unchanged.

## Deliberate limits
This is allocator metadata only. It returns physical addresses but does not map them into virtual address space, zero pages, manage page tables, provide locks, handle DMA/IOMMU constraints, or access hardware. The caller must serialize operations and only pass ranges after subtracting all boot reservations. Do not connect it to the live kernel until the kernel's physical/virtual mapping and boot metadata lifetimes are proven.

## Build
```sh
cmake -S drivers -B build/drivers
cmake --build build/drivers
ctest --test-dir build/drivers --output-on-failure
```
