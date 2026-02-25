# Capítulo 25 — International Features

## El problema de la internacionalización

El C original fue diseñado con ASCII (128 caracteres) en mente. Para soportar idiomas con caracteres especiales, C añadió mecanismos de **internacionalización** (i18n) y **localización** (l10n).

## Locales

Un **locale** define convenciones locales para:
- Clasificación de caracteres (qué es letra, dígito, etc.)
- Ordenamiento de strings
- Formato de números (decimales con `.` o `,`)
- Formato de moneda
- Formato de fecha/hora

```c
#include <locale.h>

setlocale(LC_ALL, "");        // Usa el locale del sistema
setlocale(LC_ALL, "C");       // Locale POSIX por defecto
setlocale(LC_ALL, "es_ES.UTF-8"); // Español España UTF-8
setlocale(LC_NUMERIC, "es_ES");   // Solo para números
```

### Categorías de locale

| Categoría      | Afecta                            |
|----------------|-----------------------------------|
| `LC_ALL`       | Todas las categorías              |
| `LC_CTYPE`     | Clasificación de caracteres       |
| `LC_COLLATE`   | Orden de strings (strcoll, strxfrm)|
| `LC_NUMERIC`   | Formato de números                |
| `LC_MONETARY`  | Formato de moneda                 |
| `LC_TIME`      | Formato de fecha/hora             |
| `LC_MESSAGES`  | Mensajes del sistema (POSIX)      |

## Caracteres anchos (wide characters)

Para soportar caracteres que no caben en un byte (chino, árabe, etc.), C usa **wide characters**:

```c
#include <wchar.h>
#include <locale.h>

setlocale(LC_ALL, "es_ES.UTF-8");

wchar_t wc = L'ñ';          // Wide character literal
wchar_t ws[] = L"Hola ñoño";  // Wide string literal

wprintf(L"Wide string: %ls\n", ws);
printf("Longitud: %zu\n", wcslen(ws));
```

### Tipo `wchar_t`

- Definido en `<wchar.h>` y `<stddef.h>`
- Tamaño dependiente de la plataforma (2 bytes en Windows/UTF-16, 4 bytes en Linux/UTF-32)

### Funciones de wide strings

Equivalentes a las de `<string.h>` pero para wide characters:

```c
wcslen(ws)           // Equivale a strlen
wcscpy(dst, src)     // Equivale a strcpy
wcscat(dst, src)     // Equivale a strcat
wcscmp(s1, s2)       // Equivale a strcmp
wprintf(...)         // Equivale a printf
fwprintf(f, ...)     // Equivale a fprintf
swprintf(buf, n, ...)// Equivale a snprintf
```

## Conversión entre char y wchar_t

```c
#include <stdlib.h>

// char* a wchar_t*
char    *mb  = "Hola ñoño";
wchar_t  ws[50];
mbstowcs(ws, mb, sizeof(ws)/sizeof(ws[0]));

// wchar_t* a char*
char    buf[100];
wcstombs(buf, ws, sizeof(buf));
```

## Unicode y UTF-8 en C99

C99 no tiene soporte nativo para UTF-8. La práctica moderna en sistemas Unix es:

- Usar `char *` y `char[]` para strings UTF-8
- Configurar el locale a UTF-8
- Las funciones de `<string.h>` que trabajan por byte funcionan bien para ASCII
- Para operaciones que requieren contar caracteres Unicode, usar bibliotecas externas (libunistring, ICU)

```c
setlocale(LC_ALL, "es_ES.UTF-8");

// En UTF-8, 'ñ' ocupa 2 bytes:
const char *s = "Hola ñoño";
printf("strlen: %zu (bytes)\n", strlen(s));  // Más que caracteres

// Para contar caracteres Unicode en UTF-8:
// mbstowcs(NULL, s, 0) + setlocale a UTF-8
size_t n_chars = mbstowcs(NULL, s, 0);
printf("Caracteres: %zu\n", n_chars);
```

## `strftime` y localización de fechas

```c
#include <time.h>
#include <locale.h>

setlocale(LC_TIME, "es_ES.UTF-8");
time_t now = time(NULL);
struct tm *tm = localtime(&now);

char buf[100];
strftime(buf, sizeof(buf), "%A, %d de %B de %Y", tm);
// Ejemplo: "miércoles, 25 de febrero de 2026"
printf("%s\n", buf);
```

## `struct lconv` — Convenciones de localización

Proporciona información sobre el formato numérico del locale actual:

```c
#include <locale.h>
struct lconv *lc = localeconv();
printf("Separador decimal: '%s'\n", lc->decimal_point);
printf("Separador de miles: '%s'\n", lc->thousands_sep);
printf("Símbolo de moneda: '%s'\n", lc->currency_symbol);
```

## Limitaciones del soporte i18n en C estándar

El soporte de C estándar para internacionalización es limitado comparado con frameworks modernos. Para aplicaciones serias que manejan múltiples idiomas:
- En Linux/Unix: usar `gettext` para traducciones
- Para Unicode completo: usar ICU (International Components for Unicode)
- En C moderno: considerar C11 con `<uchar.h>` para char16_t y char32_t
