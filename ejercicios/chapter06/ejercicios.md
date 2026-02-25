# Ejercicios — Capítulo 6: Loops

## Ejercicio 6.1 — Juego de adivinanza completo
Extiende el ejercicio 5.6 con un `do-while`: el usuario sigue adivinando hasta acertar. Al final muestra cuántos intentos necesitó.

## Ejercicio 6.2 — Suma de serie
Calcula la suma de la serie: `1 + 1/2 + 1/3 + ... + 1/N` donde N lo ingresa el usuario. ¿Qué tipo de variable necesitas para obtener una respuesta precisa?

## Ejercicio 6.3 — Número primo
Escribe una función `es_primo(int n)` que retorne 1 si n es primo, 0 si no. Luego en `main` imprime todos los números primos entre 2 y 100.

**Pista**: un número es primo si no es divisible por ningún número entre 2 y √n.

## Ejercicio 6.4 — FizzBuzz
Imprime los números del 1 al 100, pero:
- Si es múltiplo de 3: imprime "Fizz"
- Si es múltiplo de 5: imprime "Buzz"
- Si es múltiplo de ambos: imprime "FizzBuzz"
- Si no: imprime el número

## Ejercicio 6.5 — Pirámide
Lee un número N y dibuja una pirámide de N filas con asteriscos. Para N=5:
```
    *
   ***
  *****
 *******
*********
```

## Ejercicio 6.6 — Secuencia de Collatz
La **conjetura de Collatz**: dado un número n, si es par divídelo por 2, si es impar multiplícalo por 3 y suma 1. Repite hasta llegar a 1.
- Lee un número n
- Imprime la secuencia completa
- Imprime cuántos pasos tomó

## Ejercicio 6.7 — Mínimo común múltiplo
Usa el loop más apropiado para calcular el MCM de dos números dados por el usuario. (Pista: usa el MCD con el algoritmo de Euclides en un loop).
