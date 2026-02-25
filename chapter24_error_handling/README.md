# Capítulo 24 — Error Handling

## El problema del manejo de errores en C

C no tiene excepciones. Cada función que puede fallar debe comunicar el error de alguna manera. Existen varios mecanismos, y los buenos programas combinan varios de ellos.

## Estrategia 1: Código de retorno

La forma más común. La función retorna un valor especial para indicar éxito o fallo:

```c
// Retorna 0 en éxito, código negativo en error
int conectar(const char *host, int puerto) {
    if (host == NULL) return -1;
    // ...conexión...
    return 0;
}

if (conectar("localhost", 8080) != 0) {
    fprintf(stderr, "No se pudo conectar\n");
}
```

Para funciones que retornan punteros, `NULL` indica error:
```c
FILE *f = fopen("archivo.txt", "r");
if (f == NULL) { /* error */ }

int *arr = malloc(n * sizeof(int));
if (arr == NULL) { /* sin memoria */ }
```

## Estrategia 2: `errno` — La variable global de errores

Muchas funciones de la standard library establecen la variable global `errno` cuando fallan. `errno` es de tipo `int` y los valores están definidos en `<errno.h>`:

```c
#include <errno.h>
#include <string.h>

FILE *f = fopen("no_existe.txt", "r");
if (f == NULL) {
    // errno contiene el código de error (ej: ENOENT = 2 en Linux)
    printf("Error %d: %s\n", errno, strerror(errno));
    perror("fopen");  // Imprime "fopen: No such file or directory"
}
```

**Importante**:
- `errno` solo es válido **inmediatamente después** de una función que falla
- Las funciones exitosas no resetean `errno`
- En programas multithreaded, `errno` es thread-local (en implementaciones modernas)

### Códigos de error comunes

| Constante  | Valor típico | Significado               |
|------------|--------------|---------------------------|
| `ENOENT`   | 2            | No such file or directory |
| `EACCES`   | 13           | Permission denied         |
| `ENOMEM`   | 12           | Out of memory             |
| `EINVAL`   | 22           | Invalid argument          |
| `ERANGE`   | 34           | Result too large          |
| `EEXIST`   | 17           | File exists               |

## Estrategia 3: `assert` — Verificación en desarrollo

`assert` verifica precondiciones y aborta si fallan. Se usa durante el desarrollo:

```c
#include <assert.h>

int dividir(int a, int b) {
    assert(b != 0);   // Aborta con mensaje si b == 0
    return a / b;
}
```

Se desactiva con `#define NDEBUG` o `-DNDEBUG` en el compilador (para producción).

**Cuándo usar assert**:
- Para errores de programación (condiciones que NUNCA deberían ocurrir)
- Para verificar precondiciones internas del módulo

**No usar assert**:
- Para validar entrada del usuario (el usuario puede pasar cualquier cosa)
- Para errores que pueden ocurrir en producción (archivo no encontrado, etc.)

## Estrategia 4: `setjmp`/`longjmp` — Saltos no locales

Una forma de simular excepciones en C. Poco usada en código nuevo:

```c
#include <setjmp.h>

jmp_buf punto_retorno;

void funcion_profunda(void) {
    // Si algo sale mal...
    longjmp(punto_retorno, 1);  // Salta de vuelta a setjmp
}

int main(void) {
    if (setjmp(punto_retorno) != 0) {
        printf("Error: retorno desde función profunda\n");
        return EXIT_FAILURE;
    }
    funcion_profunda();
    printf("Todo bien\n");
    return EXIT_SUCCESS;
}
```

**Problema**: los destructores/`free` en el camino no se ejecutan → memory leaks.

## Patrones de manejo de errores

### Patrón "fail-fast" (fallar rápido)

Verificar errores y terminar inmediatamente si algo sale mal:

```c
FILE *f = fopen("datos.txt", "r");
if (f == NULL) {
    perror("No se pudo abrir datos.txt");
    exit(EXIT_FAILURE);
}
```

### Patrón "propagate" (propagar el error)

La función que detecta el error lo retorna al llamador:

```c
typedef enum { OK = 0, ERR_ARCHIVO, ERR_MEMORIA, ERR_FORMATO } Error;

Error procesar_archivo(const char *nombre) {
    FILE *f = fopen(nombre, "r");
    if (f == NULL) return ERR_ARCHIVO;

    char *buf = malloc(1024);
    if (buf == NULL) { fclose(f); return ERR_MEMORIA; }

    // ...procesar...
    free(buf);
    fclose(f);
    return OK;
}
```

### Patrón "cleanup on error" (limpiar en error)

El patrón goto para limpieza de recursos:

```c
Error hacer_tarea(void) {
    FILE *f = NULL;
    char *buf = NULL;
    Error resultado = OK;

    f = fopen("archivo.txt", "r");
    if (f == NULL) { resultado = ERR_ARCHIVO; goto limpieza; }

    buf = malloc(1024);
    if (buf == NULL) { resultado = ERR_MEMORIA; goto limpieza; }

    // ...código principal...

limpieza:
    free(buf);
    if (f) fclose(f);
    return resultado;
}
```

Este es uno de los pocos usos legítimos de `goto` en C moderno.
