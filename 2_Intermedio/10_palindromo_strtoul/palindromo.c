#include <stdio.h>
#include <stdlib.h>

int main(void) {
    char texto[50];
    char *fin;

    printf("Escribe un numero: ");
    fgets(texto, sizeof texto, stdin);

    unsigned long numero = strtoul(texto, &fin, 10);

    if (fin == texto) {
        printf("Eso no es un numero.\n");
        return 1;
    }

    // Invertir los digitos
    unsigned long original = numero;
    unsigned long invertido = 0;

    while (numero > 0) {
        invertido = invertido * 10 + numero % 10;
        numero = numero / 10;
    }

    if (original == invertido)
        printf("%lu es palindromo\n", original);
    else
        printf("%lu no es palindromo\n", original);

    return 0;
}
