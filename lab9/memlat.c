#include "benchmark.h"
#include <string.h>
#ifdef USE_ITT
#include <ittnotify.h>
static __itt_domain *measurement_domain;
#endif

static uint64_t random_state = 88172645463325252ULL;
static volatile size_t result_sink;

static void region_begin(const char *name) {
#ifdef USE_ITT
    if (!measurement_domain)
        measurement_domain = __itt_domain_create("lab9");
    __itt_task_begin(measurement_domain, __itt_null, __itt_null,
                     __itt_string_handle_create(name));
#else
    (void)name;
#endif
}

static void region_end(void) {
#ifdef USE_ITT
    __itt_task_end(measurement_domain);
#endif
}

static uint64_t next_random(void) {
    random_state ^= random_state << 13;
    random_state ^= random_state >> 7;
    random_state ^= random_state << 17;
    return random_state;
}

/* Алгоритм Саттоло: все индексы входят в один цикл. */
static void make_cycle(size_t *next, size_t count) {
    random_state = 88172645463325252ULL;
    for (size_t index = 0; index < count; ++index)
        next[index] = index;

    for (size_t index = count - 1; index > 0; --index) {
        size_t other = next_random() % index;
        size_t temporary = next[index];
        next[index] = next[other];
        next[other] = temporary;
    }
}

__attribute__((noinline))
static size_t walk_cycle(const size_t *next, size_t index, uint64_t steps) {
    for (uint64_t step = 0; step < steps; ++step)
        index = next[index];
    return index;
}

static int measure_size(size_t bytes) {
    size_t count = bytes / sizeof(size_t);
    size_t *next = allocate_memory(bytes);
    make_cycle(next, count);

    /* Полный обход проверяет цикл и прогревает каждую страницу. */
    size_t index = 0;
    for (size_t visited = 0; visited < count; ++visited) {
        index = next[index];
        if (index == 0 && visited + 1 != count) {
            fprintf(stderr, "Cycle does not cover the array\n");
            free_memory(next);
            return EXIT_FAILURE;
        }
    }
    if (index != 0) {
        free_memory(next);
        return EXIT_FAILURE;
    }

    uint64_t steps = 100000;
    double elapsed;
    do {
        double start = seconds_now();
        index = walk_cycle(next, index, steps);
        elapsed = seconds_now() - start;
        result_sink = index;
        if (elapsed < 0.05)
            steps *= 2;
    } while (elapsed < 0.05);
    steps = (uint64_t)((double)steps * 0.3 / elapsed);

    for (int repeat = 0; repeat < 3; ++repeat) {
        uint64_t ticks = 0;
        char task[96];
        int attempt;
        for (attempt = 0; attempt < 10; ++attempt) {
            /* Each attempt has a unique task; only the accepted one is saved. */
            snprintf(task, sizeof(task), "lat_%zu_%d_%d", bytes, repeat, attempt);
            region_begin(task);
            double start = seconds_now();
            uint64_t first_tick = read_ticks();
            index = walk_cycle(next, index, steps);
            ticks = read_ticks() - first_tick;
            elapsed = seconds_now() - start;
            region_end();
            result_sink = index;
            if (elapsed >= 0.2 && elapsed <= 1.0)
                break;
            steps = (uint64_t)((double)steps * 0.3 / elapsed);
        }
        if (attempt == 10) {
            fprintf(stderr, "Cannot obtain a measurement in 0.2-1 seconds\n");
            free_memory(next);
            return EXIT_FAILURE;
        }
        printf("%zu,%d,%" PRIu64 ",%.9f,%.6f,%.6f,%s\n", bytes, repeat,
               steps, elapsed, elapsed * 1e9 / steps, (double)ticks / steps,
               task);
        fflush(stdout);
    }
    free_memory(next);
    return EXIT_SUCCESS;
}

int main(int argc, char **argv) {
    if (argc == 3) {
        pin_to_cpu(atoi(argv[2]));
        return measure_size(read_size(argv[1]));
    }
    if (argc == 4 && strcmp(argv[1], "--sizes") == 0) {
        pin_to_cpu(atoi(argv[3]));
        FILE *file = fopen(argv[2], "r");
        if (!file) {
            perror("sizes file");
            return EXIT_FAILURE;
        }
        char size_text[64];
        while (fscanf(file, "%63s", size_text) == 1) {
            size_t bytes = read_size(size_text);
            fprintf(stderr, "Latency: %zu bytes\n", bytes);
            if (measure_size(bytes) != EXIT_SUCCESS) {
                fclose(file);
                return EXIT_FAILURE;
            }
        }
        fclose(file);
        return EXIT_SUCCESS;
    }
    fprintf(stderr, "Usage: %s bytes cpu | --sizes sizes.txt cpu\n", argv[0]);
    return EXIT_FAILURE;
}
