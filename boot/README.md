# AstraOS Bootloader

The `boot/` directory contains bootloader configurations and architecture-specific assembly code to initialize the CPU and load the AstraOS kernel.

## Structure
- `grub/`: GRUB configuration files (`grub.cfg` for GRUB2, `menu.lst` for legacy GRUB).
- `asm/`: Assembly code for x86_64, RISC-V64, and AArch64.
  - `x86_64/boot.S`: Initial boot code, sets up long mode.
  - `x86_64/entry.S`: Kernel entry point, initializes stack and calls kernel main.

## Build Instructions
- The bootloader is built as part of the main kernel build (`build/build.sh`).
- GRUB is used to load the kernel (`kernel.elf`) from `images/astraos.iso`.

## Usage
- Boot via QEMU: `qemu-system-x86_64 -cdrom images/astraos.iso -m 512M`.
- Install GRUB on physical hardware for bare-metal booting.
