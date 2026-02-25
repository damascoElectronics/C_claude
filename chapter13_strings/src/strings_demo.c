/* strings_demo.c - Demostración de strings y funciones de string.h
 * Compilar: gcc -Wall -std=c99 -o strings_demo strings_demo.c
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

/* Convierte un string a mayúsculas (modifica in-place) */
void a_mayusculas(char *s) {
    for (; *s != '\0'; s++) {
        *s = toupper((unsigned char)*s);
    }
}

int main(void) {
    printf("=== Básicos ===\n");
    char s1[] = "Hola Mundo";
    printf("String: \"%s\"\n", s1);
    printf("Longitud: %zu\n", strlen(s1));
    printf("sizeof(s1): %zu\n", sizeof(s1));  /* Incluye '\0' */

    printf("\n=== Copia y concatenación ===\n");
    char buf[100];
    strncpy(buf, "Buenos", sizeof(buf) - 1);
    buf[sizeof(buf) - 1] = '\0';
    strncat(buf, " días!", sizeof(buf) - strlen(buf) - 1);
    printf("Resultado: \"%s\"\n", buf);

    printf("\n=== Comparación ===\n");
    const char *a = "manzana";
    const char *b = "naranja";
    int cmp = strcmp(a, b);
    if (cmp < 0)
        printf("\"%s\" viene antes que \"%s\"\n", a, b);
    else if (cmp > 0)
        printf("\"%s\" viene después que \"%s\"\n", a, b);
    else
        printf("Son iguales\n");

    printf("\n=== Búsqueda ===\n");
    char texto[] = "Programar en C es poderoso";
    char *pos = strstr(texto, "C");
    if (pos) printf("'C' encontrada en: \"%s\"\n", pos);

    printf("\n=== Tokenización ===\n");
    char csv[] = "uno,dos,tres,cuatro";
    char *token = strtok(csv, ",");
    while (token != NULL) {
        printf("Token: %s\n", token);
        token = strtok(NULL, ",");
    }

    printf("\n=== Conversión y snprintf ===\n");
    int n = atoi("123");
    double d = atof("3.14");
    printf("atoi(\"123\") = %d\n", n);
    printf("atof(\"3.14\") = %.2f\n", d);

    char resultado[50];
    snprintf(resultado, sizeof(resultado), "n=%d, d=%.2f", n, d);
    printf("snprintf: \"%s\"\n", resultado);

    printf("\n=== Modificar string ===\n");
    char frase[] = "hola mundo";
    a_mayusculas(frase);
    printf("Mayúsculas: \"%s\"\n", frase);

    return 0;
}
