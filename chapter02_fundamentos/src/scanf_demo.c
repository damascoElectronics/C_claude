/* scanf_demo.c - Lectura de datos con scanf
 * Compilar: gcc -Wall -std=c99 -o scanf_demo scanf_demo.c
 */
#include <stdio.h>

int main(void) {
    int edad;
    float altura;
    char inicial;

    printf("Ingresa tu edad: ");
    scanf("%d", &edad);

    printf("Ingresa tu altura en metros (ej: 1.75): ");
    scanf("%f", &altura);

    printf("Ingresa tu inicial: ");
    scanf(" %c", &inicial);  /* El espacio antes de %c descarta whitespace previo */

    printf("\n--- Datos ingresados ---\n");
    printf("Inicial: %c\n", inicial);
    printf("Edad:    %d años\n", edad);
    printf("Altura:  %.2f metros\n", altura);

    return 0;
}
