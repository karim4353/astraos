#!/usr/bin/env python3
import os

syscalls = [
    ("exit", 1, ["int status"]),
    ("write", 4, ["int fd", "const void *buf", "size_t count"]),
    ("read", 3, ["int fd", "void *buf", "size_t count"]),
    ("fork", 2, []),
    ("open", 5, ["const char *pathname", "int flags"]),
    ("close", 6, ["int fd"]),
    ("socket", 41, ["int domain", "int type", "int protocol"])
]

def generate_syscall_table():
    with open("kernel/src/syscall_table.c", "w") as f:
        f.write("#include \"syscall.h\"\n#include \"kernel.h\"\n#include \"vfs.h\"\n\n")
        for name, _, args in syscalls:
            f.write(f"uint64_t sys_{name}(struct syscall_args *args);\n")
        f.write("\nstatic uint64_t (*syscall_table[])(struct syscall_args *) = {\n")
        for name, num, _ in syscalls:
            f.write(f"    [{num}] = sys_{name},\n")
        f.write("};\n")
        f.write("\nvoid syscall_init(void) { /* Setup in syscall.c */ }\n")
        f.write("\nuint64_t syscall_dispatch(uint64_t syscall_no, struct syscall_args *args) {\n")
        f.write("    if (syscall_no >= sizeof(syscall_table) / sizeof(syscall_table[0]) || !syscall_table[syscall_no]) {\n")
        f.write("        kprintf(\"Invalid syscall: %d\\n\", syscall_no);\n")
        f.write("        return -1;\n")
        f.write("    }\n")
        f.write("    return syscall_table[syscall_no](args);\n")
        f.write("}\n")

if __name__ == "__main__":
    generate_syscall_table()