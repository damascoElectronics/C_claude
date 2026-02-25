# Capítulo 20 — Low-Level Programming

## Manipulación de bits

C permite trabajar directamente a nivel de bits, esencial para programación de sistemas, drivers, protocolos de red y hardware embebido.

### Operadores bitwise

| Operador | Operación   | Ejemplo (`a=0b1010`, `b=0b1100`) | Resultado   |
|----------|-------------|----------------------------------|-------------|
| `&`      | AND         | `a & b`                          | `0b1000` (8)|
| `\|`     | OR          | `a \| b`                         | `0b1110` (14)|
| `^`      | XOR         | `a ^ b`                          | `0b0110` (6)|
| `~`      | NOT         | `~a`                             | `0b...10101` (complemento)|
| `<<`     | Left shift  | `a << 1`                         | `0b10100` (20)|
| `>>`     | Right shift | `a >> 1`                         | `0b0101` (5)|

```c
unsigned int a = 0b1010;  /* = 10 */
unsigned int b = 0b1100;  /* = 12 */
printf("a & b = %d\n", a & b);   /* 8  */
printf("a | b = %d\n", a | b);   /* 14 */
printf("a ^ b = %d\n", a ^ b);   /* 6  */
printf("~a    = %u\n", ~a);       /* complemento a 1 */
printf("a << 1 = %d\n", a << 1); /* 20 */
printf("a >> 1 = %d\n", a >> 1); /* 5  */
```

**Precaución con signed integers**: right shift de valores negativos es implementation-defined. Usa `unsigned` para operaciones bitwise.

### Técnicas comunes con bits

**Activar un bit** (set bit n):
```c
x |= (1u << n);
```

**Desactivar un bit** (clear bit n):
```c
x &= ~(1u << n);
```

**Invertir un bit** (toggle bit n):
```c
x ^= (1u << n);
```

**Verificar un bit** (test bit n):
```c
if (x & (1u << n)) { /* bit n está activo */ }
```

**Extraer bits n a m**:
```c
unsigned mascara = ((1u << (m - n + 1)) - 1) << n;
unsigned bits = (x & mascara) >> n;
```

### Flags con bits

Usar bits individuales como flags es eficiente en memoria:

```c
#define FLAG_LECTURA   (1u << 0)  /* 0b001 */
#define FLAG_ESCRITURA (1u << 1)  /* 0b010 */
#define FLAG_EJECUCION (1u << 2)  /* 0b100 */

unsigned permisos = 0;
permisos |= FLAG_LECTURA | FLAG_ESCRITURA;  /* Activa lectura y escritura */

if (permisos & FLAG_LECTURA) printf("Tiene permiso de lectura\n");
if (!(permisos & FLAG_EJECUCION)) printf("Sin permiso de ejecución\n");
```

## Representación de enteros en memoria

### Endianness

El orden en que se almacenan los bytes de un entero varía según la arquitectura:

- **Little-endian** (x86, x86-64, ARM): el byte menos significativo va primero en memoria
- **Big-endian** (SPARC, algunos ARM): el byte más significativo va primero

```c
/* Detectar endianness */
int n = 1;
if (*(char *)&n == 1) {
    printf("Little-endian\n");
} else {
    printf("Big-endian\n");
}
```

Para código portable, usa funciones de conversión como `htonl`, `ntohl` (de `<arpa/inet.h>` en Unix) al comunicarte por red.

### Representación de negativos: complemento a 2

Los enteros con signo en C (en la práctica) usan **complemento a 2**:
- El bit más significativo es el bit de signo
- `-1` se representa como `0xFFFFFFFF` (todos los bits en 1)
- Para negar: invierte todos los bits y suma 1

```c
int x = 5;     /* 0x00000005 */
int y = -5;    /* 0xFFFFFFFB */
printf("%x\n", (unsigned)x);  /* 5 */
printf("%x\n", (unsigned)y);  /* fffffffb */
```

## Operaciones con bytes: `memset` y `memcpy`

De `<string.h>`:

```c
#include <string.h>

char buf[100];
memset(buf, 0, sizeof(buf));      /* Llena con ceros */
memset(buf, 0xFF, sizeof(buf));   /* Llena con 0xFF */

int src[] = {1, 2, 3, 4, 5};
int dst[5];
memcpy(dst, src, sizeof(src));    /* Copia bytes cruda */
```

`memcpy` es más rápida que copiar elemento a elemento porque puede usar instrucciones SIMD del CPU.

## Casting y acceso a memoria cruda

```c
/* Ver la representación de bytes de un float */
float f = 3.14f;
unsigned char *bytes = (unsigned char *)&f;
printf("%.2f en bytes: ", f);
for (int i = 0; i < (int)sizeof(float); i++) {
    printf("%02X ", bytes[i]);
}
printf("\n");
```

**Strict aliasing rule**: no accedas a un objeto a través de un puntero de tipo diferente (excepto `char *` o `unsigned char *`). Violarlo es undefined behavior en C99 con optimizaciones.
