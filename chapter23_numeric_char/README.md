# Capítulo 23 — Library Support for Numbers and Character Data

## Funciones de clasificación de caracteres (`<ctype.h>`)

Estas funciones toman un `int` (el valor del carácter, o `EOF`) y retornan un entero no-cero si la condición es verdadera:

| Función       | ¿Qué verifica?                        |
|---------------|---------------------------------------|
| `isdigit(c)`  | Dígito decimal (`'0'`–`'9'`)          |
| `isalpha(c)`  | Letra (`'a'`–`'z'`, `'A'`–`'Z'`)     |
| `isalnum(c)`  | Alfanumérico (letra o dígito)         |
| `islower(c)`  | Letra minúscula                       |
| `isupper(c)`  | Letra mayúscula                       |
| `isspace(c)`  | Espacio, tab, newline, etc.           |
| `ispunct(c)`  | Puntuación                            |
| `isprint(c)`  | Carácter imprimible (incluyendo espacio)|
| `iscntrl(c)`  | Carácter de control                   |
| `isxdigit(c)` | Dígito hexadecimal                    |

**Importante**: pasa siempre `(unsigned char)c` para evitar comportamiento indefinido con chars con signo:

```c
char c = 'é';   // Puede ser negativo si char es signed
if (isalpha((unsigned char)c)) { ... }  // Correcto
```

### Funciones de conversión

```c
toupper(c)  // Convierte a mayúscula (no modifica si no es minúscula)
tolower(c)  // Convierte a minúscula
```

## Funciones matemáticas adicionales (`<math.h>`)

Compilar con `-lm`.

### Funciones de redondeo

```c
double ceil(double x)   // Redondeo hacia +∞: ceil(3.2)=4, ceil(-3.2)=-3
double floor(double x)  // Redondeo hacia -∞: floor(3.9)=3, floor(-3.9)=-4
double round(double x)  // Redondeo al entero más cercano (C99)
double trunc(double x)  // Trunca hacia 0 (C99)
```

### Funciones de potencia y logaritmo

```c
double sqrt(double x)         // √x
double cbrt(double x)         // ∛x (raíz cúbica, C99)
double pow(double x, double y)// x^y
double exp(double x)          // e^x
double exp2(double x)         // 2^x (C99)
double log(double x)          // ln(x) (logaritmo natural)
double log10(double x)        // log₁₀(x)
double log2(double x)         // log₂(x) (C99)
```

### Funciones trigonométricas

Trabajan en **radianes** (no grados):

```c
double sin(double x), cos(double x), tan(double x)
double asin(double x), acos(double x), atan(double x)
double atan2(double y, double x)  // Ángulo del vector (x,y) en [-π, π]
```

Conversión: `radianes = grados * M_PI / 180.0`

### Funciones hiperbólicas

```c
double sinh(double x), cosh(double x), tanh(double x)
```

### Funciones de valor absoluto

```c
int    abs(int x)         // <stdlib.h>
long   labs(long x)       // <stdlib.h>
double fabs(double x)     // <math.h>
```

### Funciones de mínimo y máximo (C99)

```c
double fmax(double x, double y)  // Mayor de los dos
double fmin(double x, double y)  // Menor de los dos
double fdim(double x, double y)  // max(x-y, 0)
```

### Funciones de clasificación de flotantes (C99)

```c
#include <math.h>
isnan(x)      // ¿Es NaN (Not a Number)?
isinf(x)      // ¿Es infinito?
isfinite(x)   // ¿Es finito (no NaN, no infinito)?
isnormal(x)   // ¿Es normal (no cero, no subnormal, no NaN, no infinito)?
```

```c
double cero = 0.0;
double inf_pos = 1.0 / cero;      // +∞
double nan_val = 0.0 / cero;      // NaN

printf("isinf(1/0): %d\n", isinf(inf_pos));  // 1
printf("isnan(0/0): %d\n", isnan(nan_val));  // 1
```

### Constantes matemáticas (extensiones GNU)

```c
#define _USE_MATH_DEFINES  /* Windows */
#include <math.h>
// M_PI, M_E, M_SQRT2, M_LN2, M_LOG2E disponibles en GCC
```

O definirlas manualmente:
```c
#define PI   3.14159265358979323846
#define E    2.71828182845904523536
#define SQRT2 1.41421356237309504880
```

## Tipos de datos para caracteres: locale

Las funciones de `<ctype.h>` dependen del **locale** (configuración regional). Con el locale por defecto (`"C"` o `"POSIX"`), solo reconocen ASCII. Para soporte de caracteres internacionales, ver capítulo 25.
