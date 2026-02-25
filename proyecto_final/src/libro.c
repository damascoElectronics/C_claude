/* libro.c - Implementación del módulo de libros */
#include <stdio.h>
#include <string.h>
#include "libro.h"
#include "util.h"

void catalogo_init(CatalogoLibros *c) {
    c->cantidad = 0;
    c->proximo_id = 1;
}

int catalogo_agregar(CatalogoLibros *c, const char *titulo, const char *autor,
                     const char *isbn, int anio) {
    if (c->cantidad >= MAX_LIBROS) return -1;
    Libro *l = &c->libros[c->cantidad];
    l->id = c->proximo_id++;
    strncpy(l->titulo, titulo, sizeof(l->titulo) - 1); l->titulo[sizeof(l->titulo)-1] = '\0';
    strncpy(l->autor,  autor,  sizeof(l->autor) - 1);  l->autor[sizeof(l->autor)-1] = '\0';
    strncpy(l->isbn,   isbn,   sizeof(l->isbn) - 1);   l->isbn[sizeof(l->isbn)-1] = '\0';
    l->anio = anio;
    l->disponible = 1;
    c->cantidad++;
    return l->id;
}

Libro *catalogo_buscar_id(CatalogoLibros *c, int id) {
    for (int i = 0; i < c->cantidad; i++) {
        if (c->libros[i].id == id) return &c->libros[i];
    }
    return NULL;
}

void catalogo_buscar_titulo(const CatalogoLibros *c, const char *query) {
    int encontrados = 0;
    for (int i = 0; i < c->cantidad; i++) {
        if (contiene(c->libros[i].titulo, query)) {
            const Libro *l = &c->libros[i];
            printf("  [%d] \"%s\" — %s (%d) %s\n",
                   l->id, l->titulo, l->autor, l->anio,
                   l->disponible ? "[disponible]" : "[prestado]");
            encontrados++;
        }
    }
    if (encontrados == 0) printf("  No se encontraron libros con \"%s\"\n", query);
}

void catalogo_buscar_autor(const CatalogoLibros *c, const char *query) {
    int encontrados = 0;
    for (int i = 0; i < c->cantidad; i++) {
        if (contiene(c->libros[i].autor, query)) {
            const Libro *l = &c->libros[i];
            printf("  [%d] \"%s\" — %s (%d) %s\n",
                   l->id, l->titulo, l->autor, l->anio,
                   l->disponible ? "[disponible]" : "[prestado]");
            encontrados++;
        }
    }
    if (encontrados == 0) printf("  No se encontraron libros de \"%s\"\n", query);
}

int catalogo_eliminar(CatalogoLibros *c, int id) {
    for (int i = 0; i < c->cantidad; i++) {
        if (c->libros[i].id == id) {
            if (!c->libros[i].disponible) return -2;  /* Está prestado */
            /* Desplazar el resto */
            for (int j = i; j < c->cantidad - 1; j++) {
                c->libros[j] = c->libros[j + 1];
            }
            c->cantidad--;
            return 0;
        }
    }
    return -1;  /* No encontrado */
}

void catalogo_listar(const CatalogoLibros *c, int solo_disponibles) {
    printf("%-4s %-35s %-25s %-6s %-12s\n",
           "ID", "Título", "Autor", "Año", "Estado");
    printf("%-4s %-35s %-25s %-6s %-12s\n",
           "----", "-----------------------------------",
           "-------------------------", "------", "------------");
    int mostrados = 0;
    for (int i = 0; i < c->cantidad; i++) {
        const Libro *l = &c->libros[i];
        if (solo_disponibles && !l->disponible) continue;
        printf("%-4d %-35.35s %-25.25s %-6d %-12s\n",
               l->id, l->titulo, l->autor, l->anio,
               l->disponible ? "disponible" : "prestado");
        mostrados++;
    }
    printf("Total: %d libro(s)\n", mostrados);
}

int catalogo_marcar_prestado(CatalogoLibros *c, int id, int prestado) {
    Libro *l = catalogo_buscar_id(c, id);
    if (l == NULL) return -1;
    l->disponible = !prestado;
    return 0;
}

int catalogo_cargar(CatalogoLibros *c, const char *archivo) {
    FILE *f = fopen(archivo, "r");
    if (f == NULL) return 0;  /* No hay archivo todavía */
    catalogo_init(c);
    char linea[256];
    while (fgets(linea, sizeof(linea), f) != NULL) {
        Libro l;
        if (sscanf(linea, "%d,%99[^,],%59[^,],%19[^,],%d,%d",
                   &l.id, l.titulo, l.autor, l.isbn, &l.anio, &l.disponible) == 6) {
            if (c->cantidad < MAX_LIBROS) {
                c->libros[c->cantidad++] = l;
                if (l.id >= c->proximo_id) c->proximo_id = l.id + 1;
            }
        }
    }
    fclose(f);
    return c->cantidad;
}

int catalogo_guardar(const CatalogoLibros *c, const char *archivo) {
    FILE *f = fopen(archivo, "w");
    if (f == NULL) return -1;
    for (int i = 0; i < c->cantidad; i++) {
        const Libro *l = &c->libros[i];
        fprintf(f, "%d,%s,%s,%s,%d,%d\n",
                l->id, l->titulo, l->autor, l->isbn, l->anio, l->disponible);
    }
    fclose(f);
    return c->cantidad;
}
