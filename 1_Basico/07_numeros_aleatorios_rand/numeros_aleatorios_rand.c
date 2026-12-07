#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int i;
    srand(time(NULL));
    printf("RAND_MAX = %d\n", RAND_MAX);
    for (i = 0; i < 5; i++) {
        printf("%d\n", rand());
    }
    return 0;
}
