# Capítulo 4 — Expressions

## Qué es una expression

En C, una **expression** es cualquier combinación de valores, variables, operadores y llamadas a funciones que produce un valor. Incluso una asignación es una expression:

```c
i = 5;       // Asignación: es una expression con valor 5
x = y = 0;   // Asignaciones en cadena (de derecha a izquierda)
```

## Operadores aritméticos

Los operadores básicos (`+`, `-`, `*`, `/`, `%`) ya se vieron en el capítulo 2. Puntos adicionales importantes:

- **División con enteros**: `7 / 2 = 3` (trunca hacia cero en C99)
- **Módulo**: solo aplicable a enteros; el signo del resultado sigue al dividendo en C99: `-7 % 2 = -1`
- **Unarios**: `-x` (negación), `+x` (no hace nada útil)

## Operadores de incremento y decremento

```c
++i;  // Pre-incremento:  incrementa i, luego usa el valor nuevo
i++;  // Post-incremento: usa el valor actual, luego incrementa
--i;  // Pre-decremento
i--;  // Post-decremento
```

La diferencia importa cuando se usan dentro de otras expressions:
```c
int i = 5;
int a = ++i;  // a = 6, i = 6
int b = i++;  // b = 6, i = 7
```

**Regla práctica**: si no necesitas el valor dentro de la expression, usa la forma que más clarifique la intención. En loops, `i++` e `++i` son equivalentes.

## Operadores de asignación compuesta

Combinan una operación aritmética con la asignación:

| Operador | Equivalente a   |
|----------|-----------------|
| `i += 2` | `i = i + 2`     |
| `i -= 2` | `i = i - 2`     |
| `i *= 2` | `i = i * 2`     |
| `i /= 2` | `i = i / 2`     |
| `i %= 2` | `i = i % 2`     |

## Operator precedence y associativity

La **precedencia** determina el orden de evaluación cuando hay múltiples operadores. La **associativity** determina el orden cuando hay operadores del mismo nivel:

| Precedencia | Operadores                    | Asociatividad |
|-------------|-------------------------------|---------------|
| Alta        | `++` `--` (unario), `+` `-` (unario) | Derecha→Izquierda |
|             | `*` `/` `%`                  | Izquierda→Derecha |
|             | `+` `-`                      | Izquierda→Derecha |
| Baja        | `=` `+=` `-=` `*=` `/=` `%=`| Derecha→Izquierda |

```c
int x = 2 + 3 * 4;   // x = 14 (no 20), * tiene mayor precedencia
int y = (2 + 3) * 4; // y = 20, paréntesis fuerzan el orden
```

Siempre que haya duda, usa paréntesis. Hacen el código más claro y evitan bugs.

## Type conversion (conversión de tipos)

### Implicit conversion (conversión implícita)

C convierte tipos automáticamente en operaciones mixtas siguiendo reglas de **promotion**:

```c
int i = 5;
double d = i;      // int se convierte a double implícitamente
double r = 5 / 2;  // r = 2.0 (¡no 2.5! La división es entera primero)
double r2 = 5.0 / 2; // r2 = 2.5 (5.0 es double, fuerza conversión de 2)
```

**Jerarquía de promotion** (de menor a mayor): `char` → `short` → `int` → `long` → `float` → `double` → `long double`

En una operación, ambos operandos se convierten al tipo más alto de la jerarquía.

### Explicit casting (conversión explícita)

```c
double x = 5.9;
int n = (int) x;      // n = 5, trunca (no redondea)
double r = (double) 5 / 2;  // r = 2.5 (cast aplicado antes de /)
```

El cast tiene alta precedencia — `(double) 5 / 2` castea el `5`, luego divide. `(double)(5 / 2)` = 2.0.

## El operador `sizeof`

`sizeof` retorna el tamaño en bytes de un tipo o variable. No es una función — es un operador del lenguaje evaluado en compile-time:

```c
printf("%zu\n", sizeof(int));     // Típicamente 4
printf("%zu\n", sizeof(double));  // Típicamente 8
printf("%zu\n", sizeof(char));    // Siempre 1

int arr[10];
printf("%zu\n", sizeof(arr));     // 40 (4 bytes × 10 elementos)
```

El format specifier correcto para el resultado de `sizeof` es `%zu` (unsigned `size_t`).

## Lvalue y rvalue

- **lvalue**: una expression que identifica una ubicación en memoria (puede estar a la izquierda de `=`)
- **rvalue**: una expression que produce un valor pero no una ubicación

```c
int x = 5;  // x es lvalue, 5 es rvalue
x + 1 = 5;  // ERROR: x + 1 no es lvalue
```

## Undefined behavior

C tiene muchos casos de **undefined behavior** (comportamiento indefinido): el compilador puede hacer cualquier cosa, incluyendo resultados inesperados o crashes. Ejemplos comunes:

```c
int i = 0;
int x = ++i + i++;  // Undefined behavior: dos modificaciones de i sin sequence point
int arr[5];
arr[10] = 1;        // Undefined behavior: acceso fuera de bounds
```

Evita modificar una variable más de una vez dentro de la misma expression.
