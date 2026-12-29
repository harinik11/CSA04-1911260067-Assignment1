#include <stdio.h>

static double avg(double h1, double h2) {
    return h1 * 1 + (1 - h1) * (h2 * 100 + (1 - h2) * 100000);
}

int main(void) {
    printf("base        %.3f ns\n", avg(0.90, 0.990));
    printf("cache +1%%   %.3f ns\n", avg(0.91, 0.990));
    printf("memory +0.1%% %.3f ns\n", avg(0.90, 0.991));
    return 0;
}
