/* structs_demo.c - Demostración de struct, enum y union
 * Compilar: gcc -Wall -std=c99 -o structs_demo structs_demo.c -lm
 */
#include <stdio.h>
#include <math.h>
#include <string.h>

/* Typedef + struct */
typedef struct {
    double x, y;
} Punto;

typedef struct {
    char nombre[50];
    int edad;
    double altura;
} Persona;

/* Enum */
typedef enum {
    LUNES = 1, MARTES, MIERCOLES, JUEVES, VIERNES, SABADO, DOMINGO
} DiaSemana;

/* Tagged union */
typedef enum { ENTERO, FLOTANTE } TipoNum;
typedef struct {
    TipoNum tipo;
    union { int i; double f; } val;
} Numero;

/* Funciones */
double distancia(const Punto *a, const Punto *b) {
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    return sqrt(dx * dx + dy * dy);
}

const char *nombre_dia(DiaSemana d) {
    const char *nombres[] = {"", "Lunes","Martes","Miércoles","Jueves","Viernes","Sábado","Domingo"};
    return (d >= LUNES && d <= DOMINGO) ? nombres[d] : "Inválido";
}

int main(void) {
    printf("=== Struct Punto ===\n");
    Punto a = {0.0, 0.0};
    Punto b = {3.0, 4.0};
    printf("A = (%.1f, %.1f)\n", a.x, a.y);
    printf("B = (%.1f, %.1f)\n", b.x, b.y);
    printf("Distancia A-B = %.2f\n", distancia(&a, &b));

    printf("\n=== Struct Persona ===\n");
    Persona p;
    strncpy(p.nombre, "Ana García", sizeof(p.nombre) - 1);
    p.nombre[sizeof(p.nombre) - 1] = '\0';
    p.edad = 28;
    p.altura = 1.65;
    printf("Nombre: %s\n", p.nombre);
    printf("Edad:   %d años\n", p.edad);
    printf("Altura: %.2f m\n", p.altura);

    printf("\n=== Enum DiaSemana ===\n");
    DiaSemana hoy = JUEVES;
    printf("Hoy es %s (%d)\n", nombre_dia(hoy), hoy);
    for (DiaSemana d = LUNES; d <= DOMINGO; d++) {
        printf("  %d: %s%s\n", d, nombre_dia(d), (d >= SABADO) ? " (fin de semana)" : "");
    }

    printf("\n=== Tagged Union ===\n");
    Numero n1 = {ENTERO, {.i = 42}};
    Numero n2 = {FLOTANTE, {.f = 3.14}};

    Numero nums[] = {n1, n2};
    for (int i = 0; i < 2; i++) {
        if (nums[i].tipo == ENTERO)
            printf("Entero:  %d\n", nums[i].val.i);
        else
            printf("Flotante: %.2f\n", nums[i].val.f);
    }

    return 0;
}
