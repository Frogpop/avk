#define _POSIX_C_SOURCE 200809L
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 100000000

__attribute__((noinline)) uint64_t sum_array(const uint32_t *a, size_t n) {
    uint64_t sum = 0;
    for (size_t i = 0; i < n; ++i) {
        sum += a[i];
    }

    return sum;
}

int main(void) {
    uint32_t *a = malloc((size_t)N * sizeof(*a));
    if (a == NULL) {
        return 1;
    }

    for (size_t i = 0; i < N; ++i) {
        a[i] = (uint32_t)(i % 1024);
    }

    struct timespec start, finish;
    if (clock_gettime(CLOCK_MONOTONIC, &start) != 0) {
        free(a);
        return 1;
    }

    uint64_t sum = sum_array(a, N);
    if (clock_gettime(CLOCK_MONOTONIC, &finish) != 0) {
        free(a);
        return 1;
    }

    double seconds = finish.tv_sec - start.tv_sec + (finish.tv_nsec - start.tv_nsec) * 1e-9;
    printf("%.9f %" PRIu64 "\n", seconds, sum);
    free(a);
    return 0;
}
