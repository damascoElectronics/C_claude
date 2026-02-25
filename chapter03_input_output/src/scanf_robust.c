/* scanf_robust.c - Uso robusto de scanf con verificación de retorno
 * Compilar: gcc -Wall -std=c99 -o scanf_robust scanf_robust.c
 */
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int a, b;
    double resultado;

    printf("Ingresa dos enteros separados por espacio: ");
    if (scanf("%d %d", &a, &b) != 2) {
        fprintf(stderr, "Error: se esperaban dos enteros.\n");
        return EXIT_FAILURE;
    }

    resultado = (double)a / b;

    printf("\n--- Resultados ---\n");
    printf("%d + %d = %d\n", a, b, a + b);
    printf("%d - %d = %d\n", a, b, a - b);
    printf("%d * %d = %d\n", a, b, a * b);
    if (b != 0) {
        printf("%d / %d = %.4f\n", a, b, resultado);
        printf("%d %% %d = %d\n", a, b, a % b);
    } else {
        fprintf(stderr, "Error: división por cero.\n");
    }

    return EXIT_SUCCESS;
}
