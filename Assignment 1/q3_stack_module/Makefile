CC=gcc
CFLAGS=-std=c99 -Wall -Wextra -pedantic
all: replay
replay: main.o stack.o
	$(CC) $(CFLAGS) main.o stack.o -o replay
main.o: main.c stack.h
	$(CC) $(CFLAGS) -c main.c
stack.o: stack.c stack.h
	$(CC) $(CFLAGS) -c stack.c
clean:
	rm -f *.o replay
