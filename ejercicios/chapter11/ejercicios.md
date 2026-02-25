# Ejercicios — Capítulo 11: Pointers

## Ejercicio 11.1 — Comprensión básica
Sin ejecutar el código, predice la salida. Luego verifica:
```c
int x = 10, y = 20;
int *p = &x, *q = &y;
*p = 30;
p = q;
*p = 40;
printf("x=%d y=%d\n", x, y);
```

## Ejercicio 11.2 — Divisores con punteros
Escribe `void min_max(int arr[], int n, int *min, int *max)` que encuentre el mínimo y máximo de un array usando punteros para retornar dos valores.

## Ejercicio 11.3 — Suma y producto
Escribe `void suma_producto(int a, int b, int *suma, int *producto)` que calcule la suma y el producto de dos números y los retorne por punteros.

## Ejercicio 11.4 — Aritmética de punteros
Dado `int arr[] = {10, 20, 30, 40, 50}`, usa **solo aritmética de punteros** (sin `arr[i]`) para:
- Imprimir todos los elementos
- Calcular la suma total
- Encontrar el máximo

## Ejercicio 11.5 — Intercambio genérico
Escribe `void swap_int(int *a, int *b)`, `void swap_double(double *a, double *b)` y `void swap_char(char *a, char *b)`. ¿Puedes escribir una sola función usando `void *`? (Pista: necesitas saber el tamaño del tipo).

## Ejercicio 11.6 — Contar caracteres
Escribe `void contar_chars(const char *s, int *letras, int *digitos, int *otros)` que cuente letras, dígitos y otros caracteres en un string. Usa `const char *` porque no modifica el string.

## Ejercicio 11.7 — ¿Puntero válido?
¿Qué está mal en cada fragmento?
```c
// a)
int *p;
*p = 42;

// b)
int *q = NULL;
printf("%d\n", *q);

// c)
int x = 5;
int *r = &x;
free(r);

// d)
int arr[5];
int *s = arr + 10;
printf("%d\n", *s);
```
