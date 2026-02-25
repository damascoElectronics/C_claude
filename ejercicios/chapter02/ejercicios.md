# Ejercicios — Capítulo 2: Fundamentos de C

## Ejercicio 2.1 — Conversor de temperatura
Lee una temperatura en Celsius e imprímela en Fahrenheit y Kelvin.
- Fórmula: `F = (C × 9/5) + 32`, `K = C + 273.15`
- Usa variables del tipo apropiado
- Muestra el resultado con 2 decimales

## Ejercicio 2.2 — Calculadora simple
Lee dos números enteros desde el teclado e imprime el resultado de las 5 operaciones básicas: `+`, `-`, `*`, `/`, `%`. Ten cuidado con la división por cero.

## Ejercicio 2.3 — Área y perímetro
Lee el radio de un círculo (como `double`) y calcula:
- Área: `π × r²`
- Perímetro: `2 × π × r`

Define π como una constante con `#define` o `const`.

## Ejercicio 2.4 — Intercambio de variables
Declara dos variables enteras con valores 10 y 20. Intercambia sus valores usando una variable temporal. Imprime los valores antes y después del intercambio.

## Ejercicio 2.5 — Conversión de segundos
Lee un número de segundos como `int` y conviértelo a horas, minutos y segundos restantes. Ejemplo: 3723 segundos → 1 hora, 2 minutos, 3 segundos.

## Ejercicio 2.6 — Tipos y casting
¿Cuál es el resultado de cada operación? Primero predice el resultado, luego compruébalo con un programa:
```c
int a = 7, b = 2;
printf("%d\n", a / b);
printf("%f\n", a / b);        // ¿Por qué esto no da 3.5?
printf("%f\n", (double)a / b);
printf("%f\n", a / (double)b);
printf("%f\n", (double)(a / b));
```
