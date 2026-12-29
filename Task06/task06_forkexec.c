#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    for (int i = 0; i < 1000; i++) {
        pid_t pid = fork();
        if (pid < 0) return 1;
        if (pid == 0) {
            execlp("true", "true", (char *)NULL);
            _exit(127);
        }
        if (waitpid(pid, NULL, 0) < 0) return 1;
    }
    puts("Forked, executed and waited for 1000 commands");
    return 0;
}
