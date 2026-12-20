#include <stdlib.h>
#include <stdio.h>

#if defined(TEST_HEAP)

int main(void) {
    char *p = malloc(16);
    if (p == NULL) {
        return 1;
    }

    p[24] = 1;
    free(p);
    return 0;
}

#elif defined(TEST_STACK)

int main(int argc, char **argv) {
    (void)argv;
    int local[100] = {0};
    return *(volatile int *)&local[argc + 100];
}

#elif defined(TEST_GLOBAL)

int a[100] = {0};

int main(int argc, char **argv) {
    (void)argv;
    return *(volatile int *)&a[argc + 100];
}

#elif defined(TEST_USE_AFTER_FREE)

int main(void) {
    int *p = malloc(sizeof(*p));
    if (p == NULL) {
        return 1;
    }

    *p = 7;
    free(p);
    printf("%d\n", p[0]);
    return 0;
}

#elif defined(TEST_UAR)

__attribute__((noinline)) int *local_address(void) {
    int local = 17;
    return &local;
}

int main(void) {
    int *p = local_address();
    printf("%d\n", *p);
    return 0;
}

#elif defined(TEST_UNINIT)

int main(int argc, char **argv) {
    (void)argv;
    int a[2];
    if (a[argc != 1]) {
        puts("Ненулевое значение");
    }

    return 0;
}

#elif defined(TEST_LEAK)

__attribute__((noinline)) void allocate(void) {
    char *p = malloc(10);
    if (p == NULL) {
        exit(EXIT_FAILURE);
    }

    p[0] = 42;
    printf("%d\n", p[0]);
    // Указатель теряется после возврата, освобождения намеренно нет.
    __asm__ volatile("" : : "r"(p) : "memory");
}

int main(void) {
    allocate();
    return 0;
}

#else
#error "Укажите один из флагов TEST_... для выбора опыта"
#endif
