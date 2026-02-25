/* errores_demo.c - Estrategias de manejo de errores
 * Compilar: gcc -Wall -std=c99 -o errores_demo errores_demo.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <assert.h>

typedef enum { OK = 0, ERR_ARCHIVO, ERR_MEMORIA, ERR_FORMATO } Error;

const char *error_str(Error e) {
    switch (e) {
        case OK:          return "OK";
        case ERR_ARCHIVO: return "Error de archivo";
        case ERR_MEMORIA: return "Error de memoria";
        case ERR_FORMATO: return "Error de formato";
        default:          return "Error desconocido";
    }
}

/* Función que propaga errores con goto-cleanup */
Error contar_lineas(const char *nombre, int *resultado) {
    FILE *f = NULL;
    char *linea = NULL;
    Error ret = OK;
    int count = 0;

    f = fopen(nombre, "r");
    if (f == NULL) { ret = ERR_ARCHIVO; goto limpieza; }

    linea = malloc(1024);
    if (linea == NULL) { ret = ERR_MEMORIA; goto limpieza; }

    while (fgets(linea, 1024, f) != NULL) count++;
    *resultado = count;

limpieza:
    free(linea);
    if (f) fclose(f);
    return ret;
}

/* Función con assert para precondiciones */
double calcular_promedio(const int *arr, int n) {
    assert(arr != NULL);
    assert(n > 0);
    long suma = 0;
    for (int i = 0; i < n; i++) suma += arr[i];
    return (double)suma / n;
}

int main(void) {
    printf("=== errno y perror ===\n");
    FILE *f = fopen("/no/existe/archivo.txt", "r");
    if (f == NULL) {
        printf("errno = %d\n", errno);
        printf("strerror: %s\n", strerror(errno));
        perror("fopen");
    }

    printf("\n=== Propagación de errores ===\n");
    int lineas = 0;
    Error e = contar_lineas("/etc/hostname", &lineas);
    if (e == OK)
        printf("/etc/hostname tiene %d línea(s)\n", lineas);
    else
        printf("Error contando líneas: %s\n", error_str(e));

    e = contar_lineas("/no/existe.txt", &lineas);
    printf("Archivo inexistente: %s\n", error_str(e));

    printf("\n=== assert ===\n");
    int datos[] = {10, 20, 30, 40, 50};
    double prom = calcular_promedio(datos, 5);
    printf("Promedio: %.2f\n", prom);
    /* calcular_promedio(NULL, 5); ← Abortaría con assert */
    /* calcular_promedio(datos, 0); ← Abortaría con assert */

    printf("\n=== strtol con detección de error ===\n");
    const char *entradas[] = {"123", "456abc", "xyz", "9999999999999"};
    for (int i = 0; i < 4; i++) {
        char *end;
        errno = 0;
        long n = strtol(entradas[i], &end, 10);
        if (errno == ERANGE)
            printf("\"%s\" → ERANGE (fuera de rango)\n", entradas[i]);
        else if (end == entradas[i])
            printf("\"%s\" → Sin dígitos válidos\n", entradas[i]);
        else
            printf("\"%s\" → %ld (resto: \"%s\")\n", entradas[i], n, end);
    }

    return EXIT_SUCCESS;
}
