#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

static void run_job(const char *label, int mode)
{
    (void)label;
    fflush(stdout);
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    }
    if (pid == 0) {
        if (mode == 0) execlp("true", "true", (char *) NULL);
        if (mode == 1) execlp("sh", "sh", "-c", "exit 7", (char *) NULL);
        if (mode == 2) raise(SIGKILL);
        _exit(127);
    }
    /* waitpid() intentionally removed to create zombie processes */
}

int main(void)
{
    run_job("A", 0);
    run_job("B", 1);
    run_job("C", 2);
    sleep(30);
    return 0;
}
