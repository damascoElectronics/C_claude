# Capítulo 19 — Program Design

## Principios de diseño en C

Aunque C no tiene orientación a objetos nativa, se pueden aplicar principios de diseño sólidos que hacen el código más mantenible, extensible y libre de bugs.

## Programación top-down vs bottom-up

### Top-down (de arriba hacia abajo)

Empezar desde la descripción de alto nivel y descomponer en partes más pequeñas:

```
Problema: Sistema de gestión de inventario
  → Módulo de productos
  → Módulo de usuarios
  → Módulo de reportes
    → Generar reporte de stock
    → Generar reporte de ventas
```

### Bottom-up (de abajo hacia arriba)

Construir primero las piezas más básicas y luego ensamblarlas:

```
Implementar: nodo de lista enlazada
           → lista enlazada
           → cola con prioridad
           → sistema de tareas
```

En la práctica se usa una combinación: diseño top-down, implementación bottom-up.

## Modularización

Dividir el programa en **módulos** con responsabilidades claras. Un módulo en C consta de un `.c` (implementación) y un `.h` (interfaz):

```
inventario/
├── producto.h / producto.c    → gestión de productos
├── usuario.h  / usuario.c     → gestión de usuarios
├── reporte.h  / reporte.c     → generación de reportes
└── main.c                     → orquestación
```

**Principios para módulos bien diseñados**:
- **Alta cohesión**: todo lo que está en un módulo debe estar relacionado
- **Bajo acoplamiento**: los módulos deben depender poco entre sí
- **Ocultamiento de información**: usa `static` para esconder detalles de implementación

## Abstract Data Types (ADT)

Un **ADT** define una estructura de datos por sus **operaciones** (qué puede hacer), no por su implementación interna. El usuario del ADT no necesita saber cómo está implementado:

```c
// lista.h — La interfaz (el contrato)
typedef struct Lista Lista;  // Tipo opaco: el usuario no ve la estructura interna

Lista *lista_crear(void);
void   lista_destruir(Lista *l);
int    lista_insertar(Lista *l, int valor);
int    lista_buscar(const Lista *l, int valor);
int    lista_tamanio(const Lista *l);
```

```c
// lista.c — La implementación (oculta)
struct Lista {  // Definición real, solo visible en este archivo
    int *datos;
    int capacidad;
    int tamanio;
};
```

## Diseño de la interfaz de funciones

Buenas prácticas:

1. **Nombres descriptivos**: `calcular_promedio` no `calc` ni `cp`
2. **Un propósito por función**: si la función hace dos cosas independientes, sepáralas
3. **Parámetros por valor vs puntero**:
   - Por valor: para tipos pequeños (`int`, `double`, structs pequeños)
   - Por puntero const: para leer structs grandes (`const MiStruct *`)
   - Por puntero: para modificar el original
4. **Retornar errores**: usa el retorno para indicar éxito/fallo; usa puntero para el resultado:

```c
// Mala interfaz:
int buscar(Lista *l, int valor);  // ¿Retorna el índice? ¿-1 si no está?

// Mejor interfaz:
typedef enum { OK = 0, NO_ENCONTRADO, ERROR_MEMORIA } Estado;
Estado lista_buscar(const Lista *l, int valor, int *indice);
```

## Manejo de errores

C no tiene excepciones. Las estrategias son:
- **Retorno de código de error**: la función retorna 0/OK o un código de error
- **Variable global `errno`**: usada por funciones de la standard library
- **Callback de error**: pasar una función que se llama al producirse un error
- **Abortar (`assert`, `abort`)**: para errores que "nunca deberían ocurrir"

```c
#include <errno.h>
FILE *f = fopen("archivo.txt", "r");
if (f == NULL) {
    perror("Error abriendo archivo");  // Imprime el mensaje de errno
    return EXIT_FAILURE;
}
```

## Defensiva programming

Validar las precondiciones de las funciones:

```c
double dividir(double a, double b) {
    if (b == 0.0) {
        fprintf(stderr, "Error: división por cero en dividir()\n");
        return 0.0;  // o NAN, o terminar el programa
    }
    return a / b;
}
```

## Invariantes de datos

Un **invariante** es una condición que siempre es verdadera para una estructura de datos:

```c
// Invariante de una pila: 0 <= tope <= CAPACIDAD_MAX
// La función pila_push debe mantener este invariante
int pila_push(Pila *p, int v) {
    assert(p->tope >= 0 && p->tope < CAPACIDAD_MAX);
    if (p->tope == CAPACIDAD_MAX - 1) return 0;  // Llena
    p->datos[++p->tope] = v;
    assert(p->tope >= 0 && p->tope < CAPACIDAD_MAX);  // Invariante se mantiene
    return 1;
}
```

## Refactoring gradual

Cuando el código crece, es normal refactorizar:
1. Extraer código repetido a funciones
2. Renombrar para mayor claridad
3. Dividir funciones largas (más de ~30 líneas suele ser señal de alerta)
4. Crear nuevos módulos cuando un `.c` crece demasiado

La refactorización se hace más segura con tests que verifiquen que el comportamiento no cambió.
