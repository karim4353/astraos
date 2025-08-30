#include "elf_loader.h"
#include "vfs.h"
#include "kmalloc.h"
#include "page_alloc.h"
#include "kernel.h"

#define ELF_MAGIC 0x464C457F

struct elf_header {
    uint32_t magic;
    uint8_t class;
    uint8_t endian;
    uint8_t version;
    uint8_t abi;
    uint8_t abi_version;
    uint8_t pad[7];
    uint16_t type;
    uint16_t machine;
    uint32_t version2;
    uint64_t entry;
    uint64_t phoff;
    uint64_t shoff;
    uint32_t flags;
    uint16_t ehsize;
    uint16_t phentsize;
    uint16_t phnum;
    uint16_t shentsize;
    uint16_t shnum;
    uint16_t shstrndx;
};

struct elf_program_header {
    uint32_t type;
    uint32_t flags;
    uint64_t offset;
    uint64_t vaddr;
    uint64_t paddr;
    uint64_t filesz;
    uint64_t memsz;
    uint64_t align;
};

int load_elf(const char *path, struct process *proc) {
    int fd = vfs_open(path, O_RDONLY);
    if (fd < 0) {
        return -1;
    }

    struct elf_header header;
    if (vfs_read(vfs_get_file(fd), &header, sizeof(header)) != sizeof(header)) {
        vfs_close(fd);
        return -1;
    }

    if (header.magic != ELF_MAGIC || header.class != 2 || header.machine != 0x3E) { // x86_64
        vfs_close(fd);
        return -1;
    }

    struct elf_program_header *ph = kmalloc(header.phnum * header.phentsize);
    vfs_read(vfs_get_file(fd), ph, header.phnum * header.phentsize);

    for (int i = 0; i < header.phnum; i++) {
        if (ph[i].type == 1) { // PT_LOAD
            void *mem = page_alloc((ph[i].memsz + PAGE_SIZE - 1) / PAGE_SIZE);
            if (!mem) {
                kfree(ph);
                vfs_close(fd);
                return -1;
            }
            vfs_read(vfs_get_file(fd), mem, ph[i].filesz);
            // Map into process address space (simplified)
            map_pages(proc->page_table, ph[i].vaddr, (uintptr_t)mem, ph[i].memsz);
        }
    }

    kfree(ph);
    vfs_close(fd);
    proc->threads[0].rip = header.entry; // Set entry point
    return 0;
}
