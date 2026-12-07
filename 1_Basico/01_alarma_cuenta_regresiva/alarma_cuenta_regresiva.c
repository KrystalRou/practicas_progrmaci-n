#include <stdio.h>

int main() {
    int n;    /* numero desde el que empieza la cuenta */

    printf("Ingrese un numero del 1 al 100 (-1 para desactivar):\n");
    if (scanf("%d", &n) != 1) {    /* si escriben una letra */
        printf("Entrada no valida\n");
        return 1;
    }

    /* Se repite MIENTRAS el usuario no escriba -1 */
    while (n != -1) {

        if (n < 1 || n > 100) {
            printf("Numero no valido\n");
        }
        else {
            /* Cuenta regresiva: baja de 1 en 1 hasta llegar a 1 */
            while (n >= 1) {
                printf("%d\n", n);
                n--;              /* sin esto, el ciclo nunca terminaria */
            }
            printf("RING RING!\n");
        }

        /* Se vuelve a preguntar: esto cambia n y puede romper el ciclo */
        printf("Ingrese un numero del 1 al 100 (-1 para desactivar):\n");
        if (scanf("%d", &n) != 1) {    /* si escriben una letra */
            printf("Entrada no valida\n");
            return 1;
        }
    }

    printf("Alarma desactivada\n");

    return 0;
}
