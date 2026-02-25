/* dinamico.c - Memoria dinámica y linked list
 * Compilar: gcc -Wall -std=c99 -o dinamico dinamico.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --- Linked List --- */
typedef struct Nodo {
    int dato;
    struct Nodo *siguiente;
} Nodo;

Nodo *crear_nodo(int dato) {
    Nodo *n = malloc(sizeof(Nodo));
    if (n == NULL) return NULL;
    n->dato = dato;
    n->siguiente = NULL;
    return n;
}

Nodo *insertar_frente(Nodo *lista, int dato) {
    Nodo *nuevo = crear_nodo(dato);
    if (nuevo == NULL) return lista;
    nuevo->siguiente = lista;
    return nuevo;
}

void imprimir_lista(const Nodo *lista) {
    while (lista != NULL) {
        printf("%d", lista->dato);
        if (lista->siguiente) printf(" → ");
        lista = lista->siguiente;
    }
    printf(" → NULL\n");
}

void liberar_lista(Nodo *lista) {
    while (lista != NULL) {
        Nodo *sig = lista->siguiente;
        free(lista);
        lista = sig;
    }
}

/* Comparador para qsort */
int cmp_int(const void *a, const void *b) {
    return (*(int *)a) - (*(int *)b);
}

int main(void) {
    printf("=== Array dinámico ===\n");
    int n = 5;
    int *arr = malloc(n * sizeof(int));
    if (arr == NULL) { perror("malloc"); return EXIT_FAILURE; }

    for (int i = 0; i < n; i++) arr[i] = (n - i) * 10;
    printf("Original: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");

    qsort(arr, n, sizeof(int), cmp_int);
    printf("Ordenado: ");
    for (int i = 0; i < n; i++) printf("%d ", arr[i]);
    printf("\n");
    free(arr);
    arr = NULL;

    printf("\n=== Linked List ===\n");
    Nodo *lista = NULL;
    for (int i = 1; i <= 5; i++) {
        lista = insertar_frente(lista, i * 10);
    }
    imprimir_lista(lista);
    liberar_lista(lista);
    lista = NULL;
    printf("Lista liberada\n");

    printf("\n=== String dinámico ===\n");
    const char *texto = "Hola Mundo Dinámico";
    char *copia = malloc(strlen(texto) + 1);
    if (copia == NULL) { perror("malloc"); return EXIT_FAILURE; }
    strcpy(copia, texto);
    printf("Copia: \"%s\"\n", copia);
    free(copia);
    copia = NULL;

    return 0;
}
