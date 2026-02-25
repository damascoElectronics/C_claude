/* main.c - Uso del módulo de pila
 * Compilar: gcc -Wall -std=c99 -o programa main.c pila.c
 */
#include <stdio.h>
#include "pila.h"

int main(void) {
    Pila p;
    pila_init(&p);

    printf("=== Usando la pila ===\n");
    printf("¿Vacía? %s\n", pila_vacia(&p) ? "Sí" : "No");

    /* Push de varios valores */
    int valores[] = {10, 20, 30, 40, 50};
    for (int i = 0; i < 5; i++) {
        if (pila_push(&p, valores[i])) {
            printf("Push: %d\n", valores[i]);
        }
    }

    pila_imprimir(&p);

    /* Pop de todos los valores */
    printf("\n--- Pop ---\n");
    int v;
    while (pila_pop(&p, &v)) {
        printf("Pop: %d\n", v);
    }

    printf("¿Vacía? %s\n", pila_vacia(&p) ? "Sí" : "No");

    return 0;
}
