# Capítulo 14 — The Preprocessor

## ¿Qué es el preprocessor?

El **preprocessor** (preprocesador) es un paso que ocurre **antes** de la compilación propiamente dicha. Procesa el código fuente línea por línea, ejecutando **directives** (directivas) que comienzan con `#`. Su salida es el código expandido que el compilador recibe.

## `#include`

Incluye el contenido de otro archivo en el punto de la directiva:

```c
#include <stdio.h>    // Busca en los directorios del sistema
#include "mi_header.h" // Busca primero en el directorio actual
```

Se pueden incluir archivos de sistema o propios. La convención es:
- `<nombre.h>` — headers del sistema o de libraries externas
- `"nombre.h"` — headers propios del proyecto

## `#define` — Macros

### Macros simples (object-like macros)

```c
#define MAX_SIZE 100
#define PI 3.14159
#define TRUE 1
#define FALSE 0
```

El preprocessor reemplaza textualmente cada ocurrencia de `MAX_SIZE` por `100` antes de compilar. No hay verificación de tipos.

### Macros con parámetros (function-like macros)

```c
#define CUADRADO(x) ((x) * (x))
#define MAX(a, b)   ((a) > (b) ? (a) : (b))
#define ABS(x)      ((x) >= 0 ? (x) : -(x))
```

**Regla crítica**: rodea cada parámetro con paréntesis y rodea la macro completa con paréntesis. Sin esto:

```c
#define MAL_CUADRADO(x) x * x
MAL_CUADRADO(3 + 1)  → 3 + 1 * 3 + 1 = 7  (¡no 16!)

#define BIEN_CUADRADO(x) ((x) * (x))
BIEN_CUADRADO(3 + 1) → ((3 + 1) * (3 + 1)) = 16  ✓
```

**Precaución con efectos secundarios**:
```c
int i = 5;
CUADRADO(i++)  → ((i++) * (i++))  // Undefined behavior: i se incrementa dos veces
```

Las macros son texto — se expanden literalmente. Esto es diferente de las funciones.

## Compilación condicional

### `#if`, `#ifdef`, `#ifndef`, `#else`, `#elif`, `#endif`

```c
#ifdef DEBUG
    printf("Valor de x: %d\n", x);  // Solo compila si DEBUG está definido
#endif

#ifndef MAX_SIZE
    #define MAX_SIZE 100
#endif

#if VERSION >= 2
    // Código para versión 2+
#elif VERSION == 1
    // Código para versión 1
#else
    // Fallback
#endif
```

Para activar desde la línea de comandos:
```bash
gcc -DDEBUG -o programa programa.c    # Define DEBUG
gcc -DVERSION=2 -o programa programa.c
```

### Include guards

El uso más importante de `#ifndef` es evitar inclusiones múltiples:

```c
// mi_header.h
#ifndef MI_HEADER_H
#define MI_HEADER_H

// Contenido del header...

#endif
```

Alternativa moderna (no estándar pero universalmente soportada):
```c
#pragma once
```

## Macros predefinidas

El compilador define automáticamente algunas macros útiles:

| Macro        | Contenido                           |
|--------------|-------------------------------------|
| `__FILE__`   | Nombre del archivo fuente (string)  |
| `__LINE__`   | Número de línea actual (int)        |
| `__DATE__`   | Fecha de compilación (string)       |
| `__TIME__`   | Hora de compilación (string)        |
| `__func__`   | Nombre de la función actual (C99)   |

```c
printf("Error en %s, línea %d\n", __FILE__, __LINE__);
```

## `#undef`

Elimina una definición de macro:

```c
#define TEMP 100
// ... uso de TEMP ...
#undef TEMP
// A partir de aquí, TEMP ya no está definido
```

## Operadores del preprocessor

### `#` — Stringification

Convierte un argumento en un string literal:

```c
#define STR(x) #x
printf("%s\n", STR(Hola));  // Imprime: Hola
printf("%s\n", STR(42));    // Imprime: 42
```

### `##` — Token pasting

Concatena dos tokens:

```c
#define CONCAT(a, b) a##b
int CONCAT(mi, Variable) = 5;  // Crea: int miVariable = 5;
```

## `assert` — Debugging

`<assert.h>` define la macro `assert` que verifica una condición en runtime:

```c
#include <assert.h>

int dividir(int a, int b) {
    assert(b != 0);  // Aborta si b es 0 (en modo debug)
    return a / b;
}
```

Se puede desactivar definiendo `NDEBUG` antes de incluir:
```c
#define NDEBUG
#include <assert.h>  // assert ahora no hace nada
```

## Cuándo usar macros vs funciones/const

| Situación                        | Preferir          |
|----------------------------------|-------------------|
| Constante numérica               | `const` o `enum`  |
| Lógica reutilizable              | Función           |
| Necesitas que funcione con varios tipos | Macro (con cuidado) |
| Compilación condicional          | `#if`/`#ifdef`    |
| Include guards                   | `#ifndef` o `#pragma once` |
