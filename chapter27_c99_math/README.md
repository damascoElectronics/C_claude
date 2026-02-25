# Capítulo 27 — Additional C99 Support for Mathematics

## Mejoras matemáticas en C99

C99 introdujo mejoras significativas al soporte matemático, tanto en tipos como en funciones.

## Números complejos (`<complex.h>`)

C99 añade soporte nativo para números complejos:

```c
#include <complex.h>

double complex z1 = 3.0 + 4.0 * I;   // 3 + 4i
double complex z2 = 1.0 - 2.0 * I;   // 1 - 2i

double complex suma  = z1 + z2;        // 4 + 2i
double complex prod  = z1 * z2;        // (3)(1)+(3)(-2i)+(4i)(1)+(4i)(-2i)
                                        // = 3 - 6i + 4i + 8 = 11 - 2i

printf("z1 = %.1f + %.1fi\n", creal(z1), cimag(z1));
printf("|z1| = %.4f\n", cabs(z1));     // Módulo: sqrt(3²+4²) = 5
printf("arg(z1) = %.4f\n", carg(z1)); // Argumento en radianes
```

### Tipos complejos disponibles

```c
float complex          fc = 1.0f + 2.0f * I;
double complex         dc = 1.0  + 2.0  * I;
long double complex    ldc = 1.0L + 2.0L * I;
```

### Funciones matemáticas complejas

```c
cabs(z)    // |z| — módulo
carg(z)    // arg(z) — argumento (fase)
creal(z)   // Parte real
cimag(z)   // Parte imaginaria
conj(z)    // Conjugado complejo
cexp(z)    // e^z
clog(z)    // ln(z)
csqrt(z)   // √z
cpow(z,w)  // z^w
csin(z), ccos(z), ctan(z)   // Trigonométricas complejas
```

## Números de punto flotante: `<fenv.h>`

C99 permite controlar el entorno de punto flotante:

```c
#include <fenv.h>

// Modos de redondeo
fesetround(FE_TONEAREST);   // Al más cercano (default)
fesetround(FE_UPWARD);      // Hacia +∞
fesetround(FE_DOWNWARD);    // Hacia -∞
fesetround(FE_TOWARDZERO);  // Hacia 0 (truncar)

int modo = fegetround();

// Excepciones de punto flotante
feclearexcept(FE_ALL_EXCEPT);  // Limpiar excepciones
// ... operaciones ...
if (fetestexcept(FE_DIVBYZERO)) printf("División por cero\n");
if (fetestexcept(FE_OVERFLOW))  printf("Overflow\n");
if (fetestexcept(FE_INVALID))   printf("Operación inválida (NaN)\n");
```

## Macros matemáticas de C99 (`<math.h>`)

### Funciones genéricas con `_Generic` (C11) o macros de tipo

C99 introdujo macros que seleccionan la versión `float`, `double` o `long double` automáticamente:

```c
// En <tgmath.h> (type-generic math, C99)
#include <tgmath.h>

float  x = 2.0f;
double y = 2.0;

sqrt(x)   // Llama sqrtf(x)
sqrt(y)   // Llama sqrt(y)
sin(x)    // Llama sinf(x)
```

Esto evita tener que recordar si usar `sin` (double), `sinf` (float) o `sinl` (long double).

### Funciones añadidas en C99

```c
// Potencia y logaritmo
double cbrt(double x)     // Raíz cúbica
double exp2(double x)     // 2^x
double log2(double x)     // log₂(x)
double expm1(double x)    // e^x - 1 (más preciso para x≈0)
double log1p(double x)    // ln(1+x) (más preciso para x≈0)
double hypot(double x, double y)  // √(x²+y²) (evita overflow)

// Redondeo
double round(double x)    // Redondeo al entero más cercano
double trunc(double x)    // Truncar hacia 0
double nearbyint(double x)// Redondeo según fesetround
double rint(double x)     // Como nearbyint pero puede lanzar FE_INEXACT

// Funciones adicionales
double fma(double x, double y, double z)  // x*y + z (una sola operación, más preciso)
double fmax(double x, double y)           // max sin propagar NaN
double fmin(double x, double y)           // min sin propagar NaN
double fdim(double x, double y)           // max(x-y, 0)
double remainder(double x, double y)      // Resto IEEE
```

## Tipos de ancho exacto (`<stdint.h>`) y aritmética segura

C99 standardiza tipos de tamaño exacto para código portable:

```c
#include <stdint.h>

int8_t   x8  = 127;
int16_t  x16 = 32767;
int32_t  x32 = 2147483647;
int64_t  x64 = 9223372036854775807LL;

uint8_t  u8  = 255;
uint32_t u32 = 4294967295U;
uint64_t u64 = 18446744073709551615ULL;

// Límites
printf("INT32_MAX = %d\n", INT32_MAX);
printf("UINT64_MAX = %llu\n", (unsigned long long)UINT64_MAX);

// Format macros (<inttypes.h>)
#include <inttypes.h>
printf("%" PRId32 "\n", x32);  // Formato correcto para int32_t
printf("%" PRIu64 "\n", u64);  // Formato correcto para uint64_t
```

## `restrict` para optimización

El qualifier `restrict` (C99) le dice al compilador que dos punteros no se solapan, permitiendo optimizaciones más agresivas:

```c
// El compilador puede vectorizar esta función con restrict
void multiplicar_escalar(float * restrict resultado,
                         const float * restrict vector,
                         float escalar, int n) {
    for (int i = 0; i < n; i++) {
        resultado[i] = vector[i] * escalar;
    }
}
```

Las funciones de la standard library (`memcpy`, `strcpy`, etc.) usan `restrict` en sus parámetros.
