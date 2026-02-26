CC     = gcc
CFLAGS = -Wall -Wextra -std=c99
LDLIBS = -lm
SRCS   = $(wildcard *.c)
BINS   = $(basename $(SRCS))

all: $(BINS)

# -lm disponible para funciones de geometría (sqrt, etc.)
%: %.c
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

clean:
	rm -f $(BINS)

.PHONY: all clean
