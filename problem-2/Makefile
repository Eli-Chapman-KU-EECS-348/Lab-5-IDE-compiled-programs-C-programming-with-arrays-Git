CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = main
SOURCES = main.c matrix_functions.c
HEADERS = matrix_functions.h

all: $(TARGET)

$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
