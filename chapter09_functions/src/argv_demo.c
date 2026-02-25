/* argv_demo.c - Argumentos de línea de comandos
 * Compilar: gcc -Wall -std=c99 -o argv_demo argv_demo.c
 * Usar:     ./argv_demo hola mundo 123
 */
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    printf("Número de argumentos (argc): %d\n", argc);
    printf("\nArgumentos:\n");
    for (int i = 0; i < argc; i++) {
        printf("  argv[%d] = \"%s\"\n", i, argv[i]);
    }

    if (argc > 1) {
        /* Convertir primer argumento a entero */
        int n = atoi(argv[1]);
        printf("\nPrimer argumento como entero: %d\n", n);
        printf("Su cuadrado: %d\n", n * n);
    }

    return 0;
}
