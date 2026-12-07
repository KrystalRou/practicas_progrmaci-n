#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(){
    
    int num[2][2] = {0};   /* matriz de 2 filas y 2 columnas */
    int det = 0;

    for (int i = 0; i < 2; i++){
        for (int j = 0; j < 2; j++){
            printf("Ingrese el numero de la celda %d,%d : ", i + 1, j + 1);
            scanf("%d", &num[i][j]);
        }
    }

    for (int i = 0; i < 2; i++){
        for (int j = 0; j < 2; j++){
            printf("La celda %d,%d en la matriz transpuesta de A es: %d\n", i + 1, j + 1, num[j][i]);
        }
    }

    det = num[0][0] * num[1][1] - num[0][1] * num[1][0];

    printf("El determinante de la matriz es: %d\n", det);

    return 0;
}
