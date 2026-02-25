# Capítulo 9 — Functions

## ¿Por qué usar funciones?

Las funciones son el mecanismo principal de abstracción en C. Permiten:
- **Reutilizar código**: escribir una lógica una vez y usarla muchas veces
- **Dividir el problema**: cada función hace una sola cosa (principio de responsabilidad única)
- **Facilitar el testing**: se puede probar cada función de forma independiente
- **Ocultar detalles**: el llamador solo necesita saber qué hace la función, no cómo

## Definición de una función

```c
tipo_retorno nombre_funcion(parametros) {
    cuerpo;
    return valor;   // Opcional si tipo_retorno es void
}
```

Ejemplo completo:
```c
int max(int a, int b) {
    return (a > b) ? a : b;
}

void saludar(const char *nombre) {
    printf("Hola, %s!\n", nombre);
    // No necesita return
}
```

## Function declarations (prototipos)

Si una función se define **después** de donde se usa, el compilador necesita un **prototype** (declaración adelantada):

```c
// Prototipo: le dice al compilador la firma de la función
int max(int a, int b);

int main(void) {
    printf("%d\n", max(3, 7));  // OK: el compilador ya conoce max
    return 0;
}

// Definición puede estar después
int max(int a, int b) {
    return (a > b) ? a : b;
}
```

Los prototipos normalmente van en un **header file** (`.h`).

## Paso de parámetros: call by value

En C, todos los argumentos se pasan **por valor**: la función recibe una **copia** del argumento original. Las modificaciones dentro de la función NO afectan a la variable original:

```c
void doblar(int x) {
    x = x * 2;  // Solo modifica la copia local
}

int main(void) {
    int n = 5;
    doblar(n);
    printf("%d\n", n);  // Imprime 5, no 10
    return 0;
}
```

Para modificar la variable original, se usa un **puntero** (capítulo 11):
```c
void doblar(int *x) {
    *x = *x * 2;  // Modifica el valor en la dirección apuntada
}
doblar(&n);  // Pasa la dirección de n
```

## Variables locales y `static`

Las variables declaradas dentro de una función son **locales** — existen solo durante la ejecución de esa función:

```c
void contador(void) {
    int count = 0;   // Se reinicia en cada llamada
    count++;
    printf("%d\n", count);  // Siempre imprime 1
}
```

Con `static`, la variable persiste entre llamadas:

```c
void contador(void) {
    static int count = 0;  // Se inicializa una sola vez
    count++;
    printf("%d\n", count);  // 1, 2, 3, 4...
}
```

## El tipo de retorno `void`

Una función que no retorna valor usa `void` como tipo de retorno. Se puede usar `return;` sin valor para salir anticipadamente:

```c
void validar(int n) {
    if (n < 0) {
        printf("Error: valor negativo\n");
        return;  // Salida anticipada
    }
    printf("Valor válido: %d\n", n);
}
```

## Recursión

Una función puede llamarse a sí misma. Toda función recursiva necesita:
1. Un **caso base** que termine la recursión
2. Un **caso recursivo** que reduzca el problema

```c
int factorial(int n) {
    if (n <= 1) return 1;          // Caso base
    return n * factorial(n - 1);   // Caso recursivo
}
```

**Precaución**: cada llamada recursiva consume stack. Si la recursión es muy profunda, puede causar **stack overflow**. Muchos problemas recursivos se pueden reescribir de forma iterativa con mejor rendimiento.

## Funciones inline (C99)

La keyword `inline` sugiere al compilador insertar el cuerpo de la función directamente en el lugar de la llamada, evitando el overhead del call:

```c
inline int cuadrado(int x) {
    return x * x;
}
```

El compilador puede ignorar esta sugerencia. Es útil para funciones muy pequeñas y frecuentemente llamadas.

## Argumentos de `main`

`main` puede recibir argumentos de la línea de comandos:

```c
int main(int argc, char *argv[]) {
    printf("Número de argumentos: %d\n", argc);
    for (int i = 0; i < argc; i++) {
        printf("argv[%d] = %s\n", i, argv[i]);
    }
    return 0;
}
```

- `argc` — argument count (número de argumentos, incluyendo el nombre del programa)
- `argv` — argument vector (array de strings con los argumentos)
