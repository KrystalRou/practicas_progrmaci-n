#include <stdio.h>

#define CAJA_A 2                 // tamaño del vector A 
#define CAJA_B 2                 // tamaño del vector B 
#define CAJA_C (CAJA_A + CAJA_B)   

int main() {
    int a[CAJA_A];
    int b[CAJA_B];
    int c[CAJA_C];
    int i;

    /* Leer el vector A */
    printf("Vector A (%d elementos)\n", CAJA_A);
    for (i = 0; i < CAJA_A; i++) {
        printf("A[%d]: ", i);
        if (scanf("%d", &a[i]) != 1) {
            printf("Entrada no valida\n");
            return 1;
        }
    }

    /* Leer el vector B */
    printf("Vector B (%d elementos)\n", CAJA_B);
    for (i = 0; i < CAJA_B; i++) {
        printf("B[%d]: ", i);
        if (scanf("%d", &b[i]) != 1) {
            printf("Entrada no valida\n");
            return 1;
        }
    }

    // Copiar A al inicio de C
    for (i = 0; i < CAJA_A; i++) {
        c[i] = a[i];
    }

    // Copiar B despues de A
    for (i = 0; i < CAJA_B; i++) {
        c[CAJA_A + i] = b[i];
    }

    /* Mostrar los tres vectores */
    printf("\nVector A: ");
    for (i = 0; i < CAJA_A; i++) {
        printf("%d ", a[i]);
    }

    printf("\nVector B: ");
    for (i = 0; i < CAJA_B; i++) {
        printf("%d ", b[i]);
    }

    printf("\nVector C: ");
    for (i = 0; i < CAJA_C; i++) {
        printf("%d ", c[i]);
    }
    printf("\n");

    return 0;
}
