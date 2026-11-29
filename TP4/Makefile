CC= gcc
CFLAGS= -Wall -std=c99 -Werror -g3

all: main

main: main.o priority_queue.o
	$(CC) $(CFLAGS) $^ -o $@
	echo "Build complete !"

main.o: main.c

priority_queue.o: priority_queue.h priority_queue.c

clean:
	$(RM) *.o ./main 

.PHONY: all clean
