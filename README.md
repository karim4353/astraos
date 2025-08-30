# AstraOS

AstraOS is a full-featured 64-bit operating system inspired by Linux and Windows, designed for x86_64, RISC-V64, and AArch64 architectures. It includes kernel-level support for syscalls, threading, scheduling, virtual file system (VFS), memory management (kmalloc, page allocator), device drivers (PCI, USB, network, block), networking (TCP/IP stack), and userland utilities.

## Features
- Multi-architecture support (x86_64, RISC-V64, AArch64).
- Syscall interface with POSIX-like compatibility.
- Multithreading and scheduling (round-robin, priorities).
- Filesystems: RAMFS, EXT2, FAT32, ProcFS, DevFS.
- Networking: Ethernet, IP, TCP, UDP, sockets.
- Drivers: VirtIO, PCI/PCIe, USB (UHCI/EHCI/XHCI), ATA/NVME, VGA/Framebuffer.
- Userland: Init system, shell, coreutils (ls, cat, etc.), sysutils (ps, kill).
- Build system: CMake/Make for cross-compilation.
- Testing: Unit tests, QEMU integration tests.

## Building
1. Run `./toolchain/setup-x86_64.sh` to set up the toolchain.
2. `./build/build.sh` to compile the kernel and userland.
3. `./build/image.sh` to generate bootable ISO/IMG.

## Running
- Use QEMU: `qemu-system-x86_64 -cdrom images/astraos.iso -m 512M`.
- Boot on hardware via GRUB.

## Contributing
See CONTRIBUTING.md for guidelines.

## License
MIT License (see LICENSE).