#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <unistd.h>

int main(void) {
    volatile pid_t p = 0;
    for (int i = 0; i < 1000000; i++) {
        p = getpid();
    }
    (void)p;
    return 0;
}
