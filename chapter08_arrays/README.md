# Capítulo 8 — Arrays

## Qué es un array

Un **array** es una colección de elementos del **mismo tipo** almacenados en posiciones de memoria contiguas. Se accede a cada elemento mediante un índice que empieza en **0**:

```c
int numeros[5];           // Array de 5 enteros
numeros[0] = 10;          // Primer elemento
numeros[4] = 50;          // Último elemento
```

## Declaración e inicialización

```c
// Declaración sin inicialización (valores indefinidos)
int arr[5];

// Inicialización completa
int arr[5] = {10, 20, 30, 40, 50};

// Inicialización parcial (el resto se llena con 0)
int arr[5] = {10, 20};   // arr = {10, 20, 0, 0, 0}

// Tamaño inferido por el compilador
int arr[] = {1, 2, 3, 4, 5};  // arr tiene 5 elementos

// Inicializar todo a cero
int arr[100] = {0};

// Designated initializers (C99)
int dias[7] = {[0] = 31, [1] = 28, [2] = 31};
```

## Acceso a elementos

```c
int arr[5] = {10, 20, 30, 40, 50};

printf("%d\n", arr[0]);   // 10
printf("%d\n", arr[4]);   // 50

// Recorrer con un loop
for (int i = 0; i < 5; i++) {
    printf("%d ", arr[i]);
}
```

**C no verifica límites automáticamente**: acceder a `arr[5]` o `arr[-1]` es **undefined behavior**. El compilador no dará error, pero el programa puede comportarse de forma inesperada o crashear.

## Tamaño de un array

```c
int arr[] = {1, 2, 3, 4, 5};
int n = sizeof(arr) / sizeof(arr[0]);  // n = 5
```

Este truco solo funciona con el array original, **no con punteros**.

## Arrays multidimensionales

```c
// Matriz 3x4
int matriz[3][4];
matriz[0][0] = 1;   // Primera fila, primera columna
matriz[2][3] = 12;  // Tercera fila, cuarta columna

// Inicialización
int m[2][3] = {{1, 2, 3}, {4, 5, 6}};

// Recorrido
for (int i = 0; i < 2; i++) {
    for (int j = 0; j < 3; j++) {
        printf("%d ", m[i][j]);
    }
    printf("\n");
}
```

Los arrays multidimensionales en C se almacenan en **row-major order**: los elementos de la misma fila son contiguos en memoria.

## Arrays y funciones

Cuando pasas un array a una función, en realidad pasas un **puntero al primer elemento**. La función no conoce el tamaño — debes pasarlo explícitamente:

```c
void imprimir(int arr[], int n) {  // Equivalente a: int *arr
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
}

int main(void) {
    int datos[] = {1, 2, 3, 4, 5};
    imprimir(datos, 5);
    return 0;
}
```

Los cambios al array **dentro de la función sí afectan al original** (porque se trabaja con la misma memoria).

## Variable-length arrays (VLA) — C99

C99 permite arrays cuyo tamaño se determina en runtime:

```c
int n;
printf("Tamaño del array: ");
scanf("%d", &n);
int arr[n];  // VLA: tamaño dinámico en el stack
```

**Precaución**: los VLAs viven en el stack, que tiene tamaño limitado. Para arrays grandes, usa `malloc` (capítulo 17). En C11, los VLAs son opcionales.

## Arrays de caracteres (strings)

Los strings en C son arrays de `char` terminados con el carácter nulo `'\0'`:

```c
char nombre[10] = "Hola";
// Internamente: {'H', 'o', 'l', 'a', '\0', ?, ?, ?, ?, ?}

char saludo[] = "Hola Mundo";  // Array de 11 chars (incluye '\0')
```

Las funciones para strings están en `<string.h>` y se verán en el capítulo 13.

## Inicialización vs asignación

```c
int arr[5] = {1, 2, 3, 4, 5};  // OK: inicialización
arr = {6, 7, 8, 9, 10};         // ERROR: no se puede asignar así
arr[0] = 6;                      // OK: asignación elemento a elemento
```

No existe un operador de asignación para arrays completos. Para copiar arrays, se copian elemento a elemento o se usa `memcpy` de `<string.h>`.
