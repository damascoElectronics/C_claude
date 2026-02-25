/* printf_formats.c - Demostración de format strings en printf
 * Compilar: gcc -Wall -std=c99 -o printf_formats printf_formats.c
 */
#include <stdio.h>

int main(void) {
    int n = 42;
    double pi = 3.14159265358979;

    printf("=== Enteros ===\n");
    printf("Decimal:       %d\n", n);
    printf("Octal:         %o\n", n);
    printf("Hexadecimal:   %x\n", n);
    printf("Hex uppercase: %X\n", n);
    printf("Con signo +:   %+d\n", n);
    printf("Ancho 8:       %8d\n", n);
    printf("Relleno ceros: %08d\n", n);
    printf("Izq. alineado: %-8d|\n", n);

    printf("\n=== Flotantes ===\n");
    printf("Default:       %f\n", pi);
    printf("2 decimales:   %.2f\n", pi);
    printf("Científica:    %e\n", pi);
    printf("Auto:          %g\n", pi);
    printf("Ancho 12.4:    %12.4f\n", pi);

    printf("\n=== Strings ===\n");
    const char *msg = "Hola Mundo";
    printf("Normal:        %s\n", msg);
    printf("5 chars:       %.5s\n", msg);
    printf("Ancho 15:      %15s\n", msg);
    printf("Izq. ancho 15: %-15s|\n", msg);

    return 0;
}
