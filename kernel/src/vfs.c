#include "vfs.h"
#include "kmalloc.h"
#include "kernel.h"

struct file_system {
    const char *name;
    struct inode *(*mount)(const char *path);
    struct file_ops *ops;
    struct file_system *next;
};

static struct file_system *fs_list;
static struct inode *root_inode;

void vfs_init(void) {
    fs_list = NULL;
    root_inode = NULL;
}

int vfs_register_fs(struct file_system *fs) {
    fs->next = fs_list;
    fs_list = fs;
    return 0;
}

struct file *vfs_get_file(int fd) {
    struct thread *t = thread_current();
    if (!t || fd < 0 || fd >= MAX_FILES) {
        return NULL;
    }
    return t->files[fd];
}

int vfs_open(const char *pathname, int flags) {
    struct inode *inode = NULL;
    for (struct file_system *fs = fs_list; fs; fs = fs->next) {
        inode = fs->mount(pathname);
        if (inode) {
            break;
        }
    }
    if (!inode) {
        return -1;
    }
    struct file *file = kmalloc(sizeof(struct file));
    file->inode = inode;
    file->offset = 0;
    file->flags = flags;
    struct thread *t = thread_current();
    for (int i = 0; i < MAX_FILES; i++) {
        if (!t->files[i]) {
            t->files[i] = file;
            return i;
        }
    }
    kfree(file);
    return -1;
}

int vfs_read(struct file *file, void *buf, size_t count) {
    if (!file || !file->inode || !file->inode->ops->read) {
        return -1;
    }
    return file->inode->ops->read(file->inode, file->offset, buf, count);
}

int vfs_write(struct file *file, const void *buf, size_t count) {
    if (!file || !file->inode || !file->inode->ops->write) {
        return -1;
    }
    return file->inode->ops->write(file->inode, file->offset, buf, count);
}

int vfs_close(int fd) {
    struct thread *t = thread_current();
    if (!t || fd < 0 || fd >= MAX_FILES || !t->files[fd]) {
        return -1;
    }
    kfree(t->files[fd]);
    t->files[fd] = NULL;
    return 0;
}
