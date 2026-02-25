/* prestamo.c - Módulo de préstamos
 * TODO: Implementar todas las funciones declaradas en prestamo.h
 * Este es el módulo más complejo — requiere coordinar libros y usuarios.
 */
#include <stdio.h>
#include <string.h>
#include "prestamo.h"
#include "util.h"

void prestamos_init(RegistroPrestamos *r) {
    r->cantidad = 0;
    r->proximo_id = 1;
}

/* TODO: Implementar las siguientes funciones */

int prestamo_registrar(RegistroPrestamos *r, int id_libro, int id_usuario) {
    (void)r; (void)id_libro; (void)id_usuario;
    /* Tu código aquí:
     * 1. Verificar que hay espacio
     * 2. Crear el préstamo con fecha_hoy()
     * 3. Incrementar proximo_id
     * 4. Retornar el id del préstamo nuevo
     */
    return -1;
}

int prestamo_devolver(RegistroPrestamos *r, int id_prestamo) {
    (void)r; (void)id_prestamo;
    /* Tu código aquí:
     * 1. Buscar el préstamo por id
     * 2. Marcar como devuelto con fecha actual
     * 3. Retornar 0 si OK, -1 si no encontrado
     */
    return -1;
}

void prestamos_activos(const RegistroPrestamos *r) {
    (void)r;
    printf("  [Por implementar]\n");
}

void prestamos_vencidos(const RegistroPrestamos *r) {
    (void)r;
    /* Pista: un préstamo es vencido si !devuelto y
     * fecha_dias_entre(hoy, fecha_prestamo) > DIAS_LIMITE */
    printf("  [Por implementar]\n");
}

void prestamos_por_usuario(const RegistroPrestamos *r, int id_usuario) {
    (void)r; (void)id_usuario;
    printf("  [Por implementar]\n");
}

int prestamo_tiene_activo(const RegistroPrestamos *r, int id_libro) {
    for (int i = 0; i < r->cantidad; i++) {
        if (r->prestamos[i].id_libro == id_libro && !r->prestamos[i].devuelto)
            return 1;
    }
    return 0;
}

int prestamos_cargar(RegistroPrestamos *r, const char *archivo) {
    (void)archivo;
    prestamos_init(r);
    return 0;
}

int prestamos_guardar(const RegistroPrestamos *r, const char *archivo) {
    (void)r; (void)archivo;
    return 0;
}
