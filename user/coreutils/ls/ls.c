#include <libc/unistd.h>
#include <libc/stdio.h>
#include <libc/string.h>
#include <libc/uapi/stat.h>

int main(int argc, char *argv[]) {
    const char *path = argc > 1 ? argv[1] : ".";
    int dir_fd = open(path, O_RDONLY | O_DIRECTORY);
    if (dir_fd < 0) {
        printf("ls: cannot open directory %s\n", path);
        return 1;
    }

    char buf[512];
    struct dirent *entry;
    while (getdents(dir_fd, buf, sizeof(buf)) > 0) {
        entry = (struct dirent *)buf;
        while (entry->d_off < sizeof(buf)) {
            printf("%s\n", entry->d_name);
            entry = (struct dirent *)((char *)entry + entry->d_reclen);
        }
    }

    close(dir_fd);
    return 0;
}
