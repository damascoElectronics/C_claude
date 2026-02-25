/* variables.c - Declaración e inicialización de variables
 * Compilar: gcc -Wall -std=c99 -o variables variables.c
 */
#include <stdio.h>

int main(void) {
    /* Declaración e inicialización de distintos tipos */
    int entero = 42;
    float flotante = 3.14f;
    double doble = 2.718281828;
    char caracter = 'C';

    /* Mostrando valores con printf */
    printf("int:    %d\n", entero);
    printf("float:  %.2f\n", flotante);
    printf("double: %.9f\n", doble);
    printf("char:   %c (ASCII: %d)\n", caracter, caracter);

    /* Aritmética básica */
    int a = 17, b = 5;
    printf("\n--- Aritmética ---\n");
    printf("%d + %d = %d\n", a, b, a + b);
    printf("%d - %d = %d\n", a, b, a - b);
    printf("%d * %d = %d\n", a, b, a * b);
    printf("%d / %d = %d (división entera)\n", a, b, a / b);
    printf("%d %% %d = %d (módulo)\n", a, b, a % b);

    return 0;
}
