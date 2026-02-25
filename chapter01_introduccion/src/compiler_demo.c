/* compiler_demo.c
 * Demuestra elementos básicos de un programa C:
 * - Directivas del preprocessor
 * - La función main
 * - Llamadas a funciones de la standard library
 * - El valor de retorno
 *
 * Compilar: gcc -Wall -std=c99 -o compiler_demo compiler_demo.c
 */
#include <stdio.h>
#include <stdlib.h>  /* Para EXIT_SUCCESS y EXIT_FAILURE */

int main(void) {
    /* Este es un comentario de bloque (estilo C89) */
    // Este es un comentario de línea (disponible desde C99)

    printf("=== Demostración básica ===\n");
    printf("Este programa muestra la estructura mínima de C.\n");
    printf("El preprocessor procesó los #include antes de compilar.\n");
    printf("La función main es el punto de entrada del programa.\n");

    return EXIT_SUCCESS;  /* Equivalente a return 0 */
}
