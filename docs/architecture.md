# AstraOS Architecture

## Overview
AstraOS is a 64-bit monolithic operating system supporting x86_64, RISC-V64, and AArch64 architectures. It features a POSIX-like syscall interface, multithreading, a preemptive scheduler, virtual file system (VFS), and drivers for PCI, USB, network, and block devices. The kernel is written in C99 with optional Rust modules, using a modular design for portability.

## Components
- **Bootloader**: GRUB-based, with stage2 assembly for each architecture.
- **Kernel**:
  - **Memory Management**: Buddy allocator, slab allocator, page tables, kmalloc.
  - **Process/Threading**: Multithreaded processes, context switching, round-robin scheduler.
  - **Syscalls**: POSIX-compatible (e.g., sys_exit, sys_write, sys_fork).
  - **VFS**: Supports RAMFS, EXT2, FAT32, ProcFS, DevFS.
  - **Networking**: TCP/IP stack, Ethernet, sockets.
  - **Drivers**: VirtIO, PCI/PCIe, USB (UHCI/EHCI/XHCI), ATA/NVMe.
- **Userland**: Init system, shell, coreutils (ls, cat), sysutils (ps, kill), netutils (ping, ifconfig).
- **Libraries**: Libc-like (stdio, stdlib), libkernel, Rust no_std std.

## Dataflow
1. Bootloader initializes CPU, loads kernel into memory.
2. Kernel sets up GDT/IDT (x86_64), PLIC (RISC-V), or GIC (AArch64).
3. Initializes memory (page tables, kmalloc), VFS, and drivers.
4. Spawns init process, which starts shell and services.
5. Syscalls handle user requests (e.g., file I/O, networking).
6. Interrupts route to drivers; scheduler manages threads.

## Design Principles
- **Modularity**: Arch-specific code isolated in `kernel/arch/`.
- **Portability**: Minimal arch-specific code; shared C/Rust core.
- **Security**: MPU usage, syscall validation, SELinux/AppArmor stubs.
- **Performance**: Optimized context switching, slab allocation.
