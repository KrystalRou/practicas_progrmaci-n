
# Programación Básica en C

Prácticas de **Programación Básica**

Cada carpeta de programa contiene:

| Archivo | Qué es |
|---|---|
| `programa.c` | Código fuente |
| `diagrama_flujo_*.png` | Diagrama de flujo |
| `reporte_*.pdf` | Reporte |
| `reporte_*.tex` | Reporte en LaTeX |


---

## 🟢 Nivel 1: Básico

| # | Programa | Temas |
|---|---|---|
| 01 | [Alarma con cuenta regresiva](1_Basico/01_alarma_cuenta_regresiva) | while, while anidado, centinela, validación |
| 02 | [Ahorro diario hasta una meta](1_Basico/02_ahorro_hasta_meta) | while, contador, acumulador |
| 03 | [Promedio de calificaciones con centinela](1_Basico/03_promedio_calificaciones) | while, centinela (-1), acumulador |
| 07 | [Números aleatorios con rand() y srand()](1_Basico/07_numeros_aleatorios_rand) | rand, srand(time(NULL)), for |
| 08 | [Unir dos vectores en un tercero](1_Basico/08_union_de_vectores) | arreglos, for, #define |

## 🟡 Nivel 2: Intermedio

| # | Programa | Temas |
|---|---|---|
| 04 | [Dígitos de un número](2_Intermedio/04_digitos_de_un_numero) | while, % y división entera |
| 05 | [MCD y MCM con Euclides](2_Intermedio/05_mcd_mcm_euclides) | while, algoritmo de Euclides |
| 06 | [Cajero automático con menú](2_Intermedio/06_cajero_automatico) | while con menú, if / else if |
| 09 | [Texto a número con strtoul](2_Intermedio/09_strtoul_ejemplo) | strtoul, punteros, cadenas |
| 10 | [Número palíndromo](2_Intermedio/10_palindromo_strtoul) | strtoul, fgets, invertir dígitos |
| 11 | [Hasta 20 números al revés](2_Intermedio/11_arreglo_al_reves_break) | break, arreglo, centinela |
| 13 | [Inserción (números)](2_Intermedio/13_insercion_numeros) | método de inserción, funciones |
| 14 | [Inserción (letras)](2_Intermedio/14_insercion_letras) | inserción con char, ASCII |
| 17 | [Transpuesta y determinante 2x2](2_Intermedio/17_transpuesta_determinante) | matrices 2x2, for anidados |
| 18 | [Lanzamiento de dos dados](2_Intermedio/18_lanzamiento_de_dados) | matriz, rand, tabla con formato |
| 19 | [Máximo y mínimo de una matriz](2_Intermedio/19_maximo_y_minimo) | matriz 4x5, búsqueda |
| 22 | [Inserción con arreglo fijo](2_Intermedio/22_insercion_arreglo_fijo) | inserción, while con dos condiciones |

## 🔴 Nivel 3: Avanzado

| # | Programa | Temas |
|---|---|---|
| 12 | [Ahorcado (break y continue)](3_Avanzado/12_ahorcado_break_continue) | break, continue, while(1), funciones |
| 15 | [Burbuja: media, mediana y moda](3_Avanzado/15_burbuja_media_mediana_moda) | burbuja, estadística, rand |
| 16 | [Lista de compras con qsort](3_Avanzado/16_qsort_lista_compras) | qsort, strcmp, arreglo de cadenas |
| 20 | [Inversa 2x2 con comprobación](3_Avanzado/20_inversa_2x2) | determinante, inversa, producto |
| 21 | [Operaciones con matrices](3_Avanzado/21_operaciones_con_matrices) | matrices N x M, 3 for anidados |
| 23 | [Calculadora de matrices 3x3 (Tarea 12)](3_Avanzado/23_calculadora_matrices_3x3) | funciones, determinante 3x3, inversa por adjunta |
| 24 | [Torneo de ahorcado (proyecto)](3_Avanzado/24_torneo_ahorcado) | struct, archivos, cadenas, muerte súbita |

---

## Cómo compilar

```bash
gcc programa.c -o programa
./programa
```


