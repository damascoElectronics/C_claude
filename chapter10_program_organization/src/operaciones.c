/* operaciones.c - Implementación del módulo de operaciones */
#include "operaciones.h"

int suma(int a, int b)    { return a + b; }
int resta(int a, int b)   { return a - b; }
int producto(int a, int b) { return a * b; }

double promedio(int arr[], int n) {
    int suma_total = 0;
    for (int i = 0; i < n; i++) {
        suma_total += arr[i];
    }
    return (double)suma_total / n;
}

/* Estado interno del módulo — no accesible desde fuera */
static int llamadas = 0;

void incrementar(void) {
    llamadas++;
}

int obtener_contador(void) {
    return llamadas;
}
