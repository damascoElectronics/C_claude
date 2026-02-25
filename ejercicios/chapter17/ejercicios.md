# Ejercicios — Capítulo 17: Advanced Uses of Pointers

## Ejercicio 17.1 — Array dinámico
Implementa un array dinámico que crezca automáticamente:
```c
typedef struct {
    int *datos;
    int tamanio;
    int capacidad;
} ArrayDin;

ArrayDin *array_crear(void);
void array_destruir(ArrayDin *a);
int  array_push(ArrayDin *a, int valor);    // Crece si es necesario
int  array_pop(ArrayDin *a, int *valor);
int  array_get(const ArrayDin *a, int idx, int *valor);
int  array_set(ArrayDin *a, int idx, int valor);
```
La capacidad inicial es 4 y se duplica cuando se llena.

## Ejercicio 17.2 — Linked list doblemente enlazada
Implementa una lista doblemente enlazada (cada nodo tiene puntero `anterior` y `siguiente`):
- Insertar al inicio
- Insertar al final
- Eliminar por valor
- Recorrer hacia adelante y hacia atrás
- Liberar toda la lista

## Ejercicio 17.3 — Pila con linked list
Implementa una pila (stack) usando una linked list (sin límite fijo de tamaño):
- `push` (inserta al tope)
- `pop` (extrae del tope)
- `peek` (ver el tope sin extraer)
- `is_empty`
- `destroy`

## Ejercicio 17.4 — Cola con linked list
Implementa una cola (queue) con linked list:
- `enqueue` (inserta al final)
- `dequeue` (extrae del frente)
- `is_empty`
- `destroy`

## Ejercicio 17.5 — Árbol binario de búsqueda (BST)
Implementa un BST simple:
- Insertar valor
- Buscar valor
- Recorrido inorden (imprime valores en orden)
- Liberar el árbol

## Ejercicio 17.6 — Detector de memory leaks
Escribe un programa con al menos 3 memory leaks intencionales. Luego usa `valgrind` (en Linux) para detectarlos:
```bash
valgrind --leak-check=full ./mi_programa
```
¿Qué información muestra valgrind? ¿Puede identificar exactamente dónde está el leak?

## Ejercicio 17.7 — qsort con comparadores
Usa `qsort` para ordenar:
- Un array de enteros (ascendente y descendente)
- Un array de strings (lexicográficamente)
- Un array de structs `Persona` (por edad, luego por nombre)
