/* tipos.c - Demostración de tipos básicos y sus límites
 * Compilar: gcc -Wall -std=c99 -o tipos tipos.c
 */
#include <stdio.h>
#include <limits.h>
#include <float.h>
#include <stdint.h>
#include <stdbool.h>
#include <ctype.h>

int main(void) {
    printf("=== Tamaños de tipos ===\n");
    printf("char:       %zu bytes\n", sizeof(char));
    printf("short:      %zu bytes\n", sizeof(short));
    printf("int:        %zu bytes\n", sizeof(int));
    printf("long:       %zu bytes\n", sizeof(long));
    printf("long long:  %zu bytes\n", sizeof(long long));
    printf("float:      %zu bytes\n", sizeof(float));
    printf("double:     %zu bytes\n", sizeof(double));

    printf("\n=== Límites de enteros ===\n");
    printf("INT_MAX  = %d\n", INT_MAX);
    printf("INT_MIN  = %d\n", INT_MIN);
    printf("CHAR_MAX = %d\n", CHAR_MAX);
    printf("LLONG_MAX = %lld\n", LLONG_MAX);

    printf("\n=== Tipos exactos (stdint.h) ===\n");
    int32_t a = 2147483647;
    uint64_t b = 18446744073709551615ULL;
    printf("int32_t max: %d\n", a);
    printf("uint64_t max: %llu\n", b);

    printf("\n=== Char y ctype.h ===\n");
    char c = 'H';
    printf("'%c' → isalpha: %d, isupper: %d, tolower: '%c'\n",
           c, isalpha(c), isupper(c), tolower(c));

    printf("\n=== Bool (stdbool.h) ===\n");
    bool es_par = (42 % 2 == 0);
    printf("42 es par: %s\n", es_par ? "true" : "false");

    printf("\n=== Precisión flotante ===\n");
    printf("0.1 + 0.2 == 0.3: %s\n", (0.1 + 0.2 == 0.3) ? "true" : "false");
    printf("0.1 representado: %.20f\n", 0.1);
    printf("DBL_EPSILON: %g\n", DBL_EPSILON);

    return 0;
}
