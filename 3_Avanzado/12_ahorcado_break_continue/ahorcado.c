/* Juego del ahorcado */
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FALLOS 7
#define NUM_PALABRAS 6

/* Palabras codificadas directamente en el programa */
const char *PALABRAS[NUM_PALABRAS] = {
    "pirulin", "puchita", "tinkiwinky", "loquita", "mariangula", "pedorrita"
};

/* Dibuja el muneco segun el numero de fallos:
   1 cabeza, 2 brazo izq, 3 torso, 4 brazo der,
   5 cuerpo, 6 pierna izq, 7 pierna der */
void dibujar_muneco(int fallos) {
    printf("%s\n", fallos >= 1 ? " O" : "");
    printf("%c%c%c\n",
           fallos >= 2 ? '/' : ' ',
           fallos >= 3 ? '|' : ' ',
           fallos >= 4 ? '\\' : ' ');
    printf("%s\n", fallos >= 5 ? " |" : "");
    printf("%c %c\n",
           fallos >= 6 ? '/' : ' ',
           fallos >= 7 ? '\\' : ' ');
}

/* Lee una linea del teclado, quita el salto de linea y la pasa a minusculas */
void leer_linea(char *texto, int tam) {
    int i;
    if (fgets(texto, tam, stdin) == NULL) {
        texto[0] = '\0';
        return;
    }
    texto[strcspn(texto, "\n")] = '\0';
    for (i = 0; texto[i] != '\0'; i++) {
        texto[i] = tolower((unsigned char)texto[i]);
    }
}

void jugar() {
    const char *palabra = PALABRAS[rand() % NUM_PALABRAS];
    int largo = strlen(palabra);
    char oculta[50];      // lo que ve el usuario
    char intento[50];
    char usadas[30] = ""; // letras que ya escribio
    int fallos = 0;
    int i, acierto;

    /* Al inicio todas las letras se muestran como x */
    for (i = 0; i < largo; i++) {
        oculta[i] = 'x';
    }
    oculta[largo] = '\0';

    while (1) {
        printf("\nAdivine la palabra: %s\n", oculta);
        printf("Escriba una letra (o la palabra completa): ");
        leer_linea(intento, sizeof(intento));

        if (strlen(intento) == 0) {
            printf("No escribio nada, intente de nuevo.\n");
            continue;
        }

        if (strlen(intento) > 1) {
            /* Intento con la palabra completa */
            if (strcmp(intento, palabra) == 0) {
                strcpy(oculta, palabra);
            } else {
                fallos++;
                printf("Incorrecto. Fallos: %d de %d\n", fallos, MAX_FALLOS);
                dibujar_muneco(fallos);
            }
        } else {
            /* Intento con una letra */
            char letra = intento[0];

            if (strchr(usadas, letra) != NULL) {
                printf("Ya habia escrito esa letra.\n");
                continue;
            }
            strncat(usadas, &letra, 1);

            acierto = 0;
            for (i = 0; i < largo; i++) {
                if (palabra[i] == letra) {
                    oculta[i] = letra;
                    acierto = 1;
                }
            }

            if (acierto) {
                printf("Bien! La letra esta en la palabra.\n");
            } else {
                fallos++;
                printf("Incorrecto. Fallos: %d de %d\n", fallos, MAX_FALLOS);
                dibujar_muneco(fallos);
            }
        }

        /* Gano: ya no quedan x */
        if (strchr(oculta, 'x') == NULL || strcmp(oculta, palabra) == 0) {
            printf("\nLa palabra era: %s\n", palabra);
            printf("Felicidades! Usted pudo adivinar mi palabra.\n");
            return;
        }

        /* Perdio */
        if (fallos >= MAX_FALLOS) {
            printf("\nHa sido ahocardo! La palabra era: %s\n", palabra);
            return;
        }
    }
}

int main() {
    char respuesta[20];

    srand(time(NULL));

    while (1) {
        jugar();

        /* Solo acepta si o no */
        while (1) {
            printf("Desea jugar otra vez? si/no: ");
            leer_linea(respuesta, sizeof(respuesta));
            if (strcmp(respuesta, "si") == 0 || strcmp(respuesta, "no") == 0) {
                break;
            }
            printf("Respuesta no valida. Escriba si o no.\n");
        }

        if (strcmp(respuesta, "no") == 0) {
            printf("Gracias por jugar!\n");
            break;
        }
    }

    return 0;
}
