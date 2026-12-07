#include <stdio.h>

int main() {
    int numeros[5] = {8, 3, 5, 1, 4};
    int i, j, actual;

    printf("Arreglo original:\n");
    for (i = 0; i < 5; i++) {
        printf("%d ", numeros[i]);
    }

    // Algoritmo de inserción
    for (i = 1; i < 5; i++) {   // comenzamos desde el segundo elemento
        actual = numeros[i];    // elemento a insertar
        j = i - 1;

        // mover los elementos mayores que 'actual' una posición adelante
        while (j >= 0 && numeros[j] > actual) {
            numeros[j + 1] = numeros[j];
            j--;
        }

        // insertar el elemento en la posición correcta
        numeros[j + 1] = actual;
    }

    printf("\n\nArreglo ordenado:\n");
    for (i = 0; i < 5; i++) {
        printf("%d ", numeros[i]);
    }
    printf("\n");


    return 0;
    
}


