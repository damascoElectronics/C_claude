# Capítulo 22 — Input/Output

## El modelo de I/O en C

C abstrae todos los dispositivos de I/O como **streams** (flujos de datos). Un stream es una secuencia de bytes que puede leerse o escribirse secuencialmente. Hay dos tipos:

- **Text streams**: datos como líneas de texto (newlines pueden convertirse según el OS)
- **Binary streams**: datos en forma binaria exacta, sin conversiones

## Streams estándar

Al iniciar, todo programa C tiene tres streams abiertos automáticamente:

| Stream   | Tipo    | Uso                      |
|----------|---------|--------------------------|
| `stdin`  | Entrada | Lectura del teclado      |
| `stdout` | Salida  | Escritura en terminal    |
| `stderr` | Error   | Mensajes de error        |

`stderr` no está bufferizado — los mensajes aparecen inmediatamente.

## Apertura y cierre de archivos

```c
FILE *f = fopen(nombre, modo);
if (f == NULL) {
    perror("Error abriendo archivo");
    return EXIT_FAILURE;
}
// ... usar f ...
fclose(f);
```

### Modos de apertura

| Modo   | Significado                                        |
|--------|----------------------------------------------------|
| `"r"`  | Leer (el archivo debe existir)                     |
| `"w"`  | Escribir (crea o sobreescribe)                     |
| `"a"`  | Append (agrega al final, crea si no existe)        |
| `"r+"` | Leer y escribir                                    |
| `"w+"` | Leer y escribir (crea o sobreescribe)              |
| `"rb"` | Leer en modo binario                               |
| `"wb"` | Escribir en modo binario                           |

## Lectura y escritura de texto

### Por carácter

```c
int c;
while ((c = fgetc(f)) != EOF) {
    putchar(c);  // Copiar archivo a stdout
}

fputc('A', f);  // Escribir un carácter
```

### Por línea

```c
char linea[256];
while (fgets(linea, sizeof(linea), f) != NULL) {
    printf("%s", linea);  // fgets incluye el '\n'
}

fputs("Hola\n", f);
```

### Con formato (`fprintf`/`fscanf`)

```c
fprintf(f, "Nombre: %s, Edad: %d\n", nombre, edad);

char nombre[50];
int edad;
fscanf(f, "%s %d", nombre, &edad);
```

## I/O binaria

Para datos binarios (structs, arrays) usa `fread`/`fwrite`:

```c
typedef struct {
    char nombre[50];
    int edad;
    double salario;
} Empleado;

Empleado emp = {"Ana", 28, 50000.0};

// Escribir
FILE *f = fopen("empleados.bin", "wb");
fwrite(&emp, sizeof(Empleado), 1, f);
fclose(f);

// Leer
Empleado leido;
FILE *f2 = fopen("empleados.bin", "rb");
fread(&leido, sizeof(Empleado), 1, f2);
fclose(f2);
```

## Posicionamiento en archivos

```c
fseek(f, offset, origen);  // Mover el file pointer
// origen: SEEK_SET (inicio), SEEK_CUR (actual), SEEK_END (fin)

long pos = ftell(f);   // Posición actual
rewind(f);             // Equivale a fseek(f, 0, SEEK_SET)
```

```c
// Obtener tamaño del archivo
fseek(f, 0, SEEK_END);
long tamanio = ftell(f);
rewind(f);
```

## Detectar fin de archivo y errores

```c
if (feof(f)) printf("Fin del archivo\n");
if (ferror(f)) printf("Error de lectura/escritura\n");
clearerr(f);   // Limpia indicadores de error y EOF
```

## Buffering

Los streams están bufferizados para eficiencia — los datos se acumulan y se escriben/leen en bloques:

- **Fully buffered**: se escribe cuando el buffer se llena (`stdout` cuando se redirige a archivo)
- **Line buffered**: se escribe al encontrar `\n` (`stdout` cuando es la terminal)
- **Unbuffered**: cada operación es inmediata (`stderr`)

Para forzar la escritura inmediata del buffer:
```c
fflush(stdout);  // Vacía el buffer de stdout
fflush(f);       // Vacía el buffer del archivo f
```

## Strings como streams: `sscanf` y `sprintf`/`snprintf`

```c
char datos[] = "Juan 25 1.75";
char nombre[50];
int edad;
double altura;
sscanf(datos, "%s %d %lf", nombre, &edad, &altura);

char resultado[100];
snprintf(resultado, sizeof(resultado), "%s tiene %d años", nombre, edad);
```

Muy útiles para parsear líneas de texto o construir strings con formato.
