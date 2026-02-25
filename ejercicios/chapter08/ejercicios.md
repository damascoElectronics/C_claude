# Ejercicios — Capítulo 8: Arrays

## Ejercicio 8.1 — Estadísticas básicas
Lee N números enteros en un array (N definido por el usuario, máx 100) y calcula:
- Suma total
- Promedio
- Valor mínimo y máximo
- Cuántos son positivos, negativos y cero

## Ejercicio 8.2 — Invertir array
Lee un array de N enteros e imprímelo en orden inverso. **No uses un segundo array** — invierte in-place usando dos índices (uno desde el inicio, otro desde el final).

## Ejercicio 8.3 — Ordenamiento burbuja
Implementa el **bubble sort** para ordenar un array de enteros en orden ascendente. Después de ordenar, verifica que está correctamente ordenado e imprime el resultado.

## Ejercicio 8.4 — Búsqueda lineal
Escribe una función `buscar_lineal(int arr[], int n, int objetivo)` que retorne el índice del elemento si lo encuentra, o -1 si no está. Pruébala con distintos casos.

## Ejercicio 8.5 — Matriz: suma de filas y columnas
Lee una matriz 3×3 de enteros. Imprime:
- La suma de cada fila
- La suma de cada columna
- La suma de la diagonal principal
- La suma de la diagonal secundaria

## Ejercicio 8.6 — Histograma
Lee 10 notas (0–10) y dibuja un histograma vertical con asteriscos. Ejemplo para nota 5: `*****`.

## Ejercicio 8.7 — Eliminar duplicados
Dado un array de N enteros, elimina los duplicados y muestra el array resultante (sin duplicados, manteniendo el primer orden de aparición). **Pista**: usa un array auxiliar.

## Ejercicio 8.8 — Multiplicación de matrices
Implementa la multiplicación de dos matrices 3×3 y muestra el resultado. La multiplicación de matrices A×B donde `C[i][j] = Σ(A[i][k] × B[k][j])`.
