CC = clang
CFLAGS = -Iinclude -Wall -Wextra -Wpedantic -std=c11
LDFLAGS =

SRC = src/slist.c src/dlist.c src/stack.c src/queue.c
MAIN = main.c

.PHONY: all run clean

all: demo

demo:
	$(CC) $(CFLAGS) $(SRC) $(MAIN) -o demo $(LDFLAGS)

run: demo
	./demo

clean:
	rm -f demo *.o
