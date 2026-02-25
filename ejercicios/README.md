# Ejercicios de Práctica

Este directorio contiene ejercicios para practicar los conceptos de cada capítulo. Para cada capítulo hay un archivo con los enunciados y una carpeta `soluciones/` donde guardar las respuestas.

## Cómo trabajar con los ejercicios

1. Lee el enunciado del ejercicio
2. Intenta resolverlo sin ver la solución
3. Escribe tu código en un archivo `.c` dentro de `chapter_XX/`
4. Compila y prueba
5. Compara con la solución si existe

```bash
# Compilar un ejercicio
gcc -Wall -std=c99 -o ejercicio ejercicio.c

# Con librería matemática
gcc -Wall -std=c99 -o ejercicio ejercicio.c -lm
```

## Índice de ejercicios

| Directorio          | Temas cubiertos                        |
|---------------------|----------------------------------------|
| `chapter01/`        | Estructura básica, compilación         |
| `chapter02/`        | Variables, tipos, scanf/printf         |
| `chapter03/`        | Format strings, I/O                    |
| `chapter04/`        | Expresiones, operadores, casting       |
| `chapter05/`        | if-else, switch, operadores lógicos    |
| `chapter06/`        | while, do-while, for, break, continue  |
| `chapter07/`        | Tipos numéricos, límites               |
| `chapter08/`        | Arrays 1D y 2D                         |
| `chapter09/`        | Funciones, recursión                   |
| `chapter10/`        | Módulos, scope, storage class          |
| `chapter11/`        | Punteros, address-of, deref            |
| `chapter12/`        | Arrays y punteros, punteros a funciones|
| `chapter13/`        | Strings, string.h                      |
| `chapter14/`        | Macros, compilación condicional        |
| `chapter15/`        | Proyectos multi-archivo                |
| `chapter16/`        | Structs, enums, unions                 |
| `chapter17/`        | malloc, free, linked lists             |
| `chapter18/`        | Declaraciones complejas, typedef       |
| `chapter19/`        | Diseño de ADTs y módulos               |
| `chapter20/`        | Manipulación de bits                   |
