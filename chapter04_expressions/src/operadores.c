/* operadores.c - Demostración de operadores y conversiones de tipo
 * Compilar: gcc -Wall -std=c99 -o operadores operadores.c
 */
#include <stdio.h>

int main(void) {
    printf("=== Incremento/Decremento ===\n");
    int i = 5;
    printf("i = %d\n", i);
    printf("i++ = %d, ahora i = %d\n", i++, i);  /* post: usa luego incrementa */
    printf("++i = %d, ahora i = %d\n", ++i, i);  /* pre: incrementa luego usa */

    printf("\n=== División entera vs flotante ===\n");
    printf("7 / 2   = %d (entera)\n", 7 / 2);
    printf("7 %% 2   = %d (módulo)\n", 7 % 2);
    printf("7.0 / 2 = %.1f (flotante)\n", 7.0 / 2);
    printf("(double)7 / 2 = %.1f (cast)\n", (double)7 / 2);

    printf("\n=== Asignación compuesta ===\n");
    int x = 10;
    x += 5;  printf("x += 5  → %d\n", x);
    x -= 3;  printf("x -= 3  → %d\n", x);
    x *= 2;  printf("x *= 2  → %d\n", x);
    x /= 4;  printf("x /= 4  → %d\n", x);
    x %= 3;  printf("x %%= 3  → %d\n", x);

    printf("\n=== sizeof ===\n");
    printf("sizeof(char)   = %zu bytes\n", sizeof(char));
    printf("sizeof(int)    = %zu bytes\n", sizeof(int));
    printf("sizeof(long)   = %zu bytes\n", sizeof(long));
    printf("sizeof(float)  = %zu bytes\n", sizeof(float));
    printf("sizeof(double) = %zu bytes\n", sizeof(double));

    int arr[10];
    printf("sizeof(arr[10]) = %zu bytes\n", sizeof(arr));

    return 0;
}
