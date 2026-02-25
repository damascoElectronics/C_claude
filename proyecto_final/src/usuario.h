/* usuario.h - Módulo de gestión de usuarios */
#ifndef USUARIO_H
#define USUARIO_H

#define MAX_USUARIOS 200

typedef struct {
    int  id;
    char nombre[60];
    char email[80];
    char telefono[20];
    int  activo;
} Usuario;

typedef struct {
    Usuario usuarios[MAX_USUARIOS];
    int     cantidad;
    int     proximo_id;
} RegistroUsuarios;

void     registro_init(RegistroUsuarios *r);
int      registro_agregar(RegistroUsuarios *r, const char *nombre,
                          const char *email, const char *telefono);
Usuario *registro_buscar_id(RegistroUsuarios *r, int id);
void     registro_buscar_nombre(const RegistroUsuarios *r, const char *query);
void     registro_listar(const RegistroUsuarios *r, int solo_activos);
int      registro_desactivar(RegistroUsuarios *r, int id);

int      registro_cargar(RegistroUsuarios *r, const char *archivo);
int      registro_guardar(const RegistroUsuarios *r, const char *archivo);

#endif
