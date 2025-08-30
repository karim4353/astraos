#include <vfs.h>
#include <kmalloc.h>
#include <kernel.h>

struct devfs_inode {
    struct inode base;
    void *device; // Pointer to block or char device
};

static int devfs_read(struct inode *inode, size_t offset, void *buf, size_t count) {
    struct devfs_inode *di = (struct devfs_inode *)inode;
    // Delegate to device driver
    if (di->device) {
        return block_read(di->device, offset / 512, buf, count / 512);
    }
    return -1;
}

static int devfs_write(struct inode *inode, size_t offset, const void *buf, size_t count) {
    struct devfs_inode *di = (struct devfs_inode *)inode;
    if (di->device) {
        return block_write(di->device, offset / 512, buf, count / 512);
    }
    return -1;
}

static struct file_ops devfs_ops = {
    .read = devfs_read,
    .write = devfs_write,
};

struct inode *devfs_mount(const char *path) {
    struct devfs_inode *inode = kmalloc(sizeof(struct devfs_inode));
    if (!inode) {
        return NULL;
    }
    inode->base.ops = &devfs_ops;
    inode->device = NULL; // TODO: Link to actual device
    return &inode->base;
}

static struct file_system devfs = {
    .name = "devfs",
    .mount = devfs_mount,
    .ops = &devfs_ops,
};

void devfs_init(void) {
    vfs_register_fs(&devfs);
} 
