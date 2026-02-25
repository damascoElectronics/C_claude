/* usuario.c - Módulo de usuarios
 * TODO: Implementar todas las funciones declaradas en usuario.h
 * Guíate en la implementación de libro.c como referencia.
 */
#include <stdio.h>
#include <string.h>
#include "usuario.h"
#include "util.h"

void registro_init(RegistroUsuarios *r) {
    r->cantidad = 0;
    r->proximo_id = 1;
}

/* TODO: Implementar las siguientes funciones */
int registro_agregar(RegistroUsuarios *r, const char *nombre,
                     const char *email, const char *telefono) {
    (void)r; (void)nombre; (void)email; (void)telefono;
    /* Tu código aquí */
    return -1;
}

Usuario *registro_buscar_id(RegistroUsuarios *r, int id) {
    (void)r; (void)id;
    /* Tu código aquí */
    return NULL;
}

void registro_buscar_nombre(const RegistroUsuarios *r, const char *query) {
    (void)r; (void)query;
    printf("  [Por implementar]\n");
}

void registro_listar(const RegistroUsuarios *r, int solo_activos) {
    (void)r; (void)solo_activos;
    printf("  [Por implementar]\n");
}

int registro_desactivar(RegistroUsuarios *r, int id) {
    (void)r; (void)id;
    return -1;
}

int registro_cargar(RegistroUsuarios *r, const char *archivo) {
    (void)archivo;
    registro_init(r);
    return 0;
}

int registro_guardar(const RegistroUsuarios *r, const char *archivo) {
    (void)r; (void)archivo;
    return 0;
}
