/* adt_lista.h - Abstract Data Type: Lista dinámica */
#ifndef ADT_LISTA_H
#define ADT_LISTA_H

typedef enum {
    LISTA_OK = 0,
    LISTA_VACIA,
    LISTA_LLENA,
    LISTA_ERROR_MEMORIA,
    LISTA_NO_ENCONTRADO
} ListaEstado;

typedef struct Lista Lista;

Lista       *lista_crear(void);
void         lista_destruir(Lista *l);
ListaEstado  lista_insertar(Lista *l, int valor);
ListaEstado  lista_eliminar(Lista *l, int valor);
ListaEstado  lista_buscar(const Lista *l, int valor, int *indice);
int          lista_tamanio(const Lista *l);
void         lista_imprimir(const Lista *l);

#endif
