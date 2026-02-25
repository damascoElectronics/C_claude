# Ejercicios — Capítulo 13: Strings

## Ejercicio 13.1 — Funciones propias de string
Implementa tus versiones de estas funciones de `<string.h>`:
- `int mi_strlen(const char *s)` — longitud del string
- `void mi_strcpy(char *dst, const char *src)` — copia
- `int mi_strcmp(const char *a, const char *b)` — comparación
- `char *mi_strcat(char *dst, const char *src)` — concatenación

## Ejercicio 13.2 — Inversión de string
Escribe `void invertir(char *s)` que invierta el string in-place. Ejemplo: "Hola" → "aloH".

## Ejercicio 13.3 — Palíndromo de string
Escribe `int es_palindromo(const char *s)` que retorne 1 si el string es un palíndromo (ignorando mayúsculas/minúsculas y espacios). Ejemplo: "Anita lava la tina".

## Ejercicio 13.4 — Contar palabras
Escribe una función que cuente el número de palabras en un string (palabras separadas por espacios, tabs o newlines).

## Ejercicio 13.5 — Cifrado César
Implementa el cifrado César:
- `void cifrar(char *s, int desplazamiento)` — cifra el string
- `void descifrar(char *s, int desplazamiento)` — descifra el string
- Solo desplaza letras (a-z, A-Z), deja los demás caracteres igual

## Ejercicio 13.6 — Tokenizador CSV
Lee una línea CSV con el formato `"campo1,campo2,campo3"` y muestra cada campo en una línea separada. Maneja el caso de campos vacíos (`"campo1,,campo3"`).

## Ejercicio 13.7 — Validador
Escribe funciones que validen:
- `int es_entero_valido(const char *s)` — "123", "-456" son válidos; "12a3" no
- `int es_flotante_valido(const char *s)` — "3.14", "-2.0" son válidos
- `int es_email_valido(const char *s)` — simplificado: tiene exactamente un `@` y al menos un `.` después

## Ejercicio 13.8 — Histograma de frecuencias
Lee un string e imprime la frecuencia de cada letra del alfabeto (ignorando mayúsculas/minúsculas y caracteres no-letra). Ordena el resultado de mayor a menor frecuencia.
