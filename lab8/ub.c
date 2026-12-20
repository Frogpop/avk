#include <limits.h>
#include <stdio.h>
#include <stddef.h>

#if defined(TEST_OVERFLOW)

__attribute__((noinline)) int f(int x) {
    return x + 1 > x;
}

int main(void) {
    printf("%d\n", f(INT_MAX));
    return 0;
}

#elif defined(TEST_NEGATIVE_SHIFT)

__attribute__((noinline)) int g(int x) {
    return x << 8;
}

int main(void) {
    printf("%d\n", g(-1));
    return 0;
}

#elif defined(TEST_WIDE_SHIFT)

_Static_assert(sizeof(size_t) == 8, "Нужна 64-битная платформа");

__attribute__((noinline)) size_t h(size_t x) {
    return x << 64;
}

int main(void) {
    printf("%zu\n", h(1));
    return 0;
}

#elif defined(TEST_NULL)

__attribute__((noinline)) int read_value(int *p) {
    int value = *p;
    if (p == NULL) {
        return -1;
    }

    return value;
}

int main(void) {
    printf("%d\n", read_value(NULL));
    return 0;
}

#elif defined(TEST_BOUNDS)

int elements[10];

__attribute__((noinline)) int contains(int x) {
    for (int i = 0; i <= 10; ++i) {
        if (elements[i] == x) {
            return 1;
        }
    }

    return 0;
}

int main(void) {
    printf("%d\n", contains(42));
    return 0;
}

#elif defined(TEST_ALIAS)

__attribute__((noinline)) int foo(int *x, short *y) {
    *x = 5;
    *y = 10;
    return *x;
}

int main(void) {
    int value = 0;
    printf("%d\n", foo(&value, (short *)&value));
    return 0;
}

#elif defined(TEST_UNINITIALIZED)

__attribute__((noinline)) int read_local(void) {
    int x;
    return x;
}

int main(void) {
    printf("%d\n", read_local());
    return 0;
}

#else
#error "Укажите один из флагов TEST_... для выбора опыта"
#endif
