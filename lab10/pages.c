#include "benchmark.h"
#include "pages.h"
#include <sys/mman.h>

void *allocate_pages(size_t bytes, int huge) {
    /* Выравнивание на 2 МиБ позволяет покрыть огромными страницами весь массив. */
    size_t alignment = 2 * 1024 * 1024;
    size_t reserved = bytes + alignment;
    void *raw = mmap(NULL, reserved, PROT_READ | PROT_WRITE,
                     MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (raw == MAP_FAILED) {
        perror("mmap");
        exit(EXIT_FAILURE);
    }
    uintptr_t address = ((uintptr_t)raw + alignment - 1) & ~(uintptr_t)(alignment - 1);
    size_t prefix = address - (uintptr_t)raw;
    size_t suffix = reserved - prefix - bytes;
    if (prefix && munmap(raw, prefix) != 0) {
        perror("munmap prefix");
        exit(EXIT_FAILURE);
    }
    if (suffix && munmap((void *)(address + bytes), suffix) != 0) {
        perror("munmap suffix");
        exit(EXIT_FAILURE);
    }
    void *memory = (void *)address;
    if (madvise(memory, bytes, huge ? MADV_HUGEPAGE : MADV_NOHUGEPAGE) != 0) {
        perror("madvise");
        exit(EXIT_FAILURE);
    }
    return memory;
}

int collapse_pages(void *memory, size_t bytes) {
#ifdef MADV_COLLAPSE
    if (madvise(memory, bytes, MADV_COLLAPSE) != 0)
        return errno;
    return 0;
#else
    (void)memory;
    (void)bytes;
    return ENOTSUP;
#endif
}

struct PageStats inspect_pages(const void *memory, size_t bytes) {
    struct PageStats stats = {0};
    FILE *file = fopen("/proc/self/smaps", "r");
    if (!file) {
        perror("smaps");
        exit(EXIT_FAILURE);
    }
    uintptr_t first = (uintptr_t)memory;
    uintptr_t last = first + bytes;
    char line[512];
    int selected = 0;
    while (fgets(line, sizeof(line), file)) {
        unsigned long start, end;
        if (sscanf(line, "%lx-%lx", &start, &end) == 2) {
            selected = start < last && end > first;
            if (selected && (start < first || end > last)) {
                fprintf(stderr, "Mapping boundary does not match smaps\n");
                exit(EXIT_FAILURE);
            }
        } else if (selected) {
            size_t value;
            if (sscanf(line, "AnonHugePages: %zu kB", &value) == 1)
                stats.anon_huge_kib += value;
            if (sscanf(line, "Rss: %zu kB", &value) == 1)
                stats.resident_kib += value;
            if (sscanf(line, "KernelPageSize: %zu kB", &value) == 1)
                stats.kernel_page_kib = value;
            if (sscanf(line, "MMUPageSize: %zu kB", &value) == 1)
                stats.mmu_page_kib = value;
        }
    }
    fclose(file);
    file = fopen("/proc/meminfo", "r");
    if (!file) {
        perror("meminfo");
        exit(EXIT_FAILURE);
    }
    while (fgets(line, sizeof(line), file)) {
        if (sscanf(line, "AnonHugePages: %zu kB", &stats.global_anon_huge_kib) == 1)
            break;
    }
    fclose(file);
    return stats;
}
