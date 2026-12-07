#include <stdio.h>

int main() {
    int n = -1;      /* -1: si escriben una letra, sale "no valido" */
    int digito;
    int cantidad = 0;     /* contador de digitos */
    int suma = 0;         /* acumulador de digitos */
    int pares = 0;        /* contador de digitos pares */

    printf("Entrada: ");
    scanf("%d", &n);

    if (n < 0 || n > 2000000000) {
        printf("Numero no valido\n");
        return 1;
    }

    if (n == 0) {
        /* caso especial: el while no entraria */
        cantidad = 1;
        suma = 0;
        pares = 1;
    }

    while (n > 0) {
        digito = n % 10;          /* ultimo digito */
        cantidad++;
        suma = suma + digito;
        if (digito % 2 == 0) {    /* es par si su residuo entre 2 es 0 */
            pares++;
        }
        n = n / 10;               /* quita el ultimo digito; rompe el ciclo */
    }

    printf("Digitos: %d; suma: %d; digitos pares: %d\n", cantidad, suma, pares);

    return 0;
}
