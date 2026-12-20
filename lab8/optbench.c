#define _POSIX_C_SOURCE 200809L
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000000
#define REPEATS 100

static int32_t a[N], b[N], c[N];
static volatile int32_t observed;

__attribute__((noinline))
void add_arrays(int32_t *x, const int32_t *y, const int32_t *z, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        x[i] = y[i] + z[i];
    }
}

static double now_ns(void) {
    struct timespec time;
    if (clock_gettime(CLOCK_MONOTONIC, &time) != 0) {
        perror("clock_gettime");
        exit(EXIT_FAILURE);
    }

    return time.tv_sec * 1e9 + time.tv_nsec;
}

int main(void) {
    double samples[5];
    for (size_t i = 0; i < N; ++i) {
        b[i] = (int32_t)(i % 1000);
        c[i] = (int32_t)(i % 701);
    }

    add_arrays(a, b, c, N);
    for (int run = 0; run < 5; ++run) {
        double start = now_ns();
        for (int repeat = 0; repeat < REPEATS; ++repeat) {
            add_arrays(a, b, c, N);
            observed = a[N - 1];
        }
        samples[run] = (now_ns() - start) / (N * REPEATS);
    }

    for (int i = 1; i < 5; ++i) {
        double value = samples[i];
        int j = i;
        while (j > 0 && samples[j - 1] > value) {
            samples[j] = samples[j - 1];
            --j;
        }
        samples[j] = value;
    }

    printf("%.6f\n", samples[2]);
    return 0;
}
