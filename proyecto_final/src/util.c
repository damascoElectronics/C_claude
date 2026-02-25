/* util.c - Implementación de funciones auxiliares */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "util.h"

void fecha_hoy(char *buf, size_t tam) {
    time_t now = time(NULL);
    struct tm *tm = localtime(&now);
    strftime(buf, tam, "%Y-%m-%d", tm);
}

int fecha_comparar(const char *a, const char *b) {
    return strcmp(a, b);  /* "YYYY-MM-DD" se compara lexicográficamente */
}

int fecha_dias_entre(const char *a, const char *b) {
    struct tm ta = {0}, tb = {0};
    sscanf(a, "%d-%d-%d", &ta.tm_year, &ta.tm_mon, &ta.tm_mday);
    sscanf(b, "%d-%d-%d", &tb.tm_year, &tb.tm_mon, &tb.tm_mday);
    ta.tm_year -= 1900; ta.tm_mon -= 1;
    tb.tm_year -= 1900; tb.tm_mon -= 1;
    time_t ta_t = mktime(&ta);
    time_t tb_t = mktime(&tb);
    return (int)((ta_t - tb_t) / (60 * 60 * 24));
}

void limpiar_stdin(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void leer_string(const char *prompt, char *buf, int tam) {
    printf("%s", prompt);
    if (fgets(buf, tam, stdin) != NULL) {
        size_t len = strlen(buf);
        if (len > 0 && buf[len - 1] == '\n') buf[len - 1] = '\0';
    }
}

int leer_entero(const char *prompt, int min, int max) {
    int n;
    while (1) {
        printf("%s", prompt);
        if (scanf("%d", &n) == 1 && n >= min && n <= max) {
            limpiar_stdin();
            return n;
        }
        limpiar_stdin();
        printf("  Valor inválido. Ingresa un número entre %d y %d.\n", min, max);
    }
}

void a_minusculas(char *s) {
    for (; *s; s++) *s = (char)tolower((unsigned char)*s);
}

int contiene(const char *s1, const char *s2) {
    char copia1[256], copia2[256];
    strncpy(copia1, s1, sizeof(copia1) - 1); copia1[sizeof(copia1) - 1] = '\0';
    strncpy(copia2, s2, sizeof(copia2) - 1); copia2[sizeof(copia2) - 1] = '\0';
    a_minusculas(copia1);
    a_minusculas(copia2);
    return strstr(copia1, copia2) != NULL;
}
