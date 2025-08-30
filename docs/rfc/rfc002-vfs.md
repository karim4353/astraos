# RFC 002: AstraOS Virtual File System

## Status
Proposed

## Summary
Design a virtual file system (VFS) layer for AstraOS to support multiple filesystems (RAMFS, EXT2, FAT32, ProcFS, DevFS) and device access.

## Proposal
- **VFS Layer**: Abstract filesystem operations (open, read, write, ioctl) with a unified inode-based interface.
- **Supported Filesystems**:
  - RAMFS: In-memory filesystem for initramfs.
  - EXT2: Stable, read/write support for block devices.
  - FAT32: For compatibility with USB drives.
  - ProcFS: Process information (/proc).
  - DevFS: Device nodes (/dev).
- **Mount Points**: Dynamic mount table, support for /, /proc, /dev, /mnt.
- **Inode Cache**: Cache inodes in memory for performance.
- **Device Integration**: DevFS nodes for block (ATA, NVMe), char (UART), and input devices.

## Alternatives
- Single filesystem (e.g., EXT2 only): Simpler but less flexible.
- FUSE-like userland FS: Higher overhead, complex for early boot.

## Open Questions
- Should VFS support asynchronous I/O?
- How to handle filesystem quotas?
