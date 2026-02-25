/* pila.h - Interfaz del módulo de pila (stack)
 * Include guard para evitar inclusión múltiple
 */
#ifndef PILA_H
#define PILA_H

#define PILA_MAX 100

typedef struct {
    int datos[PILA_MAX];
    int tope;
} Pila;

void pila_init(Pila *p);
int  pila_push(Pila *p, int valor);
int  pila_pop(Pila *p, int *valor);
int  pila_peek(const Pila *p, int *valor);
int  pila_vacia(const Pila *p);
int  pila_llena(const Pila *p);
void pila_imprimir(const Pila *p);

#endif
