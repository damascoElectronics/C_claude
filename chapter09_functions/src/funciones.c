/* funciones.c - Demostración de definición, prototipos, recursión y static
 * Compilar: gcc -Wall -std=c99 -o funciones funciones.c
 */
#include <stdio.h>

/* Prototipos */
int max(int a, int b);
int min(int a, int b);
long factorial(int n);
long fibonacci(int n);
void contador(void);

int main(void) {
    printf("=== max y min ===\n");
    printf("max(3, 7)    = %d\n", max(3, 7));
    printf("min(3, 7)    = %d\n", min(3, 7));
    printf("max(-5, -10) = %d\n", max(-5, -10));

    printf("\n=== factorial (recursivo) ===\n");
    for (int i = 0; i <= 10; i++) {
        printf("%2d! = %ld\n", i, factorial(i));
    }

    printf("\n=== fibonacci (recursivo) ===\n");
    for (int i = 0; i <= 10; i++) {
        printf("fib(%d) = %ld\n", i, fibonacci(i));
    }

    printf("\n=== contador con variable static ===\n");
    contador();  // 1
    contador();  // 2
    contador();  // 3

    return 0;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

int min(int a, int b) {
    return (a < b) ? a : b;
}

long factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

long fibonacci(int n) {
    if (n <= 0) return 0;
    if (n == 1) return 1;
    return fibonacci(n - 1) + fibonacci(n - 2);
}

void contador(void) {
    static int count = 0;
    count++;
    printf("Llamada #%d\n", count);
}
