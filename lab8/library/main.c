#include <stdlib.h>

void corrupt(char *p);

int main(void) {
    char *p = malloc(16);
    if (p == NULL) {
        return 1;
    }

    corrupt(p);
    free(p);
    return 0;
}
