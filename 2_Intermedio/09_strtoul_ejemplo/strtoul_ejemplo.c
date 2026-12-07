#include <stdio.h>
#include <stdlib.h>

int main() {
    const char *texto = "   4294967295 esto es texto extra";
    char *puntero_final;
    unsigned long numero;

    // Convertir el texto en base 10
    numero = strtoul(texto, &puntero_final, 10);

    printf("Número extraído: %lu\n", numero);
    printf("Texto sobrante o no convertible: '%s'\n", puntero_final);

    // Ejemplo de uso de validación con endptr
    if (texto == puntero_final) {
        printf("Error: No se encontró ningún número en la cadena.\n");
    }

    return 0;
}
