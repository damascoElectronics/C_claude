# Capítulo 26 — Miscellaneous Library Functions

## `<stdarg.h>` — Funciones variádicas

Permiten crear funciones que aceptan un número variable de argumentos (como `printf`):

```c
#include <stdarg.h>

double sumar(int count, ...) {
    va_list args;
    va_start(args, count);  // Inicializa la lista, count es el último param fijo

    double total = 0;
    for (int i = 0; i < count; i++) {
        total += va_arg(args, double);  // Lee el siguiente argumento
    }

    va_end(args);  // Limpia la lista
    return total;
}

// Uso:
double s = sumar(3, 1.0, 2.0, 3.0);  // s = 6.0
```

**Reglas**:
- Debe haber al menos un parámetro fijo antes de `...`
- `va_arg` debe saber el tipo — no hay información de tipo en runtime
- Si lees el tipo equivocado, el comportamiento es undefined
- Siempre llama `va_end` antes de retornar

### Implementar un `printf` simplificado

```c
int mi_printf(const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    int r = vprintf(fmt, args);  // vprintf acepta va_list
    va_end(args);
    return r;
}
```

Las variantes `v*` de las funciones de I/O aceptan `va_list`: `vprintf`, `vfprintf`, `vsprintf`, `vsnprintf`.

## `<signal.h>` — Manejo de señales

Las señales son notificaciones asíncronas enviadas al proceso por el OS o por otros procesos:

```c
#include <signal.h>

void manejador_sigint(int sig) {
    printf("\nRecibí señal %d (Ctrl+C)\n", sig);
    exit(EXIT_SUCCESS);
}

int main(void) {
    signal(SIGINT, manejador_sigint);  // Registrar manejador
    while (1) {
        printf("Trabajando...\n");
        // ...
    }
    return 0;
}
```

### Señales estándar de C

| Señal    | Causa habitual                          |
|----------|-----------------------------------------|
| `SIGABRT`| `abort()` llamado                       |
| `SIGFPE` | Error aritmético (división por cero)    |
| `SIGILL` | Instrucción ilegal                      |
| `SIGINT` | Interrupción (Ctrl+C)                   |
| `SIGSEGV`| Acceso a memoria inválido               |
| `SIGTERM`| Solicitud de terminación                |

`signal(SIGNUM, SIG_DFL)` restaura el comportamiento por defecto.
`signal(SIGNUM, SIG_IGN)` ignora la señal.

**Precaución**: los manejadores de señal deben ser muy simples — evita llamar funciones no-async-signal-safe como `printf`. Para sistemas serios, usa `sigaction` (POSIX).

## `<setjmp.h>` — Saltos no locales

```c
#include <setjmp.h>

jmp_buf env;

void funcion_anidada(void) {
    longjmp(env, 42);   // Salta de vuelta a setjmp con valor 42
}

int main(void) {
    int valor = setjmp(env);
    if (valor == 0) {
        printf("Primera vez (valor=0)\n");
        funcion_anidada();
    } else {
        printf("Retornó con valor=%d\n", valor);
    }
    return 0;
}
```

Útil para manejo de errores en código profundamente anidado, pero complica el flujo del programa. Úsalo con precaución.

## `<stddef.h>` — Tipos fundamentales

```c
#include <stddef.h>

size_t     // Tipo sin signo para tamaños (resultado de sizeof)
ptrdiff_t  // Tipo con signo para diferencia de punteros
NULL       // Puntero nulo
offsetof(type, member)  // Offset de un miembro de struct en bytes
```

```c
typedef struct {
    char a;
    int  b;
    double c;
} MiStruct;

printf("offset de b: %zu\n", offsetof(MiStruct, b));  // Típicamente 4
printf("offset de c: %zu\n", offsetof(MiStruct, c));  // Típicamente 8
```

`offsetof` es útil para serialización o para entender el layout de memoria.

## `<string.h>` — Funciones de memoria adicionales

Además de las funciones de string vistas en el capítulo 13:

```c
// Comparación de bloques de memoria
memcmp(p1, p2, n)   // Compara n bytes: retorna <0, 0, o >0

// Búsqueda en bloque de memoria
memchr(ptr, c, n)   // Primer byte con valor c en los n bytes desde ptr

// Mover memoria (seguro para solapamiento)
memmove(dst, src, n) // Como memcpy pero seguro si src y dst se solapan
```

```c
int a[] = {1, 2, 3, 4, 5};
int b[] = {1, 2, 3, 4, 5};
if (memcmp(a, b, sizeof(a)) == 0) printf("Arrays iguales\n");

// memmove es seguro para solapamiento:
memmove(a + 1, a, 4 * sizeof(int));  // Shift del array a la derecha
```

## `<stdlib.h>` — Funciones adicionales

```c
// Terminar el programa
exit(status)    // Llama funciones de atexit, cierra streams, termina
_Exit(status)   // Termina inmediatamente sin cleanup (C99)
abort()         // Termina anormalmente (SIGABRT)

// Registrar función de cleanup al terminar
atexit(funcion);  // Hasta 32 funciones; se llaman en orden LIFO

// Variables de entorno
char *val = getenv("HOME");   // Obtener variable de entorno
if (val) printf("HOME=%s\n", val);
```
