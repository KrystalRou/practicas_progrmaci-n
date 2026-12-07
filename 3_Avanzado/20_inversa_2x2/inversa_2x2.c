/* Problema 4. Matriz inversa de 2 x 2
 *
 * Para A = | a  b |     det(A) = a*d - b*c
 *          | c  d |
 *
 * Si det = 0, la matriz NO tiene inversa.
 * Si det != 0:
 *
 *   A^-1 = 1/det * |  d  -b |
 *                  | -c   a |
 *
 * (se intercambian a y d, y se les cambia el signo a b y c)
 *
 * Al final se comprueba que A x A^-1 = matriz identidad | 1 0 |
 *                                                      | 0 1 |
 */
#include <stdio.h>

int main() {
    double A[2][2];
    double inv[2][2];
    double comp[2][2];      /* comprobacion: A x inversa */
    double det;
    int i, j, t;

    /* Leer la matriz */
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            printf("A[%d][%d]: ", i + 1, j + 1);
            if (scanf("%lf", &A[i][j]) != 1) {      /* %lf porque es double */
                printf("Entrada no valida\n");
                return 1;
            }
        }
    }

    det = A[0][0] * A[1][1] - A[0][1] * A[1][0];
    printf("\nDeterminante: %.4f\n", det);

    if (det == 0) {
        printf("La matriz no tiene inversa (determinante = 0)\n");
        return 0;
    }

    /* Formula de la inversa de 2x2 */
    inv[0][0] =  A[1][1] / det;
    inv[0][1] = -A[0][1] / det;
    inv[1][0] = -A[1][0] / det;
    inv[1][1] =  A[0][0] / det;

    printf("\nMatriz inversa:\n");
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            printf("%10.4f", inv[i][j]);
        }
        printf("\n");
    }

    /* Comprobacion: A x A^-1 debe dar la identidad */
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            comp[i][j] = 0;
            for (t = 0; t < 2; t++) {
                comp[i][j] = comp[i][j] + A[i][t] * inv[t][j];
            }
        }
    }

    printf("\nComprobacion A x A^-1:\n");
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            /* Los decimales pueden dejar restos como -0.00000001;
               si el valor es casi 0, se muestra como 0 */
            if (comp[i][j] > -0.00005 && comp[i][j] < 0.00005) {
                comp[i][j] = 0;
            }
            printf("%10.4f", comp[i][j]);
        }
        printf("\n");
    }

    return 0;
}
