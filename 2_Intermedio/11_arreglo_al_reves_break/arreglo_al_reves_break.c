#include <stdio.h>

#define MAX 20                  // números que caben en el arreglo

int main() {
    int numeros[MAX];           // arreglo con posiciones 0 a 19
    int cantidad = 0;           // contador, donde se van guardado
    int n;
    int i;

    printf("Ingrese numeros enteros positivos (-1 para terminar, maximo %d)\n", MAX);

    /* Se repite el while hasta que se acaben los lugares en el arreglo lugar */
    while (cantidad < MAX) {
        printf("Numero %d: ", cantidad + 1);
        if (scanf("%d", &n) != 1) {          // si es una letra 
            printf("Entrada no valida\n");
            return 1;
        }

        if (n == -1) {          // centinela: se termina la captura
            break;
        }

        if (n <= 0) {           // 0 o negativos (distintos de -1) 
            printf("Solo se aceptan enteros positivos\n");
        }
        else {
            numeros[cantidad] = n;   //se guarda en la siguiente cajita libre
            cantidad++;
        }
    }

    if (cantidad == 0) {
        printf("No se introdujo ningun numero\n");
        return 0;
    }

    /* Orden inverso: empezamos en la ultima posicion usada (cantidad - 1)
       y bajamos hasta la posicion 0 */
    printf("\nNumeros en orden inverso:\n");
    for (i = cantidad - 1; i >= 0; i--) {
        printf("%d ", numeros[i]);
    }
    printf("\n");

    return 0;
}
