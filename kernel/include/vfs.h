#ifndef VFS_H
#define VFS_H

#include <sys/types.h>

#define MAX_FILES 16
#define O_RDONLY  0x0000
#define O_WRONLY  0x0001
#define O_RDWR    0x0002
#define O_CREAT   0x0100
#define O_DIRECTORY 0x1000

struct inode;

struct file_ops {
    int (*read)(struct inode *inode, size_t offset, void *buf, size_t count);
    int (*write)(struct inode *inode, size_t offset, const void *buf, size_t count);
};

struct inode {
    struct file_ops *ops;
    void *priv_data;
};

struct file {
    struct inode *inode;
    size_t offset;
    int flags;
};

struct dirent {
    ino_t d_ino;
    off_t d_off;
    unsigned short d_reclen;
    char d_name[256];
};

void vfs_init(void);
int vfs_register_fs(struct file_system *fs);
struct file *vfs_get_file(int fd);
int vfs_open(const char *pathname, int flags);
int vfs_read(struct file *file, void *buf, size_t count);
int vfs_write(struct file *file, const void *buf, size_t count);
int vfs_close(int fd);
int getdents(int fd, void *buf, size_t count);

#endif // VFS_H
