# Ejercicios — Capítulo 5: Selection Statements

## Ejercicio 5.1 — Clasificador de triángulo
Lee tres lados de un triángulo (como doubles). Determina si es:
- Imposible (algún lado es ≤ 0, o la suma de dos lados no es mayor al tercero)
- Equilátero (tres lados iguales)
- Isósceles (dos lados iguales)
- Escaleno (todos distintos)

## Ejercicio 5.2 — Calculadora con menú
Lee dos números y un operador (`+`, `-`, `*`, `/`). Usa un `switch` para ejecutar la operación correspondiente. Maneja el caso de división por cero.

## Ejercicio 5.3 — Año bisiesto
Un año es bisiesto si:
- Es divisible por 4, Y
- NO es divisible por 100, O sí es divisible por 400

Escribe un programa que lea un año y diga si es bisiesto.

## Ejercicio 5.4 — Calificaciones
Lee una nota numérica (0–100) e imprime la calificación en letra:
- 90–100: A
- 80–89: B
- 70–79: C
- 60–69: D
- 0–59: F
- Fuera de rango: Error

## Ejercicio 5.5 — Operador ternario
Reescribe el ejercicio 5.4 usando el operador ternario `?:` en lugar de `if-else`. ¿Es más legible o menos? ¿Por qué?

## Ejercicio 5.6 — Juego de adivinanza (una ronda)
El programa tiene un número secreto entre 1 y 100 (definido con `#define`). El usuario ingresa un número y el programa responde:
- "Muy bajo"
- "Muy alto"
- "¡Correcto!"
