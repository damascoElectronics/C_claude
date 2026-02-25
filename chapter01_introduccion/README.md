# Capítulo 1 — Introduciendo C

## ¿Qué es C?

C es un lenguaje de programación de propósito general creado por **Dennis Ritchie** en los Laboratorios Bell entre 1969 y 1973. Nació como evolución del lenguaje B, y se hizo famoso por ser el lenguaje en que se reescribió el sistema operativo **UNIX**. Hoy en día sigue siendo uno de los lenguajes más influyentes y usados en sistemas embebidos, sistemas operativos, compiladores y software de alto rendimiento.

## Características principales

- **Lenguaje de bajo nivel con sintaxis de alto nivel**: C permite manipular memoria directamente (pointers, arrays) mientras mantiene una sintaxis legible y estructurada.
- **Portabilidad**: Un programa C escrito para una plataforma puede compilarse en otra con mínimas modificaciones.
- **Eficiencia**: El código generado es muy cercano al código máquina, con poco overhead.
- **Pequeño núcleo**: El lenguaje en sí tiene pocas keywords; la mayoría de funcionalidades vienen de la **standard library**.
- **Sin garbage collection**: La gestión de memoria es manual, lo que da control pero también responsabilidad al programador.

## Puntos fuertes y débiles

**Fortalezas:**
- Control absoluto sobre hardware y memoria
- Rendimiento predecible
- Portabilidad entre plataformas
- Base para entender lenguajes modernos (C++, Rust, Go)

**Debilidades:**
- Sin comprobación automática de bounds en arrays
- Gestión manual de memoria (riesgo de memory leaks, dangling pointers)
- Sin tipos genéricos nativos
- Fácil cometer errores de seguridad (buffer overflows, etc.)

## El proceso de compilación

Un programa C pasa por varias etapas antes de convertirse en un ejecutable:

```
Código fuente (.c)
       ↓
  Preprocessor       → Expande #include, #define, macros
       ↓
   Compiler          → Traduce C a assembly/código objeto (.o)
       ↓
   Assembler         → Traduce assembly a código máquina
       ↓
    Linker           → Une los .o con las libraries → ejecutable
```

## Estructura de un programa C

Todo programa C necesita al menos una función `main`, que es el punto de entrada:

```c
#include <stdio.h>   // Incluye la standard I/O library

int main(void) {
    printf("Hello, World!\n");
    return 0;        // 0 indica ejecución exitosa
}
```

Elementos clave:
- `#include <stdio.h>` — **preprocessor directive** que incluye la librería de I/O estándar
- `int main(void)` — **function definition**: retorna un `int`, no recibe argumentos
- `printf(...)` — función de la standard library para imprimir en pantalla
- `return 0` — indica al sistema operativo que el programa terminó sin errores
- Cada sentencia termina con `;`
- Los bloques de código se delimitan con `{` `}`

## Compilar y ejecutar

```bash
# Compilar
gcc -Wall -o hello hello.c

# Ejecutar
./hello
```

La flag `-Wall` habilita todos los warnings más comunes — siempre es buena práctica usarla.

## Keywords de C

C tiene 32 keywords reservadas (en C89/C90). No pueden usarse como nombres de variables:

```
auto     break    case     char     const    continue
default  do       double   else     enum     extern
float    for      goto     if       int      long
register return   short    signed   sizeof   static
struct   switch   typedef  union    unsigned void
volatile while
```

C99 agregó: `_Bool`, `_Complex`, `_Imaginary`, `inline`, `restrict`

## Estándares del lenguaje

| Estándar | Año  | Nombre común |
|----------|------|--------------|
| ANSI C   | 1989 | C89 / C90    |
| ISO C    | 1999 | C99          |
| ISO C    | 2011 | C11          |
| ISO C    | 2018 | C18          |
| ISO C    | 2023 | C23          |

Este repositorio usa principalmente **C99**, que es ampliamente soportado y añade mejoras importantes como declaraciones de variables en cualquier punto, `//` comments, y tipos como `bool` e `int64_t`.
