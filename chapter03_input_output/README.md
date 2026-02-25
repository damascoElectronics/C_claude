# Capítulo 3 — Formatted Input/Output

## La función `printf`

`printf` escribe en el **standard output** (la terminal) siguiendo un format string que puede contener texto literal y **conversion specifications** (especificadores de conversión).

```c
printf(format_string, expr1, expr2, ...);
```

Una conversion specification tiene la forma:
```
%[flags][width][.precision][length modifier]conversion
```

### Flags

| Flag  | Efecto                                      |
|-------|---------------------------------------------|
| `-`   | Alinea a la izquierda dentro del ancho      |
| `+`   | Muestra signo `+` en números positivos      |
| ` `   | Espacio antes de números positivos          |
| `0`   | Rellena con ceros en lugar de espacios      |
| `#`   | Forma alternativa (ej: `0x` para hex)       |

### Width (ancho mínimo)

Especifica el número mínimo de caracteres a imprimir. Si el valor es más corto, se rellena con espacios (o ceros con flag `0`):

```c
printf("%10d\n", 42);    // "        42"
printf("%-10d|\n", 42);  // "42        |"
printf("%010d\n", 42);   // "0000000042"
```

### Precision (precisión)

Para `float`/`double`: número de decimales. Para strings: número máximo de caracteres.

```c
printf("%.3f\n", 3.14159);   // "3.142"
printf("%.5s\n", "Hola Mundo"); // "Hola "
```

### Conversiones principales

| Especificador | Tipo     | Salida                    |
|---------------|----------|---------------------------|
| `%d` / `%i`   | `int`    | Decimal con signo         |
| `%u`          | unsigned | Decimal sin signo         |
| `%o`          | unsigned | Octal                     |
| `%x` / `%X`  | unsigned | Hexadecimal               |
| `%f`          | double   | Punto flotante            |
| `%e` / `%E`  | double   | Notación científica       |
| `%g` / `%G`  | double   | `%f` o `%e` según tamaño |
| `%c`          | char     | Carácter                  |
| `%s`          | char*    | String                    |
| `%%`          | —        | Literal `%`               |

### Length modifiers

| Modifier | Uso                            |
|----------|--------------------------------|
| `h`      | `short int` (`%hd`)           |
| `l`      | `long int` (`%ld`), `double` con `%lf` en scanf |
| `ll`     | `long long int` (`%lld`)      |

## La función `scanf`

`scanf` lee del **standard input** y convierte los datos según el format string:

```c
scanf("%d %f", &entero, &flotante);
```

### Diferencias clave con `printf`

- Los argumentos **deben ser punteros** (usa `&` para variables normales)
- `%f` lee `float`, `%lf` lee `double` (en `printf` ambos usan `%f`)
- Los espacios en el format string de `scanf` hacen match con cualquier cantidad de whitespace
- El especificador `%c` lee el siguiente carácter, incluyendo espacios y newlines

### Comportamiento ante errores de lectura

`scanf` retorna el número de items leídos exitosamente. Siempre es buena práctica verificarlo:

```c
if (scanf("%d", &n) != 1) {
    fprintf(stderr, "Error: entrada inválida\n");
    return 1;
}
```

## Secuencias de escape

| Secuencia | Significado         |
|-----------|---------------------|
| `\n`      | Newline             |
| `\t`      | Tab horizontal      |
| `\r`      | Carriage return     |
| `\\`      | Backslash literal   |
| `\"`      | Comilla doble       |
| `\'`      | Comilla simple      |
| `\0`      | Null character      |
| `\a`      | Alert (bell)        |

## `fprintf` y `stderr`

Para mensajes de error, es buena práctica escribir en `stderr` (standard error), no en `stdout`:

```c
fprintf(stderr, "Error: valor %d fuera de rango\n", valor);
```

Esto permite que el usuario redirija stdout sin perder los mensajes de error.

## Ancho dinámico con `*`

El ancho y la precisión pueden especificarse en tiempo de ejecución usando `*`:

```c
int ancho = 10;
int precision = 3;
printf("%*.*f\n", ancho, precision, 3.14159);  // "     3.142"
```
