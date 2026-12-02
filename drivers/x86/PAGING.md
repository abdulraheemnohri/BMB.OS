# x86-64 Paging Primitives

This milestone adds pure, host-testable x86-64 paging validation and entry encoders. It deliberately does not write page tables or modify CR3/CR4/EFER.

## Implemented
- 48-bit (4-level) and 57-bit (5-level) canonical virtual-address validation.
- PML4/PDPT/PD/PT index and 4 KiB offset decoding.
- 4 KiB leaf-entry encoding with present, writable, user, cache, accessed, dirty, global and NX flags.
- 2 MiB PDE encoding with alignment validation and the page-size bit.
- Physical-address-width validation for CPU MAXPHYADDR values from 12 through 52 bits.
- NX rejection when execute-disable is not reported as supported.
- CR3 root validation (4 KiB alignment and architectural physical-address ceiling).
- All output parameters remain unchanged on invalid input.

## Safety boundary
These are entry-format primitives, not a page-table manager. They do not allocate or zero table pages, install intermediate levels, map virtual memory, flush TLBs, set CR0/CR4/EFER, enable LA57, or write CR3. Callers must detect CPU capabilities, establish page-table-page ownership, avoid conflicting mappings, and serialize updates before using these values in a live kernel.

## Build and test
```sh
cmake -S drivers -B build/drivers
cmake --build build/drivers
ctest --test-dir build/drivers --output-on-failure
```
