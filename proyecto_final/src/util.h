/* util.h - Funciones auxiliares del proyecto */
#ifndef UTIL_H
#define UTIL_H

#include <time.h>

/* Obtiene la fecha actual en formato "YYYY-MM-DD" */
void fecha_hoy(char *buf, size_t tam);

/* Compara dos fechas "YYYY-MM-DD". Retorna -1, 0 o 1 */
int fecha_comparar(const char *a, const char *b);

/* Días entre dos fechas "YYYY-MM-DD" (a - b) */
int fecha_dias_entre(const char *a, const char *b);

/* Limpia el buffer de stdin */
void limpiar_stdin(void);

/* Lee un string del usuario con límite de tamaño */
void leer_string(const char *prompt, char *buf, int tam);

/* Lee un entero del usuario, repite si no es válido */
int leer_entero(const char *prompt, int min, int max);

/* Convierte string a lowercase in-place */
void a_minusculas(char *s);

/* Verifica si s1 contiene s2 (case-insensitive) */
int contiene(const char *s1, const char *s2);

#endif
