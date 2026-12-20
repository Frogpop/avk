#include "benchmark.h"
#include <sys/mman.h>

static volatile size_t result_sink;

__attribute__((noinline))
static size_t walk_offsets(const unsigned char *memory, size_t offset, uint64_t steps) {
    for (uint64_t step = 0; step < steps; ++step)
        offset = *(const size_t *)(memory + offset);
    return offset;
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s nodes stride cpu\n", argv[0]);
        return EXIT_FAILURE;
    }
    size_t nodes = read_number(argv[1], 1, 64);
    size_t stride = read_number(argv[2], 4096, 4160);
    int cpu = (int)read_number(argv[3], 0, CPU_SETSIZE - 1);
    if ((stride != 4096 && stride != 4160) || sysconf(_SC_PAGESIZE) != 4096) {
        fprintf(stderr, "Expected stride 4096 or 4160 and 4 KiB base pages\n");
        return EXIT_FAILURE;
    }
    pin_to_cpu(cpu);
    size_t bytes = ((nodes - 1) * stride + sizeof(size_t) + 4095) / 4096 * 4096;
    unsigned char *memory = mmap(NULL, bytes, PROT_READ | PROT_WRITE,
                                 MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (memory == MAP_FAILED) {
        perror("mmap");
        return EXIT_FAILURE;
    }
    if (madvise(memory, bytes, MADV_NOHUGEPAGE) != 0) {
        perror("madvise");
        munmap(memory, bytes);
        return EXIT_FAILURE;
    }

    /* Саттоло задаёт один случайный цикл по всем выбранным адресам. */
    size_t order[64];
    uint64_t random_state = 88172645463325252ULL;
    for (size_t node = 0; node < nodes; ++node)
        order[node] = node;
    for (size_t node = nodes - 1; node > 0; --node) {
        size_t other = next_random(&random_state) % node;
        size_t temporary = order[node];
        order[node] = order[other];
        order[other] = temporary;
    }
    for (size_t node = 0; node < nodes; ++node)
        *(size_t *)(memory + node * stride) = order[node] * stride;

    size_t offset = 0;
    for (size_t visited = 0; visited < nodes; ++visited) {
        offset = *(const size_t *)(memory + offset);
        if (offset == 0 && visited + 1 != nodes) {
            fprintf(stderr, "Invalid cycle\n");
            munmap(memory, bytes);
            return EXIT_FAILURE;
        }
    }
    if (offset != 0) {
        munmap(memory, bytes);
        return EXIT_FAILURE;
    }
    offset = walk_offsets(memory, offset, nodes * 1000);
    uint64_t steps = 1000000;
    double elapsed;
    do {
        double start = now();
        offset = walk_offsets(memory, offset, steps);
        elapsed = now() - start;
        result_sink = offset;
        if (elapsed < 0.05)
            steps *= 2;
    } while (elapsed < 0.05);
    steps = (uint64_t)((double)steps * 0.3 / elapsed);

    for (int repeat = 0; repeat < 3; ++repeat) {
        int attempt;
        for (attempt = 0; attempt < 10; ++attempt) {
            double start = now();
            offset = walk_offsets(memory, offset, steps);
            elapsed = now() - start;
            result_sink = offset;
            if (elapsed >= 0.2 && elapsed <= 1.0)
                break;
            steps = (uint64_t)((double)steps * 0.3 / elapsed);
        }
        if (attempt == 10) {
            fprintf(stderr, "Cannot obtain a measurement in 0.2-1 seconds\n");
            munmap(memory, bytes);
            return EXIT_FAILURE;
        }
        printf("%zu,%zu,%d,%" PRIu64 ",%.9f,%.6f\n", nodes, stride, repeat,
               steps, elapsed, elapsed * 1e9 / steps);
    }
    munmap(memory, bytes);
    return EXIT_SUCCESS;
}
