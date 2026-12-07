/* Problema 3. Operaciones con dos matrices de N x M y un numero K
 *
 * a) Multiplica todos los elementos de cada matriz por K.
 * b) Genera una tercera matriz con la suma A + B.
 * c) Genera una tercera matriz con la multiplicacion A x B, si es posible.
 *
 * Regla de la multiplicacion: A x B solo se puede si las COLUMNAS de A
 * son iguales a las FILAS de B. Como las dos son de N x M, eso pasa
 * solo cuando N == M (matrices cuadradas).
 *
 * Cada elemento del producto es fila de A "por" columna de B:
 *   P[i][j] = A[i][0]*B[0][j] + A[i][1]*B[1][j] + ... + A[i][M-1]*B[M-1][j]
 */
#include <stdio.h>

#define MAX 10        /* tamano maximo permitido para N y M */

int main() {
    int a[MAX][MAX], b[MAX][MAX];
    int ka[MAX][MAX], kb[MAX][MAX];   /* A por K y B por K */
    int s[MAX][MAX];                  /* suma */
    int p[MAX][MAX];                  /* producto */
    int n = 0, m = 0, k = 0;
    int i, j, t;

    printf("Filas N (1 a %d): ", MAX);
    if (scanf("%d", &n) != 1 || n < 1 || n > MAX) {
        printf("N no valido\n");
        return 1;
    }
    printf("Columnas M (1 a %d): ", MAX);
    if (scanf("%d", &m) != 1 || m < 1 || m > MAX) {
        printf("M no valido\n");
        return 1;
    }
    printf("Numero K: ");
    if (scanf("%d", &k) != 1) {
        printf("K no valido\n");
        return 1;
    }

    /* Leer matriz A */
    printf("\nMatriz A:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            printf("A[%d][%d]: ", i + 1, j + 1);
            if (scanf("%d", &a[i][j]) != 1) {
                printf("Entrada no valida\n");
                return 1;
            }
        }
    }

    /* Leer matriz B */
    printf("\nMatriz B:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            printf("B[%d][%d]: ", i + 1, j + 1);
            if (scanf("%d", &b[i][j]) != 1) {
                printf("Entrada no valida\n");
                return 1;
            }
        }
    }

    /* ---------- a) Multiplicar por K ---------- */
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            ka[i][j] = a[i][j] * k;
            kb[i][j] = b[i][j] * k;
        }
    }

    printf("\na) A x %d:\n", k);
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            printf("%6d", ka[i][j]);
        }
        printf("\n");
    }

    printf("\na) B x %d:\n", k);
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            printf("%6d", kb[i][j]);
        }
        printf("\n");
    }

    /* ---------- b) Suma: elemento con elemento ---------- */
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            s[i][j] = a[i][j] + b[i][j];
        }
    }

    printf("\nb) A + B:\n");
    for (i = 0; i < n; i++) {
        for (j = 0; j < m; j++) {
            printf("%6d", s[i][j]);
        }
        printf("\n");
    }

    /* ---------- c) Multiplicacion A x B ---------- */
    if (m != n) {
        printf("\nc) A x B no es posible: A tiene %d columnas y B tiene %d filas.\n", m, n);
        printf("   Para multiplicar deben ser iguales (matrices cuadradas, N = M).\n");
    }
    else {
        for (i = 0; i < n; i++) {
            for (j = 0; j < m; j++) {
                p[i][j] = 0;                       /* acumulador */
                for (t = 0; t < m; t++) {          /* recorre fila de A y columna de B */
                    p[i][j] = p[i][j] + a[i][t] * b[t][j];
                }
            }
        }

        printf("\nc) A x B:\n");
        for (i = 0; i < n; i++) {
            for (j = 0; j < m; j++) {
                printf("%6d", p[i][j]);
            }
            printf("\n");
        }
    }

    return 0;
}
