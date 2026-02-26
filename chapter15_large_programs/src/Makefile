CC     = gcc
CFLAGS = -Wall -Wextra -std=c99

# Programa multi-archivo: main.c + pila.c
all: programa

programa: main.c pila.c pila.h
	$(CC) $(CFLAGS) -o programa main.c pila.c

clean:
	rm -f programa *.o

.PHONY: all clean
