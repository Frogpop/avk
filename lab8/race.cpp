#include <thread>
#include <cstdio>

volatile bool ready = false;
volatile bool done = false;

int main() {
    std::thread reader([] {
        while (!ready) {
        }
        done = true;
    });

    std::thread writer([] {
        ready = true;
        while (!done) {
        }
    });

    reader.join();
    writer.join();
    std::puts("Потоки завершены");
    return 0;
}
