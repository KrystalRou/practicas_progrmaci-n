/* Problema 1. Lanzamiento de dos dados
 *
 * Simula varias tiradas de dos dados. Guarda en una matriz el
 * numero de tirada y el valor de cada dado, y muestra todo en
 * forma de tabla (con la suma de cada tirada).
 *
 * La matriz tiradas[MAX][3] tiene una fila por tirada y 3 columnas:
 *   columna 0 -> numero de tirada
 *   columna 1 -> valor del dado 1
 *   columna 2 -> valor del dado 2
 */
#include <stdio.h>
#include <stdlib.h>   /* rand, srand */
#include <time.h>     /* time */

#define MAX 100       /* maximo de tiradas */

int main() {
    int tiradas[MAX][3];
    int n = 0;         /* cuantas tiradas quiere el usuario */
    int i;

    printf("Cuantas tiradas? (1 a %d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("Numero de tiradas no valido\n");
        return 1;
    }

    srand(time(NULL));             /* una sola vez, antes del ciclo */

    /* Guardar cada tirada en su fila */
    for (i = 0; i < n; i++) {
        tiradas[i][0] = i + 1;             /* numero de tirada: 1, 2, 3... */
        tiradas[i][1] = rand() % 6 + 1;    /* dado 1: de 1 a 6 */
        tiradas[i][2] = rand() % 6 + 1;    /* dado 2: de 1 a 6 */
    }

    /* Mostrar la tabla. %-8s y %8d alinean las columnas */
    printf("\n%-8s %8s %8s %8s\n", "Tirada", "Dado 1", "Dado 2", "Suma");
    printf("------------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-8d %8d %8d %8d\n",
               tiradas[i][0], tiradas[i][1], tiradas[i][2],
               tiradas[i][1] + tiradas[i][2]);
    }

    return 0;
}
