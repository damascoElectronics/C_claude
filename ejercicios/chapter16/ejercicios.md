# Ejercicios — Capítulo 16: Structures, Unions y Enumerations

## Ejercicio 16.1 — Punto en el plano
Define un `struct Punto` con coordenadas `x` e `y` (double). Implementa funciones:
- `Punto crear_punto(double x, double y)`
- `double distancia(Punto a, Punto b)`
- `Punto punto_medio(Punto a, Punto b)`
- `void imprimir_punto(Punto p)`

## Ejercicio 16.2 — Rectángulo
Define `struct Rectangulo` con dos `Punto` (esquinas opuestas). Implementa:
- `double area(Rectangulo r)`
- `double perimetro(Rectangulo r)`
- `int contiene_punto(Rectangulo r, Punto p)` — ¿el punto está dentro?
- `int se_intersectan(Rectangulo a, Rectangulo b)` — ¿se solapan?

## Ejercicio 16.3 — Agenda de contactos
Define `struct Contacto` con: nombre (50 chars), teléfono (20 chars), email (50 chars). Implementa un array de hasta 10 contactos con funciones para:
- Agregar un contacto
- Buscar por nombre (case-insensitive)
- Eliminar por nombre
- Listar todos

## Ejercicio 16.4 — Fecha
Define `struct Fecha` con día, mes, año. Implementa:
- `int es_valida(Fecha f)` — valida si la fecha existe (considera años bisiestos)
- `int comparar(Fecha a, Fecha b)` — retorna -1, 0 o 1
- `Fecha sumar_dias(Fecha f, int dias)` — suma N días a una fecha
- `int dias_entre(Fecha a, Fecha b)` — días entre dos fechas

## Ejercicio 16.5 — Unión de tipos
Implementa una **tagged union** `Valor` que pueda almacenar un `int`, un `double` o un string (char[50]). Usa un `enum Tipo` para indicar qué tipo tiene actualmente. Implementa `void imprimir_valor(Valor v)` que imprima el valor correctamente según su tipo.

## Ejercicio 16.6 — Cola de prioridad simple
Usando un `struct` con un `enum` de prioridad (`ALTA`, `MEDIA`, `BAJA`) y un mensaje (string), implementa una cola simple (array de hasta 20 elementos) que inserte elementos en orden de prioridad y los extraiga del frente.
