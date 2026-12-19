#ifndef LAB7_ALGORITHMS_H
#define LAB7_ALGORITHMS_H
#include <stddef.h>
#include <stdint.h>

#define NO_INLINE __attribute__((noinline, noclone))
#define BRANCHY_FUNCTION NO_INLINE __attribute__((optimize("no-if-conversion,no-if-conversion2")))

typedef struct {
	int value;
	int buy;
} Order;

typedef uint64_t (*SumFunction)(const int *, size_t, int);
typedef int (*SmallFunction)(int, int);
typedef size_t (*SearchFunction)(const int *, size_t, int);
typedef uint64_t (*OrderFunction)(Order *, size_t, int *, int *);

uint64_t sum_if(const int *a, size_t n, int p);
uint64_t sum_ternary(const int *a, size_t n, int p);
uint64_t sum_mul(const int *a, size_t n, int p);
uint64_t sum_all(const int *a, size_t n, int p);

int abs_if(int x, int y);
int abs_ternary(int x, int y);
int abs_mask(int x, int y);

int relu_if(int x, int y);
int relu_ternary(int x, int y);
int relu_mask(int x, int y);

int max_if(int x, int y);
int max_ternary(int x, int y);
int max_mask(int x, int y);

void add_if(int *p, int a);
void add_goto(int *p, int a);
void add_safe(int *p, int a);

int ascii_cmp(int x, int y);
int ascii_table(int x, int y);

int inc_if(int x, int y);
int inc_math(int x, int y);

int zero_if(int x, int y);
int zero_math(int x, int y);

size_t lower_if(const int *a, size_t n, int x);
size_t lower_mask(const int *a, size_t n, int x);
size_t lower_prefetch(const int *a, size_t n, int x);

void eytzinger_build(const int *sorted, int *tree, size_t n);
size_t lower_eytzinger(const int *tree, size_t n, int x);

uint64_t orders_if(Order *a, size_t n, int *b, int *c);
uint64_t orders_split(Order *a, size_t n, int *b, int *c);

int h0(int value);
int h1(int value);
int h2(int value);
int h3(int value);
int h4(int value);
int h5(int value);
int h6(int value);
int h7(int value);

int dispatch_switch(int x, int k);
int dispatch_ptr(int x, int k);
int dispatch_direct(int x, int k);

void initialize_ascii_table(void);
#endif
