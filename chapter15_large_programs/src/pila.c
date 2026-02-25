/* pila.c - Implementación del módulo de pila */
#include <stdio.h>
#include "pila.h"

void pila_init(Pila *p) {
    p->tope = -1;
}

int pila_push(Pila *p, int valor) {
    if (pila_llena(p)) return 0;
    p->datos[++p->tope] = valor;
    return 1;
}

int pila_pop(Pila *p, int *valor) {
    if (pila_vacia(p)) return 0;
    *valor = p->datos[p->tope--];
    return 1;
}

int pila_peek(const Pila *p, int *valor) {
    if (pila_vacia(p)) return 0;
    *valor = p->datos[p->tope];
    return 1;
}

int pila_vacia(const Pila *p) {
    return p->tope == -1;
}

int pila_llena(const Pila *p) {
    return p->tope == PILA_MAX - 1;
}

void pila_imprimir(const Pila *p) {
    printf("Pila [tope → fondo]: ");
    for (int i = p->tope; i >= 0; i--) {
        printf("%d ", p->datos[i]);
    }
    printf("\n");
}
