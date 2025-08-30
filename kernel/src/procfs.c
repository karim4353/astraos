#include <vfs.h>
#include <kmalloc.h>
#include <kernel.h>
#include <string.h>

struct procfs_inode {
    struct inode base;
    uint64_t pid;
    char data[512];
};

static int procfs_read(struct inode *inode, size_t offset, void *buf, size_t count) {
    struct procfs_inode *pi = (struct procfs_inode *)inode;
    if (offset >= strlen(pi->data)) {
        return 0;
    }
    size_t to_read = strlen(pi->data) - offset < count ? strlen(pi->data) - offset : count;
    memcpy(buf, pi->data + offset, to_read);
    return to_read;
}

static struct file_ops procfs_ops = {
    .read = procfs_read,
    .write = NULL, // Read-only
};

struct inode *procfs_mount(const char *path) {
    struct procfs_inode *inode = kmalloc(sizeof(struct procfs_inode));
    if (!inode) {
        return NULL;
    }
    inode->base.ops = &procfs_ops;
    // Simplified: Generate /proc/<pid>/status content
    if (strstr(path, "/status")) {
        snprintf(inode->data, sizeof(inode->data), "Name: unknown\nState: RUNNING\n");
    }
    return &inode->base;
}

static struct file_system procfs = {
    .name = "procfs",
    .mount = procfs_mount,
    .ops = &procfs_ops,
};

void procfs_init(void) {
    vfs_register_fs(&procfs);
}
