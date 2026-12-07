#include <stdio.h>

/* Ordena una lista de letras alfabéticamente con el método de inserción */

void insercion(char lista[], int n) { // tipo de retorno, nombre de la función, tipos y nombres de los parámetros
    int i, j; // i, j son contadores (posiciones), por eso siguen siendo int
    char clave; // clave es char porque guarda una letra, la que se va a acomodar, para no perderla al recorrer las demás
    for (i = 1; i < n; i++) { // inicio, condición, incremento, sabemos cuántas vueltas dará
        clave = lista[i]; // clave guarda la letra de la lista en la posición i
        j = i - 1; // j empieza en la posición anterior a la clave para comparar hacia la izquierda

        /* Recorremos a la derecha las letras mayores que la clave */
        while (j >= 0 && lista[j] > clave) { // dos condiciones que se deben cumplir, la segunda es que la letra en la posición j sea mayor que la clave (se compara por su valor ASCII)
            lista[j + 1] = lista[j]; // si es mayor, se recorre a la derecha, para que la lista quede en orden alfabético
            j--; // j se decrementa para seguir comparando con las letras a la izquierda
        }
        lista[j + 1] = clave; // insertamos la clave en su lugar
    }
} // termina el cuerpo de la función inserción

void imprimir(char lista[], int n) { // muestra la lista en pantalla, no regresa nada
    int i; // contador para recorrer la lista
    for (i = 0; i < n; i++) {
        printf("%c ", lista[i]); // imprime la letra en la posición i (%c es para caracteres), seguida de un espacio
    }
    printf("\n"); // salto de línea al terminar
}

int main() { // función principal y lo primero que se ejecuta al correr el programa
    int n, i; // n cantidad de letras, i contador

    printf("Cuantas letras vas a ingresar? "); // pregunta la cantidad de letras
    scanf("%d", &n); // lee la cantidad y la guarda en n (es un número, por eso %d)

    char lista[n]; // crea la lista con n espacios para letras
    for (i = 0; i < n; i++) { // recorre cada posición para llenar la lista
        printf("Letra %d: ", i + 1); // pide cada letra, contando desde 1 para el usuario
        scanf(" %c", &lista[i]); // guarda la letra en la posición i; el espacio antes de %c ignora los Enter
    }

    printf("\nLista original: ");
    imprimir(lista, n); // muestra la lista como la escribió el usuario

    insercion(lista, n); // ordena la lista alfabéticamente

    printf("Lista ordenada: ");
    imprimir(lista, n); // muestra la lista ya ordenada

    return 0; // termina el programa sin errores
}
