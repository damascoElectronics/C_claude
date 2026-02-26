CC     = gcc
CFLAGS = -Wall -Wextra -std=c99
SRCS   = $(wildcard *.c)
BINS   = $(basename $(SRCS))

all: $(BINS)

# Versión con DEBUG activo
debug: macros_demo.c
	$(CC) $(CFLAGS) -DDEBUG -o macros_demo_debug macros_demo.c

%: %.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(BINS) macros_demo_debug

.PHONY: all debug clean
