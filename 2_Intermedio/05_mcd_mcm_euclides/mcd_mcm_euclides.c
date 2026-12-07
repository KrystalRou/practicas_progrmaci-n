#include <stdio.h>

int main() {
    int n1 = 0, n2 = 0;   /* valores originales: no se modifican */
    int a, b;        /* copias que el ciclo va cambiando */
    int r;           /* variable temporal: guarda el residuo */
    long long mcm;   /* long long porque el MCM puede ser muy grande */

    printf("N1: ");
    scanf("%d", &n1);
    printf("N2: ");
    scanf("%d", &n2);

    if (n1 < 1 || n1 > 1000000000 || n2 < 1 || n2 > 1000000000) {
        printf("Numeros no validos\n");
        return 1;
    }

    a = n1;
    b = n2;

    while (b != 0) {
        r = a % b;
        printf("%d %% %d = %d\n", a, b, r);   /* %% imprime el signo % */
        a = b;
        b = r;           /* b se hace mas pequeno: el ciclo termina */
    }

    printf("MCD(%d, %d): %d\n", n1, n2, a);

    /* Primero dividir, despues multiplicar */
    mcm = (long long)(n1 / a) * n2;
    printf("MCM(%d, %d): %lld\n", n1, n2, mcm);

    return 0;
}
