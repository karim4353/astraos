#ifndef UAPI_FCNTL_H
#define UAPI_FCNTL_H

#define O_RDONLY  0x0000
#define O_WRONLY  0x0001
#define O_RDWR    0x0002
#define O_CREAT   0x0100
#define O_APPEND  0x0400
#define O_DIRECTORY 0x1000

int open(const char *pathname, int flags);
int fcntl(int fd, int cmd, ...);

#endif // UAPI_FCNTL_H
