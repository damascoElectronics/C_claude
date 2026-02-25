/* persistencia.c - TODO: implementar si decides centralizar la I/O */
#include <stdio.h>
#include "persistencia.h"

int sistema_cargar(CatalogoLibros *libros, RegistroUsuarios *usuarios,
                   RegistroPrestamos *prestamos, const char *dir) {
    char path[256];
    snprintf(path, sizeof(path), "%s/libros.csv", dir);
    catalogo_cargar(libros, path);
    snprintf(path, sizeof(path), "%s/usuarios.csv", dir);
    registro_cargar(usuarios, path);
    snprintf(path, sizeof(path), "%s/prestamos.csv", dir);
    prestamos_cargar(prestamos, path);
    return 0;
}

int sistema_guardar(const CatalogoLibros *libros, const RegistroUsuarios *usuarios,
                    const RegistroPrestamos *prestamos, const char *dir) {
    char path[256];
    snprintf(path, sizeof(path), "%s/libros.csv", dir);
    catalogo_guardar(libros, path);
    snprintf(path, sizeof(path), "%s/usuarios.csv", dir);
    registro_guardar(usuarios, path);
    snprintf(path, sizeof(path), "%s/prestamos.csv", dir);
    prestamos_guardar(prestamos, path);
    return 0;
}
