# Capítulo 16 — Structures, Unions y Enumerations

## Structures (`struct`)

Una **structure** agrupa variables relacionadas de distintos tipos bajo un mismo nombre:

```c
struct Punto {
    double x;
    double y;
};

struct Persona {
    char nombre[50];
    int edad;
    double altura;
};
```

### Declaración e inicialización

```c
struct Punto p1;           // Sin inicializar
struct Punto p2 = {3.0, 4.0};   // Positional
struct Punto p3 = {.x = 3.0, .y = 4.0};  // Designated (C99, preferido)

// Acceso a miembros: operador .
p1.x = 1.0;
p1.y = 2.0;
printf("(%f, %f)\n", p1.x, p1.y);
```

### `typedef` para simplificar nombres

```c
typedef struct {
    double x;
    double y;
} Punto;

// Ahora puedes usar Punto directamente (sin struct)
Punto p = {3.0, 4.0};
```

### Structs y punteros: operador `->`

Cuando tienes un puntero a un struct, usa `->` en lugar de `(*ptr).campo`:

```c
Punto *ptr = &p;
printf("%f\n", (*ptr).x);  // Equivalente...
printf("%f\n", ptr->x);    // ...pero más legible (preferido)
```

### Structs como argumentos de funciones

Pasados por valor (se copia el struct completo). Para eficiencia, pasa por puntero:

```c
// Por valor: ineficiente para structs grandes
double distancia(Punto p1, Punto p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    return sqrt(dx*dx + dy*dy);
}

// Por puntero const: eficiente, no modifica el original
double distancia_ptr(const Punto *p1, const Punto *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    return sqrt(dx*dx + dy*dy);
}
```

### Structs anidados

```c
typedef struct {
    double x, y;
} Punto;

typedef struct {
    Punto centro;
    double radio;
} Circulo;

Circulo c = {{0.0, 0.0}, 5.0};
printf("Centro: (%.1f, %.1f)\n", c.centro.x, c.centro.y);
printf("Radio: %.1f\n", c.radio);
```

## Enumerations (`enum`)

Un `enum` define un conjunto de constantes enteras con nombres descriptivos:

```c
enum DiaSemana {
    LUNES = 1,
    MARTES,
    MIERCOLES,
    JUEVES,
    VIERNES,
    SABADO,
    DOMINGO
};

enum DiaSemana hoy = MIERCOLES;

if (hoy == MIERCOLES) {
    printf("Mitad de la semana\n");
}
```

Si no se asignan valores, empieza en 0 e incrementa de uno en uno. Con `= 1`, `LUNES=1`, `MARTES=2`, etc.

`typedef` con enum:
```c
typedef enum { FALSO = 0, VERDADERO = 1 } Bool;
```

Los `enum` son más legibles y seguros que los `#define` para conjuntos de constantes relacionadas.

## Unions

Una **union** es como un struct, pero todos los miembros **comparten el mismo espacio de memoria**. Solo puede almacenar un valor a la vez:

```c
union Numero {
    int i;
    float f;
    double d;
};

union Numero n;
n.i = 42;
printf("%d\n", n.i);   // 42
n.f = 3.14f;           // ¡Sobreescribe el espacio!
printf("%f\n", n.f);   // 3.14 (n.i ahora tiene basura)
```

El tamaño de una union es el tamaño del miembro más grande.

### Uso común: tagged union (discriminated union)

Combinar un `enum` con una `union` para saber cuál miembro está activo:

```c
typedef enum { ENTERO, FLOTANTE, CADENA } TipoDato;

typedef struct {
    TipoDato tipo;
    union {
        int i;
        double f;
        char s[50];
    } valor;
} Dato;

Dato d;
d.tipo = ENTERO;
d.valor.i = 42;

if (d.tipo == ENTERO) {
    printf("Entero: %d\n", d.valor.i);
}
```

## Bit fields

Los structs pueden tener campos de ancho de bits específico, útil para interfaces con hardware o protocolos de red:

```c
struct Flags {
    unsigned int activo   : 1;  // 1 bit
    unsigned int modo     : 2;  // 2 bits (valores 0-3)
    unsigned int prioridad: 4;  // 4 bits (valores 0-15)
};
```
