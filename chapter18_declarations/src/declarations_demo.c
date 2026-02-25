/* declarations_demo.c - Declaraciones complejas, typedef y qualifiers
 * Compilar: gcc -Wall -std=c99 -o declarations_demo declarations_demo.c
 */
#include <stdio.h>
#include <stdlib.h>

/* typedef para simplificar tipos complejos */
typedef int Entero;
typedef double Real;
typedef int (*FnComparador)(int, int);

/* Array global: se inicializa a 0 automáticamente */
int tabla_global[10];

/* Usando el typedef de función */
int mayor(int a, int b) { return a > b ? a : b; }
int menor(int a, int b) { return a < b ? a : b; }

Entero aplicar(FnComparador fn, Entero a, Entero b) {
    return fn(a, b);
}

int main(void) {
    printf("=== Tipos con typedef ===\n");
    Entero n = 42;
    Real pi = 3.14159;
    printf("Entero: %d, Real: %.5f\n", n, pi);

    printf("\n=== Punteros a función via typedef ===\n");
    printf("mayor(5, 3) = %d\n", aplicar(mayor, 5, 3));
    printf("menor(5, 3) = %d\n", aplicar(menor, 5, 3));

    printf("\n=== const ===\n");
    const int MAX = 100;
    printf("MAX = %d\n", MAX);
    /* MAX = 200;  Error de compilación */

    const int arr[] = {1, 2, 3, 4, 5};
    printf("arr[2] = %d\n", arr[2]);
    /* arr[2] = 99; Error de compilación */

    printf("\n=== Tabla global (inicializada a 0) ===\n");
    for (int i = 0; i < 10; i++) {
        printf("%d ", tabla_global[i]);  /* Todos son 0 */
    }
    printf("\n");

    printf("\n=== Inicialización local (advertencia si se omite) ===\n");
    int inicializado = 99;
    /* int no_inicializado;  <- Usar esto daría basura */
    printf("Inicializado: %d\n", inicializado);

    printf("\n=== Designated initializers (C99) ===\n");
    int dias_mes[12] = {
        [0] = 31, [1] = 28, [2] = 31, [3] = 30,
        [4] = 31, [5] = 30, [6] = 31, [7] = 31,
        [8] = 30, [9] = 31, [10] = 30, [11] = 31
    };
    const char *meses[] = {"Ene","Feb","Mar","Abr","May","Jun",
                           "Jul","Ago","Sep","Oct","Nov","Dic"};
    for (int i = 0; i < 12; i++) {
        printf("%s: %d días\n", meses[i], dias_mes[i]);
    }

    return 0;
}
