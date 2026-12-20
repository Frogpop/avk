#include "benchmark.h"
#include "pages.h"
#include <sys/mman.h>

static volatile size_t result_sink;

static void make_cycle(size_t *next, size_t count) {
    uint64_t random_state = 88172645463325252ULL;
    for (size_t index = 0; index < count; ++index)
        next[index] = index;
    for (size_t index = count - 1; index > 0; --index) {
        size_t other = next_random(&random_state) % index;
        size_t temporary = next[index];
        next[index] = next[other];
        next[other] = temporary;
    }
}

static void warm_and_check(const size_t *next, size_t count, size_t starts[32]) {
    size_t index = 0;
    size_t checkpoint = 0;
    size_t position_of_checkpoint = 0;
    for (size_t position = 0; position < count; ++position) {
        if (position == position_of_checkpoint && checkpoint < 32) {
            starts[checkpoint++] = index;
            position_of_checkpoint += count / 32;
        }
        index = next[index];
        if (index == 0 && position + 1 != count) {
            fprintf(stderr, "Cycle does not cover the whole array\n");
            exit(EXIT_FAILURE);
        }
    }
    if (index != 0 || checkpoint != 32) {
        fprintf(stderr, "Invalid cycle\n");
        exit(EXIT_FAILURE);
    }
}

__attribute__((noinline))
static void walk_chains(const size_t *restrict next, size_t *restrict heads,
                        size_t chains, uint64_t rounds) {
    for (uint64_t round = 0; round < rounds; ++round) {
        /* Между цепочками нет зависимости; внутри каждой она сохраняется. */
        #pragma GCC unroll 32
        for (size_t chain = 0; chain < chains; ++chain)
            heads[chain] = next[heads[chain]];
    }
}

static void save_page_stats(FILE *file, const char *mode, const char *phase,
                            const size_t *next, size_t bytes, int collapse_error) {
    struct PageStats stats = inspect_pages(next, bytes);
    fprintf(file, "%s,%s,%zu,%zu,%zu,%zu,%zu,%zu,%d\n", mode, phase, bytes,
            stats.anon_huge_kib, stats.resident_kib, stats.kernel_page_kib,
            stats.mmu_page_kib, stats.global_anon_huge_kib, collapse_error);
    fflush(file);
}

static void measure_chains(size_t *next, size_t bytes, const size_t starts[32],
                            size_t chains, const char *mode) {
    size_t heads[32];
    for (size_t chain = 0; chain < chains; ++chain)
        heads[chain] = starts[chain * 32 / chains];
    uint64_t rounds = 10000;
    double elapsed;
    do {
        double start = now();
        walk_chains(next, heads, chains, rounds);
        elapsed = now() - start;
        result_sink = heads[0];
        if (elapsed < 0.05)
            rounds *= 2;
    } while (elapsed < 0.05);
    rounds = (uint64_t)((double)rounds * 0.3 / elapsed);

    for (int repeat = 0; repeat < 3; ++repeat) {
        int attempt;
        for (attempt = 0; attempt < 10; ++attempt) {
            double start = now();
            walk_chains(next, heads, chains, rounds);
            elapsed = now() - start;
            for (size_t chain = 0; chain < chains; ++chain)
                result_sink ^= heads[chain];
            if (elapsed >= 0.2 && elapsed <= 1.0)
                break;
            rounds = (uint64_t)((double)rounds * 0.3 / elapsed);
        }
        if (attempt == 10) {
            fprintf(stderr, "Cannot obtain a measurement in 0.2-1 seconds\n");
            exit(EXIT_FAILURE);
        }
        uint64_t accesses = rounds * chains;
        double ns = elapsed * 1e9 / accesses;
        printf("%s,%zu,%zu,%d,%" PRIu64 ",%" PRIu64 ",%.9f,%.6f,%.6f,%.6f\n",
               mode, bytes, chains, repeat, rounds, accesses, elapsed, ns,
               accesses / elapsed / 1e6, accesses * 8.0 / elapsed / 1e9);
        fflush(stdout);
    }
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s bytes cpu page-stats.csv\n", argv[0]);
        return EXIT_FAILURE;
    }
    size_t bytes = read_number(argv[1], 2 * 1024 * 1024, (size_t)1 << 30);
    if (bytes % (2 * 1024 * 1024) != 0 || sysconf(_SC_PAGESIZE) != 4096) {
        fprintf(stderr, "Expected a multiple of 2 MiB and 4 KiB base pages\n");
        return EXIT_FAILURE;
    }
    pin_to_cpu((int)read_number(argv[2], 0, CPU_SETSIZE - 1));
    FILE *page_file = fopen(argv[3], "w");
    if (!page_file) {
        perror("page-stats output");
        return EXIT_FAILURE;
    }
    fprintf(page_file, "mode,phase,bytes,anon_huge_kib,resident_kib,kernel_page_kib,"
                       "mmu_page_kib,global_anon_huge_kib,collapse_error\n");
    for (int huge = 0; huge <= 1; ++huge) {
        const char *mode = huge ? "huge" : "base";
        fprintf(stderr, "Preparing %s pages: %zu bytes\n", mode, bytes);
        size_t *next = allocate_pages(bytes, huge);
        make_cycle(next, bytes / sizeof(size_t));
        int collapse_error = 0;
        if (huge && inspect_pages(next, bytes).anon_huge_kib < bytes / 1024)
            collapse_error = collapse_pages(next, bytes);
        save_page_stats(page_file, mode, "prepared", next, bytes, collapse_error);
        size_t starts[32];
        warm_and_check(next, bytes / sizeof(size_t), starts);
        for (size_t chains = 1; chains <= 32; chains *= 2) {
            fprintf(stderr, "%s pages: %zu chains\n", mode, chains);
            measure_chains(next, bytes, starts, chains, mode);
        }
        save_page_stats(page_file, mode, "finished", next, bytes, collapse_error);
        if (munmap(next, bytes) != 0) {
            perror("munmap");
            return EXIT_FAILURE;
        }
    }
    fclose(page_file);
    return EXIT_SUCCESS;
}
