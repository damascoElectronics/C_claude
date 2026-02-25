# Ejercicios — Capítulo 9: Functions

## Ejercicio 9.1 — Biblioteca matemática propia
Implementa las siguientes funciones sin usar `<math.h>`:
- `int potencia(int base, int exp)` — potencia entera
- `int mcd(int a, int b)` — máximo común divisor (Euclides)
- `int mcm(int a, int b)` — mínimo común múltiplo
- `int es_perfecto(int n)` — 1 si la suma de divisores propios de n es n

## Ejercicio 9.2 — Ordenar tres números
Escribe `void ordenar_tres(int *a, int *b, int *c)` que ordene tres números de menor a mayor (modifica los originales). Pruébala con varios casos.

## Ejercicio 9.3 — Fibonacci iterativo vs recursivo
Implementa `fib_recursivo(int n)` y `fib_iterativo(int n)`. Para n=40, ¿cuál es más rápido? Usa `clock()` para medir el tiempo de cada uno. ¿Qué concluyes?

## Ejercicio 9.4 — Palíndromo
Escribe `int es_palindromo(int n)` que retorne 1 si el número es un palíndromo (se lee igual al derecho y al revés). Ejemplos: 121, 1331, 12321. **Pista**: extrae los dígitos.

## Ejercicio 9.5 — Números de Armstrong
Un número de Armstrong (o número narcisista) es igual a la suma de sus dígitos elevados a la potencia del número de dígitos. Ejemplo: 153 = 1³ + 5³ + 3³.
Escribe `int es_armstrong(int n)` y encuentra todos los números de Armstrong entre 1 y 9999.

## Ejercicio 9.6 — Torre de Hanoi
La Torre de Hanoi con N discos: implementa la solución recursiva que imprima los movimientos:
```
Mueve disco 1 de A a C
Mueve disco 2 de A a B
...
```
¿Cuántos movimientos necesitas para N discos? (la respuesta es 2^N - 1).

## Ejercicio 9.7 — Argumentos de main
Escribe un programa que tome argumentos de línea de comandos:
- `./suma 1 2 3 4 5` → imprime la suma de todos los argumentos numéricos
- Si no se dan argumentos, imprime "Uso: suma num1 num2 ..."
