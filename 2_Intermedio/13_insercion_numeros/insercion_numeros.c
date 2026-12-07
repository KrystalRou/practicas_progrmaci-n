#include <stdio.h>

/* Ordena un lista de enteros de menor a mayor con el método de inserción */

void insercion(int lista[], int n) { // tipo de retorno, nombre de la función, tipo de parámetro y nombre del parámetro
    int i, j, clave; // i, j son contadores y clave guarda el numero a acomodar para no perderlo al recorrer los demás
    for (i = 1; i < n; i++) { // inicio, condición, incremento, sabemos cuantás vueltas dará
        clave = lista[i];      // clave guarda el elemento de la lista en la posicion i
        j = i - 1; // j empieza en la posicion anterior a la clave para comparar hacia la izquierda
       
        /* Recorremos a la derecha los elementos mayores que la clave */
        while (j >= 0 && lista[j] > clave) { // dos condiciones que se deben cumplir, la segunda es que el número en la posición j sea mayor que la clave.
            lista[j + 1] = lista[j]; // Si es mayor, se recorre a la derecha, para que la lista quede de menor a mayor
            j--; //j + 1 (derecha) recibe una copia del número que está en j para moverlo a la derecha, y luego j se decrementa para seguir comparando con los números a la izquierda
        }
        lista[j + 1] = clave;  // insertamos la clave en su lugar
    }
}//termina el cuerpo de la función inserción

void imprimir(int lista[], int n) { // muestra la lista en pantalla, no regresa nada
    int i; // contador para recorrer la lista
    for (i = 0; i < n; i++) {
        printf("%d ", lista[i]); // imprime el numero en la posicion i, seguido de un espacio
    }
    printf("\n"); // salto de linea al terminar
}

int main() { // funcion principal y lo primero que se ejecuta al correr el programa
    int n, i; // n cantidad de numeros, i contador

    printf("Cuantos numeros vas a ingresar? "); // pregunta la cantidad de numeros
    scanf("%d", &n); // lee la cantidad y la guarda en n

    int lista[n]; // crea la lista con n espacios
    for (i = 0; i < n; i++) { // recorre cada posicion para llenar la lista
        printf("Numero %d: ", i + 1); // pide cada numero, contando desde 1 para el usuario
        scanf("%d", &lista[i]); // guarda el numero en la posicion i
    }

    printf("\nLista original: ");
    imprimir(lista, n); // muestra la lista como la escribio el usuario


    insercion(lista, n); // ordena la lista de menor a mayor

    printf("Lista ordenada: "); 
    imprimir(lista, n); // muestra la lista ya ordenada

    return 0; // termina el programa sin errores
}
