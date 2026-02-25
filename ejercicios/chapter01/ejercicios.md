# Ejercicios — Capítulo 1: Introduciendo C

## Ejercicio 1.1 — Hello personalizado
Escribe un programa que imprima tu nombre en la pantalla con el siguiente formato:
```
Nombre: [tu nombre]
Lenguaje: C (K.N. King, 2da edición)
Compilador: gcc
```

## Ejercicio 1.2 — Información del sistema
Usa las macros predefinidas para imprimir:
- El nombre del archivo fuente (`__FILE__`)
- La fecha de compilación (`__DATE__`)
- La hora de compilación (`__TIME__`)

## Ejercicio 1.3 — Multiple statements
Escribe un programa que imprima un rectángulo de asteriscos de 5×3 usando solo `printf` y sin usar loops (los loops se ven en el capítulo 6):
```
*****
*****
*****
```

## Ejercicio 1.4 — Valores de retorno
Escribe dos programas:
- `exitoso.c`: que termine con `return 0` (éxito)
- `fallido.c`: que termine con `return 1` (fallo)

En la terminal, después de ejecutar cada uno, escribe `echo $?` para ver el código de salida. ¿Qué diferencia ves?

## Ejercicio 1.5 — Investigación
¿Cuántos bytes ocupa cada tipo en tu computadora? Escribe un programa que use `sizeof` para imprimir el tamaño de: `char`, `short`, `int`, `long`, `long long`, `float`, `double`, `long double`. ¿Coincide con lo que dice el libro?
