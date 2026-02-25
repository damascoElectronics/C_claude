/* loops_demo.c - Demostración de while, do-while y for
 * Compilar: gcc -Wall -std=c99 -o loops_demo loops_demo.c
 */
#include <stdio.h>

int main(void) {
    printf("=== while: potencias de 2 ===\n");
    int potencia = 1;
    while (potencia <= 1024) {
        printf("%d ", potencia);
        potencia *= 2;
    }
    printf("\n");

    printf("\n=== do-while: validación de entrada ===\n");
    int opcion;
    do {
        printf("Elige (1-3): ");
        scanf("%d", &opcion);
    } while (opcion < 1 || opcion > 3);
    printf("Elegiste: %d\n", opcion);

    printf("\n=== for: tabla de multiplicar ===\n");
    int tabla = 7;
    for (int i = 1; i <= 10; i++) {
        printf("%d x %d = %d\n", tabla, i, tabla * i);
    }

    printf("\n=== break y continue ===\n");
    printf("Impares del 1 al 15: ");
    for (int i = 1; i <= 15; i++) {
        if (i % 2 == 0) continue;
        printf("%d ", i);
    }
    printf("\n");

    printf("Números hasta encontrar múltiplo de 7: ");
    for (int i = 1; i <= 100; i++) {
        if (i % 7 == 0) {
            printf("(paré en %d)\n", i);
            break;
        }
        printf("%d ", i);
    }

    printf("\n=== Loops anidados: tabla de multiplicar ===\n");
    for (int i = 1; i <= 5; i++) {
        for (int j = 1; j <= 5; j++) {
            printf("%4d", i * j);
        }
        printf("\n");
    }

    return 0;
}
