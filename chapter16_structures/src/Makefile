CC     = gcc
CFLAGS = -Wall -Wextra -std=c99
LDLIBS = -lm
SRCS   = $(wildcard *.c)
BINS   = $(basename $(SRCS))

all: $(BINS)

# Necesita -lm por sqrt() en distancia()
%: %.c
	$(CC) $(CFLAGS) -o $@ $< $(LDLIBS)

clean:
	rm -f $(BINS)

.PHONY: all clean
