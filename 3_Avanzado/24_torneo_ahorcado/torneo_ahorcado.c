/* ==============================================================
   TORNEO DE AHORCADO - EDICION ARCADE
   Programa en C para un torneo de 2 a 4 jugadores.
   ============================================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>   // solo en Windows para activar los colores
#endif

// ---------------- PARTE 1: constantes y colores ----------------
#define MAX_PALABRAS      50
#define MIN_JUGADORES     2
#define MAX_JUGADORES     4
#define MAX_FALLOS        7     // 7 partes del cuerpo
#define MAX_RONDAS        5
#define PUNTOS_ACIERTO    10
#define LARGO_MATRICULA   9     // la matrícula BUAP tiene 9 dígitos
#define NUM_PISTAS        3     // categoría, descripcion y pista específica
#define ARCHIVO_PALABRAS  "palabras.txt"
#define ARCHIVO_HISTORIAL "historial.txt"

// Codigos ANSI cambian el color del texto en la terminal
#define RESET    "\033[0m"
#define ROJO     "\033[1;31m"
#define VERDE    "\033[1;32m"
#define AMARILLO "\033[1;33m"
#define AZUL     "\033[1;34m"
#define MAGENTA  "\033[1;35m"
#define CIAN     "\033[1;36m"
#define BLANCO   "\033[1;37m"
#define PARPADEO "\033[5m"

// ---------------- PARTE 2: estructuras ----------------
typedef struct {
    char palabra[30];
    char pistas[NUM_PISTAS][120];    // 0: categoría (Es una comida...)
                                     // 1: para que sirve o como es
                                     // 2: pista específica
} Palabra;

typedef struct {
    char codigo[15];     // matrícula de 9 digitos
    char nombre[40];
    int puntos;
    int adivinadas;      // palabras adivinadas correctamente
    int fallos_totales;  // fallos sumados de todo el torneo
} Jugador;

// Banco de palabras 
Palabra banco[MAX_PALABRAS];
int total_palabras = 0;
int usadas[MAX_PALABRAS];   // 1 si la palabra ya salió en el torneo

// ---------------- PARTE 3: funciones de apoyo ----------------

// En Windows hay que activar los colores de la consola
void activar_colores() {
#ifdef _WIN32
    HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD modo = 0;
    GetConsoleMode(consola, &modo);
    SetConsoleMode(consola, modo | 0x0004);
#endif
}

// Borra la pantalla y pone el cursor arriba a la izquierda
void limpiar_pantalla() {
    printf("\033[2J\033[H");
}

// Lee una linea del teclado y le quita el salto de linea
void leer_linea(char *texto, int tam) {
    int c;
    if (fgets(texto, tam, stdin) == NULL) {
        /* Ya no hay entrada (Ctrl+D o Ctrl+Z): se termina el programa
           para no quedarse en un ciclo infinito */
        printf("\n%sFin de la entrada. Hasta luego!%s\n", CIAN, RESET);
        exit(0);
    }
    if (strchr(texto, '\n') != NULL) {
        texto[strcspn(texto, "\n")] = '\0';
    } else {
        // Si escribió de más, se descarta el resto de la linea
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
}

// Espera a que el usuario presione ENTER
void pausa(const char *mensaje) {
    char basura[10];
    printf("\n%s%s%s", PARPADEO AMARILLO, mensaje, RESET);
    leer_linea(basura, sizeof(basura));
}

// Pide un número entero y repite hasta que este entre min y max
int leer_entero(const char *mensaje, int min, int max) {
    char texto[20];
    char *fin;
    long valor;

    while (1) {
        printf("%s%s%s", CIAN, mensaje, RESET);
        leer_linea(texto, sizeof(texto));
        valor = strtol(texto, &fin, 10);
        if (fin != texto && *fin == '\0' && valor >= min && valor <= max) {
            return (int)valor;
        }
        printf("%s>> Dato no válido. Escriba un número entre %d y %d.%s\n",
               ROJO, min, max, RESET);
    }
}

// Convierte una cadena a minusculas
void a_minusculas(char *texto) {
    int i;
    for (i = 0; texto[i] != '\0'; i++) {
        texto[i] = tolower((unsigned char)texto[i]);
    }
}

// ---------------- PARTE 4: archivo de palabras ----------------

// Lee palabras.txt y llena el banco. Regresa cuantas palabras leyo
int cargar_palabras() {
    FILE *archivo = fopen(ARCHIVO_PALABRAS, "r");
    char linea[400];
    char *partes[NUM_PISTAS + 1];  // palabra + 3 pistas
    int k, completa;

    if (archivo == NULL) {
        return 0;
    }

    total_palabras = 0;
    while (fgets(linea, sizeof(linea), archivo) != NULL &&
           total_palabras < MAX_PALABRAS) {
        linea[strcspn(linea, "\r\n")] = '\0';

        // strtok separa la linea en sus 4 partes usando el ';'
        partes[0] = strtok(linea, ";");
        completa = (partes[0] != NULL);
        for (k = 1; k <= NUM_PISTAS && completa; k++) {
            partes[k] = strtok(NULL, ";");
            if (partes[k] == NULL) {
                completa = 0;
            }
        }
        if (!completa) {
            continue;              // linea incompleta: se ignora
        }

        strncpy(banco[total_palabras].palabra, partes[0], 29);
        banco[total_palabras].palabra[29] = '\0';
        a_minusculas(banco[total_palabras].palabra);

        for (k = 0; k < NUM_PISTAS; k++) {
            strncpy(banco[total_palabras].pistas[k], partes[k + 1], 119);
            banco[total_palabras].pistas[k][119] = '\0';
        }

        total_palabras++;
    }

    fclose(archivo);
    return total_palabras;
}

// Elige al azar una palabra que no haya salido en el torneo
int elegir_palabra() {
    int i, libres = 0, indice;

    for (i = 0; i < total_palabras; i++) {
        if (usadas[i] == 0) {
            libres++;
        }
    }
    if (libres == 0) {             // si ya salieron todas, se reinicia
        for (i = 0; i < total_palabras; i++) {
            usadas[i] = 0;
        }
    }

    do {
        indice = rand() % total_palabras;
    } while (usadas[indice] == 1);

    usadas[indice] = 1;
    return indice;
}

// ---------------- PARTE 5: graficos arcade y reglas ----------------

// Titulos grandes hechos con caracteres (arte ASCII)
const char *titulo[] = {
    "    _    _   _  ___  ____   ____    _    ____   ___",
    "   / \\  | | | |/ _ \\|  _ \\ / ___|  / \\  |  _ \\ / _ \\",
    "  / _ \\ | |_| | | | | |_) | |     / _ \\ | | | | | | |",
    " / ___ \\|  _  | |_| |  _ <| |___ / ___ \\| |_| | |_| |",
    "/_/   \\_\\_| |_|\\___/|_| \\_\\\\____/_/   \\_\\____/ \\___/",
};
#define LINEAS_TITULO 5
const char *game_over[] = {
    "  ____    _    __  __ _____    _____     _______ ____",
    " / ___|  / \\  |  \\/  | ____|  / _ \\ \\   / / ____|  _ \\",
    "| |  _  / _ \\ | |\\/| |  _|   | | | \\ \\ / /|  _| | |_) |",
    "| |_| |/ ___ \\| |  | | |___  | |_| |\\ V / | |___|  _ <",
    " \\____/_/   \\_\\_|  |_|_____|  \\___/  \\_/  |_____|_| \\_\\",
};
#define LINEAS_GAME_OVER 5
const char *winner[] = {
    "__        _____ _   _ _   _ _____ ____  _",
    "\\ \\      / /_ _| \\ | | \\ | | ____|  _ \\| |",
    " \\ \\ /\\ / / | ||  \\| |  \\| |  _| | |_) | |",
    "  \\ V  V /  | || |\\  | |\\  | |___|  _ <|_|",
    "   \\_/\\_/  |___|_| \\_|_| \\_|_____|_| \\_(_)",
};
#define LINEAS_WINNER 5

// Imprime un titulo grande; si arcoiris es 1, cada renglon cambia de color
void mostrar_banner(const char *lineas[], int n, const char *color, int arcoiris) {
    const char *colores[] = {ROJO, AMARILLO, VERDE, CIAN, AZUL, MAGENTA};
    int i;
    printf("\n");
    for (i = 0; i < n; i++) {
        printf("  %s%s%s\n", arcoiris ? colores[i % 6] : color, lineas[i], RESET);
    }
    printf("\n");
}

// Linea decorativa de colores alternados
void linea_arcade() {
    int i;
    for (i = 0; i < 29; i++) {
        printf("%s=%s=", i % 2 ? MAGENTA : CIAN, RESET);
    }
    printf("\n");
}

// Dibuja la horca (amarilla) y el muneco (rojo) segun los fallos
void dibujar_muneco(int fallos) {
    printf("%s     +---+%s\n", AMARILLO, RESET);
    printf("%s     |   %s%c%s\n", AMARILLO, ROJO, fallos >= 1 ? 'O' : ' ', RESET);
    printf("%s     |  %s%c%c%c%s\n", AMARILLO, ROJO,
           fallos >= 2 ? '/' : ' ',
           fallos >= 3 ? '|' : ' ',
           fallos >= 4 ? '\\' : ' ', RESET);
    printf("%s     |   %s%c%s\n", AMARILLO, ROJO, fallos >= 5 ? '|' : ' ', RESET);
    printf("%s     |  %s%c %c%s\n", AMARILLO, ROJO,
           fallos >= 6 ? '/' : ' ',
           fallos >= 7 ? '\\' : ' ', RESET);
    printf("%s   =====%s\n", AMARILLO, RESET);
}

// Muestra las vidas como corazones: <3 rojo = vida, x gris = perdida
void mostrar_vidas(int fallos) {
    int i;
    printf("%sVIDAS:%s ", BLANCO, RESET);
    for (i = 0; i < MAX_FALLOS; i++) {
        if (i < MAX_FALLOS - fallos) {
            printf("%s<3%s ", ROJO, RESET);
        } else {
            printf("\033[90mx%s  ", RESET);
        }
    }
    printf("\n");
}

void mostrar_reglas() {
    limpiar_pantalla();
    linea_arcade();
    printf("%s                    REGLAS DEL JUEGO%s\n", AMARILLO, RESET);
    linea_arcade();
    printf("%s1.%s Participan de %d a %d jugadores. Cada uno se registra\n",
           CIAN, RESET, MIN_JUGADORES, MAX_JUGADORES);
    printf("   con su matricula (9 digitos, no se puede repetir) y nombre.\n");
    printf("%s2.%s El torneo tiene de 1 a %d rondas. En cada ronda cada\n",
           CIAN, RESET, MAX_RONDAS);
    printf("   jugador recibe una palabra al azar del banco de palabras.\n");
    printf("   Ninguna palabra se repite dentro del mismo torneo.\n");
    printf("%s3.%s En su turno, el jugador puede escribir:\n", CIAN, RESET);
    printf("     - una letra,\n");
    printf("     - la palabra completa, o\n");
    printf("     - el signo ? para ver una pista (cada una cuesta 1 vida).\n");
    printf("   Hay %d pistas por palabra, de la mas general a la mas\n", NUM_PISTAS);
    printf("   especifica: 1) la categoria (es una comida, un animal...),\n");
    printf("   2) para que sirve o como es, y 3) una pista casi regalada.\n");
    printf("%s4.%s Cada letra o palabra equivocada quita una vida y\n", CIAN, RESET);
    printf("   agrega una parte del cuerpo. Con %d fallos: GAME OVER.\n", MAX_FALLOS);
    printf("%s5.%s Puntos: adivinar la palabra da %d puntos, mas 1 punto\n",
           CIAN, RESET, PUNTOS_ACIERTO);
    printf("   por cada vida que le haya sobrado. Si es colgado: 0.\n");
    printf("%s6.%s Gana quien tenga mas puntos al final. Si hay empate,\n",
           CIAN, RESET);
    printf("   los empatados juegan rondas de desempate.\n");
    printf("%s7.%s El ganador se guarda en los HIGH SCORES, que se\n", CIAN, RESET);
    printf("   conservan aunque se cierre el programa.\n");
    linea_arcade();
    pausa("Presiona ENTER para volver al menu...");
}

// ---------------- PARTE 6: registro de jugadores ----------------

// Regresa 1 si el texto tiene exactamente 9 digitos, 0 si no
int es_matricula_valida(const char *texto) {
    int i;
    if (strlen(texto) != LARGO_MATRICULA) {
        return 0;
    }
    for (i = 0; texto[i] != '\0'; i++) {
        if (!isdigit((unsigned char)texto[i])) {
            return 0;
        }
    }
    return 1;
}

void registrar_jugadores(Jugador jugadores[], int n) {
    const char *colores[] = {ROJO, AZUL, VERDE, AMARILLO};
    int i, k, repetido;

    for (i = 0; i < n; i++) {
        printf("\n%s>>> PLAYER %d <<<%s\n", colores[i], i + 1, RESET);

        // Matricula: 9 digitos y sin repetirse
        do {
            printf("Matrícula (%d digitos): ", LARGO_MATRICULA);
            leer_linea(jugadores[i].codigo, sizeof(jugadores[i].codigo));
            repetido = 0;
            for (k = 0; k < i; k++) {
                if (strcmp(jugadores[i].codigo, jugadores[k].codigo) == 0) {
                    repetido = 1;
                }
            }
            if (!es_matricula_valida(jugadores[i].codigo)) {
                printf("%s>> La matricula debe tener exactamente %d numeros.%s\n",
                       ROJO, LARGO_MATRICULA, RESET);
                repetido = 1;
            } else if (repetido) {
                printf("%s>> Esa matricula ya la tiene otro jugador.%s\n",
                       ROJO, RESET);
            }
        } while (repetido);

        // Nombre: no vacio y sin ';'
        do {
            printf("Nombre: ");
            leer_linea(jugadores[i].nombre, sizeof(jugadores[i].nombre));
        } while (strlen(jugadores[i].nombre) == 0 ||
                 strchr(jugadores[i].nombre, ';') != NULL);

        jugadores[i].puntos = 0;
        jugadores[i].adivinadas = 0;
        jugadores[i].fallos_totales = 0;
    }
}

// ---------------- PARTE 7: un turno de ahorcado ----------------

// Juega una palabra completa con un jugador. Regresa los puntos ganados
int jugar_turno(Jugador *jug, int ronda) {
    int indice = elegir_palabra();
    const char *palabra = banco[indice].palabra;
    int largo = strlen(palabra);
    char oculta[30];
    char letras_usadas[30] = "";
    char intento[40];
    char mensaje[100] = "";        // aviso que se muestra en la pantalla
    int fallos = 0, pistas_vistas = 0;
    int i, acierto, puntos, n;
    char letra;

    for (i = 0; i < largo; i++) {
        oculta[i] = '_';
    }
    oculta[largo] = '\0';

    // Pantalla de READY antes de empezar
    limpiar_pantalla();
    linea_arcade();
    if (ronda > 0) {
        printf("%s   STAGE %d%s   -   PLAYER: %s%s (%s)%s\n", AMARILLO, ronda,
               RESET, CIAN, jug->nombre, jug->codigo, RESET);
    } else {
        printf("%s   SUDDEN DEATH (DESEMPATE)%s   -   PLAYER: %s%s (%s)%s\n",
               ROJO, RESET, CIAN, jug->nombre, jug->codigo, RESET);
    }
    linea_arcade();
    pausa("READY? Presiona ENTER para empezar...");

    while (1) {
        // Cada vuelta se redibuja toda la pantalla del juego
        limpiar_pantalla();
        linea_arcade();
        printf("%s %s%s  |  PUNTOS: %s%d%s\n", CIAN, jug->nombre, RESET,
               AMARILLO, jug->puntos, RESET);
        linea_arcade();
        printf("\n");
        dibujar_muneco(fallos);
        printf("\n");
        mostrar_vidas(fallos);
        printf("%sAdivine la palabra:%s  ", BLANCO, RESET);
        for (i = 0; i < largo; i++) {
            printf("%s%c %s", oculta[i] == '_' ? BLANCO : VERDE, oculta[i], RESET);
        }
        printf("  (%d letras)\n", largo);
        printf("%sLetras usadas:%s %s\n", BLANCO, RESET, letras_usadas);
        // Muestra las pistas que ya desbloqueo
        for (i = 0; i < pistas_vistas; i++) {
            printf("%sPISTA %d:%s %s\n", MAGENTA, i + 1, RESET,
                   banco[indice].pistas[i]);
        }
        printf("%sPistas disponibles: %d%s\n", MAGENTA,
               NUM_PISTAS - pistas_vistas, RESET);
        if (strlen(mensaje) > 0) {
            printf("\n%s\n", mensaje);
            mensaje[0] = '\0';
        }

        // Instrucciones para el jugador
        printf("\n%s>%s Escribe una %sLETRA%s o la %sPALABRA COMPLETA%s\n",
               CIAN, RESET, VERDE, RESET, VERDE, RESET);
        if (pistas_vistas < NUM_PISTAS && fallos < MAX_FALLOS - 1) {
            printf("%s>%s Para ver una %sPISTA%s escribe %s?%s y presiona ENTER\n",
                   CIAN, RESET, MAGENTA, RESET, AMARILLO, RESET);
        } else {
            printf("%s>%s Ya no puedes pedir pistas\n", CIAN, RESET);
        }
        printf("%sTu respuesta: %s", BLANCO, RESET);
        leer_linea(intento, sizeof(intento));
        a_minusculas(intento);

        if (strlen(intento) == 0) {
            continue;
        }

        /* Se acepta ? y tambien el signo de apertura de pregunta,
           que segun la terminal llega con distinto codigo */
        if (strcmp(intento, "?") == 0 || strcmp(intento, "\xc2\xbf") == 0 ||
            strcmp(intento, "\xbf") == 0 || strcmp(intento, "\xa8") == 0) {
            // Pedir la siguiente pista
            if (pistas_vistas == NUM_PISTAS) {
                sprintf(mensaje, "%sYa vio todas las pistas.%s", AMARILLO, RESET);
            } else if (fallos >= MAX_FALLOS - 1) {
                sprintf(mensaje, "%sNo puede pedir pistas con una sola vida.%s",
                        ROJO, RESET);
            } else {
                pistas_vistas++;
                fallos++;
                sprintf(mensaje, "%sPista %d desbloqueada (le costo 1 vida).%s",
                        MAGENTA, pistas_vistas, RESET);
            }
            continue;
        }

        if (strlen(intento) > 1) {
            // Intento con la palabra completa
            if (strcmp(intento, palabra) == 0) {
                strcpy(oculta, palabra);
            } else {
                fallos++;
                sprintf(mensaje, "%sOOOOOOUCH! Esa no es la palabra.%s", ROJO, RESET);
            }
        } else {
            // Intento con una letra
            letra = intento[0];
            if (!isalpha((unsigned char)letra)) {
                sprintf(mensaje, "%sEscriba solo letras.%s", ROJO, RESET);
                continue;
            }
            if (strchr(letras_usadas, letra) != NULL) {
                sprintf(mensaje, "%sYa habia usado la letra %c.%s", AMARILLO, letra, RESET);
                continue;
            }
            n = strlen(letras_usadas);
            letras_usadas[n] = letra;
            letras_usadas[n + 1] = '\0';

            acierto = 0;
            for (i = 0; i < largo; i++) {
                if (palabra[i] == letra) {
                    oculta[i] = letra;
                    acierto = 1;
                }
            }
            if (acierto) {
                sprintf(mensaje, "%sNICEEEE! La letra %c esta en la palabra.%s",
                        VERDE, letra, RESET);
            } else {
                fallos++;
                sprintf(mensaje, "%sOOOOOOUCH! La letra %c no esta.%s", ROJO, letra, RESET);
            }
        }

        // Gano ya no quedan guiones
        if (strchr(oculta, '_') == NULL) {
            puntos = PUNTOS_ACIERTO + (MAX_FALLOS - fallos);
            limpiar_pantalla();
            printf("\n%s   *** STAGE CLEAR! ***%s\n\n", VERDE, RESET);
            printf("Felicidades %s! Usted pudo adivinar mi palabra: %s%s%s\n",
                   jug->nombre, VERDE, palabra, RESET);
            printf("%s+%d PUNTOS%s\n", AMARILLO, puntos, RESET);
            jug->puntos += puntos;
            jug->adivinadas++;
            jug->fallos_totales += fallos;
            pausa("Presiona ENTER para continuar...");
            return puntos;
        }

        // Perdio llego a 7 fallos
        if (fallos >= MAX_FALLOS) {
            limpiar_pantalla();
            mostrar_banner(game_over, LINEAS_GAME_OVER, ROJO, 0);
            dibujar_muneco(fallos);
            printf("\n%s ha sido colgado! La palabra era: %s%s%s\n",
                   jug->nombre, AMARILLO, palabra, RESET);
            jug->fallos_totales += fallos;
            pausa("Presiona ENTER para continuar...");
            return 0;
        }
    }
}

// ---------------- PARTE 8: tabla de posiciones ----------------

void mostrar_tabla(Jugador jugadores[], int n) {
    const char *colores[] = {AMARILLO, BLANCO, CIAN, MAGENTA};
    Jugador copia[MAX_JUGADORES], aux;
    int i, j;

    // Ordena una copia de mayor a menor puntaje (metodo burbuja)
    for (i = 0; i < n; i++) {
        copia[i] = jugadores[i];
    }
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - 1 - i; j++) {
            if (copia[j].puntos < copia[j + 1].puntos) {
                aux = copia[j];
                copia[j] = copia[j + 1];
                copia[j + 1] = aux;
            }
        }
    }

    printf("\n%s%-4s %-10s %-20s %7s %10s %7s%s\n", VERDE,
           "POS", "MATRICULA", "NOMBRE", "PUNTOS", "ADIVINADAS", "FALLOS", RESET);
    for (i = 0; i < n; i++) {
        printf("%s%-4d %-10s %-20s %7d %10d %7d%s\n", colores[i], i + 1,
               copia[i].codigo, copia[i].nombre, copia[i].puntos,
               copia[i].adivinadas, copia[i].fallos_totales, RESET);
    }
}

// ---------------- PARTE 9: historial (HIGH SCORES) ----------------

// Agrega el ganador al final de historial.txt
void guardar_ganador(Jugador *g, int num_jugadores, int rondas) {
    FILE *archivo = fopen(ARCHIVO_HISTORIAL, "a");
    char fecha[30];
    time_t ahora = time(NULL);

    if (archivo == NULL) {
        printf("%sNo se pudo guardar el historial.%s\n", ROJO, RESET);
        return;
    }
    strftime(fecha, sizeof(fecha), "%d/%m/%Y %H:%M", localtime(&ahora));
    fprintf(archivo, "%s;%s;%s;%d;%d;%d\n", fecha, g->codigo, g->nombre,
            g->puntos, num_jugadores, rondas);
    fclose(archivo);
}

// Lee historial.txt y lo muestra en forma de tabla
void mostrar_historial() {
    FILE *archivo = fopen(ARCHIVO_HISTORIAL, "r");
    char linea[200];
    char *fecha, *codigo, *nombre, *puntos, *jugadores, *rondas;
    char matriculas[100][15];
    char nombres[100][40];
    int victorias[100];
    int distintos = 0, torneos = 0, i, encontrado, mejor = 0;

    limpiar_pantalla();
    linea_arcade();
    printf("%s                 * * *  HIGH SCORES  * * *%s\n", AMARILLO, RESET);
    linea_arcade();

    if (archivo == NULL) {
        printf("\nAun no hay ganadores registrados. Se el primero!\n");
        pausa("Presiona ENTER para volver al menu...");
        return;
    }

    printf("%s%-3s %-17s %-10s %-18s %6s %4s %6s%s\n", VERDE,
           "#", "FECHA", "MATRICULA", "NOMBRE", "PUNTOS", "JUG.", "RONDAS", RESET);

    while (fgets(linea, sizeof(linea), archivo) != NULL) {
        linea[strcspn(linea, "\r\n")] = '\0';
        fecha     = strtok(linea, ";");
        codigo    = strtok(NULL, ";");
        nombre    = strtok(NULL, ";");
        puntos    = strtok(NULL, ";");
        jugadores = strtok(NULL, ";");
        rondas    = strtok(NULL, ";");
        if (rondas == NULL) {
            continue;              // linea incompleta
        }
        torneos++;
        printf("%s%-3d %-17s %-10s %-18s %6s %4s %6s%s\n",
               torneos % 2 ? CIAN : MAGENTA, torneos, fecha, codigo, nombre,
               puntos, jugadores, rondas, RESET);

        // Cuenta cuantas veces ha ganado cada matricula
        encontrado = 0;
        for (i = 0; i < distintos; i++) {
            if (strcmp(matriculas[i], codigo) == 0) {
                victorias[i]++;
                encontrado = 1;
            }
        }
        if (!encontrado && distintos < 100) {
            strncpy(matriculas[distintos], codigo, 14);
            matriculas[distintos][14] = '\0';
            strncpy(nombres[distintos], nombre, 39);
            nombres[distintos][39] = '\0';
            victorias[distintos] = 1;
            distintos++;
        }
    }
    fclose(archivo);

    if (torneos == 0) {
        printf("Aun no hay ganadores registrados. Se el primero!\n");
    } else {
        for (i = 1; i < distintos; i++) {
            if (victorias[i] > victorias[mejor]) {
                mejor = i;
            }
        }
        linea_arcade();
        printf("Torneos jugados: %s%d%s\n", AMARILLO, torneos, RESET);
        printf("Jugador con mas victorias: %s%s - %s (%d)%s\n", AMARILLO,
               nombres[mejor], matriculas[mejor], victorias[mejor], RESET);
    }
    pausa("Presiona ENTER para volver al menu...");
}

// ---------------- PARTE 10: el torneo ----------------

void jugar_torneo() {
    Jugador jugadores[MAX_JUGADORES];
    int en_desempate[MAX_JUGADORES];
    int n, rondas, r, i, maximo, empatados, ganador = 0;

    limpiar_pantalla();
    linea_arcade();
    printf("%s                    INSERT COIN: NUEVO TORNEO%s\n", AMARILLO, RESET);
    linea_arcade();
    n = leer_entero("\nNumero de jugadores (2 a 4): ", MIN_JUGADORES, MAX_JUGADORES);
    registrar_jugadores(jugadores, n);
    rondas = leer_entero("\nNumero de rondas (1 a 5): ", 1, MAX_RONDAS);

    for (i = 0; i < total_palabras; i++) {
        usadas[i] = 0;             // ninguna palabra usada todavia
    }

    // Rondas normales: cada jugador juega una palabra por ronda
    for (r = 1; r <= rondas; r++) {
        for (i = 0; i < n; i++) {
            jugar_turno(&jugadores[i], r);
        }
        limpiar_pantalla();
        linea_arcade();
        printf("%s           POSICIONES AL TERMINAR LA RONDA %d%s\n",
               AMARILLO, r, RESET);
        linea_arcade();
        mostrar_tabla(jugadores, n);
        pausa("Presiona ENTER para continuar...");
    }

    // Todos empiezan como posibles ganadores
    for (i = 0; i < n; i++) {
        en_desempate[i] = 1;
    }

    /* Busca el puntaje maximo y cuantos lo tienen; si hay empate,
       los empatados juegan otra palabra hasta que quede uno */
    while (1) {
        maximo = -1;
        for (i = 0; i < n; i++) {
            if (en_desempate[i] && jugadores[i].puntos > maximo) {
                maximo = jugadores[i].puntos;
            }
        }
        empatados = 0;
        for (i = 0; i < n; i++) {
            if (en_desempate[i] && jugadores[i].puntos == maximo) {
                empatados++;
                ganador = i;
            } else {
                en_desempate[i] = 0;
            }
        }
        if (empatados == 1) {
            break;
        }
        printf("\n%sEMPATE con %d puntos! Viene la muerte subita.%s\n",
               ROJO, maximo, RESET);
        pausa("Presiona ENTER para continuar...");
        for (i = 0; i < n; i++) {
            if (en_desempate[i]) {
                jugar_turno(&jugadores[i], 0);
            }
        }
    }

    // Pantalla final del ganador
    limpiar_pantalla();
    mostrar_banner(winner, LINEAS_WINNER, "", 1);
    printf("%s   El ganador del torneo es %s (%s) con %d puntos!%s\n",
           AMARILLO, jugadores[ganador].nombre, jugadores[ganador].codigo,
           jugadores[ganador].puntos, RESET);
    mostrar_tabla(jugadores, n);

    guardar_ganador(&jugadores[ganador], n, rondas);
    printf("\n%sGanador guardado en los HIGH SCORES.%s\n", VERDE, RESET);
    pausa("Presiona ENTER para volver al menu...");
}

// ---------------- PARTE 11: menu principal ----------------

int main() {
    int opcion;

    activar_colores();
    srand((unsigned)time(NULL));

    if (cargar_palabras() == 0) {
        printf("%sError: no se encontro el archivo %s o esta vacio.%s\n",
               ROJO, ARCHIVO_PALABRAS, RESET);
        printf("Coloque el archivo en la misma carpeta que el programa.\n");
        return 1;
    }

    // Pantalla de inicio
    limpiar_pantalla();
    mostrar_banner(titulo, LINEAS_TITULO, "", 1);
    printf("%s              T O R N E O   %s\n", BLANCO, RESET);
    printf("              Se cargaron %d palabras del banco.\n", total_palabras);
    pausa("            PRESS START (ENTER)");

    do {
        limpiar_pantalla();
        mostrar_banner(titulo, LINEAS_TITULO, "", 1);
        printf("%s   +==================================+%s\n", MAGENTA, RESET);
        printf("%s   |%s   %s1.%s Ver reglas del juego        %s|%s\n",
               MAGENTA, RESET, AMARILLO, RESET, MAGENTA, RESET);
        printf("%s   |%s   %s2.%s Jugar un torneo             %s|%s\n",
               MAGENTA, RESET, AMARILLO, RESET, MAGENTA, RESET);
        printf("%s   |%s   %s3.%s HIGH SCORES (historial)     %s|%s\n",
               MAGENTA, RESET, AMARILLO, RESET, MAGENTA, RESET);
        printf("%s   |%s   %s4.%s Salir                       %s|%s\n",
               MAGENTA, RESET, AMARILLO, RESET, MAGENTA, RESET);
        printf("%s   +==================================+%s\n", MAGENTA, RESET);
        opcion = leer_entero("   Elija una opcion: ", 1, 4);

        switch (opcion) {
            case 1: mostrar_reglas();    break;
            case 2: jugar_torneo();      break;
            case 3: mostrar_historial(); break;
            case 4: printf("\n%s   GAME OVER... Gracias por jugar!%s\n\n",
                           CIAN, RESET); break;
        }
    } while (opcion != 4);

    return 0;
}