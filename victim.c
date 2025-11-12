#include <stdio.h>
#include <stdlib.h>

int main(void) {
    void *p = malloc(123);
    if (!p) return 1;
    free(p);
    // printf("done\n");
    return 0;
}
