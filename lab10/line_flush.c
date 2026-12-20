#include "benchmark.h"
#include <x86intrin.h>

#define SAMPLES 1001

static volatile uint64_t result_sink;

static uint64_t ticks_now(void) {
    _mm_lfence();
    uint64_t ticks = __rdtsc();
    _mm_lfence();
    return ticks;
}

static int compare_ticks(const void *left, const void *right) {
    uint64_t first = *(const uint64_t *)left;
    uint64_t second = *(const uint64_t *)right;
    return (first > second) - (first < second);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s cpu\n", argv[0]);
        return EXIT_FAILURE;
    }
    pin_to_cpu((int)read_number(argv[1], 0, CPU_SETSIZE - 1));
    uint8_t *memory = NULL;
    int error = posix_memalign((void **)&memory, 4096, 4096);
    if (error) {
        fprintf(stderr, "posix_memalign: %d\n", error);
        return EXIT_FAILURE;
    }
    for (size_t index = 0; index < 4096; ++index)
        memory[index] = (uint8_t)index;

    for (int repeat = 0; repeat < 3; ++repeat) {
        for (size_t offset = 0; offset <= 128; offset += 8) {
            for (int flushed = 0; flushed <= 1; ++flushed) {
                uint64_t samples[SAMPLES];
                volatile const uint8_t *target = memory + offset;
                for (int sample = 0; sample < SAMPLES; ++sample) {
                    result_sink = *target;
                    _mm_lfence();
                    /* Сбрасывается только линия базового адреса, не target. */
                    if (flushed)
                        _mm_clflush(memory);
                    _mm_mfence();
                    uint64_t start = ticks_now();
                    uint8_t value = *target;
                    uint64_t end = ticks_now();
                    result_sink = value;
                    samples[sample] = end - start;
                }
                qsort(samples, SAMPLES, sizeof(samples[0]), compare_ticks);
                printf("%zu,%d,%d,%d,%" PRIu64 ",%" PRIu64 ",%" PRIu64 "\n",
                       offset, flushed, repeat, SAMPLES, samples[0],
                       samples[SAMPLES / 2], samples[SAMPLES * 9 / 10]);
            }
        }
    }
    free(memory);
    return EXIT_SUCCESS;
}
