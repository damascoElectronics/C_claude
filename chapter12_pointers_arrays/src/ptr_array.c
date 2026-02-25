/* ptr_array.c - Relación entre punteros y arrays, punteros a funciones
 * Compilar: gcc -Wall -std=c99 -o ptr_array ptr_array.c
 */
#include <stdio.h>

int suma(int a, int b)     { return a + b; }
int resta(int a, int b)    { return a - b; }
int producto(int a, int b) { return a * b; }

int aplicar(int (*op)(int, int), int x, int y) {
    return op(x, y);
}

void buscar(int *arr, int n, int objetivo) {
    for (int *p = arr; p < arr + n; p++) {
        if (*p == objetivo) {
            printf("Encontrado %d en índice %td\n", objetivo, p - arr);
            return;
        }
    }
    printf("%d no encontrado\n", objetivo);
}

int main(void) {
    printf("=== Equivalencia array/puntero ===\n");
    int arr[] = {10, 20, 30, 40, 50};
    int *p = arr;
    printf("arr[2] = %d\n", arr[2]);
    printf("*(arr+2) = %d\n", *(arr + 2));
    printf("p[2] = %d\n", p[2]);
    printf("*(p+2) = %d\n", *(p + 2));

    printf("\n=== sizeof: array vs puntero ===\n");
    printf("sizeof(arr) = %zu\n", sizeof(arr));  /* 20 */
    printf("sizeof(p)   = %zu\n", sizeof(p));    /* 8 en 64-bit */

    printf("\n=== Recorrido con puntero ===\n");
    for (int *q = arr; q < arr + 5; q++) {
        printf("%d ", *q);
    }
    printf("\n");

    printf("\n=== Array de strings ===\n");
    const char *dias[] = {"Lunes","Martes","Miércoles","Jueves","Viernes","Sábado","Domingo"};
    for (int i = 0; i < 7; i++) {
        printf("Día %d: %s\n", i + 1, dias[i]);
    }

    printf("\n=== Búsqueda en array ===\n");
    buscar(arr, 5, 30);
    buscar(arr, 5, 99);

    printf("\n=== Punteros a funciones ===\n");
    int (*ops[])(int, int) = {suma, resta, producto};
    const char *nombres[] = {"suma", "resta", "producto"};
    int x = 10, y = 3;
    for (int i = 0; i < 3; i++) {
        printf("%s(%d, %d) = %d\n", nombres[i], x, y, aplicar(ops[i], x, y));
    }

    return 0;
}
