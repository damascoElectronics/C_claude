/* locale_demo.c - Demostración de locales y wide characters
 * Compilar: gcc -Wall -std=c99 -o locale_demo locale_demo.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>
#include <wchar.h>
#include <string.h>

int main(void) {
    printf("=== Locale por defecto (C) ===\n");
    printf("Locale actual: %s\n", setlocale(LC_ALL, NULL));

    printf("\n=== Formato de números con locale ===\n");
    /* Locale C: punto decimal */
    printf("Número: %.2f\n", 1234567.89);

    printf("\n=== Fecha con locale del sistema ===\n");
    setlocale(LC_TIME, "");  /* Usa locale del sistema */
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    char buf[100];
    strftime(buf, sizeof(buf), "%A %d de %B de %Y", tm);
    printf("Fecha (locale del sistema): %s\n", buf);

    /* Locale POSIX */
    setlocale(LC_TIME, "C");
    strftime(buf, sizeof(buf), "%A %B %d %Y", tm);
    printf("Fecha (locale C/POSIX): %s\n", buf);

    printf("\n=== localeconv ===\n");
    setlocale(LC_ALL, "");
    struct lconv *lc = localeconv();
    printf("Separador decimal: '%s'\n", lc->decimal_point);
    printf("Separador de miles: '%s'\n", lc->thousands_sep);
    if (lc->currency_symbol[0] != '\0')
        printf("Símbolo de moneda: '%s'\n", lc->currency_symbol);

    printf("\n=== Wide characters ===\n");
    setlocale(LC_ALL, "es_ES.UTF-8");
    wchar_t ws[] = L"Hola, ¡C con ñoño!";
    printf("wcslen: %zu caracteres\n", wcslen(ws));
    wprintf(L"Wide string: %ls\n", ws);

    printf("\n=== mbstowcs: UTF-8 a wide ===\n");
    const char *utf8 = "Programación en C";
    size_t n = mbstowcs(NULL, utf8, 0);
    printf("Chars Unicode en \"%s\": %zu\n", utf8, n);

    return 0;
}
