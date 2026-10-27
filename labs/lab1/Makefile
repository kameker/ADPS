CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -finput-charset=UTF-8 -fexec-charset=UTF-8 -Iinclude
TARGET = lab1.exe
SOURCES = src/main.c src/lab1.c src/furie.c src/plot.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET) -lm

run: $(TARGET)
	./$(TARGET)

.PHONY: all run
