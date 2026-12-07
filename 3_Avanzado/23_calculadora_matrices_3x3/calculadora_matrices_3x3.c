/*
Tarea 12. Calculadora de matrices
Operaciones:
1. Suma
2. Resta
3. Multiplicacion con un escalar
4. Multiplicacion de matrices
5. Determinante 2x2
6. Matriz transpuesta
7. Matriz inversa
Trabaja con matrices de dimension 3x3. Las matrices se pueden
ingresar por el usuario o elegir de entre 5 matrices precargadas.
*/
#include <stdio.h>
#include <math.h>

#define N 3              // Dimension de las matrices (3x3)
#define NUM_PRECARGADAS 5

/* ---------------- Matrices precargadas ---------------- */
double precargadas[NUM_PRECARGADAS][N][N] = {
    { {1, 2, 3},
      {1, 1, 4},
      {5, 6, 0} },          

    { {2, 1, 1},
      {2, 3, 2},
      {1, 1, 1} },          

    { {1, 0, 0},
      {0, 1, 0},
      {0, 0, 1} },         

    { {4, 7, 2},
      {3, 6, 1},
      {2, 5, 3} },          

    { {1, 2, 3},
      {4, 5, 6},
      {7, 8, 9} }          
};

/* ---------------- funciones que usaremos más adelante ---------------- */
void mostrarMenu(void);
void leerMatriz(double m[N][N]);
void copiarMatriz(double origen[N][N], double destino[N][N]);
void obtenerMatriz(double m[N][N], char nombre);
void imprimirMatriz(double m[N][N]);
void mostrarPrecargadas(void);

void suma(double a[N][N], double b[N][N], double r[N][N]);
void resta(double a[N][N], double b[N][N], double r[N][N]);
void multEscalar(double a[N][N], double k, double r[N][N]);
void multMatrices(double a[N][N], double b[N][N], double r[N][N]);
double determinante2x2(double m[2][2]);
double determinante3x3(double m[N][N]);
void transpuesta(double a[N][N], double r[N][N]);
int inversa(double a[N][N], double r[N][N]);

/* ---------------- Programa principal ---------------- */
int main(void)
{
    int opcion;
    double A[N][N], B[N][N], R[N][N];
    double escalar;

    do {
        mostrarMenu();
        if (scanf("%d", &opcion) != 1) {
            while (getchar() != '\n');
            opcion = -1;
        }

        switch (opcion) {
        case 1: /* Suma */
            obtenerMatriz(A, 'A');
            obtenerMatriz(B, 'B');
            suma(A, B, R);
            printf("\nResultado A + B:\n");
            imprimirMatriz(R);
            break;

        case 2: /* Resta */
            obtenerMatriz(A, 'A');
            obtenerMatriz(B, 'B');
            resta(A, B, R);
            printf("\nResultado A - B:\n");
            imprimirMatriz(R);
            break;

        case 3: /* Multiplicacion por escalar */
            obtenerMatriz(A, 'A');
            printf("Ingresa el escalar k: ");
            scanf("%lf", &escalar);
            multEscalar(A, escalar, R);
            printf("\nResultado k * A:\n");
            imprimirMatriz(R);
            break;

        case 4: /* Multiplicacion de matrices */
            obtenerMatriz(A, 'A');
            obtenerMatriz(B, 'B');
            multMatrices(A, B, R);
            printf("\nResultado A x B:\n");
            imprimirMatriz(R);
            break;

        case 5: { /* Determinante 2x2 */
            double m2[2][2];
            int fuente;
            printf("\n1. Ingresar una matriz 2x2\n");
            printf("2. Usar la submatriz 2x2 (esquina superior izquierda) de una matriz 3x3\n");
            printf("Opcion: ");
            scanf("%d", &fuente);

            if (fuente == 1) {
                int i, j;
                printf("Ingresa los elementos de la matriz 2x2:\n");
                for (i = 0; i < 2; i++)
                    for (j = 0; j < 2; j++) {
                        printf("  [%d][%d] = ", i + 1, j + 1);
                        scanf("%lf", &m2[i][j]);
                    }
            } else {
                obtenerMatriz(A, 'A');
                m2[0][0] = A[0][0]; m2[0][1] = A[0][1];
                m2[1][0] = A[1][0]; m2[1][1] = A[1][1];
            }

            printf("\nMatriz 2x2:\n");
            printf("| %8.2f %8.2f |\n", m2[0][0], m2[0][1]);
            printf("| %8.2f %8.2f |\n", m2[1][0], m2[1][1]);
            printf("Determinante = (%.2f)(%.2f) - (%.2f)(%.2f) = %.2f\n",
                   m2[0][0], m2[1][1], m2[0][1], m2[1][0], determinante2x2(m2));
            break;
        }

        case 6: /* Transpuesta */
            obtenerMatriz(A, 'A');
            transpuesta(A, R);
            printf("\nTranspuesta de A:\n");
            imprimirMatriz(R);
            break;

        case 7: /* Inversa */
            obtenerMatriz(A, 'A');
            printf("\nDeterminante de A = %.4f\n", determinante3x3(A));
            if (inversa(A, R)) {
                printf("Inversa de A:\n");
                imprimirMatriz(R);
            } else {
                printf("La matriz NO tiene inversa porque su determinante es 0.\n");
            }
            break;

        case 8:
            mostrarPrecargadas();
            break;

        case 0:
            printf("\nSaliendo del programa...\n");
            break;

        default:
            printf("\nOpcion no valida, intenta de nuevo.\n");
        }

    } while (opcion != 0);

    return 0;
}

/* ---------------- Funciones de interfaz ---------------- */

void mostrarMenu(void)
{
    printf("\n========== CALCULADORA DE MATRICES (3x3) ==========\n");
    printf("1. Suma\n");
    printf("2. Resta\n");
    printf("3. Multiplicacion con un escalar\n");
    printf("4. Multiplicacion de matrices\n");
    printf("5. Determinante 2x2\n");
    printf("6. Matriz transpuesta\n");
    printf("7. Matriz inversa\n");
    printf("8. Ver matrices precargadas\n");
    printf("0. Salir\n");
    printf("Selecciona una opcion: ");
}

/* Pide al usuario los 9 elementos de una matriz 3x3 */
void leerMatriz(double m[N][N])
{
    int i, j;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++) {
            printf("  [%d][%d] = ", i + 1, j + 1);
            scanf("%lf", &m[i][j]);
        }
}

void copiarMatriz(double origen[N][N], double destino[N][N])
{
    int i, j;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            destino[i][j] = origen[i][j];
}

/* Pregunta si la matriz se ingresa a mano o se toma de las precargadas */
void obtenerMatriz(double m[N][N], char nombre)
{
    int fuente, num;

    printf("\n--- Matriz %c ---\n", nombre);
    printf("1. Ingresar elementos\n");
    printf("2. Usar una matriz precargada\n");
    printf("Opcion: ");
    scanf("%d", &fuente);

    if (fuente == 2) {
        mostrarPrecargadas();
        do {
            printf("Elige la matriz precargada (1-%d): ", NUM_PRECARGADAS);
            scanf("%d", &num);
        } while (num < 1 || num > NUM_PRECARGADAS);
        copiarMatriz(precargadas[num - 1], m);
    } else {
        printf("Ingresa los elementos de la matriz %c (3x3):\n", nombre);
        leerMatriz(m);
    }

    printf("Matriz %c:\n", nombre);
    imprimirMatriz(m);
}

void imprimirMatriz(double m[N][N])
{
    int i, j;
    for (i = 0; i < N; i++) {
        printf("| ");
        for (j = 0; j < N; j++) {
            /* Evita que se imprima "-0.00" */
            double v = (fabs(m[i][j]) < 1e-9) ? 0.0 : m[i][j];
            printf("%8.2f ", v);
        }
        printf("|\n");
    }
}

void mostrarPrecargadas(void)
{
    int k;
    printf("\nMatrices precargadas:\n");
    for (k = 0; k < NUM_PRECARGADAS; k++) {
        printf("Matriz %d:\n", k + 1);
        imprimirMatriz(precargadas[k]);
    }
}

/* ---------------- Operaciones ---------------- */

/* R = A + B  (se suman elemento por elemento) */
void suma(double a[N][N], double b[N][N], double r[N][N])
{
    int i, j;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            r[i][j] = a[i][j] + b[i][j];
}

/* R = A - B  (se restan elemento por elemento) */
void resta(double a[N][N], double b[N][N], double r[N][N])
{
    int i, j;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            r[i][j] = a[i][j] - b[i][j];
}

/* R = k * A  (cada elemento se multiplica por k) */
void multEscalar(double a[N][N], double k, double r[N][N])
{
    int i, j;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            r[i][j] = k * a[i][j];
}

/* R = A x B  (fila de A por columna de B) */
void multMatrices(double a[N][N], double b[N][N], double r[N][N])
{
    int i, j, k;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++) {
            r[i][j] = 0;
            for (k = 0; k < N; k++)
                r[i][j] += a[i][k] * b[k][j];
        }
}

/* det = ad - bc */
double determinante2x2(double m[2][2])
{
    return m[0][0] * m[1][1] - m[0][1] * m[1][0];
}

/* Determinante 3x3 por cofactores (desarrollo por la primera fila) */
double determinante3x3(double m[N][N])
{
    return m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1])
         - m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0])
         + m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
}

/* R = A^T  (las filas se vuelven columnas) */
void transpuesta(double a[N][N], double r[N][N])
{
    int i, j;
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            r[j][i] = a[i][j];
}

/*
Inversa por el metodo de la adjunta:
A^-1 = (1/det(A)) * adj(A)
*/
int inversa(double a[N][N], double r[N][N])
{
    double det = determinante3x3(a);
    double cof[N][N];
    int i, j;

    if (fabs(det) < 1e-9)
        return 0;

    /* Matriz de cofactores */
    cof[0][0] =  (a[1][1] * a[2][2] - a[1][2] * a[2][1]);
    cof[0][1] = -(a[1][0] * a[2][2] - a[1][2] * a[2][0]);
    cof[0][2] =  (a[1][0] * a[2][1] - a[1][1] * a[2][0]);

    cof[1][0] = -(a[0][1] * a[2][2] - a[0][2] * a[2][1]);
    cof[1][1] =  (a[0][0] * a[2][2] - a[0][2] * a[2][0]);
    cof[1][2] = -(a[0][0] * a[2][1] - a[0][1] * a[2][0]);

    cof[2][0] =  (a[0][1] * a[1][2] - a[0][2] * a[1][1]);
    cof[2][1] = -(a[0][0] * a[1][2] - a[0][2] * a[1][0]);
    cof[2][2] =  (a[0][0] * a[1][1] - a[0][1] * a[1][0]);

    /* Adjunta = transpuesta de cofactores; luego se divide entre det */
    for (i = 0; i < N; i++)
        for (j = 0; j < N; j++)
            r[i][j] = cof[j][i] / det;

    return 1;
}