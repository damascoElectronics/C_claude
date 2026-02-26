CC     = gcc
CFLAGS = -Wall -Wextra -std=c99
LDLIBS = -lm
SRCS   = $(wildcard *.c)
BINS   = $(basename $(SRCS))

all: $(BINS)

# -lm disponible por si los ejercicios usan funciones matemáticas
%: %.c
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

clean:
	rm -f $(BINS)

.PHONY: all clean
