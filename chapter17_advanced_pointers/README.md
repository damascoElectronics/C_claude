# Capítulo 17 — Advanced Uses of Pointers

## Memoria dinámica

Hasta ahora, todas las variables se almacenaban en el **stack** (tamaño fijo, determinado en compile-time). La **memoria dinámica** (heap) permite reservar memoria en runtime, de tamaño variable.

### `malloc` — Memory allocation

```c
#include <stdlib.h>

int *p = malloc(n * sizeof(int));  // Reserva espacio para n enteros
if (p == NULL) {
    // malloc falló (sin memoria)
    fprintf(stderr, "Error: malloc falló\n");
    exit(EXIT_FAILURE);
}
```

`malloc` retorna `void *` (o `NULL` si falla). No inicializa la memoria — puede contener basura.

### `calloc` — Cleared allocation

```c
int *p = calloc(n, sizeof(int));  // Reserva y INICIALIZA a cero
```

### `realloc` — Resize allocation

```c
p = realloc(p, nuevo_n * sizeof(int));  // Cambia el tamaño
if (p == NULL) { ... }  // El puntero original puede perderse si falla
```

**Patrón seguro**:
```c
int *tmp = realloc(p, nuevo_n * sizeof(int));
if (tmp == NULL) {
    free(p);  // Libera el original si realloc falla
    return NULL;
}
p = tmp;
```

### `free` — Liberar memoria

```c
free(p);     // Devuelve la memoria al sistema
p = NULL;    // Buena práctica: evitar dangling pointer
```

**Reglas**:
- Cada `malloc`/`calloc`/`realloc` debe tener su `free` correspondiente
- No hagas `free` de la misma memoria dos veces (double free → undefined behavior)
- No uses un puntero después de hacer `free` (dangling pointer)
- No hagas `free` de punteros que no vienen de `malloc`

## Arrays dinámicos

```c
int n;
printf("Tamaño: ");
scanf("%d", &n);

int *arr = malloc(n * sizeof(int));
if (arr == NULL) { ... }

for (int i = 0; i < n; i++) {
    arr[i] = i * 2;
}

// Usar arr como array normal...

free(arr);  // ¡No olvidar!
arr = NULL;
```

## Strings dinámicos

```c
#include <string.h>

const char *fuente = "Hola Mundo";
size_t len = strlen(fuente);

char *copia = malloc(len + 1);  // +1 para el '\0'
if (copia == NULL) { ... }
strcpy(copia, fuente);

printf("%s\n", copia);
free(copia);
```

## Linked lists (listas enlazadas)

El uso más clásico de la memoria dinámica es implementar estructuras de datos como listas enlazadas:

```c
typedef struct Nodo {
    int dato;
    struct Nodo *siguiente;  // Puntero al siguiente nodo
} Nodo;

// Crear un nodo nuevo
Nodo *crear_nodo(int dato) {
    Nodo *n = malloc(sizeof(Nodo));
    if (n == NULL) return NULL;
    n->dato = dato;
    n->siguiente = NULL;
    return n;
}

// Insertar al frente de la lista
Nodo *insertar_frente(Nodo *lista, int dato) {
    Nodo *nuevo = crear_nodo(dato);
    if (nuevo == NULL) return lista;
    nuevo->siguiente = lista;
    return nuevo;
}

// Liberar toda la lista
void liberar_lista(Nodo *lista) {
    while (lista != NULL) {
        Nodo *siguiente = lista->siguiente;
        free(lista);
        lista = siguiente;
    }
}
```

## Memory leaks

Un **memory leak** ocurre cuando se reserva memoria con `malloc` y nunca se libera. En programas cortos no es crítico (el OS recupera la memoria al terminar), pero en daemons o servidores de larga ejecución puede agotar la RAM.

Herramientas para detectar leaks:
```bash
valgrind --leak-check=full ./programa     # Linux
```

## Punteros a funciones avanzados

Los punteros a funciones permiten implementar callbacks y despacho dinámico:

```c
// Tipo de función comparadora (para qsort)
typedef int (*Comparador)(const void *, const void *);

int cmp_enteros(const void *a, const void *b) {
    return (*(int *)a) - (*(int *)b);
}

int arr[] = {5, 2, 8, 1, 9, 3};
qsort(arr, 6, sizeof(int), cmp_enteros);
```

`qsort` de `<stdlib.h>` ordena cualquier array usando un comparador que tú provees.

## Restricciones del qualifier `restrict` (C99)

`restrict` es una promesa al compilador de que dos punteros no apuntan a la misma memoria, permitiendo optimizaciones:

```c
void copiar(int * restrict destino, const int * restrict fuente, int n) {
    for (int i = 0; i < n; i++) {
        destino[i] = fuente[i];
    }
}
```

Si la promesa se rompe (los punteros se solapan), el comportamiento es undefined.
