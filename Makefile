CC = gcc
CFLAGS = -Wall -Wextra -std=c11

all: fila_banco

fila_banco: main.o queue.o
	$(CC) $(CFLAGS) -o fila_banco main.o queue.o

main.o: main.c queue.h
	$(CC) $(CFLAGS) -c main.c

queue.o: queue.c queue.h
	$(CC) $(CFLAGS) -c queue.c

clean:
	rm -f *.o fila_banco fila_banco.exe
