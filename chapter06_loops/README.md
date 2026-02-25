# Capítulo 6 — Loops

## El loop `while`

Ejecuta un bloque mientras la condición sea verdadera. La condición se evalúa **antes** de cada iteración:

```c
while (condicion) {
    cuerpo;
}
```

Si la condición es falsa desde el inicio, el cuerpo nunca se ejecuta.

```c
int i = 0;
while (i < 5) {
    printf("%d ", i);
    i++;
}
// Output: 0 1 2 3 4
```

## El loop `do-while`

Similar a `while`, pero la condición se evalúa **después** de cada iteración. El cuerpo se ejecuta **al menos una vez**:

```c
do {
    cuerpo;
} while (condicion);
```

Útil para menús interactivos donde siempre quieres mostrar las opciones al menos una vez:

```c
int opcion;
do {
    printf("1) Nueva partida\n2) Salir\nOpción: ");
    scanf("%d", &opcion);
} while (opcion != 1 && opcion != 2);
```

## El loop `for`

Combina inicialización, condición e incremento en una sola línea. Ideal cuando se conoce el número de iteraciones:

```c
for (inicializacion; condicion; incremento) {
    cuerpo;
}
```

Equivale exactamente a:
```c
inicializacion;
while (condicion) {
    cuerpo;
    incremento;
}
```

Ejemplos:
```c
// Suma del 1 al 100
int suma = 0;
for (int i = 1; i <= 100; i++) {  // Variable i local al loop (C99)
    suma += i;
}

// Cuenta regresiva
for (int i = 10; i >= 0; i--) {
    printf("%d ", i);
}

// Múltiples variables (separadas por coma)
for (int i = 0, j = 10; i < j; i++, j--) {
    printf("i=%d j=%d\n", i, j);
}
```

Cualquiera de las tres partes puede omitirse:
```c
for (;;) {  // Loop infinito (requiere break interno)
    ...
}
```

## Sentencias `break` y `continue`

### `break`
Termina inmediatamente el loop más interno (o el `switch`):
```c
for (int i = 0; i < 100; i++) {
    if (i == 5) break;  // Sale del loop cuando i llega a 5
    printf("%d ", i);
}
// Output: 0 1 2 3 4
```

### `continue`
Salta el resto del cuerpo del loop y pasa a la siguiente iteración:
```c
for (int i = 0; i < 10; i++) {
    if (i % 2 == 0) continue;  // Salta los pares
    printf("%d ", i);
}
// Output: 1 3 5 7 9
```

**Nota**: en un `do-while`, `continue` salta al test de la condición.

## Loops anidados

Se pueden anidar loops de cualquier tipo. Cada `break`/`continue` afecta solo al loop más interno:

```c
for (int i = 1; i <= 3; i++) {
    for (int j = 1; j <= 3; j++) {
        printf("%d*%d=%d  ", i, j, i * j);
    }
    printf("\n");
}
```

## La sentencia `goto`

C tiene `goto` pero su uso está **fuertemente desaconsejado** — hace el flujo del código impredecible (spaguetti code). La única excepción razonable es salir de loops profundamente anidados:

```c
for (int i = 0; i < N; i++) {
    for (int j = 0; j < M; j++) {
        if (error) goto salida;
    }
}
salida:
printf("Salida de emergencia\n");
```

En código moderno, se prefiere usar funciones o flags booleanos.

## Loops infinitos controlados

Patrón común para procesar entrada hasta EOF o condición de salida:

```c
while (1) {
    printf("Ingresa un número (0 para salir): ");
    int n;
    scanf("%d", &n);
    if (n == 0) break;
    printf("Cuadrado: %d\n", n * n);
}
```

## Elección del loop correcto

| Loop       | Cuándo usar                                        |
|------------|----------------------------------------------------|
| `for`      | Cuando conoces el número de iteraciones            |
| `while`    | Cuando la condición se verifica antes de entrar    |
| `do-while` | Cuando el cuerpo debe ejecutarse al menos una vez  |
