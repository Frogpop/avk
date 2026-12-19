#ifndef LAB7_BENCHMARK_H
#define LAB7_BENCHMARK_H

#include "algorithms.h"

enum {
	LARGE_ARRAY_SIZE = 1000000,
	SMALL_ARRAY_SIZE = 1000,
	PAIR_COUNT = 262144,
	QUERY_COUNT = 1000000,
	TIMING_RUNS = 7
};

typedef struct {
	int hardware_counters;
	const char *variant;
	const char *dataset;
	int passes;
} RunOptions;

void pin_thread(void);
void print_reference_frequency(void);
double now_seconds(void);

void reset_random(void);
uint32_t random_number(void);

void region_begin(const char *part, const char *variant, const char *dataset);
void region_end(void);

void verify_results(void);

void run_part_a(const RunOptions *options);
void run_part_b(const RunOptions *options);
void run_part_c(const RunOptions *options);
void run_part_d(const RunOptions *options);
void run_part_e(const RunOptions *options);

#endif
