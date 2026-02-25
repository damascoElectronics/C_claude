# Capítulo 7 — Basic Types

## Tipos enteros

C ofrece varios tamaños de enteros. Los calificadores `short`, `long` y `long long` ajustan el tamaño:

| Tipo                | Tamaño mínimo | Rango típico (64-bit)             |
|---------------------|---------------|-----------------------------------|
| `char`              | 1 byte        | -128 a 127                        |
| `unsigned char`     | 1 byte        | 0 a 255                           |
| `short int`         | 2 bytes       | -32,768 a 32,767                  |
| `unsigned short`    | 2 bytes       | 0 a 65,535                        |
| `int`               | 2 bytes*      | -2,147,483,648 a 2,147,483,647    |
| `unsigned int`      | 2 bytes*      | 0 a 4,294,967,295                 |
| `long int`          | 4 bytes       | -2,147,483,648 a 2,147,483,647    |
| `long long int`     | 8 bytes       | ±9.2 × 10¹⁸                      |

*En la práctica, `int` es de 4 bytes en casi todas las plataformas modernas.

El estándar solo garantiza tamaños **mínimos**. Para tamaños exactos, usa `<stdint.h>` (C99):

```c
#include <stdint.h>
int32_t  x;   // Exactamente 32 bits con signo
uint64_t y;   // Exactamente 64 bits sin signo
int8_t   z;   // Exactamente 8 bits con signo
```

## Tipos flotantes

| Tipo          | Tamaño  | Precisión          | Rango aproximado     |
|---------------|---------|--------------------|----------------------|
| `float`       | 4 bytes | ~7 dígitos         | ±3.4 × 10⁻³⁸ a ±3.4 × 10³⁸  |
| `double`      | 8 bytes | ~15 dígitos        | ±1.7 × 10⁻³⁰⁸ a ±1.7 × 10³⁰⁸|
| `long double` | 10-16 b | ~18-19 dígitos     | Varía por plataforma |

**Regla**: usa `double` por defecto. `float` solo cuando necesitas ahorrar memoria en grandes arrays. Las constantes flotantes son `double` por defecto; agrega `f` para `float`: `3.14f`.

### Problemas de precisión

Los flotantes no pueden representar todos los valores exactamente:

```c
printf("%.20f\n", 0.1);   // 0.10000000000000000555...
printf("%d\n", 0.1 + 0.2 == 0.3);  // 0 (¡false!)
```

Para comparar flotantes, usa un epsilon:
```c
#define EPSILON 1e-9
if (fabs(a - b) < EPSILON) { /* son "iguales" */ }
```

## El tipo `char`

`char` almacena un carácter, representado internamente como su código ASCII (un entero). Puede ser `signed` o `unsigned` según la plataforma:

```c
char c = 'A';           // c almacena 65
printf("%c %d\n", c, c); // A 65
c = c + 1;              // c es ahora 'B' (66)
```

### Funciones de clasificación de caracteres (`<ctype.h>`)

```c
#include <ctype.h>
isdigit(c)   // ¿Es dígito?
isalpha(c)   // ¿Es letra?
isalnum(c)   // ¿Es alfanumérico?
isupper(c)   // ¿Es mayúscula?
islower(c)   // ¿Es minúscula?
isspace(c)   // ¿Es espacio/tab/newline?
toupper(c)   // Convierte a mayúscula
tolower(c)   // Convierte a minúscula
```

## El tipo `bool` (C99)

C99 introduce el tipo `_Bool` y el header `<stdbool.h>` que define `bool`, `true` y `false`:

```c
#include <stdbool.h>

bool es_par = (n % 2 == 0);
if (es_par) {
    printf("Es par\n");
}
```

Antes de C99, se simulaba con `int` o `#define`.

## Constantes enteras

Se pueden escribir en distintas bases:

```c
int decimal     = 255;    // Base 10
int octal       = 0377;   // Base 8  (prefijo 0)
int hexadecimal = 0xFF;   // Base 16 (prefijo 0x o 0X)
```

Para `long` y `long long`:
```c
long         x = 100L;
long long    y = 100LL;
unsigned int z = 100U;
unsigned long long w = 100ULL;
```

## Límites de tipos (`<limits.h>` y `<float.h>`)

```c
#include <limits.h>
printf("INT_MAX  = %d\n", INT_MAX);   // 2147483647
printf("INT_MIN  = %d\n", INT_MIN);   // -2147483648
printf("CHAR_MAX = %d\n", CHAR_MAX);  // 127 o 255

#include <float.h>
printf("FLT_MAX  = %g\n", FLT_MAX);   // ~3.4e+38
printf("DBL_MAX  = %g\n", DBL_MAX);   // ~1.8e+308
printf("DBL_EPSILON = %g\n", DBL_EPSILON); // ~2.2e-16
```

## Integer overflow

Cuando un entero con signo excede su rango, el comportamiento es **undefined**. Para sin signo, el overflow hace wrap-around (módulo 2^N):

```c
unsigned char uc = 255;
uc++;  // uc = 0 (wrap-around bien definido)

signed char sc = 127;
sc++;  // Undefined behavior (¡no asumas que es -128!)
```
