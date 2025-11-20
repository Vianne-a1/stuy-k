CC = gcc
CFLAGS = -Wall -Werror -g
TARGET = structrw

all: $(TARGET)

run: 
	./structrw

$(TARGET):
	$(CC) $(CFLAGS) -o $(TARGET) csv.c

clean:
	rm -f $(TARGET)
