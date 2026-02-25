/* main.c - Ejemplo de programa dividido en múltiples archivos
 * Compilar: gcc -Wall -std=c99 -o programa main.c operaciones.c
 */
#include <stdio.h>
#include "operaciones.h"

int main(void) {
    printf("=== Operaciones matemáticas ===\n");
    printf("suma(5, 3)  = %d\n", suma(5, 3));
    printf("resta(5, 3) = %d\n", resta(5, 3));
    printf("producto(5, 3) = %d\n", producto(5, 3));

    int notas[] = {85, 92, 78, 95, 88};
    int n = sizeof(notas) / sizeof(notas[0]);
    printf("Promedio = %.2f\n", promedio(notas, n));

    printf("\n=== Contador con static ===\n");
    incrementar();  // 1
    incrementar();  // 2
    incrementar();  // 3
    printf("Total llamadas: %d\n", obtener_contador());

    return 0;
}
