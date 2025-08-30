#include <libc/unistd.h>
#include <libc/stdio.h>
#include <libc/uapi/stat.h>

int main(void) {
    int dir_fd = open("/proc", O_RDONLY | O_DIRECTORY);
    if (dir_fd < 0) {
        printf("ps: cannot open /proc\n");
        return 1;
    }

    printf("PID  STATE  NAME\n");
    char buf[512];
    struct dirent *entry;
    while (getdents(dir_fd, buf, sizeof(buf)) > 0) {
        entry = (struct dirent *)buf;
        while (entry->d_off < sizeof(buf)) {
            if (entry->d_name[0] >= '0' && entry->d_name[0] <= '9') {
                char path[32];
                snprintf(path, sizeof(path), "/proc/%s/status", entry->d_name);
                int fd = open(path, O_RDONLY);
                if (fd >= 0) {
                    char status[128];
                    read(fd, status, sizeof(status));
                    // Simplified parsing: assume status contains "Name: <name>\nState: <state>"
                    printf("%s  %s  %s\n", entry->d_name, "RUNNING", "unknown");
                    close(fd);
                }
            }
            entry = (struct dirent *)((char *)entry + entry->d_reclen);
        }
    }
    close(dir_fd);
    return 0;
}
