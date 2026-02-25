# Capítulo 13 — Strings

## Strings en C

En C no existe un tipo `string` nativo. Un string es un **array de `char`** terminado por el carácter nulo `'\0'` (valor ASCII 0). Esta convención es lo que las funciones de string usan para saber dónde termina:

```c
char saludo[] = "Hola";
// Internamente: {'H', 'o', 'l', 'a', '\0'}
// Tamaño del array: 5 (4 chars + 1 nulo)
```

## Declaración de strings

```c
// Array con espacio fijo (puede modificarse)
char nombre[50] = "Carlos";
char nombre[50];
strcpy(nombre, "Carlos");  // Copiar en array declarado sin inicializar

// Puntero a string literal (NO modificable)
const char *mensaje = "Hola Mundo";
// mensaje[0] = 'h';  ← Undefined behavior: string literals son read-only
```

La diferencia clave: un array de char es memoria propia modificable. Un `char *` que apunta a un string literal apunta a memoria de solo lectura.

## La librería `<string.h>`

### Longitud: `strlen`

```c
#include <string.h>
char s[] = "Hola";
size_t len = strlen(s);   // 4 (no incluye el '\0')
```

### Copia: `strcpy` y `strncpy`

```c
char destino[50];
strcpy(destino, "Fuente");         // Copia completa (peligroso: no verifica bounds)
strncpy(destino, "Fuente", 49);    // Copia hasta n-1 caracteres (más seguro)
destino[49] = '\0';                // strncpy no garantiza terminación nula
```

**Nunca uses `strcpy` si el destino puede ser más pequeño que el origen** — causa buffer overflow.

### Concatenación: `strcat` y `strncat`

```c
char s[50] = "Hola";
strcat(s, " Mundo");   // s = "Hola Mundo"
strncat(s, "!!!", 3);  // Agrega hasta 3 caracteres
```

### Comparación: `strcmp` y `strncmp`

```c
int r = strcmp(s1, s2);
// r < 0 si s1 < s2 (lexicográficamente)
// r == 0 si son iguales
// r > 0 si s1 > s2
```

**Nunca uses `==` para comparar strings** — compara punteros, no contenido.

### Búsqueda: `strchr`, `strrchr`, `strstr`

```c
char s[] = "Hola Mundo";
char *p = strchr(s, 'o');    // Primer 'o' → apunta a "ola Mundo"
char *q = strrchr(s, 'o');   // Último 'o' → apunta a "o"
char *r = strstr(s, "Mundo"); // Substring → apunta a "Mundo"
```

### Tokenización: `strtok`

```c
char csv[] = "uno,dos,tres,cuatro";
char *token = strtok(csv, ",");  // "uno"
while (token != NULL) {
    printf("%s\n", token);
    token = strtok(NULL, ",");   // Pasa NULL para continuar
}
```

**Precaución**: `strtok` modifica la cadena original y no es thread-safe.

## Funciones de conversión (`<stdlib.h>`)

```c
#include <stdlib.h>
int n = atoi("42");         // String → int
double d = atof("3.14");    // String → double
long l = strtol("100", NULL, 10);  // Más robusto que atoi
```

## Lectura de strings

```c
char nombre[50];

// scanf: lee hasta espacio/newline
scanf("%s", nombre);        // No necesita &, nombre ya es puntero
scanf("%49s", nombre);      // Limitar a 49 chars (seguro)

// fgets: lee línea completa (incluyendo espacios)
fgets(nombre, sizeof(nombre), stdin);  // Incluye el '\n' al final
```

`fgets` es la forma más segura de leer strings del usuario.

## Comparación de funciones

| Función   | Qué hace                          | Segura? |
|-----------|-----------------------------------|---------|
| `strcpy`  | Copia string                      | No (sin límite) |
| `strncpy` | Copia hasta n caracteres          | Sí (con cuidado) |
| `strcat`  | Concatena                         | No |
| `strncat` | Concatena hasta n caracteres      | Sí |
| `gets`    | Lee línea (OBSOLETO, eliminado C11)| No |
| `fgets`   | Lee línea con límite              | Sí |

## Formato de strings: `sprintf` y `snprintf`

Generan strings con formato, como `printf` pero en un buffer:

```c
char buffer[100];
int n = snprintf(buffer, sizeof(buffer), "Valor: %d", 42);
// buffer = "Valor: 42"
// n = número de chars escritos (sin '\0')
```

`snprintf` es seguro porque recibe el tamaño del buffer. Evita `sprintf` en código nuevo.
