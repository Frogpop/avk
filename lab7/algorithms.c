#include "algorithms.h"

/* Часть A. Суммы с порогом. */
BRANCHY_FUNCTION uint64_t sum_if(const int *values, size_t count, int threshold) {
	uint64_t total = 0;

	for (size_t index = 0; index < count; index++) {
		if (values[index] < threshold) {
			total += values[index];
		}
	}

	return total;
}

NO_INLINE uint64_t sum_ternary(const int *values, size_t count, int threshold) {
	uint64_t total = 0;

	for (size_t index = 0; index < count; index++) {
		total += values[index] < threshold ? values[index] : 0;
	}

	return total;
}

NO_INLINE uint64_t sum_mul(const int *values, size_t count, int threshold) {
	uint64_t total = 0;

	for (size_t index = 0; index < count; index++) {
		total += values[index] * (values[index] < threshold);
	}

	return total;
}

NO_INLINE uint64_t sum_all(const int *values, size_t count, int threshold) {
	(void)threshold;
	uint64_t total = 0;

	for (size_t index = 0; index < count; index++) {
		total += values[index];
	}

	return total;
}

/* Входы ограничены диапазоном [-999, 999], поэтому разность не переполняется. */
/* Часть B. Маленькие функции и короткое замыкание. */
BRANCHY_FUNCTION int abs_if(int x, int y) {
	if (x < y) {
		return y - x;
	}
	return x - y;
}

NO_INLINE int abs_ternary(int x, int y) {
	return x < y ? y - x : x - y;
}

NO_INLINE int abs_mask(int x, int y) {
	int difference = x - y, mask = -(difference < 0);
	return (difference ^ mask) - mask;
}

BRANCHY_FUNCTION int relu_if(int x, int y) {
	(void)y;
	if (x >= 0) {
		return x;
	}
	return 0;
}

NO_INLINE int relu_ternary(int x, int y) {
	(void)y;
	return x >= 0 ? x : 0;
}

NO_INLINE int relu_mask(int x, int y) {
	(void)y;
	return x & -(x >= 0);
}

BRANCHY_FUNCTION int max_if(int x, int y) {
	if (x > y) {
		return x;
	}
	return y;
}

NO_INLINE int max_ternary(int x, int y) {
	return x > y ? x : y;
}

NO_INLINE int max_mask(int x, int y) {
	return y ^ ((x ^ y) & -(x > y));
}

BRANCHY_FUNCTION void add_if(int *p, int a) {
	if (p && a > 0) {
		*p += a;
	}
}

BRANCHY_FUNCTION void add_goto(int *p, int a) {
	if (!p) {
		goto done;
	}
	if (a <= 0) {
		goto done;
	}
	*p += a;
done:;
}

NO_INLINE void add_safe(int *p, int a) {
	int dummy = 0;
	int *q = p ? p : &dummy;
	*q += a * (a > 0);
}

/* Часть C. Таблица ASCII и булевы флаги. */
static unsigned char lowercase_table[256];

NO_INLINE int ascii_cmp(int x, int y) {
	(void)y;
	return (unsigned)(unsigned char)x - 'a' <= ('z' - 'a');
}

NO_INLINE int ascii_table(int x, int y) {
	(void)y;
	return lowercase_table[(unsigned char)x];
}

BRANCHY_FUNCTION int inc_if(int x, int y) {
	if (y) {
		x++;
	}
	return x;
}

NO_INLINE int inc_math(int x, int y) {
	return x + (y != 0);
}

BRANCHY_FUNCTION int zero_if(int x, int y) {
	if (y) {
		x = 0;
	}
	return x;
}

NO_INLINE int zero_math(int x, int y) {
	return x * (y == 0);
}

/* Часть C. Обработка заказов и разбиение массива. */
BRANCHY_FUNCTION uint64_t orders_if(Order *orders, size_t count, int *buy, int *sell) {
	(void)buy;
	(void)sell;
	uint64_t total = 0;

	for (size_t index = 0; index < count; index++) {
		if (orders[index].buy) {
			total += orders[index].value * 3;
		} else {
			total += orders[index].value * 7;
		}
	}

	return total;
}

NO_INLINE uint64_t orders_split(Order *orders, size_t count, int *buy, int *sell) {
	size_t buy_count = 0, sell_count = 0;
	for (size_t index = 0; index < count; index++) {
		if (orders[index].buy) {
			buy[buy_count++] = orders[index].value;
		} else {
			sell[sell_count++] = orders[index].value;
		}
	}

	uint64_t total = 0;

	for (size_t index = 0; index < buy_count; index++) {
		total += buy[index] * 3;
	}
	for (size_t index = 0; index < sell_count; index++) {
		total += sell[index] * 7;
	}

	return total;
}

/* Часть D. Варианты бинарного поиска. */
BRANCHY_FUNCTION size_t lower_if(const int *array, size_t right, int key) {
	size_t left = 0;

	while (left < right) {
		size_t middle = left + (right - left) / 2;
		if (array[middle] < key) {
			left = middle + 1;
		} else {
			right = middle;
		}
	}

	return left;
}

NO_INLINE size_t lower_mask(const int *array, size_t remaining, int key) {
	size_t left = 0;

	while (remaining) {
		size_t half = remaining / 2, middle = left + half;
		int go_right = array[middle] < key;
		size_t mask = 0 - (size_t)go_right;

		left ^= (left ^ (middle + 1)) & mask;
		remaining = half ^ ((half ^ (remaining - half - 1)) & mask);
	}

	return left;
}

NO_INLINE size_t lower_prefetch(const int *array, size_t remaining, int key) {
	size_t left = 0;

	while (remaining) {
		size_t half = remaining / 2, middle = left + half;
		if (half) {
			__builtin_prefetch(array + left + half / 2, 0, 1);
		}
		size_t right_count = remaining - half - 1;
		if (right_count) {
			__builtin_prefetch(array + middle + 1 + right_count / 2, 0, 1);
		}

		int go_right = array[middle] < key;
		size_t mask = 0 - (size_t)go_right;

		left ^= (left ^ (middle + 1)) & mask;
		remaining = half ^ ((half ^ right_count) & mask);
	}

	return left;
}

/* Значения дерева занимают индексы 1..n, исходные ранги — n+1..2*n+1.
   Для отсутствующего ответа хранится ранг n. Построение дерева не входит в замер. */
static void eytzinger_fill(const int *sorted, int *tree, size_t n, size_t node, size_t *rank) {
	if (node > n) {
		return;
	}

	eytzinger_fill(sorted, tree, n, node * 2, rank);
	tree[node] = sorted[*rank];
	tree[n + 1 + node] = (int)(*rank);
	++*rank;
	eytzinger_fill(sorted, tree, n, node * 2 + 1, rank);
}

void eytzinger_build(const int *sorted, int *tree, size_t n) {
	size_t rank = 0;
	tree[n + 1] = (int)n;
	eytzinger_fill(sorted, tree, n, 1, &rank);
}

NO_INLINE size_t lower_eytzinger(const int *tree, size_t n, int x) {
	size_t node = 1, candidate = 0;

	while (node <= n) {
		/* Потомки на четыре уровня ниже расположены подряд в памяти. */
		if (node <= n / 16) {
			__builtin_prefetch(tree + node * 16, 0, 1);
		}
		int right = tree[node] < x;
		size_t mask = 0 - (size_t)!right;
		candidate ^= (candidate ^ node) & mask;
		node = 2 * node + (size_t)right;
	}
	return (size_t)tree[n + 1 + candidate];
}

/* Часть E. Косвенные вызовы и размещение функций. */
NO_INLINE int h0(int value) {
	return value * 1 + 0;
}

NO_INLINE int h1(int value) {
	return value * 2 + 1;
}

NO_INLINE int h2(int value) {
	return value * 3 + 2;
}

NO_INLINE int h3(int value) {
	return value * 4 + 3;
}

NO_INLINE int h4(int value) {
	return value * 5 + 4;
}

NO_INLINE int h5(int value) {
	return value * 6 + 5;
}

NO_INLINE int h6(int value) {
	return value * 7 + 6;
}

NO_INLINE int h7(int value) {
	return value * 8 + 7;
}

static int (*handlers[8])(int) = {h0, h1, h2, h3, h4, h5, h6, h7};

NO_INLINE __attribute__((cold)) int rare_error(int x) {
	return -x;
}

NO_INLINE int dispatch_switch(int x, int k) {
	switch (k) {
	case 0:
		return h0(x);
	case 1:
		return h1(x);
	case 2:
		return h2(x);
	case 3:
		return h3(x);
	case 4:
		return h4(x);
	case 5:
		return h5(x);
	case 6:
		return h6(x);
	case 7:
		return h7(x);
	default:
		return rare_error(x);
	}
}

NO_INLINE int dispatch_ptr(int x, int k) {
	return handlers[k](x);
}

NO_INLINE int dispatch_direct(int x, int k) {
	(void)k;
	return h0(x);
}

void initialize_ascii_table(void) {
	for (int symbol = 'a'; symbol <= 'z'; symbol++) {
		lowercase_table[symbol] = 1;
	}
}
