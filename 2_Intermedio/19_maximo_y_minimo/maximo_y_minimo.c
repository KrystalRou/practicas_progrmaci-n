/* Problema 2. Maximo y minimo de una matriz
 *
 * Llena una matriz de FILAS x COLS con numeros al azar del 1 al 100,
 * la muestra y encuentra el valor maximo y el minimo, indicando en que
 * posicion (fila, columna) estan. Si un valor se repite, muestra
 * todas sus posiciones.
 * Las posiciones se muestran contando desde 1 (fila 1, columna 1).
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define FILAS 4
#define COLS 5

int main() {
    int m[FILAS][COLS];
    int i, j;
    int maximo, minimo;

    srand(time(NULL));

    /* Llenar y mostrar la matriz */
    printf("Matriz de %d x %d:\n", FILAS, COLS);
    for (i = 0; i < FILAS; i++) {
        for (j = 0; j < COLS; j++) {
            m[i][j] = rand() % 100 + 1;
            printf("%5d", m[i][j]);
        }
        printf("\n");                  /* fin de la fila */
    }

    /* Buscar maximo y minimo.
       Se empieza suponiendo que el primer elemento es ambos,
       y se compara con todos los demas. */
    maximo = m[0][0];
    minimo = m[0][0];
    for (i = 0; i < FILAS; i++) {
        for (j = 0; j < COLS; j++) {
            if (m[i][j] > maximo) {
                maximo = m[i][j];
            }
            if (m[i][j] < minimo) {
                minimo = m[i][j];
            }
        }
    }

    /* Segundo recorrido: mostrar TODAS las posiciones donde aparecen */
    printf("\nMaximo: %d en posicion(es):", maximo);
    for (i = 0; i < FILAS; i++) {
        for (j = 0; j < COLS; j++) {
            if (m[i][j] == maximo) {
                printf(" (%d,%d)", i + 1, j + 1);
            }
        }
    }

    printf("\nMinimo: %d en posicion(es):", minimo);
    for (i = 0; i < FILAS; i++) {
        for (j = 0; j < COLS; j++) {
            if (m[i][j] == minimo) {
                printf(" (%d,%d)", i + 1, j + 1);
            }
        }
    }
    printf("\n");

    return 0;
}
