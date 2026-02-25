# Capítulo 15 — Writing Large Programs

## Por qué dividir el código

A medida que un programa crece, mantenerlo en un solo archivo se vuelve impráctico:
- Cada cambio requiere recompilar todo
- Es difícil navegar y encontrar código
- Dificulta el trabajo en equipo
- Los módulos no pueden reutilizarse

La solución es dividir el código en **múltiples archivos fuente** (`.c`) con sus correspondientes **header files** (`.h`).

## Estructura de un proyecto multi-archivo

```
proyecto/
├── Makefile           # Script de compilación
├── include/           # Headers públicos
│   ├── pila.h
│   └── utilidades.h
└── src/               # Código fuente
    ├── main.c
    ├── pila.c
    └── utilidades.c
```

## Header files (archivos de cabecera)

Un header file define la **interfaz pública** de un módulo: lo que otros archivos pueden usar. Debe contener:

- Prototipos de funciones públicas
- Definiciones de tipos (`typedef`, `struct`, `enum`)
- Constantes (`#define`, `const`, `enum`)
- **No debe** contener definiciones de funciones ni variables globales (solo `extern` declarations)

```c
// pila.h
#ifndef PILA_H
#define PILA_H

#define PILA_MAX 100

typedef struct {
    int datos[PILA_MAX];
    int tope;
} Pila;

void pila_init(Pila *p);
int  pila_push(Pila *p, int valor);
int  pila_pop(Pila *p, int *valor);
int  pila_vacia(const Pila *p);

#endif
```

## Archivos de implementación

El `.c` implementa lo declarado en el `.h`:

```c
// pila.c
#include "pila.h"

void pila_init(Pila *p) {
    p->tope = -1;
}

int pila_push(Pila *p, int valor) {
    if (p->tope >= PILA_MAX - 1) return 0;  // Llena
    p->datos[++p->tope] = valor;
    return 1;
}

int pila_pop(Pila *p, int *valor) {
    if (pila_vacia(p)) return 0;  // Vacía
    *valor = p->datos[p->tope--];
    return 1;
}

int pila_vacia(const Pila *p) {
    return p->tope == -1;
}
```

## Linkage (enlazado)

Cada archivo `.c` se compila de forma **independiente** produciendo un archivo objeto (`.o`). El **linker** luego los une en el ejecutable final:

```bash
gcc -c pila.c -o pila.o         # Compila sin linkear
gcc -c main.c -o main.o
gcc main.o pila.o -o programa   # Linkea
```

Gracias a esto, si solo cambias `pila.c`, solo recompilas ese archivo.

## Makefile

Un Makefile automatiza la compilación:

```makefile
CC = gcc
CFLAGS = -Wall -Wextra -std=c99

programa: main.o pila.o
	$(CC) $(CFLAGS) -o programa main.o pila.o

main.o: main.c pila.h
	$(CC) $(CFLAGS) -c main.c

pila.o: pila.c pila.h
	$(CC) $(CFLAGS) -c pila.c

clean:
	rm -f *.o programa
```

Uso: `make` compila, `make clean` limpia.

## `extern` y variables globales compartidas

Para compartir una variable global entre archivos:

```c
// config.c — Define la variable
int modo_debug = 0;

// config.h — Declara la variable (sin definir)
extern int modo_debug;

// main.c
#include "config.h"
if (modo_debug) printf("Debug activo\n");
```

**Regla**: define la variable en exactamente un `.c`. Declárale con `extern` en el header.

## `static` para encapsulación

Las funciones y variables `static` en un archivo `.c` son privadas — no accesibles desde otros archivos:

```c
// pila.c
static int validar_indice(int i) { ... }  // Función auxiliar privada
static int capacidad_actual = PILA_MAX;    // Variable interna
```

Esto es el equivalente C de `private` en lenguajes OO.

## Errores comunes en proyectos multi-archivo

| Error | Causa | Solución |
|-------|-------|----------|
| `undefined reference` | Función no encontrada por el linker | Asegúrate de incluir todos los `.c` al compilar |
| `multiple definition` | Variable global definida en un header | Mover la definición al `.c`, usar `extern` en el `.h` |
| `redefinition of struct` | Header incluido dos veces | Usar include guards |
| Cambio no detectado | Makefile no actualizado | Agregar dependencias correctas al Makefile |
