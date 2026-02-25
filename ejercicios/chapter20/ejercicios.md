# Ejercicios — Capítulo 20: Low-Level Programming

## Ejercicio 20.1 — Manipulación de bits
Implementa las siguientes funciones:
```c
int   obtener_bit(unsigned int n, int pos);         // Retorna el bit en posición pos
unsigned int activar_bit(unsigned int n, int pos);  // Activa el bit en pos
unsigned int desactivar_bit(unsigned int n, int pos);// Desactiva el bit en pos
unsigned int invertir_bit(unsigned int n, int pos); // Invierte el bit en pos
void imprimir_binario(unsigned int n, int bits);    // Imprime en binario
```

## Ejercicio 20.2 — Sistema de permisos
Simula un sistema de permisos tipo Unix usando bits:
```c
#define PERM_READ    (1u << 0)
#define PERM_WRITE   (1u << 1)
#define PERM_EXECUTE (1u << 2)
```
Implementa funciones para agregar, quitar y verificar permisos. Convierte los permisos a formato `rwx` (como `ls -l`).

## Ejercicio 20.3 — Intercambio sin variable temporal
Intercambia dos enteros **sin usar variable temporal**, usando XOR:
```c
a ^= b;
b ^= a;
a ^= b;
```
Verifica que funciona con varios pares. ¿Qué pasa si `a == b`? ¿Qué pasa si `a` y `b` son la misma variable?

## Ejercicio 20.4 — Contar bits activos
Implementa `int contar_bits(unsigned int n)` que cuente cuántos bits son 1 en la representación binaria de n. Implementa tres versiones:
1. Loop simple: verifica cada bit
2. Truco de Kernighan: `n &= (n-1)` elimina el bit menos significativo
3. Compara el rendimiento de ambas con n = UINT_MAX

## Ejercicio 20.5 — Detección de endianness
Escribe un programa que detecte si tu sistema es big-endian o little-endian e imprima la representación en bytes de varios tipos:
- `int` con valor 0x12345678
- `float` con valor 1.0
- `double` con valor 1.0

## Ejercicio 20.6 — Serialización simple
Escribe dos funciones:
- `int serializar(const void *datos, size_t tam, const char *archivo)` — guarda bytes en archivo binario
- `int deserializar(void *datos, size_t tam, const char *archivo)` — lee bytes del archivo

Pruébalas con un `struct` que contenga un int, un float y un char[20].
