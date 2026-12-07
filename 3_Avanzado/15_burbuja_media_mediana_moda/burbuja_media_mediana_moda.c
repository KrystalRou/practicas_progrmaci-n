#include <stdio.h>
#include <stdlib.h>   /* rand() y srand(): numeros al azar */
#include <time.h>     

#define N 50          /* cantidad de numeros */

int main() {
    int numeros[N];   /* ARREGLO: 50 cajitas seguidas, de numeros[0] a numeros[49] */
    int i, j;
    int aux;          /* variable temporal para intercambiar al ordenar */
    int suma = 0;     /* acumulador para la media */
    double media;
    double mediana;
    int repeticiones;       /* cuantas veces aparece el numero que estamos revisando */
    int max_repeticiones = 0;

    /* ---------- Generar los numeros al azar ---------- */
    /* srand usa la hora actual como "semilla" y rand() daría siempre los mismos numeros. */
    srand(time(NULL));

    for (i = 0; i < N; i++) {
        numeros[i] = rand() % 100 + 1;   /* rand() % 100 da de 0 a 99; +1 -> de 1 a 100 */
    }

    printf("Numeros generados:\n");
    for (i = 0; i < N; i++) {
        printf("%4d", numeros[i]);
        if ((i + 1) % 10 == 0) {         /* salto de linea cada 10 numeros */
            printf("\n");
        }
    }

    /* ---------- MEDIA ---------- */
    for (i = 0; i < N; i++) {
        suma = suma + numeros[i];
    }
    media = (double)suma / N;            

    /* ---------- Ordenar para sacar mediana ---------- */
    /* Para la mediana los numeros deben estar de menor a mayor. */
    for (i = 0; i < N - 1; i++) {
        for (j = 0; j < N - 1 - i; j++) {
            if (numeros[j] > numeros[j + 1]) {
                aux = numeros[j];            /* aux guarda el valor para no perderlo */
                numeros[j] = numeros[j + 1];
                numeros[j + 1] = aux;
            }
        }
    }

    printf("\nNumeros ordenados:\n");
    for (i = 0; i < N; i++) {
        printf("%4d", numeros[i]);
        if ((i + 1) % 10 == 0) {
            printf("\n");
        }
    }

    /* ---------- MEDIANA ---------- */
    mediana = (numeros[N / 2 - 1] + numeros[N / 2]) / 2.0;

    /* ---------- MODA ---------- */
    i = 0;
    while (i < N) {
        repeticiones = 1;
        while (i + repeticiones < N && numeros[i + repeticiones] == numeros[i]) {
            repeticiones++;
        }
        if (repeticiones > max_repeticiones) {
            max_repeticiones = repeticiones;
        }
        i = i + repeticiones;            /* saltamos al siguiente numero distinto */
    }

    /* ---------- RESULTADOS ---------- */
    printf("\nMedia:   %.2f\n", media);
    printf("Mediana: %.2f\n", mediana);

    if (max_repeticiones == 1) {
        printf("Moda:    no hay (ningun numero se repite)\n");
    }
    else {
        printf("Moda:   ");
        i = 0;
        while (i < N) {
            repeticiones = 1;
            while (i + repeticiones < N && numeros[i + repeticiones] == numeros[i]) {
                repeticiones++;
            }
            if (repeticiones == max_repeticiones) {
                printf(" %d", numeros[i]);
            }
            i = i + repeticiones;
        }
        printf(" (se repite %d veces)\n", max_repeticiones);
    }

    return 0;
}
