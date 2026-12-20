#include <cstdio>

__attribute__((noinline)) int half_plain(int x) {
    return x / 2;
}

__attribute__((noinline)) int half(int x) {
    [[assume(x >= 0)]];
    return x / 2;
}

int main() {
    std::printf("plain=%d assume=%d\n", half_plain(-1), half(-1));
    return 0;
}
