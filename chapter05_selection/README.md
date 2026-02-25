# Capítulo 5 — Selection Statements

## La sentencia `if`

La sentencia `if` permite ejecutar código condicionalmente:

```c
if (expresion)
    sentencia;

// Con bloque (siempre preferible):
if (expresion) {
    sentencia1;
    sentencia2;
}
```

La `expresion` se evalúa como booleana: **cero es false**, cualquier valor no-cero es true. C no tiene un tipo `bool` nativo en C89 (C99 lo agregó mediante `<stdbool.h>`).

## La cláusula `else`

```c
if (expresion) {
    // Se ejecuta si expresion es true (≠ 0)
} else {
    // Se ejecuta si expresion es false (== 0)
}
```

### Encadenamiento `else if`

```c
if (nota >= 90) {
    printf("A\n");
} else if (nota >= 80) {
    printf("B\n");
} else if (nota >= 70) {
    printf("C\n");
} else {
    printf("F\n");
}
```

### El problema del dangling else

En cadenas sin llaves, el `else` siempre pertenece al `if` más cercano:

```c
if (i > 0)
    if (j > 0)
        printf("positivos\n");
else              // ← pertenece al segundo if, NO al primero
    printf("j no es positivo\n");
```

**Solución**: siempre usa llaves `{}`. Evitas ambigüedades y futuros bugs.

## Operadores relacionales y de igualdad

| Operador | Significado     |
|----------|-----------------|
| `<`      | Menor que       |
| `>`      | Mayor que       |
| `<=`     | Menor o igual   |
| `>=`     | Mayor o igual   |
| `==`     | Igual           |
| `!=`     | Diferente       |

**Error común**: usar `=` (asignación) en lugar de `==` (comparación):
```c
if (x = 5)   // ¡Error lógico! Asigna 5 a x, siempre true
if (x == 5)  // Correcto: compara x con 5
```

Algunos programadores escriben `if (5 == x)` para que el compilador detecte el error si se escribe `if (5 = x)`.

## Operadores lógicos

| Operador | Significado | Ejemplo            |
|----------|-------------|--------------------|
| `&&`     | AND lógico  | `a > 0 && b > 0`  |
| `\|\|`   | OR lógico   | `a > 0 \|\| b > 0`|
| `!`      | NOT lógico  | `!bandera`         |

### Short-circuit evaluation

- `A && B`: si A es false, B no se evalúa
- `A || B`: si A es true, B no se evalúa

```c
if (n != 0 && total / n > 10)  // Seguro: no divide por cero si n == 0
```

## La sentencia `switch`

`switch` es más legible que una cadena larga de `if-else` cuando se compara un entero contra valores específicos:

```c
switch (expresion_entera) {
    case valor1:
        sentencias;
        break;
    case valor2:
        sentencias;
        break;
    default:
        sentencias;
        break;
}
```

### Fallthrough

Sin `break`, la ejecución **cae** al siguiente `case`:

```c
switch (dia) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        printf("Día de semana\n");
        break;
    case 6:
    case 7:
        printf("Fin de semana\n");
        break;
    default:
        printf("Día inválido\n");
}
```

El fallthrough puede ser intencional (como arriba) o un bug. En C99 no hay forma nativa de documentar el fallthrough intencional, pero se puede comentar: `/* fallthrough */`.

### Restricciones de `switch`

- La expresión debe ser de tipo entero (`int`, `char`, `enum`)
- Los valores de `case` deben ser **integer constant expressions** (conocidas en compile-time)
- No se puede usar con `float`, `double` ni strings

## El operador ternario `?:`

Una forma compacta de `if-else` para asignar valores:

```c
max = (a > b) ? a : b;
// Equivalente a:
if (a > b)
    max = a;
else
    max = b;
```

Útil para expresiones simples, pero no abuses de él en condiciones anidadas — reduce la legibilidad.
