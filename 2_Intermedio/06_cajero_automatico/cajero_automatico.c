#include <stdio.h>

int main() {
    double saldo = 1000;      /* saldo inicial */
    double cantidad;          /* monto a depositar o retirar */
    int opcion = -1;          /* -1 para que el while entre la primera vez */
    int operaciones = 0;      /* operaciones que cambiaron el saldo */
    int retiros = 0;          /* retiros exitosos (maximo 3) */

    while (opcion != 0) {

        printf("\n--- CAJERO ---\n");
        printf("1. Consultar\n");
        printf("2. Depositar\n");
        printf("3. Retirar\n");
        printf("0. Salir\n");
        printf("Opcion: ");
        if (scanf("%d", &opcion) != 1) {    /* si escriben una letra */
            printf("Entrada no valida\n");
            return 1;
        }

        if (opcion == 1) {
            printf("Saldo: $%.2f\n", saldo);
        }
        else if (opcion == 2) {
            printf("Deposito: ");
            if (scanf("%lf", &cantidad) != 1) {    /* si escriben una letra */
                printf("Entrada no valida\n");
                return 1;
            }
            if (cantidad <= 0 || cantidad > 1000000) {
                printf("Cantidad no valida\n");
            }
            else {
                saldo = saldo + cantidad;
                operaciones++;
                printf("Saldo: $%.2f\n", saldo);
            }
        }
        else if (opcion == 3) {
            if (retiros >= 3) {
                printf("Limite de 3 retiros alcanzado\n");
            }
            else {
                printf("Retiro: ");
                if (scanf("%lf", &cantidad) != 1) {    /* si escriben una letra */
                    printf("Entrada no valida\n");
                    return 1;
                }
                if (cantidad <= 0 || cantidad > 1000000) {
                    printf("Cantidad no valida\n");
                }
                else if (cantidad > saldo) {
                    printf("Fondos insuficientes\n");
                }
                else {
                    saldo = saldo - cantidad;
                    operaciones++;
                    retiros++;
                    printf("Saldo: $%.2f\n", saldo);
                }
            }
        }
        else if (opcion != 0) {
            printf("Opcion invalida\n");
        }
    }

    printf("Saldo final: $%.2f; operaciones: %d\n", saldo, operaciones);

    return 0;
}
