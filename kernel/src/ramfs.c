#include "vfs.h"
#include "kmalloc.h"
#include "kernel.h"

struct ramfs_inode {
    struct inode base;
    void *data;
    size_t size;
};

static struct file_ops ramfs_ops = {
    .read = ramfs_read,
    .write = ramfs_write,
};

struct inode *ramfs_mount(const char *path) {
    struct ramfs_inode *inode = kmalloc(sizeof(struct ramfs_inode));
    if (!inode) {
        return NULL;
    }
    inode->base.ops = &ramfs_ops;
    inode->data = NULL;
    inode->size = 0;
    return &inode->base;
}

int ramfs_read(struct inode *inode, size_t offset, void *buf, size_t count) {
    struct ramfs_inode *ri = (struct ramfs_inode *)inode;
    if (offset >= ri->size) {
        return 0;
    }
    size_t to_read = ri->size - offset < count ? ri->size - offset : count;
    memcpy(buf, (char *)ri->data + offset, to_read);
    return to_read;
}

int ramfs_write(struct inode *inode, size_t offset, const void *buf, size_t count) {
    struct ramfs_inode *ri = (struct ramfs_inode *)inode;
    size_t new_size = offset + count > ri->size ? offset + count : ri->size;
    void *new_data = kmalloc(new_size);
    if (!new_data) {
        return -1;
    }
    if (ri->data) {
        memcpy(new_data, ri->data, ri->size);
        kfree(ri->data);
    }
    memcpy((char *)new_data + offset, buf, count);
    ri->data = new_data;
    ri->size = new_size;
    return count;
}

static struct file_system ramfs = {
    .name = "ramfs",
    .mount = ramfs_mount,
    .ops = &ramfs_ops,
};

void ramfs_init(void) {
    vfs_register_fs(&ramfs);
}
