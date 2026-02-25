/* stdlib_demo.c - Demostración de stdlib.h, math.h y time.h
 * Compilar: gcc -Wall -std=c99 -o stdlib_demo stdlib_demo.c -lm
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

int cmp_int(const void *a, const void *b) {
    return (*(int *)a) - (*(int *)b);
}

int main(void) {
    printf("=== Conversión robusta de strings ===\n");
    char *end;
    long n = strtol("123abc", &end, 10);
    printf("strtol(\"123abc\") = %ld, resto: \"%s\"\n", n, end);
    double d = strtod("3.14xyz", &end);
    printf("strtod(\"3.14xyz\") = %.2f, resto: \"%s\"\n", d, end);

    printf("\n=== qsort y bsearch ===\n");
    int arr[] = {5, 2, 8, 1, 9, 3, 7, 4, 6};
    int m = sizeof(arr) / sizeof(arr[0]);
    qsort(arr, m, sizeof(int), cmp_int);
    printf("Ordenado: ");
    for (int i = 0; i < m; i++) printf("%d ", arr[i]);
    printf("\n");
    int clave = 7;
    int *found = bsearch(&clave, arr, m, sizeof(int), cmp_int);
    printf("bsearch(%d): %s\n", clave, found ? "encontrado" : "no encontrado");

    printf("\n=== Números aleatorios ===\n");
    srand((unsigned)time(NULL));
    printf("Dados (6 tiradas): ");
    for (int i = 0; i < 6; i++) printf("%d ", rand() % 6 + 1);
    printf("\n");

    printf("\n=== Funciones matemáticas ===\n");
    double x = 2.0;
    printf("sqrt(%.1f) = %.4f\n", x, sqrt(x));
    printf("pow(%.1f, 10) = %.0f\n", x, pow(x, 10));
    printf("sin(π/6) = %.4f\n", sin(3.14159265 / 6));
    printf("log(e)   = %.4f\n", log(2.71828182));
    printf("ceil(3.2)  = %.1f\n", ceil(3.2));
    printf("floor(3.9) = %.1f\n", floor(3.9));

    printf("\n=== Tiempo ===\n");
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char buf[64];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm_info);
    printf("Fecha/hora: %s\n", buf);

    clock_t inicio = clock();
    /* Operación que toma tiempo */
    double suma = 0;
    for (long i = 0; i < 10000000L; i++) suma += i;
    clock_t fin = clock();
    printf("Suma = %.0f en %.4f segundos\n", suma,
           (double)(fin - inicio) / CLOCKS_PER_SEC);

    return 0;
}
