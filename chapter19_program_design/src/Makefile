CC     = gcc
CFLAGS = -Wall -Wextra -std=c99

# Programa multi-archivo: main.c + adt_lista.c
all: programa

programa: main.c adt_lista.c adt_lista.h
	$(CC) $(CFLAGS) -o programa main.c adt_lista.c

clean:
	rm -f programa *.o

.PHONY: all clean
