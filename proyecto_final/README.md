# Proyecto Final — Sistema de Gestión de Biblioteca

## Descripción

Desarrollar un **sistema de gestión de biblioteca** en C que ponga en práctica todos los conceptos del curso. El sistema permite gestionar libros, usuarios y préstamos, con persistencia de datos en archivos.

## Objetivos de aprendizaje

Este proyecto integra los siguientes conceptos:
- **Structs y enums** (capítulos 16) para modelar las entidades
- **Dynamic memory y linked lists** (capítulo 17) para estructuras de datos flexibles
- **Modularización** (capítulos 10, 15) con múltiples archivos .c/.h
- **I/O de archivos** (capítulo 22) para persistencia
- **Strings** (capítulo 13) para búsqueda y manipulación
- **Manejo de errores** (capítulo 24) con códigos de retorno
- **Program design y ADTs** (capítulo 19)

## Entidades del sistema

### Libro
```c
typedef struct {
    int     id;
    char    titulo[100];
    char    autor[60];
    char    isbn[20];
    int     anio;
    int     disponible;  // 1 = disponible, 0 = prestado
} Libro;
```

### Usuario
```c
typedef struct {
    int  id;
    char nombre[60];
    char email[80];
    char telefono[20];
    int  activo;
} Usuario;
```

### Préstamo
```c
typedef struct {
    int  id;
    int  id_libro;
    int  id_usuario;
    char fecha_prestamo[11];  // "YYYY-MM-DD"
    char fecha_devolucion[11]; // "" si no devuelto
    int  devuelto;
} Prestamo;
```

## Funcionalidades requeridas

### Gestión de libros
- [ ] Agregar un libro nuevo
- [ ] Buscar libro por título, autor o ISBN
- [ ] Listar todos los libros
- [ ] Listar libros disponibles / prestados
- [ ] Eliminar un libro (solo si no está prestado)
- [ ] Editar información de un libro

### Gestión de usuarios
- [ ] Registrar un usuario
- [ ] Buscar usuario por nombre o email
- [ ] Listar todos los usuarios
- [ ] Desactivar/activar usuario
- [ ] Ver historial de préstamos de un usuario

### Gestión de préstamos
- [ ] Registrar préstamo (libro → usuario, fecha actual)
- [ ] Registrar devolución
- [ ] Ver préstamos activos (sin devolver)
- [ ] Ver préstamos vencidos (más de 14 días sin devolver)
- [ ] Historial completo de préstamos

### Persistencia
- [ ] Guardar datos en archivos CSV o binarios
- [ ] Cargar datos al iniciar el programa
- [ ] Guardado automático al salir

### Interfaz
- [ ] Menú interactivo por consola
- [ ] Manejo de errores con mensajes claros
- [ ] Validación de entradas del usuario

## Estructura de archivos sugerida

```
proyecto_final/
├── Makefile
├── README.md
└── src/
    ├── main.c           # Punto de entrada, menú principal
    ├── libro.h          # Interfaz del módulo de libros
    ├── libro.c          # Implementación
    ├── usuario.h        # Interfaz del módulo de usuarios
    ├── usuario.c        # Implementación
    ├── prestamo.h       # Interfaz del módulo de préstamos
    ├── prestamo.c       # Implementación
    ├── persistencia.h   # Interfaz para I/O de archivos
    ├── persistencia.c   # Implementación
    ├── util.h           # Funciones auxiliares
    └── util.c           # Implementación
```

## Fases de desarrollo sugeridas

### Fase 1 — Estructura básica (capítulos 1-10)
- Definir los structs y tipos
- Implementar el menú interactivo
- CRUD básico de libros con array fijo

### Fase 2 — Módulos (capítulos 10, 15)
- Separar en archivos .c/.h
- Crear el Makefile
- Agregar gestión de usuarios

### Fase 3 — Memoria dinámica (capítulo 17)
- Reemplazar arrays fijos por listas dinámicas
- Implementar gestión de préstamos
- Agregar búsquedas

### Fase 4 — Persistencia (capítulo 22)
- Implementar carga/guardado en archivos
- Formato CSV para portabilidad
- Manejo robusto de errores de I/O

### Fase 5 — Pulido
- Validación completa de entradas
- Detección de préstamos vencidos
- Estadísticas (libro más prestado, usuario más activo)
- Prueba con valgrind (sin memory leaks)

## Compilación

```bash
# Con Makefile:
make

# Sin Makefile:
gcc -Wall -Wextra -std=c99 -o biblioteca src/main.c src/libro.c \
    src/usuario.c src/prestamo.c src/persistencia.c src/util.c
```

## Criterios de evaluación

| Criterio                        | Puntos |
|---------------------------------|--------|
| Todas las funcionalidades       | 40%    |
| Manejo de errores robusto       | 15%    |
| Código limpio y bien organizado | 15%    |
| Persistencia de datos correcta  | 15%    |
| Sin memory leaks (valgrind)     | 15%    |

## Extensiones opcionales

Si quieres ir más allá:
- **Ordenamiento**: listar libros por título, autor o año
- **Estadísticas**: libro más prestado, usuario más activo, libros nunca prestados
- **Exportar**: generar reporte en formato CSV o texto formateado
- **Categorías**: agregar género/categoría a los libros con filtros
- **Multas**: calcular multas por devoluciones tardías

## Archivos de datos de ejemplo

El sistema debe poder trabajar con estos archivos al iniciar:

`libros.csv`:
```
1,El Principito,Antoine de Saint-Exupéry,978-0156012195,1943,1
2,1984,George Orwell,978-0451524935,1949,1
3,Don Quijote,Miguel de Cervantes,978-8420412146,1605,0
```

`usuarios.csv`:
```
1,Ana García,ana@mail.com,555-0101,1
2,Carlos López,carlos@mail.com,555-0202,1
```

`prestamos.csv`:
```
1,3,1,2024-01-15,,0
```
