#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <spawn.h>
#include <sys/wait.h>

extern char **environ;

int main(void) {
    char *args[] = {"true", NULL};
    for (int i = 0; i < 1000; i++) {
        pid_t pid;
        if (posix_spawnp(&pid, "true", NULL, NULL, args, environ) != 0) return 1;
        if (waitpid(pid, NULL, 0) < 0) return 1;
    }
    puts("Spawned and waited for 1000 commands");
    return 0;
}
