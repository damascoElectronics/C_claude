# Capítulo 10 — Program Organization

## Variables locales vs globales

### Variables locales (automatic variables)

Declaradas dentro de una función. Existen solo mientras la función se ejecuta:

- Almacenadas en el **stack**
- No se inicializan automáticamente (tienen valores basura)
- Privadas a la función — no accesibles desde fuera

```c
void funcion(void) {
    int local = 10;  // Solo existe durante esta llamada
}
```

### Variables globales (external variables)

Declaradas fuera de cualquier función. Existen durante toda la vida del programa:

- Almacenadas en la sección de datos del programa
- Se inicializan a cero automáticamente
- Accesibles desde cualquier función (en el mismo archivo o en otros con `extern`)

```c
int contador = 0;  // Variable global

void incrementar(void) {
    contador++;  // Modifica la global
}
```

**Cuándo usarlas**: las globales facilitan compartir datos entre funciones, pero dificultan entender el flujo del programa y pueden causar bugs difíciles de rastrear. Úsalas con moderación; prefiere pasar datos como argumentos.

## Storage classes (clases de almacenamiento)

La **storage class** determina dónde se almacena una variable, cuánto vive y quién puede accederla:

| Clase    | Dónde     | Lifetime      | Visibilidad        |
|----------|-----------|---------------|--------------------|
| `auto`   | Stack     | Función       | Local a la función |
| `static` | Data seg. | Programa      | Local a la función (o al archivo) |
| `extern` | Data seg. | Programa      | Global (entre archivos) |
| `register`| Registro | Función       | Local a la función |

`auto` es el default para variables locales (raramente se escribe explícitamente).
`register` es solo una sugerencia al compilador, hoy en día casi nunca se usa.

## La keyword `static`

`static` tiene dos usos diferentes:

### 1. Variables estáticas locales
Persisten entre llamadas a la función, pero son visibles solo dentro de ella:

```c
void contador(void) {
    static int n = 0;  // Inicializada una sola vez
    printf("%d\n", ++n);
}
```

### 2. Funciones y variables estáticas globales
Limitan la visibilidad al archivo actual (**internal linkage**):

```c
// archivo.c
static int privado = 0;  // Solo visible en este archivo
static void helper(void) { ... }  // Solo visible en este archivo
```

Esto es útil para encapsular detalles de implementación.

## Organización en múltiples archivos

Para programas grandes, es mejor dividir el código en varios archivos:

```
proyecto/
├── main.c        # Función main
├── operaciones.c # Implementación
└── operaciones.h # Declaraciones (interfaz pública)
```

**Header file** (`operaciones.h`):
```c
#ifndef OPERACIONES_H    // Include guard: evita inclusión doble
#define OPERACIONES_H

int suma(int a, int b);
int resta(int a, int b);
double promedio(int arr[], int n);

#endif
```

**Implementación** (`operaciones.c`):
```c
#include "operaciones.h"

int suma(int a, int b) { return a + b; }
int resta(int a, int b) { return a - b; }
```

**Main** (`main.c`):
```c
#include <stdio.h>
#include "operaciones.h"

int main(void) {
    printf("%d\n", suma(3, 4));
    return 0;
}
```

**Compilación**:
```bash
gcc -Wall -std=c99 -o programa main.c operaciones.c
```

## Include guards

Para evitar que un header se incluya más de una vez en la misma unidad de compilación:

```c
#ifndef NOMBRE_H
#define NOMBRE_H

// Contenido del header

#endif
```

Alternativamente, muchos compiladores modernos soportan:
```c
#pragma once
```

## La keyword `extern`

Para acceder a una variable global definida en otro archivo:

```c
// archivo1.c
int total = 0;  // Definición

// archivo2.c
extern int total;  // Declaración: dice "total existe en otro archivo"
// Ahora puedo usar total aquí
```

## Scope (alcance)

El **scope** define desde dónde es visible una variable:

- **File scope**: declarada fuera de funciones — visible en todo el archivo
- **Block scope**: declarada dentro de `{}` — visible solo en ese bloque
- **Function prototype scope**: parámetros en el prototipo

Una variable de block scope puede **ocultar** (shadow) una de file scope con el mismo nombre — esto es legal pero confuso:

```c
int x = 10;  // File scope

void funcion(void) {
    int x = 20;  // Block scope: oculta la x global
    printf("%d\n", x);  // Imprime 20
}
```
