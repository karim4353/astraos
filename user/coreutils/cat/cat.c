#include <libc/unistd.h>
#include <libc/stdio.h>
#include <libc/string.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("cat: missing file operand\n");
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        int fd = open(argv[i], O_RDONLY);
        if (fd < 0) {
            printf("cat: %s: No such file\n", argv[i]);
            continue;
        }

        char buf[512];
        ssize_t n;
        while ((n = read(fd, buf, sizeof(buf))) > 0) {
            write(stdout, buf, n);
        }
        close(fd);
    }
    return 0;
}
