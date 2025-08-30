#include <libc/unistd.h>
#include <libc/stdio.h>
#include <libc/string.h>

#define MAX_CMD 128

void execute_command(char *cmd) {
    if (strcmp(cmd, "exit") == 0) {
        exit(0);
    } else if (strcmp(cmd, "hello") == 0) {
        char *argv[] = {"/bin/hello", NULL};
        int pid = fork();
        if (pid == 0) {
            execve("/bin/hello", argv, NULL);
            printf("Failed to execute hello\n");
            exit(1);
        }
        waitpid(pid, NULL, 0);
    } else {
        printf("Unknown command: %s\n", cmd);
    }
}

int main(void) {
    char cmd[MAX_CMD];
    printf("AstraOS Shell\n");
    while (1) {
        printf("> ");
        if (fgets(cmd, MAX_CMD, stdin) == NULL) {
            continue;
        }
        cmd[strcspn(cmd, "\n")] = 0; // Remove newline
        if (cmd[0] == '\0') {
            continue;
        }
        execute_command(cmd);
    }
    return 0;
}
