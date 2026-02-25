/* adt_lista.c - Implementación oculta del ADT Lista */
#include <stdio.h>
#include <stdlib.h>
#include "adt_lista.h"

#define CAPACIDAD_INICIAL 8

struct Lista {
    int *datos;
    int tamanio;
    int capacidad;
};

Lista *lista_crear(void) {
    Lista *l = malloc(sizeof(Lista));
    if (l == NULL) return NULL;
    l->datos = malloc(CAPACIDAD_INICIAL * sizeof(int));
    if (l->datos == NULL) { free(l); return NULL; }
    l->tamanio = 0;
    l->capacidad = CAPACIDAD_INICIAL;
    return l;
}

void lista_destruir(Lista *l) {
    if (l == NULL) return;
    free(l->datos);
    free(l);
}

ListaEstado lista_insertar(Lista *l, int valor) {
    if (l->tamanio == l->capacidad) {
        int nueva_cap = l->capacidad * 2;
        int *tmp = realloc(l->datos, nueva_cap * sizeof(int));
        if (tmp == NULL) return LISTA_ERROR_MEMORIA;
        l->datos = tmp;
        l->capacidad = nueva_cap;
    }
    l->datos[l->tamanio++] = valor;
    return LISTA_OK;
}

ListaEstado lista_buscar(const Lista *l, int valor, int *indice) {
    for (int i = 0; i < l->tamanio; i++) {
        if (l->datos[i] == valor) {
            if (indice) *indice = i;
            return LISTA_OK;
        }
    }
    return LISTA_NO_ENCONTRADO;
}

ListaEstado lista_eliminar(Lista *l, int valor) {
    int idx;
    if (lista_buscar(l, valor, &idx) != LISTA_OK) return LISTA_NO_ENCONTRADO;
    for (int i = idx; i < l->tamanio - 1; i++) {
        l->datos[i] = l->datos[i + 1];
    }
    l->tamanio--;
    return LISTA_OK;
}

int lista_tamanio(const Lista *l) {
    return l->tamanio;
}

void lista_imprimir(const Lista *l) {
    printf("[");
    for (int i = 0; i < l->tamanio; i++) {
        printf("%d%s", l->datos[i], (i < l->tamanio - 1) ? ", " : "");
    }
    printf("] (tamaño: %d)\n", l->tamanio);
}
