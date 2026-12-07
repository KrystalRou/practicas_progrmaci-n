#include <stdio.h>
#include <stdlib.h>
#include <string.h>

    int comparar(const void *a, const void *b) {
        /* a y b apuntan a cada cadena (cada fila de compras) */
        const char *valA = (const char *)a;
        const char *valB = (const char *)b;

        return strcmp(valA, valB);
    }

int main(){

    char compras[15][100];

    for (int i = 0; i < 15; i++){
        printf("Ingrese el producto %d: ", i + 1);
        scanf("%s", compras[i]);
    }

    int cantidad = sizeof(compras) / sizeof(compras[0]);
    qsort(compras, cantidad, sizeof(compras[0]), comparar);

    printf("\nLista de compras ordenada:\n");
    for (int i = 0; i < cantidad; i++){
        printf("%s\n", compras[i]);
    }
    printf("\n");


    return 0;
}
