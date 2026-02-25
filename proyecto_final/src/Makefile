CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = biblioteca
SRCS = main.c libro.c usuario.c prestamo.c persistencia.c util.c
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Dependencias
main.o: main.c libro.h usuario.h prestamo.h util.h
libro.o: libro.c libro.h util.h
usuario.o: usuario.c usuario.h util.h
prestamo.o: prestamo.c prestamo.h libro.h usuario.h util.h
persistencia.o: persistencia.c persistencia.h libro.h usuario.h prestamo.h
util.o: util.c util.h

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean
