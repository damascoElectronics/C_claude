/* libro.h - Módulo de gestión de libros */
#ifndef LIBRO_H
#define LIBRO_H

#define MAX_LIBROS 500

typedef struct {
    int  id;
    char titulo[100];
    char autor[60];
    char isbn[20];
    int  anio;
    int  disponible;
} Libro;

typedef struct {
    Libro libros[MAX_LIBROS];
    int   cantidad;
    int   proximo_id;
} CatalogoLibros;

void  catalogo_init(CatalogoLibros *c);
int   catalogo_agregar(CatalogoLibros *c, const char *titulo, const char *autor,
                       const char *isbn, int anio);
Libro *catalogo_buscar_id(CatalogoLibros *c, int id);
void  catalogo_buscar_titulo(const CatalogoLibros *c, const char *query);
void  catalogo_buscar_autor(const CatalogoLibros *c, const char *query);
int   catalogo_eliminar(CatalogoLibros *c, int id);
void  catalogo_listar(const CatalogoLibros *c, int solo_disponibles);
int   catalogo_marcar_prestado(CatalogoLibros *c, int id, int prestado);

int   catalogo_cargar(CatalogoLibros *c, const char *archivo);
int   catalogo_guardar(const CatalogoLibros *c, const char *archivo);

#endif
