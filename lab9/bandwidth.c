#include "benchmark.h"

static volatile uint64_t result_sink;

__attribute__((noinline))
static uint64_t sum_array(const uint64_t *array, size_t count) {
    uint64_t sum0 = 0, sum1 = 0, sum2 = 0, sum3 = 0;
    size_t index = 0;
    for (; index + 3 < count; index += 4) {
        sum0 += array[index];
        sum1 += array[index + 1];
        sum2 += array[index + 2];
        sum3 += array[index + 3];
    }
    for (; index < count; ++index)
        sum0 += array[index];
    return sum0 + sum1 + sum2 + sum3;
}

__attribute__((noinline))
static void fill_array(uint64_t *array, size_t count, uint64_t value) {
    for (size_t index = 0; index < count; ++index)
        array[index] = value + index;
}

static double measure(uint64_t *array, size_t count, uint64_t passes, int write) {
    double start = seconds_now();
    for (uint64_t pass = 0; pass < passes; ++pass) {
        /* Компилятор обязан сохранить каждый проход по памяти. */
        __asm__ volatile("" ::: "memory");
        if (write)
            fill_array(array, count, pass);
        else
            result_sink = sum_array(array, count);
    }
    /* Дожидаемся завершения обычных записей перед остановкой таймера. */
    if (write)
        _mm_sfence();
    double elapsed = seconds_now() - start;
    result_sink = array[count - 1];
    return elapsed;
}

int main(int argc, char **argv) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s bytes cpu\n", argv[0]);
        return EXIT_FAILURE;
    }
    size_t bytes = read_size(argv[1]);
    pin_to_cpu(atoi(argv[2]));
    size_t count = bytes / sizeof(uint64_t);
    uint64_t *array = allocate_memory(bytes);
    fill_array(array, count, 1);
    uint64_t expected_sum = (uint64_t)count * (count + 1) / 2;
    if (sum_array(array, count) != expected_sum) {
        fprintf(stderr, "Read verification failed\n");
        free_memory(array);
        return EXIT_FAILURE;
    }

    for (int write = 0; write <= 1; ++write) {
        uint64_t passes = 1;
        double elapsed;
        do {
            elapsed = measure(array, count, passes, write);
            if (elapsed < 0.05)
                passes *= 2;
        } while (elapsed < 0.05);
        passes = (uint64_t)((double)passes * 0.3 / elapsed);
        if (passes == 0)
            passes = 1;
        for (int repeat = 0; repeat < 3; ++repeat) {
            int attempt;
            for (attempt = 0; attempt < 10; ++attempt) {
                elapsed = measure(array, count, passes, write);
                if (elapsed >= 0.2 && elapsed <= 1.0)
                    break;
                passes = (uint64_t)((double)passes * 0.3 / elapsed);
                if (passes == 0)
                    passes = 1;
            }
            if (attempt == 10) {
                fprintf(stderr, "Cannot obtain a measurement in 0.2-1 seconds\n");
                free_memory(array);
                return EXIT_FAILURE;
            }
            double gigabytes = (double)bytes * passes / 1e9;
            printf("%zu,%s,%d,%" PRIu64 ",%.9f,%.6f\n", bytes,
                   write ? "write" : "read", repeat, passes,
                   elapsed, gigabytes / elapsed);
        }
        if (write) {
            for (size_t index = 0; index < count; ++index) {
                if (array[index] != passes - 1 + index) {
                    fprintf(stderr, "Write verification failed\n");
                    free_memory(array);
                    return EXIT_FAILURE;
                }
            }
        }
    }
    free_memory(array);
    return EXIT_SUCCESS;
}
