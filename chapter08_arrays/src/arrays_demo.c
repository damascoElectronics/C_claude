/* arrays_demo.c - Demostración de arrays unidimensionales y 2D
 * Compilar: gcc -Wall -std=c99 -o arrays_demo arrays_demo.c
 */
#include <stdio.h>

#define N 5

/* Función que recibe un array y su tamaño */
double promedio(int arr[], int n) {
    int suma = 0;
    for (int i = 0; i < n; i++) {
        suma += arr[i];
    }
    return (double)suma / n;
}

int main(void) {
    /* Array 1D */
    int notas[N] = {85, 92, 78, 95, 88};

    printf("=== Array de notas ===\n");
    for (int i = 0; i < N; i++) {
        printf("Nota[%d] = %d\n", i, notas[i]);
    }
    printf("Promedio: %.2f\n", promedio(notas, N));

    /* Búsqueda del máximo */
    int max = notas[0];
    for (int i = 1; i < N; i++) {
        if (notas[i] > max) max = notas[i];
    }
    printf("Máximo: %d\n", max);

    /* Array 2D: matriz identidad 3x3 */
    printf("\n=== Matriz identidad 3x3 ===\n");
    int identidad[3][3] = {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1}
    };
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf("%d ", identidad[i][j]);
        }
        printf("\n");
    }

    /* Tamaño con sizeof */
    printf("\nTamaño del array notas: %zu bytes\n", sizeof(notas));
    printf("Número de elementos: %zu\n", sizeof(notas) / sizeof(notas[0]));

    return 0;
}
