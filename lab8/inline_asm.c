#define _POSIX_C_SOURCE 200809L
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>
#include <x86intrin.h>

#define ITERATIONS 1000000

long add_asm(long a, long b) {
    __asm__("addq %1, %0" : "+r"(a) : "r"(b) : "cc");
    return a;
}

long add_c(long a, long b) {
    return a + b;
}

unsigned long long add_intrinsic(unsigned long long a, unsigned long long b) {
    unsigned long long result;
    _addcarry_u64(0, a, b, &result);
    return result;
}

static uint64_t tsc_relaxed(void) {
    unsigned low, high;
    __asm__("rdtsc" : "=a"(low), "=d"(high));
    return ((uint64_t)high << 32) | low;
}

static uint64_t tsc_volatile(void) {
    unsigned low, high;
    __asm__ volatile("rdtsc" : "=a"(low), "=d"(high));
    return ((uint64_t)high << 32) | low;
}

static uint64_t tsc_ordered(void) {
    unsigned low, high;
    __asm__ volatile("lfence\n\trdtsc\n\tlfence" : "=a"(low), "=d"(high) : : "memory");
    return ((uint64_t)high << 32) | low;
}

uint64_t delta_relaxed(void) {
    uint64_t start = tsc_relaxed();
    return tsc_relaxed() - start;
}

uint64_t delta_volatile(void) {
    uint64_t start = tsc_volatile();
    return tsc_volatile() - start;
}

uint64_t delta_memory(void) {
    uint64_t start = tsc_ordered();
    return tsc_ordered() - start;
}

int main(void) {
    const long pairs[][2] = {{0, 0}, {2, 3}, {-7, 4}, {-8, -9}, {100, -100}};
    for (size_t i = 0; i < sizeof(pairs) / sizeof(pairs[0]); ++i) {
        long a = pairs[i][0], b = pairs[i][1];
        long result = add_asm(a, b);
        printf("%ld + %ld = %ld, C=%ld, intrinsic(bits)=%llu\n",
               a, b, result, add_c(a, b), add_intrinsic(a, b));
        if (result != add_c(a, b) || (unsigned long long)result != add_intrinsic(a, b)) {
            return 1;
        }
    }

    printf("relaxed=%" PRIu64 " volatile=%" PRIu64 " memory=%" PRIu64 "\n",
           delta_relaxed(), delta_volatile(), delta_memory());

    struct timespec start, finish;
    clock_gettime(CLOCK_MONOTONIC, &start);
    uint64_t first = tsc_ordered();
    uint64_t intrinsic_first = __rdtsc();
    for (int i = 0; i < ITERATIONS; ++i) {
        __asm__ volatile("");
    }
    uint64_t intrinsic_last = __rdtsc();
    uint64_t last = tsc_ordered();
    clock_gettime(CLOCK_MONOTONIC, &finish);
    double ns = (finish.tv_sec - start.tv_sec) * 1e9 + finish.tv_nsec - start.tv_nsec;
    printf("empty: tsc=%" PRIu64 " intrinsic=%" PRIu64 " ns=%.0f\n",
           last - first, intrinsic_last - intrinsic_first, ns);

    volatile uint64_t value = 1;
    clock_gettime(CLOCK_MONOTONIC, &start);
    first = tsc_ordered();
    for (int i = 0; i < ITERATIONS; ++i) {
        value = value * 3 + 1;
    }
    last = tsc_ordered();
    clock_gettime(CLOCK_MONOTONIC, &finish);
    ns = (finish.tv_sec - start.tv_sec) * 1e9 + finish.tv_nsec - start.tv_nsec;
    printf("dependent: tsc=%" PRIu64 " ns=%.0f checksum=%" PRIu64 "\n",
           last - first, ns, value);
    return 0;
}
