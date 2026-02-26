CC     = gcc
CFLAGS = -Wall -Wextra -std=c99

# Programa multi-archivo: main.c + operaciones.c
all: programa

programa: main.c operaciones.c operaciones.h
	$(CC) $(CFLAGS) -o programa main.c operaciones.c

clean:
	rm -f programa *.o

.PHONY: all clean
