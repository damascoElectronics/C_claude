# Capítulo 11 — Pointers

## ¿Qué es un pointer?

Un **pointer** (puntero) es una variable que almacena una **dirección de memoria**. En lugar de contener un valor directamente, contiene la ubicación donde está ese valor. Son una de las características más poderosas y distintivas de C.

```
Memoria:
Dirección  Valor
1000       42       ← int x = 42
1004       1000     ← int *p = &x (p apunta a x)
```

## Declaración de punteros

```c
int *p;      // p es un puntero a int
double *q;   // q es un puntero a double
char *r;     // r es un puntero a char
```

La posición del `*` en la declaración no importa (`int* p`, `int * p`, `int *p` son equivalentes), pero conviene escribir `int *p` para que sea claro que `*p` es el int, no `p`.

**Error común**: declarar múltiples punteros en una línea:
```c
int *p, q;   // p es int*, pero q es int (¡no int*!)
int *p, *q;  // Ambos son int*
```

## Operadores de punteros

### `&` — address-of operator
Obtiene la dirección de memoria de una variable:

```c
int x = 42;
int *p = &x;   // p almacena la dirección de x
```

### `*` — dereference operator (indirection)
Accede al valor en la dirección apuntada:

```c
int x = 42;
int *p = &x;
printf("%d\n", *p);  // Imprime 42 (valor de x)
*p = 100;            // Modifica x a través del puntero
printf("%d\n", x);   // Imprime 100
```

## El puntero nulo `NULL`

`NULL` representa un puntero que no apunta a nada (dirección 0). Siempre inicializa los punteros a `NULL` si no tienen un valor inicial:

```c
int *p = NULL;

if (p != NULL) {
    *p = 5;  // Solo desreferencia si no es NULL
}
```

**Desreferenciar NULL es undefined behavior** y típicamente causa un segmentation fault.

## Punteros y funciones: call by reference

Como en C todo se pasa por valor, para que una función modifique una variable del llamador, se pasa un puntero:

```c
void intercambiar(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main(void) {
    int x = 5, y = 10;
    intercambiar(&x, &y);
    printf("x=%d, y=%d\n", x, y);  // x=10, y=5
}
```

## Pointer arithmetic (aritmética de punteros)

Puedes sumar o restar enteros a punteros. El resultado se escala automáticamente por el tamaño del tipo apuntado:

```c
int arr[] = {10, 20, 30, 40, 50};
int *p = arr;         // p apunta a arr[0]

printf("%d\n", *p);   // 10
p++;                  // Avanza un int (4 bytes)
printf("%d\n", *p);   // 20
p += 2;               // Avanza dos ints
printf("%d\n", *p);   // 40
```

Diferencia entre dos punteros del mismo array da el número de elementos entre ellos:
```c
int *inicio = &arr[0];
int *fin    = &arr[4];
ptrdiff_t distancia = fin - inicio;  // 4
```

## Punteros a punteros

Un puntero puede apuntar a otro puntero:

```c
int x = 42;
int *p = &x;
int **pp = &p;  // pp apunta a p, que apunta a x

printf("%d\n", **pp);  // 42 (doble deref)
```

## Punteros `const`

`const` con punteros puede aplicarse al dato apuntado o al puntero mismo:

```c
const int *p = &x;   // No puedes modificar *p (el valor), sí p
int * const p = &x;  // No puedes cambiar p (a qué apunta), sí *p
const int * const p = &x; // Ni el valor ni el puntero
```

Regla: lee de derecha a izquierda. `const int *p` = "p es un pointer to const int".

## `void *` — pointer genérico

Un `void *` puede apuntar a cualquier tipo. Se usa en funciones genéricas como `malloc`, `memcpy`:

```c
void *ptr;
int x = 42;
ptr = &x;  // Asignación sin cast

int *p = (int *)ptr;  // Cast explícito para desreferenciar
printf("%d\n", *p);   // 42
```
