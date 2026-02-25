/* main.c - Sistema de Gestión de Biblioteca
 * Compilar: make (en src/) o:
 * gcc -Wall -std=c99 -o biblioteca main.c libro.c usuario.c prestamo.c util.c
 *
 * NOTA: Los archivos usuario.c, prestamo.c quedan como ejercicio para completar.
 * Solo libro.c y util.c están implementados como punto de partida.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "libro.h"
#include "usuario.h"
#include "prestamo.h"
#include "util.h"

#define ARCHIVO_LIBROS    "libros.csv"
#define ARCHIVO_USUARIOS  "usuarios.csv"
#define ARCHIVO_PRESTAMOS "prestamos.csv"

/* Estado global del sistema */
static CatalogoLibros   catalogo;
static RegistroUsuarios usuarios;
static RegistroPrestamos prestamos;

/* ---- Menús ---- */

void menu_libros(void) {
    int opcion;
    do {
        printf("\n=== Gestión de Libros ===\n");
        printf("1. Agregar libro\n");
        printf("2. Listar todos\n");
        printf("3. Listar disponibles\n");
        printf("4. Buscar por título\n");
        printf("5. Buscar por autor\n");
        printf("6. Eliminar libro\n");
        printf("0. Volver\n");
        opcion = leer_entero("Opción: ", 0, 6);

        char titulo[100], autor[60], isbn[20];
        int anio, id;

        switch (opcion) {
            case 1:
                leer_string("Título: ", titulo, sizeof(titulo));
                leer_string("Autor: ", autor, sizeof(autor));
                leer_string("ISBN: ", isbn, sizeof(isbn));
                anio = leer_entero("Año: ", 1000, 2100);
                id = catalogo_agregar(&catalogo, titulo, autor, isbn, anio);
                if (id > 0) printf("  Libro agregado con ID %d\n", id);
                else printf("  Error: catálogo lleno\n");
                break;

            case 2: catalogo_listar(&catalogo, 0); break;
            case 3: catalogo_listar(&catalogo, 1); break;

            case 4:
                leer_string("Buscar título: ", titulo, sizeof(titulo));
                catalogo_buscar_titulo(&catalogo, titulo);
                break;

            case 5:
                leer_string("Buscar autor: ", autor, sizeof(autor));
                catalogo_buscar_autor(&catalogo, autor);
                break;

            case 6:
                id = leer_entero("ID del libro a eliminar: ", 1, 99999);
                {
                    int r = catalogo_eliminar(&catalogo, id);
                    if (r == 0) printf("  Libro eliminado\n");
                    else if (r == -2) printf("  Error: el libro está prestado\n");
                    else printf("  Error: libro no encontrado\n");
                }
                break;
        }
    } while (opcion != 0);
}

void menu_principal(void) {
    int opcion;
    do {
        printf("\n╔═══════════════════════════════╗\n");
        printf("║   Sistema de Biblioteca        ║\n");
        printf("╠═══════════════════════════════╣\n");
        printf("║ 1. Gestión de Libros           ║\n");
        printf("║ 2. Gestión de Usuarios         ║\n");
        printf("║ 3. Gestión de Préstamos        ║\n");
        printf("║ 0. Salir                       ║\n");
        printf("╚═══════════════════════════════╝\n");
        opcion = leer_entero("Opción: ", 0, 3);

        switch (opcion) {
            case 1: menu_libros(); break;
            case 2: printf("  [Por implementar — Ejercicio]\n"); break;
            case 3: printf("  [Por implementar — Ejercicio]\n"); break;
            case 0: printf("¡Hasta luego!\n"); break;
        }
    } while (opcion != 0);
}

int main(void) {
    /* Cargar datos */
    printf("Cargando datos...\n");
    catalogo_init(&catalogo);
    registro_init(&usuarios);
    prestamos_init(&prestamos);

    catalogo_cargar(&catalogo, ARCHIVO_LIBROS);
    registro_cargar(&usuarios, ARCHIVO_USUARIOS);
    prestamos_cargar(&prestamos, ARCHIVO_PRESTAMOS);

    printf("  %d libro(s) cargado(s)\n", catalogo.cantidad);
    printf("  %d usuario(s) cargado(s)\n", usuarios.cantidad);
    printf("  %d préstamo(s) cargado(s)\n", prestamos.cantidad);

    menu_principal();

    /* Guardar datos al salir */
    printf("Guardando datos...\n");
    catalogo_guardar(&catalogo, ARCHIVO_LIBROS);
    registro_guardar(&usuarios, ARCHIVO_USUARIOS);
    prestamos_guardar(&prestamos, ARCHIVO_PRESTAMOS);

    return EXIT_SUCCESS;
}
