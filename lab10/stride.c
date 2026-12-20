#include "benchmark.h"

#ifndef BYTES
#define BYTES (256u * 1024u * 1024u)
#endif

int main(int argc, char **argv) {
    if (argc > 3) {
        fprintf(stderr, "Usage: %s [stride [cpu]]\n", argv[0]);
        return EXIT_FAILURE;
    }
    int stride = argc > 1 ? (int)read_number(argv[1], 1, 4096) : 64;
    int cpu = argc > 2 ? (int)read_number(argv[2], 0, CPU_SETSIZE - 1) : 0;
    pin_to_cpu(cpu);
    uint8_t *a = malloc(BYTES);
    if (!a) {
        perror("malloc");
        return EXIT_FAILURE;
    }

    /* Инициализация и вычислительный цикл сохранены из методички. */
    for (size_t i = 0; i < BYTES; i++)
        a[i] = (uint8_t)i;

    volatile uint64_t sink = 0;
    for (int r = 0; r < 3; r++) {
        uint64_t s = 0;
        double t0 = now();
        for (size_t i = 0; i < BYTES; i += (size_t)stride)
            s += a[i];
        double t = now() - t0;
        sink ^= s;

        double accesses = (double)BYTES / (double)stride;
        printf("%d,%u,%d,%.0f,%.9f,%.6f,%.6f,%.6f,%" PRIu64 "\n", stride, BYTES, r,
               accesses, t, t * 1e9 / accesses, (double)BYTES / t / 1e9,
               accesses / t / 1e9, s);
    }
    free(a);
    return EXIT_SUCCESS;
}
