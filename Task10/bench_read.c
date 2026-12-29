#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

/* usage: bench_read <file> <buffer size> ; prints its own read() count */
int main(int argc, char **argv) {
    if (argc != 3) return 1;
    long b = atol(argv[2]);
    if (b <= 0) return 1;
    char *buf = malloc(b);
    int fd = open(argv[1], O_RDONLY);
    if (!buf || fd < 0) return 1;
    long calls = 0;
    ssize_t n;
    do { n = read(fd, buf, b); calls++; } while (n > 0);
    printf("buffer %ld: %ld read() calls\n", b, calls);
    close(fd);
    free(buf);
    return n < 0;
}
