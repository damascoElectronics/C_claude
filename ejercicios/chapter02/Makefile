CC     = gcc
CFLAGS = -Wall -Wextra -std=c99
SRCS   = $(wildcard *.c)
BINS   = $(basename $(SRCS))

all: $(BINS)

%: %.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(BINS)

.PHONY: all clean
