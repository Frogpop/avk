#include <stdio.h>

#if defined(TEST_ALIGNMENT)

__attribute__((noinline)) int read_aligned(const int *p) {
    const int *aligned = __builtin_assume_aligned(p, 32);
    return *aligned;
}

int main(void) {
    _Alignas(32) unsigned char buffer[64] = {0};
    const int *p = (const int *)(buffer + 1);
    printf("%d\n", read_aligned(p));
    return 0;
}

#elif defined(TEST_UNREACHABLE)

__attribute__((noinline)) int choose(int x) {
    switch (x) {
        case 0:
            return 10;
        case 1:
            return 20;
        default:
            __builtin_unreachable();
    }
}

int main(void) {
    printf("%d\n", choose(7));
    return 0;
}

#else
#error "Укажите один из флагов TEST_... для выбора опыта"
#endif
