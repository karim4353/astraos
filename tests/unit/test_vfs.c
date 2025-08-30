#include <vfs.h>
#include <kmalloc.h>
#include <kernel.h>

int test_vfs(void) {
    ramfs_init();
    int fd = vfs_open("/test.txt", O_CREAT | O_WRONLY);
    if (fd < 0) {
        kprintf("test_vfs: Failed to open file\n");
        return 1;
    }

    const char *data = "Hello, AstraOS!";
    if (vfs_write(vfs_get_file(fd), data, strlen(data)) != strlen(data)) {
        kprintf("test_vfs: Failed to write file\n");
        vfs_close(fd);
        return 1;
    }

    char buf[32];
    vfs_close(fd);
    fd = vfs_open("/test.txt", O_RDONLY);
    if (fd < 0) {
        kprintf("test_vfs: Failed to reopen file\n");
        return 1;
    }

    if (vfs_read(vfs_get_file(fd), buf, strlen(data)) != strlen(data)) {
        kprintf("test_vfs: Failed to read file\n");
        vfs_close(fd);
        return 1;
    }

    if (strncmp(buf, data, strlen(data)) != 0) {
        kprintf("test_vfs: Data mismatch\n");
        vfs_close(fd);
        return 1;
    }

    vfs_close(fd);
    kprintf("test_vfs: All tests passed\n");
    return 0;
}
