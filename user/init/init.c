#include <libc/unistd.h>
#include <libc/stdio.h>

void spawn_shell(void) {
    int pid = fork();
    if (pid == 0) {
        // Child process: execute shell
        char *argv[] = {"/bin/shell", NULL};
        execve("/bin/shell", argv, NULL);
        printf("Failed to start shell\n");
        exit(1);
    }
}

int main(void) {
    printf("AstraOS Init Process\n");
    // Mount essential filesystems
    mount("ramfs", "/", NULL);
    mount("procfs", "/proc", NULL);
    mount("devfs", "/dev", NULL);

    // Create /bin directory
    mkdir("/bin", 0755);

    // Spawn shell
    spawn_shell();

    // Main loop: monitor and restart shell if needed
    while (1) {
        int status;
        waitpid(-1, &status, 0);
        spawn_shell();
    }
    return 0;
}
