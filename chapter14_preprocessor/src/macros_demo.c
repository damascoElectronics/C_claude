/* macros_demo.c - Demostración del preprocessor y macros
 * Compilar normal:  gcc -Wall -std=c99 -o macros_demo macros_demo.c
 * Compilar debug:   gcc -Wall -std=c99 -DDEBUG -o macros_demo macros_demo.c
 */
#include <stdio.h>
#include <assert.h>

/* Constantes */
#define MAX_N 10
#define PI    3.14159265358979

/* Macros con parámetros (bien protegidas con paréntesis) */
#define CUADRADO(x)   ((x) * (x))
#define MAX(a, b)     ((a) > (b) ? (a) : (b))
#define MIN(a, b)     ((a) < (b) ? (a) : (b))
#define ABS(x)        ((x) >= 0 ? (x) : -(x))
#define SWAP(T, a, b) do { T tmp = (a); (a) = (b); (b) = tmp; } while (0)

/* Macro de logging condicional */
#ifdef DEBUG
    #define LOG(fmt, ...) printf("[DEBUG %s:%d] " fmt "\n", __func__, __LINE__, ##__VA_ARGS__)
#else
    #define LOG(fmt, ...) /* nada en producción */
#endif

/* Macro de stringification */
#define STR(x) #x

int main(void) {
    printf("=== Constantes y macros simples ===\n");
    printf("MAX_N = %d\n", MAX_N);
    printf("PI = %.5f\n", PI);

    printf("\n=== Macros con parámetros ===\n");
    int a = 5, b = 3;
    printf("CUADRADO(5) = %d\n", CUADRADO(a));
    printf("MAX(5, 3) = %d\n", MAX(a, b));
    printf("MIN(5, 3) = %d\n", MIN(a, b));
    printf("ABS(-7) = %d\n", ABS(-7));

    printf("\n=== SWAP ===\n");
    printf("Antes: a=%d, b=%d\n", a, b);
    SWAP(int, a, b);
    printf("Después: a=%d, b=%d\n", a, b);

    printf("\n=== Macros predefinidas ===\n");
    printf("Archivo: %s\n", __FILE__);
    printf("Línea actual: %d\n", __LINE__);
    printf("Fecha: %s\n", __DATE__);
    printf("Hora: %s\n", __TIME__);

    printf("\n=== Stringification ===\n");
    printf("STR(MAX_N) = %s\n", STR(MAX_N));
    printf("STR(PI) = %s\n", STR(PI));

    printf("\n=== Logging condicional ===\n");
    LOG("Empezando cálculos con a=%d, b=%d", a, b);
    int resultado = CUADRADO(a) + CUADRADO(b);
    LOG("Resultado = %d", resultado);
    printf("Resultado = %d\n", resultado);

    printf("\n=== assert ===\n");
    int x = 10;
    assert(x > 0);  /* No falla: 10 > 0 */
    printf("assert pasó: x = %d > 0\n", x);

    return 0;
}
