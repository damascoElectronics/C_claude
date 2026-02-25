# Capítulo 18 — Declarations

## Anatomía de una declaración

En C, una declaración especifica las propiedades de una o más identificadores. Tiene esta forma general:

```
[storage class] [type qualifiers] type declarators;
```

Ejemplos:
```c
int x;                   // tipo: int
const double PI = 3.14;  // type qualifier: const, tipo: double
static int contador = 0; // storage class: static, tipo: int
extern int global;       // storage class: extern
```

## Type qualifiers

### `const`

Declara que el valor no puede cambiar después de la inicialización:

```c
const int MAX = 100;
MAX = 200;  // Error de compilación

const int *p;       // Puntero a const int (no puedes modificar *p)
int * const p;      // Const pointer a int (no puedes modificar p)
const int * const p; // Ambos const
```

### `volatile`

Le dice al compilador que la variable puede cambiar en cualquier momento (por hardware, otro thread, etc.) y que no debe optimizar los accesos:

```c
volatile int *registro_hardware = (int *)0x4000;
while (*registro_hardware == 0) { /* Espera activa */ }
```

Sin `volatile`, el compilador podría leer el valor una vez y cachear el resultado, ignorando cambios externos.

### `restrict` (C99)

Ya visto en el capítulo anterior: promesa de no aliasing.

## Declaraciones de tipos complejos

### Cómo leer declaraciones complejas

La regla es leer de dentro hacia afuera, dando preferencia a `[]` y `()` sobre `*`:

```c
int *p;                // p es un pointer to int
int *arr[10];          // arr es un array[10] of pointers to int
int (*arr)[10];        // arr es un pointer to array[10] of int
int *f(void);          // f es una function returning pointer to int
int (*f)(void);        // f es un pointer to function returning int
int (*arr[10])(void);  // arr es array[10] of pointers to functions returning int
```

**Truco**: empieza por el nombre, ve a la derecha hasta el `)` o `;`, luego izquierda, luego sube al nivel siguiente.

### `typedef` — Alias de tipos

```c
typedef int Entero;
typedef double Real;
typedef char *String;
typedef int (*Comparador)(const void *, const void *);

Entero x = 5;           // Equivale a: int x = 5
String nombre = "Ana";  // Equivale a: char *nombre = "Ana"
Comparador cmp = strcmp; // Puntero a función
```

`typedef` no crea un nuevo tipo — crea un alias. Es especialmente útil con structs:

```c
typedef struct Nodo {
    int dato;
    struct Nodo *siguiente;  // Debe usar 'struct Nodo' aquí
} Nodo;

Nodo *lista = NULL;  // Sin typedef necesitaríamos: struct Nodo *lista
```

## Inicialización

### Reglas de inicialización automática

- Variables de **file scope** (globales) y **static**: se inicializan a cero automáticamente
- Variables **locales** (auto): **no se inicializan** — tienen valores basura

```c
int global;          // 0 automáticamente
static int s;        // 0 automáticamente

void f(void) {
    int local;       // Valor indeterminado — NO uses sin inicializar
    int init = 0;    // Correctamente inicializada
}
```

### Inicialización de structs y arrays

```c
// Inicialización posicional
int arr[5] = {1, 2, 3, 4, 5};
struct Punto p = {3.0, 4.0};

// Designated initializers (C99) — más seguro y legible
int arr[5] = {[0] = 1, [4] = 5};  // Los demás son 0
struct Punto q = {.x = 3.0, .y = 4.0};
```

## Declaraciones implícitas (peligro)

En C89, usar una función no declarada implica que retorna `int`. En C99 esto es un error. Siempre declara las funciones antes de usarlas (prototipo o definición adelantada).

## `inline` functions (C99)

```c
inline int cuadrado(int x) {
    return x * x;
}
```

El compilador puede insertar el cuerpo de la función en el punto de llamada, eliminando el overhead. Es solo una sugerencia — el compilador puede ignorarla.

## Resumen de storage classes

| Clase      | Scope   | Lifetime  | Linkage  | Inicialización |
|------------|---------|-----------|----------|----------------|
| `auto`     | Bloque  | Función   | Ninguno  | No automática  |
| `static` (local) | Bloque | Programa | Ninguno | Cero automática |
| `static` (global) | Archivo | Programa | Interna | Cero automática |
| `extern`   | Global  | Programa  | Externa  | Cero automática |
| `register` | Bloque  | Función   | Ninguno  | No automática  |
