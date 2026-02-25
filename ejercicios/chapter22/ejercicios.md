# Ejercicios — Capítulo 22: Input/Output

## Ejercicio 22.1 — Copiar archivo
Escribe un programa `copiar.c` que tome dos argumentos de línea de comandos (archivo origen y destino) y copie el contenido byte a byte. Maneja todos los errores posibles.

Uso: `./copiar origen.txt destino.txt`

## Ejercicio 22.2 — Contar palabras, líneas y caracteres
Implementa `wc` (word count): lee un archivo y muestra cuántas líneas, palabras y caracteres tiene.

Uso: `./mi_wc archivo.txt`

## Ejercicio 22.3 — Base de datos en archivo CSV
Crea una agenda simple que:
- Guarda contactos en `agenda.csv` (nombre,telefono,email)
- Soporta operaciones: agregar, listar, buscar, eliminar
- Persiste los datos entre ejecuciones

Uso:
```
./agenda agregar "Ana" "555-1234" "ana@mail.com"
./agenda listar
./agenda buscar "Ana"
./agenda eliminar "Ana"
```

## Ejercicio 22.4 — Base de datos binaria
Reimplementa el ejercicio 22.3 pero usando formato binario (fwrite/fread de structs). Compara el tamaño del archivo con la versión CSV. ¿Cuál es más eficiente? ¿Cuál es más portable?

## Ejercicio 22.5 — Archivo de configuración
Escribe un parser de archivos de configuración en formato `clave=valor`:
```ini
nombre=Mi Programa
version=1.0
debug=1
max_usuarios=100
```
Lee el archivo y almacena los pares clave-valor. Implementa `const char *obtener(const char *clave)`.

## Ejercicio 22.6 — Concatenador de archivos
Escribe `./concat archivo1 archivo2 ... archivoN` que concatene el contenido de todos los archivos dados y lo imprima en stdout. Si no se dan argumentos, lee de stdin (como `cat` de Unix).
