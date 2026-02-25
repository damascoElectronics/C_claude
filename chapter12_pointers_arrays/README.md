# Capítulo 12 — Pointers y Arrays

## La relación entre arrays y punteros

En C, los arrays y los punteros están estrechamente relacionados. Cuando usas el nombre de un array en una expresión (sin `[]` ni `&`), el compilador lo convierte automáticamente en un **puntero al primer elemento**:

```c
int arr[5] = {10, 20, 30, 40, 50};
int *p = arr;   // Equivalente a: int *p = &arr[0]
```

Por tanto, estas formas de acceso son equivalentes:

```c
arr[i]    ←→    *(arr + i)
&arr[i]   ←→    arr + i
```

## Diferencias importantes entre arrays y punteros

Aunque son similares, **NO son lo mismo**:

| Característica       | Array                      | Puntero                  |
|----------------------|----------------------------|--------------------------|
| `sizeof`             | Tamaño total del array     | Tamaño del puntero (8 bytes en 64-bit) |
| Modificable          | No (no puedes reasignar)   | Sí (`p = &otra_var`)     |
| `&arr`               | Puntero al array completo  | Puntero al puntero       |

```c
int arr[5];
int *p = arr;
printf("%zu\n", sizeof(arr));  // 20 (5 * 4 bytes)
printf("%zu\n", sizeof(p));    // 8 (tamaño del puntero en 64-bit)
```

## Usar punteros para recorrer arrays

El acceso por puntero puede ser ligeramente más eficiente (aunque los compiladores modernos optimizan bien ambos):

```c
int arr[] = {1, 2, 3, 4, 5};
int n = 5;

// Por índice (más legible)
for (int i = 0; i < n; i++) {
    printf("%d ", arr[i]);
}

// Por puntero
for (int *p = arr; p < arr + n; p++) {
    printf("%d ", *p);
}
```

## Pasar arrays a funciones

Cuando pasas un array a una función, se convierte en un puntero (decays to pointer). Las tres declaraciones siguientes son equivalentes para parámetros de función:

```c
void f(int arr[], int n)   { ... }
void f(int *arr, int n)    { ... }
void f(int arr[10], int n) { ... }  // El 10 se ignora
```

Por eso siempre debes pasar el tamaño como argumento separado.

## Arrays de punteros

Un array puede contener punteros. El uso más común son los **arrays de strings**:

```c
const char *dias[] = {
    "Lunes", "Martes", "Miércoles",
    "Jueves", "Viernes", "Sábado", "Domingo"
};

printf("%s\n", dias[0]);  // "Lunes"
printf("%c\n", dias[0][0]);  // 'L' (primer char del primer string)
```

Cada `dias[i]` es un `const char *` que apunta al inicio de un string literal.

## Punteros a arrays

A diferencia de los punteros a elementos, un puntero a array apunta al array completo:

```c
int arr[5] = {1, 2, 3, 4, 5};
int (*p)[5] = &arr;  // Puntero a un array de 5 ints

printf("%d\n", (*p)[0]);  // 1
printf("%d\n", (*p)[4]);  // 5
```

Esto se usa principalmente con matrices (arrays 2D) como parámetros de función.

## Matrices y punteros

Una matriz `int m[3][4]` puede pensarse como un array de 3 elementos, donde cada elemento es un array de 4 ints:

```c
int m[3][4] = {{1,2,3,4},{5,6,7,8},{9,10,11,12}};

// Pasar a función
void imprimir_matriz(int filas, int cols, int m[filas][cols]) {
    for (int i = 0; i < filas; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%4d", m[i][j]);
        }
        printf("\n");
    }
}
// Llamar (C99 con VLA-compatible):
imprimir_matriz(3, 4, m);
```

## Pointer to function (punteros a funciones)

Los punteros también pueden apuntar a funciones, permitiendo pasarlas como argumentos:

```c
int suma(int a, int b)  { return a + b; }
int resta(int a, int b) { return a - b; }

int aplicar(int (*op)(int, int), int x, int y) {
    return op(x, y);
}

int main(void) {
    printf("%d\n", aplicar(suma, 5, 3));   // 8
    printf("%d\n", aplicar(resta, 5, 3));  // 2
    return 0;
}
```

La declaración `int (*op)(int, int)` significa: `op` es un puntero a función que toma dos `int` y retorna `int`.
