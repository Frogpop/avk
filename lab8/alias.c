#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stddef.h>

void add_plain(int *dst, const int *left, const int *right, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        dst[i] = left[i] + right[i];
    }
}

void add_restrict(int *restrict dst, const int *restrict left,
                  const int *restrict right, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        dst[i] = left[i] + right[i];
    }
}

void scale_plain(int *dst, const int *src, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        dst[i] = src[i] * 2;
    }
}

void scale_restrict(int *restrict dst, const int *restrict src, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        dst[i] = src[i] * 2;
    }
}

static void print_array(const char *name, const int *a, size_t n) {
    printf("%s:", name);
    for (size_t i = 0; i < n; ++i) {
        printf(" %d", a[i]);
    }
    putchar('\n');
}

int main(void) {
    int left[8] = {1, 2, 3, 4, 5, 6, 7, 8};
    int right[8] = {8, 7, 6, 5, 4, 3, 2, 1};
    int plain[8], restricted[8];
    add_plain(plain, left, right, 8);
    add_restrict(restricted, left, right, 8);
    print_array("sum plain", plain, 8);
    print_array("sum restrict", restricted, 8);

    int a[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    int b[9] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    scale_plain(a + 1, a, 8);
    scale_restrict(b + 1, b, 8);
    print_array("overlap plain", a, 9);
    print_array("overlap restrict (UB)", b, 9);
    return 0;
}
