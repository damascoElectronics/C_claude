/* prestamo.h - Módulo de gestión de préstamos */
#ifndef PRESTAMO_H
#define PRESTAMO_H

#define MAX_PRESTAMOS 1000
#define DIAS_LIMITE   14

typedef struct {
    int  id;
    int  id_libro;
    int  id_usuario;
    char fecha_prestamo[11];
    char fecha_devolucion[11];
    int  devuelto;
} Prestamo;

typedef struct {
    Prestamo prestamos[MAX_PRESTAMOS];
    int      cantidad;
    int      proximo_id;
} RegistroPrestamos;

void     prestamos_init(RegistroPrestamos *r);
int      prestamo_registrar(RegistroPrestamos *r, int id_libro, int id_usuario);
int      prestamo_devolver(RegistroPrestamos *r, int id_prestamo);
void     prestamos_activos(const RegistroPrestamos *r);
void     prestamos_vencidos(const RegistroPrestamos *r);
void     prestamos_por_usuario(const RegistroPrestamos *r, int id_usuario);
int      prestamo_tiene_activo(const RegistroPrestamos *r, int id_libro);

int      prestamos_cargar(RegistroPrestamos *r, const char *archivo);
int      prestamos_guardar(const RegistroPrestamos *r, const char *archivo);

#endif
