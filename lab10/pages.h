#ifndef PAGES_H
#define PAGES_H

#include <stddef.h>

struct PageStats {
    size_t anon_huge_kib;
    size_t resident_kib;
    size_t kernel_page_kib;
    size_t mmu_page_kib;
    size_t global_anon_huge_kib;
};

void *allocate_pages(size_t bytes, int huge);
int collapse_pages(void *memory, size_t bytes);
struct PageStats inspect_pages(const void *memory, size_t bytes);

#endif
