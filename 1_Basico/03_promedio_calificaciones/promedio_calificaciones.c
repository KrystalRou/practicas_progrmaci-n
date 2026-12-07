#include <stdio.h>

int main() {
    double calif;           /* double porque puede tener decimales: 8.5 */
    double suma = 0;        /* acumulador */
    int cantidad = 0;       /* contador de calificaciones validas */
    int aprobados = 0;      /* contador de calificaciones >= 6 */

    printf("Calificacion (0 a 10, -1 para terminar): ");
    if (scanf("%lf", &calif) != 1) {    /* si escriben una letra */
        printf("Entrada no valida\n");
        return 1;
    }

    while (calif != -1) {

        if (calif < 0 || calif > 10) {
            printf("Calificacion no valida\n");
        }
        else {
            suma = suma + calif;
            cantidad++;
            if (calif >= 6) {
                aprobados++;
            }
        }

        /* Se lee la siguiente; si es -1 el ciclo termina */
        printf("Calificacion (0 a 10, -1 para terminar): ");
        if (scanf("%lf", &calif) != 1) {    /* si escriben una letra */
            printf("Entrada no valida\n");
            return 1;
        }
    }

    /* Si cantidad es 0 no se puede dividir: no hay promedio */
    if (cantidad == 0) {
        printf("Sin calificaciones\n");
    }
    else {
        printf("Cantidad: %d; promedio: %.2f; aprobados: %d\n",
               cantidad, suma / cantidad, aprobados);
    }

    return 0;
}
