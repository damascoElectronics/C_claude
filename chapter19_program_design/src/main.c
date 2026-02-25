/* main.c - Uso del ADT Lista
 * Compilar: gcc -Wall -std=c99 -o programa main.c adt_lista.c
 */
#include <stdio.h>
#include <stdlib.h>
#include "adt_lista.h"

int main(void) {
    Lista *l = lista_crear();
    if (l == NULL) {
        fprintf(stderr, "Error: no se pudo crear la lista\n");
        return EXIT_FAILURE;
    }

    printf("=== Insertando elementos ===\n");
    int valores[] = {42, 17, 8, 99, 34, 56};
    for (int i = 0; i < 6; i++) {
        if (lista_insertar(l, valores[i]) != LISTA_OK) {
            fprintf(stderr, "Error insertando %d\n", valores[i]);
        }
    }
    lista_imprimir(l);

    printf("\n=== Búsqueda ===\n");
    int idx;
    int buscar[] = {99, 100};
    for (int i = 0; i < 2; i++) {
        if (lista_buscar(l, buscar[i], &idx) == LISTA_OK)
            printf("%d encontrado en índice %d\n", buscar[i], idx);
        else
            printf("%d no encontrado\n", buscar[i]);
    }

    printf("\n=== Eliminación ===\n");
    lista_eliminar(l, 17);
    printf("Después de eliminar 17: ");
    lista_imprimir(l);

    lista_destruir(l);
    printf("\nLista destruida correctamente\n");

    return EXIT_SUCCESS;
}
