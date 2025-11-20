CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET = dir_stats
SOURCES = main.c dir.c

all: compile run

compile: 
	gcc main.c dir.c -o dir_stats 
run:
	./$(TARGET) $(ARGS)

clean:
	rm -f $(TARGET)
