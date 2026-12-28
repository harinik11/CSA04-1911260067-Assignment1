#include <stdio.h>

__attribute__((noinline)) static int dummy(int x) {
    return x + 1;
}

int main(void) {
    volatile int v = 0;
    for (int i = 0; i < 1000000; i++) {
        v = dummy(i);
    }
    (void)v;
    return 0;
}
