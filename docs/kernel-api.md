# AstraOS Kernel API Reference

## Syscalls
- `sys_exit(int status)`: Terminate the calling process.
- `sys_write(int fd, const void *buf, size_t count)`: Write to a file descriptor.
- `sys_read(int fd, void *buf, size_t count)`: Read from a file descriptor.
- `sys_fork()`: Create a new process.
- `sys_open(const char *pathname, int flags)`: Open a file.
- `sys_close(int fd)`: Close a file descriptor.
- `sys_socket(int domain, int type, int protocol)`: Create a socket.

## Kernel Functions
- `kmalloc(size_t size)`: Allocate memory from slab allocator.
- `kfree(void *ptr)`: Free allocated memory.
- `thread_create(void (*fn)(void*), void *arg)`: Create a kernel thread.
- `vfs_register_fs(struct fs_driver *fs)`: Register a filesystem.
- `sched_yield()`: Yield CPU to other threads.
- `irq_register(uint32_t irq, void (*handler)(void*))`: Register interrupt handler.

## Data Structures
- `struct thread`: Thread control block (TCB) with registers, stack, priority.
- `struct process`: Process control block (PCB) with PID, threads, address space.
- `struct inode`: VFS inode for file metadata.
- `struct socket`: Network socket with state and buffers.
