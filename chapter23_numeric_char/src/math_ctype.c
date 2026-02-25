/* math_ctype.c - Funciones matemáticas y clasificación de caracteres
 * Compilar: gcc -Wall -std=c99 -o math_ctype math_ctype.c -lm
 */
#include <stdio.h>
#include <math.h>
#include <ctype.h>

#define PI 3.14159265358979323846

int main(void) {
    printf("=== ctype.h ===\n");
    const char *test = "Hola, Mundo! 123 \t\n";
    for (int i = 0; test[i] != '\0'; i++) {
        unsigned char c = (unsigned char)test[i];
        if (isprint(c) || c == '\t' || c == '\n') {
            printf("'%c' (0x%02X): alpha=%d digit=%d space=%d upper=%d lower=%d\n",
                   isprint(c) ? c : '?', c,
                   isalpha(c), isdigit(c), isspace(c),
                   isupper(c), islower(c));
        }
    }

    printf("\n=== Conversión de caso ===\n");
    char frase[] = "Hola Mundo";
    printf("Original:   %s\n", frase);
    for (int i = 0; frase[i]; i++) frase[i] = toupper((unsigned char)frase[i]);
    printf("Mayúsculas: %s\n", frase);
    for (int i = 0; frase[i]; i++) frase[i] = tolower((unsigned char)frase[i]);
    printf("Minúsculas: %s\n", frase);

    printf("\n=== Funciones matemáticas ===\n");
    printf("sqrt(2)      = %.6f\n", sqrt(2.0));
    printf("pow(2, 10)   = %.0f\n", pow(2.0, 10.0));
    printf("exp(1)       = %.6f (e)\n", exp(1.0));
    printf("log(e)       = %.6f\n", log(exp(1.0)));
    printf("log10(1000)  = %.1f\n", log10(1000.0));

    printf("\n=== Trigonometría ===\n");
    printf("sin(90°) = %.6f\n", sin(PI / 2));
    printf("cos(0°)  = %.6f\n", cos(0.0));
    printf("atan2(1,1) = %.6f (=π/4 = 45°)\n", atan2(1.0, 1.0));

    printf("\n=== Redondeo ===\n");
    double vals[] = {3.2, 3.5, 3.9, -3.2, -3.9};
    for (int i = 0; i < 5; i++) {
        printf("x=%.1f: ceil=%.0f floor=%.0f round=%.0f trunc=%.0f\n",
               vals[i], ceil(vals[i]), floor(vals[i]),
               round(vals[i]), trunc(vals[i]));
    }

    printf("\n=== Clasificación de flotantes ===\n");
    double inf = 1.0 / 0.0;
    double nan = 0.0 / 0.0;
    printf("1/0  → isinf=%d isnan=%d\n", isinf(inf), isnan(inf));
    printf("0/0  → isinf=%d isnan=%d\n", isinf(nan), isnan(nan));
    printf("3.14 → isfinite=%d isnormal=%d\n", isfinite(3.14), isnormal(3.14));

    return 0;
}
