# Capítulo 21 — The Standard Library

## ¿Qué es la Standard Library?

La **C Standard Library** es un conjunto de funciones, tipos y macros disponibles en cualquier implementación conforme al estándar. No es parte del lenguaje en sí — son funciones externas que el linker une a tu programa. Se accede a ellas mediante headers (`.h`).

## Organización de la Standard Library (C99)

| Header            | Contenido principal                              |
|-------------------|--------------------------------------------------|
| `<stdio.h>`       | I/O estándar: `printf`, `scanf`, `fopen`, etc.  |
| `<stdlib.h>`      | Utilidades: `malloc`, `free`, `exit`, `qsort`   |
| `<string.h>`      | Strings y memoria: `strcpy`, `strlen`, `memcpy` |
| `<math.h>`        | Funciones matemáticas: `sqrt`, `sin`, `pow`     |
| `<ctype.h>`       | Clasificación de caracteres: `isdigit`, `toupper`|
| `<time.h>`        | Tiempo y fecha: `time`, `clock`, `strftime`     |
| `<assert.h>`      | Aserciones de debugging: `assert`               |
| `<limits.h>`      | Límites de tipos enteros: `INT_MAX`, `CHAR_MIN` |
| `<float.h>`       | Límites de tipos flotantes: `FLT_MAX`, `DBL_EPSILON`|
| `<stdint.h>`      | Tipos de tamaño exacto: `int32_t`, `uint64_t`   |
| `<stdbool.h>`     | Tipo `bool`, `true`, `false`                    |
| `<stddef.h>`      | `size_t`, `ptrdiff_t`, `NULL`                   |
| `<errno.h>`       | Códigos de error: `errno`, `ENOENT`, `EINVAL`   |
| `<signal.h>`      | Manejo de señales                               |
| `<setjmp.h>`      | Saltos no locales: `setjmp`, `longjmp`          |

## `<stdlib.h>` — Utilidades generales

### Conversión de strings a números

```c
#include <stdlib.h>

int    atoi("42");          // String → int (no detecta errores)
long   atol("100000");      // String → long
double atof("3.14");        // String → double

// Versiones robustas (C99): detectan errores y el fin de conversión
char *end;
long   n = strtol("42abc", &end, 10);  // end apunta a "abc"
double d = strtod("3.14xyz", &end);
```

### Control del proceso

```c
exit(EXIT_SUCCESS);   // Termina con código 0
exit(EXIT_FAILURE);   // Termina con código 1 (o el que definas)
abort();              // Termina anormalmente (genera SIGABRT)
atexit(mi_funcion);   // Registra función a llamar al terminar
```

### Números aleatorios

```c
#include <stdlib.h>
#include <time.h>

srand(time(NULL));           // Inicializar semilla (una vez al inicio)
int r = rand();              // Número pseudoaleatorio [0, RAND_MAX]
int dado = rand() % 6 + 1;  // Número en [1, 6]
```

**Precaución**: `rand` no es criptográficamente seguro. Para aplicaciones de seguridad usa `/dev/urandom` o funciones específicas del OS.

### Búsqueda y ordenamiento

```c
// Ordenar array con función comparadora personalizada
int cmp(const void *a, const void *b) {
    return (*(int *)a) - (*(int *)b);
}
qsort(arr, n, sizeof(int), cmp);

// Búsqueda binaria en array ordenado
int *found = bsearch(&clave, arr, n, sizeof(int), cmp);
```

## `<math.h>` — Funciones matemáticas

Compilar con `-lm`:

```c
#include <math.h>

sqrt(x)          // Raíz cuadrada
pow(x, y)        // x^y
fabs(x)          // Valor absoluto de double
ceil(x)          // Redondeo hacia arriba
floor(x)         // Redondeo hacia abajo
round(x)         // Redondeo al más cercano (C99)
sin(x), cos(x), tan(x)   // Trigonométricas (en radianes)
exp(x)           // e^x
log(x)           // ln(x)
log10(x)         // log₁₀(x)
```

Constantes matemáticas (con `_GNU_SOURCE` o definidas manualmente):
```c
#define M_PI    3.14159265358979323846
#define M_E     2.71828182845904523536
```

## `<time.h>` — Tiempo

```c
#include <time.h>

time_t now = time(NULL);         // Segundos desde epoch (1970-01-01)
clock_t start = clock();         // Tiempo de CPU al inicio
// ... código a medir ...
clock_t end = clock();
double segundos = (double)(end - start) / CLOCKS_PER_SEC;

// Formatear fecha/hora
struct tm *tm_info = localtime(&now);
char buf[64];
strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tm_info);
printf("Ahora: %s\n", buf);
```

## `<errno.h>` — Manejo de errores del sistema

Muchas funciones de la library establecen `errno` cuando fallan:

```c
#include <errno.h>
#include <string.h>

FILE *f = fopen("no_existe.txt", "r");
if (f == NULL) {
    printf("Error %d: %s\n", errno, strerror(errno));
    // o simplemente:
    perror("fopen falló");
}
```

## Funciones que deben evitarse (obsoletas o inseguras)

| Función     | Problema                | Alternativa        |
|-------------|-------------------------|--------------------|
| `gets`      | Buffer overflow (eliminada C11) | `fgets`  |
| `strcpy`    | Sin límite de tamaño    | `strncpy` + terminación manual |
| `sprintf`   | Sin límite              | `snprintf`         |
| `atoi`      | Sin manejo de errores   | `strtol`           |
| `rand`      | Calidad baja            | Mejor PRNG o `/dev/urandom` |
