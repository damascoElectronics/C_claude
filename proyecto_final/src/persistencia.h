/* persistencia.h - Funciones de carga/guardado del sistema completo
 * Alternativa: centralizar toda la I/O aquí en lugar de en cada módulo
 */
#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H

#include "libro.h"
#include "usuario.h"
#include "prestamo.h"

/* Carga todos los datos del sistema */
int sistema_cargar(CatalogoLibros *libros,
                   RegistroUsuarios *usuarios,
                   RegistroPrestamos *prestamos,
                   const char *dir);

/* Guarda todos los datos del sistema */
int sistema_guardar(const CatalogoLibros *libros,
                    const RegistroUsuarios *usuarios,
                    const RegistroPrestamos *prestamos,
                    const char *dir);

#endif
