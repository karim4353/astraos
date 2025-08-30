# RFC 001: AstraOS Memory Model

## Status
Proposed

## Summary
Define a memory management model for AstraOS, supporting virtual memory, page allocation, and dynamic allocation for kernel and userland.

## Proposal
- **Page Allocator**: Buddy allocator for 4 KB pages, supporting huge pages (2 MB, 1 GB on x86_64).
- **Slab Allocator**: kmalloc/kfree for small objects (<4 KB), with slab caches for common sizes (64 B, 128 B, etc.).
- **Virtual Memory**: Per-process address spaces with 4-level page tables (x86_64), RISC-V Sv39, AArch64 4K pages.
- **Physical Memory**: Bitmap for tracking free pages; initialize from bootloader memory map.
- **Security**: MPU for kernel regions, guard pages for stacks.
- **Swap**: Optional swap file support on block devices.

## Alternatives
- Zone-based allocator (Linux-style): More complex, higher overhead.
- No virtual memory: Simpler but limits process isolation.

## Open Questions
- Should huge pages be enabled by default?
- How to handle memory overcommit?