/* c99_math.c - Características matemáticas de C99
 * Compilar: gcc -Wall -std=c99 -o c99_math c99_math.c -lm
 * Para números complejos: gcc -Wall -std=c99 -o c99_math c99_math.c -lm
 */
#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <inttypes.h>
#include <complex.h>

int main(void) {
    printf("=== Números complejos (C99) ===\n");
    double complex z1 = 3.0 + 4.0 * I;
    double complex z2 = 1.0 - 2.0 * I;

    printf("z1 = %.1f + %.1fi\n", creal(z1), cimag(z1));
    printf("z2 = %.1f + %.1fi\n", creal(z2), cimag(z2));
    printf("|z1| = %.4f (módulo)\n", cabs(z1));
    printf("arg(z1) = %.4f rad\n", carg(z1));
    printf("conj(z1) = %.1f + %.1fi\n", creal(conj(z1)), cimag(conj(z1)));

    double complex suma = z1 + z2;
    double complex prod = z1 * z2;
    printf("z1 + z2 = %.1f + %.1fi\n", creal(suma), cimag(suma));
    printf("z1 * z2 = %.1f + %.1fi\n", creal(prod), cimag(prod));

    printf("\n=== Nuevas funciones matemáticas C99 ===\n");
    printf("cbrt(8)   = %.1f  (raíz cúbica)\n", cbrt(8.0));
    printf("exp2(10)  = %.0f  (2^10)\n", exp2(10.0));
    printf("log2(1024)= %.1f  (log₂ 1024)\n", log2(1024.0));
    printf("hypot(3,4)= %.1f  (√(3²+4²))\n", hypot(3.0, 4.0));
    printf("fma(2,3,4)= %.1f  (2*3+4)\n", fma(2.0, 3.0, 4.0));
    printf("log1p(0.001)= %.10f\n", log1p(0.001));  /* Más preciso que log(1+x) */

    printf("\n=== Redondeo C99 ===\n");
    double vals[] = {3.2, 3.5, 3.9, -3.2, -3.5};
    for (int i = 0; i < 5; i++) {
        printf("%.1f: round=%.0f trunc=%.0f nearbyint=%.0f\n",
               vals[i], round(vals[i]), trunc(vals[i]), nearbyint(vals[i]));
    }

    printf("\n=== stdint.h y inttypes.h ===\n");
    int32_t  i32 = INT32_MAX;
    uint64_t u64 = UINT64_MAX;
    int8_t   i8  = -128;
    printf("int32_t  MAX = %" PRId32 "\n", i32);
    printf("uint64_t MAX = %" PRIu64 "\n", u64);
    printf("int8_t   MIN = %" PRId8 "\n", i8);
    printf("sizeof(int32_t)  = %zu\n", sizeof(int32_t));
    printf("sizeof(uint64_t) = %zu\n", sizeof(uint64_t));

    printf("\n=== Clasificación de flotantes ===\n");
    double valores[] = {3.14, 1.0/0.0, -1.0/0.0, 0.0/0.0, 0.0};
    const char *nombres[] = {"3.14", "+inf", "-inf", "NaN", "0.0"};
    for (int i = 0; i < 5; i++) {
        printf("%-6s: isfinite=%d isinf=%d isnan=%d isnormal=%d\n",
               nombres[i],
               isfinite(valores[i]), isinf(valores[i]),
               isnan(valores[i]), isnormal(valores[i]));
    }

    return 0;
}
