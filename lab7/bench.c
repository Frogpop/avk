#include "benchmark.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* volatile не даёт компилятору удалить результат вычислений. */
static volatile uint64_t measured_result;

typedef struct {
	const char *part;
	const char *variant;
	const char *dataset;
	size_t size;
	int parameter;
} BenchmarkCase;

static int case_selected(const RunOptions *options, const BenchmarkCase *test) {
	int variant_matches = !strcmp(options->variant, "all") || !strcmp(options->variant, test->variant);
	int data_matches = !strcmp(options->dataset, "all") || !strcmp(options->dataset, test->dataset);
	return variant_matches && data_matches;
}

static int number_of_passes(const RunOptions *options, int normal_passes, int counter_passes) {
	if (!options->hardware_counters) {
		return normal_passes;
	}
	return options->passes > 0 ? options->passes : counter_passes;
}

static double begin_sample(const RunOptions *options, const BenchmarkCase *test) {
	if (options->hardware_counters) {
		region_begin(test->part, test->variant, test->dataset);
	}
	return now_seconds();
}

static void finish_sample(const RunOptions *options, const BenchmarkCase *test, int sample, size_t operations,
    double started, uint64_t result) {
	double elapsed = now_seconds() - started;
	measured_result = result;
	if (options->hardware_counters) {
		region_end();
		printf("part=%s variant=%s data=%s operations=%zu seconds=%.9f checksum=%llu\n", test->part,
		    test->variant, test->dataset, operations, elapsed, (unsigned long long)result);
	} else {
		printf("%s,%s,%s,%zu,%d,%d,%.9f,%llu\n", test->part, test->variant, test->dataset, test->size,
		    test->parameter, sample, elapsed * 1e9 / operations, (unsigned long long)result);
	}
}

static int compare_ints(const void *left, const void *right) {
	int a = *(const int *)left, b = *(const int *)right;
	return (a > b) - (a < b);
}

static NO_INLINE uint64_t call_small_function(
    SmallFunction function, const int *first, const int *second, size_t count) {
	uint64_t total = 0;

	for (size_t i = 0; i < count; i++) {
		total += function(first[i], second[i]);
	}

	return total;
}

static NO_INLINE uint64_t search_queries(
    SearchFunction function, const int *array, size_t size, const int *queries, size_t count) {
	uint64_t total = 0;

	for (size_t i = 0; i < count; i++) {
		total += function(array, size, queries[i]);
	}

	return total;
}

static void measure_sum(const RunOptions *options, const BenchmarkCase *test, SumFunction function,
    const int *array, size_t size, int threshold) {
	if (!case_selected(options, test)) {
		return;
	}

	int passes = number_of_passes(options, size == SMALL_ARRAY_SIZE ? 256 : 1, 128);
	int samples = options->hardware_counters ? 1 : TIMING_RUNS;

	measured_result = function(array, size, threshold);

	for (int sample = 0; sample < samples; sample++) {
		double started = begin_sample(options, test);
		uint64_t result = 0;

		for (int pass = 0; pass < passes; pass++) {
			result = function(array, size, threshold);
			measured_result = result;
			__asm__ volatile("" ::: "memory");
		}

		finish_sample(options, test, sample, (size_t)passes * size, started, result);
	}
}

static void measure_small(const RunOptions *options, const BenchmarkCase *test, SmallFunction function,
    const int *first, const int *second, size_t count) {
	if (!case_selected(options, test)) {
		return;
	}

	int passes = number_of_passes(options, 1, !strcmp(test->part, "E") ? 256 : 128);
	int samples = options->hardware_counters ? 1 : TIMING_RUNS;

	measured_result = call_small_function(function, first, second, count);

	for (int sample = 0; sample < samples; sample++) {
		double started = begin_sample(options, test);
		uint64_t result = 0;

		for (int pass = 0; pass < passes; pass++) {
			result = call_small_function(function, first, second, count);
			measured_result = result;
			__asm__ volatile("" ::: "memory");
		}

		finish_sample(options, test, sample, (size_t)passes * count, started, result);
	}
}

static void measure_orders(const RunOptions *options, const BenchmarkCase *test, OrderFunction function,
    Order *orders, size_t count, int *buy, int *sell) {
	if (!case_selected(options, test)) {
		return;
	}

	int passes = number_of_passes(options, 1, 1);
	int samples = options->hardware_counters ? 1 : TIMING_RUNS;

	measured_result = function(orders, count, buy, sell);

	for (int sample = 0; sample < samples; sample++) {
		double started = begin_sample(options, test);
		uint64_t result = 0;

		for (int pass = 0; pass < passes; pass++) {
			result = function(orders, count, buy, sell);
			measured_result = result;
			__asm__ volatile("" ::: "memory");
		}

		finish_sample(options, test, sample, (size_t)passes * count, started, result);
	}
}

static void measure_search(const RunOptions *options, const BenchmarkCase *test, SearchFunction function,
    const int *array, size_t size, const int *queries, size_t count) {
	if (!case_selected(options, test)) {
		return;
	}

	int passes = number_of_passes(options, 1, 4);
	int samples = options->hardware_counters ? 1 : TIMING_RUNS;

	measured_result = search_queries(function, array, size, queries, count);

	for (int sample = 0; sample < samples; sample++) {
		double started = begin_sample(options, test);
		uint64_t result = 0;

		for (int pass = 0; pass < passes; pass++) {
			result = search_queries(function, array, size, queries, count);
			measured_result = result;
			__asm__ volatile("" ::: "memory");
		}

		finish_sample(options, test, sample, (size_t)passes * count, started, result);
	}
}

void run_part_a(const RunOptions *options) {
	SumFunction functions[] = {sum_if, sum_ternary, sum_mul, sum_all};
	const char *names[] = {"if", "ternary", "multiply", "all"};
	size_t sizes[] = {LARGE_ARRAY_SIZE, SMALL_ARRAY_SIZE};
	int size_count = options->hardware_counters ? 1 : 2;

	int *array = malloc(LARGE_ARRAY_SIZE * sizeof(int));
	assert(array);

	for (int s = 0; s < size_count; s++) {
		size_t size = sizes[s];
		reset_random();
		for (size_t i = 0; i < size; i++) {
			array[i] = random_number() % 100;
		}

		int order_count = options->hardware_counters ? 1 : 2;
		for (int order = 0; order < order_count; order++) {
			if (order) {
				qsort(array, size, sizeof(int), compare_ints);
			}

			int step = options->hardware_counters ? 50 : 5;
			for (int threshold = 0; threshold <= 100; threshold += step) {
				char threshold_text[16];
				snprintf(threshold_text, sizeof threshold_text, "%d", threshold);
				const char *dataset = options->hardware_counters
				    ? threshold_text : order ? "sorted" : "random";
				int variant_count = options->hardware_counters ? 1 : 4;

				for (int variant = 0; variant < variant_count; variant++) {
					BenchmarkCase test = {"A", names[variant], dataset, size, threshold};
					measure_sum(options, &test, functions[variant], array, size, threshold);
				}
			}
		}
	}

	free(array);
}

/* Все варианты функции получают одинаковую последовательность данных. */
static void prepare_pairs(int *first, int *second, size_t count, const char *dataset, int absdiff) {
	reset_random();
	for (size_t i = 0; i < count; i++) {
		first[i] = (int)(random_number() % 1999) - 999;
		second[i] = (int)(random_number() % 1999) - 999;

		if (strcmp(dataset, "random")) {
			int positive = !strcmp(dataset, "predictable") || i % 2;
			int magnitude = 1 + random_number() % 999;
			first[i] = positive ? magnitude : -magnitude;
			second[i] = -first[i];

			if (absdiff && !strcmp(dataset, "predictable")) {
				first[i] = -first[i];
				second[i] = -second[i];
			}
		}
	}
}

void run_part_b(const RunOptions *options) {
	SmallFunction functions[] = {
		abs_if, abs_ternary, abs_mask,
		relu_if, relu_ternary, relu_mask,
		max_if, max_ternary, max_mask
	};
	const char *names[] = {
		"abs_if", "abs_ternary", "abs_mask",
		"relu_if", "relu_ternary", "relu_mask",
		"max_if", "max_ternary", "max_mask"
	};
	const char *datasets[] = {"random", "predictable", "alternating"};

	int *first = malloc(PAIR_COUNT * sizeof(int)), *second = malloc(PAIR_COUNT * sizeof(int));
	assert(first && second);

	for (int data = 0; data < 3; data++) {
		for (int variant = 0; variant < 9; variant++) {
			prepare_pairs(first, second, PAIR_COUNT, datasets[data], variant < 3);
			BenchmarkCase test = {"B", names[variant], datasets[data], PAIR_COUNT, 0};
			measure_small(options, &test, functions[variant], first, second, PAIR_COUNT);
		}
	}

	free(first);
	free(second);
}

void run_part_c(const RunOptions *options) {
	if (options->hardware_counters) {
		return;
	}

	int *symbols = malloc(PAIR_COUNT * sizeof(int)), *flags = malloc(PAIR_COUNT * sizeof(int));
	assert(symbols && flags);

	reset_random();
	for (size_t i = 0; i < PAIR_COUNT; i++) {
		symbols[i] = random_number() % 256;
		flags[i] = random_number() % 2;
	}

	SmallFunction functions[] = {ascii_cmp, ascii_table, inc_if, inc_math, zero_if, zero_math};
	const char *names[] = {"ascii_cmp", "ascii_table", "inc_if", "inc_math", "zero_if", "zero_math"};
	for (int variant = 0; variant < 6; variant++) {
		BenchmarkCase test = {"C", names[variant], "random", PAIR_COUNT, 0};
		measure_small(options, &test, functions[variant], symbols, flags, PAIR_COUNT);
	}

	Order *orders = malloc(PAIR_COUNT * sizeof(Order));
	int *buy = malloc(PAIR_COUNT * sizeof(int)), *sell = malloc(PAIR_COUNT * sizeof(int));
	assert(orders && buy && sell);

	for (size_t i = 0; i < PAIR_COUNT; i++) {
		orders[i] = (Order){symbols[i], flags[i]};
	}

	assert(orders_if(orders, PAIR_COUNT, buy, sell) == orders_split(orders, PAIR_COUNT, buy, sell));

	BenchmarkCase branchy = {"C", "orders_if", "random", PAIR_COUNT, 0};
	BenchmarkCase split = {"C", "orders_split", "random", PAIR_COUNT, 0};
	measure_orders(options, &branchy, orders_if, orders, PAIR_COUNT, buy, sell);
	measure_orders(options, &split, orders_split, orders, PAIR_COUNT, buy, sell);

	free(orders);
	free(buy);
	free(sell);
	free(symbols);
	free(flags);
}

void run_part_d(const RunOptions *options) {
	SearchFunction functions[] = {lower_if, lower_mask, lower_prefetch, lower_eytzinger};
	const char *names[] = {"branchy", "branchless", "prefetch", "eytzinger"};

	int *queries = malloc(QUERY_COUNT * sizeof(int));
	assert(queries);

	for (int power = 10; power <= 22; power += 2) {
		size_t size = (size_t)1 << power;
		int *sorted = malloc(size * sizeof(int)), *tree = malloc((2 * size + 2) * sizeof(int));
		assert(sorted && tree);
		for (size_t i = 0; i < size; i++) {
			sorted[i] = 2 * i;
		}

		reset_random();
		for (size_t i = 0; i < QUERY_COUNT; i++) {
			queries[i] = random_number() % (2 * size + 1);
		}
		eytzinger_build(sorted, tree, size);

		char power_text[16];
		snprintf(power_text, sizeof power_text, "%d", power);
		for (int variant = 0; variant < 4; variant++) {
			BenchmarkCase test = {
			    "D", names[variant], options->hardware_counters ? power_text : "random", size, power};
			const int *array = variant == 3 ? tree : sorted;
			measure_search(options, &test, functions[variant], array, size, queries, QUERY_COUNT);
		}
		free(sorted);
		free(tree);
	}

	free(queries);
}

void run_part_e(const RunOptions *options) {
	SmallFunction functions[] = {dispatch_switch, dispatch_ptr, dispatch_direct};
	const char *names[] = {"switch", "pointer", "direct"};
	const char *datasets[] = {"constant", "cycle", "random"};

	int *values = malloc(PAIR_COUNT * sizeof(int)), *targets = malloc(PAIR_COUNT * sizeof(int));
	assert(values && targets);

	for (int data = 0; data < 3; data++) {
		reset_random();
		for (size_t i = 0; i < PAIR_COUNT; i++) {
			values[i] = i % 100;
			if (data == 0) {
				targets[i] = 0;
			} else if (data == 1) {
				targets[i] = i % 8;
			} else {
				targets[i] = random_number() % 8;
			}
		}

		for (int variant = 0; variant < 3; variant++) {
			BenchmarkCase test = {"E", names[variant], datasets[data], PAIR_COUNT, 0};
			measure_small(options, &test, functions[variant], values, targets, PAIR_COUNT);
		}
	}

	free(values);
	free(targets);
}

void verify_results(void) {
	for (int x = -100; x <= 100; x++) {
		for (int y = -100; y <= 100; y++) {
			assert(abs_if(x, y) == abs_ternary(x, y) && abs_if(x, y) == abs_mask(x, y));
			assert(relu_if(x, y) == relu_mask(x, y));
			assert(relu_if(x, y) == relu_ternary(x, y));
			assert(max_if(x, y) == max_mask(x, y));
			assert(max_if(x, y) == max_ternary(x, y));
		}
	}

	int a[] = {1, 1, 3, 7};
	for (int n = 0; n <= 4; n++) {
		for (int x = -1; x < 10; x++) {
			assert(lower_if(a, n, x) == lower_mask(a, n, x));
			assert(lower_if(a, n, x) == lower_prefetch(a, n, x));
		}
	}

	for (size_t n = 0; n <= 128; n++) {
		int sorted[128], tree[258];
		for (size_t i = 0; i < n; i++) {
			sorted[i] = (int)(i / 3);
		}
		eytzinger_build(sorted, tree, n);
		for (int x = -1; x <= 45; x++) {
			assert(lower_eytzinger(tree, n, x) == lower_if(sorted, n, x));
		}
	}

	void (*fs[])(int *, int) = {add_if, add_goto, add_safe};
	for (int i = 0; i < 3; i++) {
		fs[i](NULL, 3);
		int v = 5;
		fs[i](&v, -2);
		assert(v == 5);
		fs[i](&v, 3);
		assert(v == 8);
	}

	for (int i = 0; i < 256; i++) {
		assert(ascii_cmp(i, 0) == ascii_table(i, 0));
	}
}

int main(int argc, char **argv) {
	pin_thread();
	initialize_ascii_table();
	verify_results();

	const char *part = argc > 1 ? argv[1] : "all";
	if (!strcmp(part, "frequency")) {
		print_reference_frequency();
		return 0;
	}

	if (!strcmp(part, "check")) {
		puts("correctness OK");
		return 0;
	}

	RunOptions options = {0, "all", "all", 0};
	if (!strcmp(part, "counter")) {
		if (argc < 5) {
			fprintf(stderr, "Usage: bench counter PART variant dataset [passes]\n");
			return 2;
		}
		options.hardware_counters = 1;
		part = argv[2];
		options.variant = argv[3];
		options.dataset = argv[4];
		options.passes = argc > 5 ? atoi(argv[5]) : 0;
		if (argc > 5 && options.passes < 1) {
			fprintf(stderr, "The number of passes must be positive\n");
			return 2;
		}
	} else {
		puts("part,variant,data,n,param,run,ns_per_op,checksum");
	}

	if (!strcmp(part, "all") || !strcmp(part, "A")) {
		run_part_a(&options);
	}
	if (!strcmp(part, "all") || !strcmp(part, "B")) {
		run_part_b(&options);
	}
	if (!strcmp(part, "all") || !strcmp(part, "C")) {
		run_part_c(&options);
	}
	if (!strcmp(part, "all") || !strcmp(part, "D")) {
		run_part_d(&options);
	}
	if (!strcmp(part, "all") || !strcmp(part, "E")) {
		run_part_e(&options);
	}
	if (strcmp(part, "all") && strcmp(part, "A") && strcmp(part, "B") && strcmp(part, "C") &&
	    strcmp(part, "D") && strcmp(part, "E")) {
		fprintf(stderr, "Unknown part: %s\n", part);
		return 2;
	}
	return 0;
}
