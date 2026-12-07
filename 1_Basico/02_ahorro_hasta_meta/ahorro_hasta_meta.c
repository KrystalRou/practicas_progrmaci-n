#include <stdio.h>

int main() {
    int meta = 0;
    int dia = 0;         /* contador de dias */
    int deposito = 0;    /* lo que se guarda en el dia actual */
    int saldo = 0;       /* acumulador: todo lo ahorrado */

    printf("Meta: ");
    scanf("%d", &meta);

    if (meta < 1 || meta > 1000000) {
        printf("Meta no valida\n");
        return 1;
    }

    /* Se repite MIENTRAS todavia no se alcance la meta */
    while (saldo < meta) {
        dia++;                       /* pasa un dia */
        deposito = deposito + 5;     /* hoy se guardan $5 mas que ayer */
        saldo = saldo + deposito;    /* este cambio es el que rompe el ciclo */

        printf("Dia %d: deposito $%d; saldo $%d\n", dia, deposito, saldo);
    }

    printf("Dias: %d; meta alcanzada!!!\n", dia);

    return 0;
}
