# C Programming: A Modern Approach — Repositorio de Aprendizaje

Repositorio de estudio basado en **"C Programming: A Modern Approach, 2nd Edition"** de K.N. King. El objetivo es explorar el lenguaje C de manera progresiva, desde los fundamentos hasta conceptos avanzados, con ejemplos prácticos y ejercicios por capítulo.

## Estructura del repositorio

```
C_claude/
├── chapter01_introduccion/
│   ├── src/           # Ejemplos de código del capítulo
│   └── README.md      # Explicación del capítulo
├── chapter02_fundamentos/
│   ├── src/
│   └── README.md
├── ...
├── ejercicios/
│   ├── chapter01/     # Ejercicios por capítulo
│   ├── chapter02/
│   └── ...
└── proyecto_final/    # Proyecto integrador
    ├── src/
    └── README.md
```

## Contenido por parte

### Parte 1 — C Básico (Capítulos 1–10)
| Capítulo | Tema |
|----------|------|
| 01 | Introduciendo C |
| 02 | Fundamentos de C |
| 03 | Formatted Input/Output |
| 04 | Expressions |
| 05 | Selection Statements |
| 06 | Loops |
| 07 | Basic Types |
| 08 | Arrays |
| 09 | Functions |
| 10 | Program Organization |

### Parte 2 — Características de C (Capítulos 11–20)
| Capítulo | Tema |
|----------|------|
| 11 | Pointers |
| 12 | Pointers y Arrays |
| 13 | Strings |
| 14 | The Preprocessor |
| 15 | Writing Large Programs |
| 16 | Structures, Unions y Enumerations |
| 17 | Advanced Uses of Pointers |
| 18 | Declarations |
| 19 | Program Design |
| 20 | Low-Level Programming |

### Parte 3 — Standard Library (Capítulos 21–27)
| Capítulo | Tema |
|----------|------|
| 21 | The Standard Library |
| 22 | Input/Output |
| 23 | Library Support for Numbers and Character Data |
| 24 | Error Handling |
| 25 | International Features |
| 26 | Miscellaneous Library Functions |
| 27 | Additional C99 Support for Mathematics |

## Cómo compilar los ejemplos

La mayoría de los ejemplos se compilan con:

```bash
gcc -Wall -Wextra -std=c99 -o nombre_programa archivo.c
```

Para programas con múltiples archivos:

```bash
gcc -Wall -Wextra -std=c99 -o programa archivo1.c archivo2.c
```

## Convenciones

- Los READMEs están en **español**, pero los términos técnicos clave se mantienen en **inglés** (keywords, types, funciones de biblioteca, etc.)
- El código sigue el estándar **C99** salvo que se indique lo contrario
- Cada capítulo tiene ejemplos funcionales en `src/` que se pueden compilar y ejecutar directamente

## Referencia

**K.N. King — C Programming: A Modern Approach, 2nd Edition (2008)**
W. W. Norton & Company — ISBN: 978-0393979503
