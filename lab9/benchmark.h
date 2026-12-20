#ifndef BENCHMARK_H
#define BENCHMARK_H

#define _GNU_SOURCE
#include <errno.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <x86intrin.h>
#ifdef _WIN32
#include <windows.h>
#include <malloc.h>
#else
#include <sched.h>
#endif

static double seconds_now(void) {
#ifdef _WIN32
    static LARGE_INTEGER frequency;
    LARGE_INTEGER counter;
    if (!frequency.QuadPart)
        QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&counter);
    return (double)counter.QuadPart / frequency.QuadPart;
#else
    struct timespec time;
    clock_gettime(CLOCK_MONOTONIC_RAW, &time);
    return (double)time.tv_sec + (double)time.tv_nsec * 1e-9;
#endif
}

/* TSC считает такты опорной частоты, а не текущей частоты ядра. */
static inline uint64_t read_ticks(void) {
    _mm_lfence();
    uint64_t ticks = __rdtsc();
    _mm_lfence();
    return ticks;
}

static size_t read_size(const char *text) {
    char *end;
    errno = 0;
    unsigned long long bytes = strtoull(text, &end, 10);
    if (errno || text[0] == '-' || *end || bytes < 4096 ||
        bytes > (1ULL << 30) || bytes % sizeof(uint64_t)) {
        fprintf(stderr, "Size must be a multiple of 8, from 4096 to 1073741824 bytes\n");
        exit(EXIT_FAILURE);
    }
    return (size_t)bytes;
}

static void pin_to_cpu(int cpu) {
#ifdef _WIN32
    if (cpu < 0 || cpu >= (int)(8 * sizeof(DWORD_PTR)) ||
        !SetThreadAffinityMask(GetCurrentThread(), (DWORD_PTR)1 << cpu)) {
        fprintf(stderr, "Cannot pin thread to CPU %d\n", cpu);
        exit(EXIT_FAILURE);
    }
#else
    if (cpu < 0 || cpu >= CPU_SETSIZE) {
        fprintf(stderr, "Invalid CPU number\n");
        exit(EXIT_FAILURE);
    }
    cpu_set_t set;
    CPU_ZERO(&set);
    CPU_SET(cpu, &set);
    if (sched_setaffinity(0, sizeof(set), &set) != 0) {
        perror("sched_setaffinity");
        exit(EXIT_FAILURE);
    }
#endif
}

static void *allocate_memory(size_t bytes) {
#ifdef _WIN32
    void *memory = _aligned_malloc(bytes, 64);
    if (!memory) {
        fprintf(stderr, "Cannot allocate %zu bytes\n", bytes);
        exit(EXIT_FAILURE);
    }
#else
    void *memory = NULL;
    int error = posix_memalign(&memory, 64, bytes);
    if (error) {
        fprintf(stderr, "Cannot allocate %zu bytes (error %d)\n", bytes, error);
        exit(EXIT_FAILURE);
    }
#endif
    return memory;
}

static void free_memory(void *memory) {
#ifdef _WIN32
    _aligned_free(memory);
#else
    free(memory);
#endif
}

#endif
