# Compiler and flags
CC = gcc
CFLAGS = -Wall -g

# Targets
all: compile

compile: signals.c
	$(CC) $(CFLAGS) -o signals signals.c

run:
	./signals

clean:
	rm -f signals output.txt