# Capítulo 2 — Fundamentos de C

## Variables y tipos básicos

En C, toda variable debe **declararse** antes de usarse. Una declaración especifica el tipo y el nombre de la variable:

```c
int edad;          // Declara una variable entera
float temperatura; // Declara un número de punto flotante
char inicial;      // Declara un carácter
```

Se puede declarar e inicializar en la misma línea:

```c
int edad = 25;
float pi = 3.14159f;
char letra = 'A';
```

## Tipos de datos fundamentales

| Tipo      | Tamaño típico | Rango aproximado              | Uso principal         |
|-----------|---------------|-------------------------------|-----------------------|
| `char`    | 1 byte        | -128 a 127 (o 0 a 255)       | Caracteres            |
| `int`     | 4 bytes       | -2,147,483,648 a 2,147,483,647| Enteros               |
| `float`   | 4 bytes       | ±3.4 × 10⁻³⁸ a ±3.4 × 10³⁸  | Decimales (precisión simple) |
| `double`  | 8 bytes       | ±1.7 × 10⁻³⁰⁸ a ±1.7 × 10³⁰⁸| Decimales (precisión doble) |

> Los tamaños **no están garantizados** por el estándar y varían según la plataforma y compilador. Para tamaños exactos, usa `<stdint.h>` (C99): `int32_t`, `uint64_t`, etc.

## Naming conventions (convenciones de nombres)

- Los nombres de variables solo pueden contener letras, dígitos y `_`
- No pueden empezar con un dígito
- Son **case-sensitive**: `edad`, `Edad` y `EDAD` son variables distintas
- No pueden ser keywords del lenguaje

Convención habitual: `snake_case` para variables y funciones, `UPPER_CASE` para constantes.

## Constantes

### Constantes literales
```c
42        // integer constant
3.14      // floating-point constant (double por defecto)
3.14f     // floating-point constant (float)
'A'       // character constant (valor ASCII 65)
"Hola"    // string literal (no es un tipo char, es un array)
```

### Constantes simbólicas con `#define`
```c
#define MAX_SIZE 100
#define PI 3.14159
```
El preprocessor reemplaza `MAX_SIZE` por `100` en todo el código antes de compilar.

### Constantes con `const`
```c
const int MAX_SIZE = 100;
const double PI = 3.14159;
```
`const` le dice al compilador que la variable no debe modificarse. Es preferible a `#define` porque es type-safe.

## Operadores aritméticos

| Operador | Operación       | Ejemplo       |
|----------|-----------------|---------------|
| `+`      | Suma            | `a + b`       |
| `-`      | Resta           | `a - b`       |
| `*`      | Multiplicación  | `a * b`       |
| `/`      | División        | `a / b`       |
| `%`      | Módulo (resto)  | `a % b`       |

**División entera**: cuando ambos operandos son `int`, `/` hace división entera:
```c
7 / 2   → 3   (no 3.5)
7 % 2   → 1
```

## Scanf: leyendo datos del usuario

`scanf` lee datos desde el standard input siguiendo un **format string**:

```c
int n;
scanf("%d", &n);  // Lee un entero y lo guarda en n
```

El `&` (address-of operator) pasa la **dirección de memoria** de la variable para que `scanf` pueda escribir en ella. Sin `&`, el programa tiene comportamiento indefinido.

### Format specifiers principales

| Specifier | Tipo          |
|-----------|---------------|
| `%d`      | `int`         |
| `%f`      | `float`       |
| `%lf`     | `double`      |
| `%c`      | `char`        |
| `%s`      | string (char array)|

## Printf: mostrando datos

```c
int edad = 25;
float altura = 1.75f;
printf("Edad: %d, Altura: %.2f metros\n", edad, altura);
// Output: Edad: 25, Altura: 1.75 metros
```

El `%.2f` indica 2 decimales. Otros modificadores de formato:
- `%5d` — ancho mínimo de 5 caracteres
- `%-5d` — alineado a la izquierda
- `%05d` — relleno con ceros

## Comentarios

```c
// Comentario de una línea (C99)

/* Comentario
   de múltiples
   líneas (C89 y C99) */
```

Nunca anides comentarios de bloque — el primero `*/` que encuentre cerrará el comentario.
