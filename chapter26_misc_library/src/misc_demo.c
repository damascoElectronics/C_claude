/* misc_demo.c - stdarg, signal, setjmp y funciones misc
 * Compilar: gcc -Wall -std=c99 -o misc_demo misc_demo.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <signal.h>
#include <setjmp.h>
#include <string.h>
#include <stddef.h>

/* --- variadic functions --- */
double sumar_todos(int count, ...) {
    va_list args;
    va_start(args, count);
    double total = 0;
    for (int i = 0; i < count; i++) {
        total += va_arg(args, double);
    }
    va_end(args);
    return total;
}

void log_msg(const char *nivel, const char *fmt, ...) {
    printf("[%s] ", nivel);
    va_list args;
    va_start(args, fmt);
    vprintf(fmt, args);
    va_end(args);
    printf("\n");
}

/* --- setjmp/longjmp --- */
static jmp_buf env_error;

void operacion_riesgosa(int n) {
    if (n == 0) longjmp(env_error, 1);  /* Error: división por cero */
    printf("Resultado: %d\n", 100 / n);
}

/* --- offsetof --- */
typedef struct {
    char   a;
    int    b;
    double c;
} Demo;

/* --- cleanup con atexit --- */
void cleanup(void) {
    printf("[atexit] Limpiando recursos antes de salir\n");
}

int main(void) {
    atexit(cleanup);

    printf("=== Funciones variádicas ===\n");
    printf("sumar_todos(3, 1.0, 2.0, 3.0) = %.1f\n", sumar_todos(3, 1.0, 2.0, 3.0));
    printf("sumar_todos(5, 10.0, 20.0, 30.0, 40.0, 50.0) = %.1f\n",
           sumar_todos(5, 10.0, 20.0, 30.0, 40.0, 50.0));
    log_msg("INFO", "Valor de n = %d", 42);
    log_msg("ERROR", "Archivo '%s' no encontrado", "datos.csv");

    printf("\n=== setjmp / longjmp ===\n");
    if (setjmp(env_error) == 0) {
        operacion_riesgosa(5);  /* OK */
        operacion_riesgosa(0);  /* Error: longjmp */
        printf("Esta línea no se ejecuta\n");
    } else {
        printf("Error capturado con longjmp\n");
    }

    printf("\n=== offsetof ===\n");
    printf("sizeof(Demo): %zu\n", sizeof(Demo));
    printf("offsetof(a): %zu\n", offsetof(Demo, a));
    printf("offsetof(b): %zu\n", offsetof(Demo, b));
    printf("offsetof(c): %zu\n", offsetof(Demo, c));

    printf("\n=== memcmp y memmove ===\n");
    int x[] = {1, 2, 3, 4, 5};
    int y[] = {1, 2, 3, 4, 5};
    printf("x == y (memcmp): %s\n", memcmp(x, y, sizeof(x)) == 0 ? "Sí" : "No");
    y[3] = 99;
    printf("y[3]=99, x == y: %s\n", memcmp(x, y, sizeof(x)) == 0 ? "Sí" : "No");

    /* memmove: shift interno del array (solapamiento seguro) */
    int arr[] = {1, 2, 3, 4, 5};
    memmove(arr + 1, arr, 4 * sizeof(int));  /* Mueve arr[0..3] → arr[1..4] */
    arr[0] = 0;
    printf("Después de shift: ");
    for (int i = 0; i < 5; i++) printf("%d ", arr[i]);
    printf("\n");

    printf("\n=== getenv ===\n");
    const char *home = getenv("HOME");
    printf("HOME = %s\n", home ? home : "(no definido)");

    return EXIT_SUCCESS;
}
