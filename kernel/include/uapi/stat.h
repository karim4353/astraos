#ifndef UAPI_STAT_H
#define UAPI_STAT_H

#include <sys/types.h>

#define S_IFDIR  0040000
#define S_IFREG  0100000

struct stat {
    dev_t st_dev;      // Device ID
    ino_t st_ino;      // Inode number
    mode_t st_mode;    // File type and mode
    nlink_t st_nlink;  // Number of hard links
    uid_t st_uid;      // User ID of owner
    gid_t st_gid;      // Group ID of owner
    dev_t st_rdev;     // Device ID (if special file)
    off_t st_size;     // Total size, in bytes
    time_t st_atime;   // Time of last access
    time_t st_mtime;   // Time of last modification
    time_t st_ctime;   // Time of last status change
};

#endif // UAPI_STAT_H
