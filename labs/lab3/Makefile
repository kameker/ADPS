CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -finput-charset=UTF-8 -fexec-charset=UTF-8 -Iinclude
TARGET = lab3.exe
SOURCES = src/main.c src/lab3.c src/plot.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET) -lm

run: $(TARGET)
	./$(TARGET)

.PHONY: all run
