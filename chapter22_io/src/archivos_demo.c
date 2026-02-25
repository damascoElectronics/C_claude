/* archivos_demo.c - I/O de archivos: texto y binario
 * Compilar: gcc -Wall -std=c99 -o archivos_demo archivos_demo.c
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char nombre[30];
    int edad;
    double salario;
} Empleado;

void escribir_texto(const char *archivo) {
    FILE *f = fopen(archivo, "w");
    if (f == NULL) { perror("fopen"); return; }

    const char *nombres[] = {"Ana García", "Carlos López", "María Rodríguez"};
    int edades[] = {28, 35, 42};
    double salarios[] = {45000.0, 60000.0, 55000.0};

    for (int i = 0; i < 3; i++) {
        fprintf(f, "%s,%d,%.2f\n", nombres[i], edades[i], salarios[i]);
    }
    fclose(f);
    printf("Archivo de texto escrito: %s\n", archivo);
}

void leer_texto(const char *archivo) {
    FILE *f = fopen(archivo, "r");
    if (f == NULL) { perror("fopen"); return; }

    printf("\nContenido de %s:\n", archivo);
    char linea[100];
    while (fgets(linea, sizeof(linea), f) != NULL) {
        /* Parsear CSV con sscanf */
        char nombre[30];
        int edad;
        double salario;
        if (sscanf(linea, "%29[^,],%d,%lf", nombre, &edad, &salario) == 3) {
            printf("  Nombre: %-20s Edad: %d  Salario: %.2f\n",
                   nombre, edad, salario);
        }
    }
    fclose(f);
}

void escribir_binario(const char *archivo) {
    FILE *f = fopen(archivo, "wb");
    if (f == NULL) { perror("fopen"); return; }

    Empleado emps[] = {
        {"Ana García", 28, 45000.0},
        {"Carlos López", 35, 60000.0},
        {"María Rodríguez", 42, 55000.0}
    };
    fwrite(emps, sizeof(Empleado), 3, f);
    fclose(f);
    printf("\nArchivo binario escrito: %s\n", archivo);
}

void leer_binario(const char *archivo) {
    FILE *f = fopen(archivo, "rb");
    if (f == NULL) { perror("fopen"); return; }

    /* Obtener tamaño */
    fseek(f, 0, SEEK_END);
    long tamanio = ftell(f);
    rewind(f);
    int n = (int)(tamanio / sizeof(Empleado));
    printf("Empleados en binario (%d registros):\n", n);

    Empleado emp;
    while (fread(&emp, sizeof(Empleado), 1, f) == 1) {
        printf("  %-20s %3d  %.2f\n", emp.nombre, emp.edad, emp.salario);
    }
    fclose(f);
}

int main(void) {
    printf("=== I/O de texto ===\n");
    escribir_texto("/tmp/empleados.csv");
    leer_texto("/tmp/empleados.csv");

    printf("\n=== I/O binaria ===\n");
    escribir_binario("/tmp/empleados.bin");
    leer_binario("/tmp/empleados.bin");

    return 0;
}
