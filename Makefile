# Makefile for Process Lab
CC = gcc
CFLAGS = -Wall -g
TARGET = my3proc
SOURCES = main3.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET)

.PHONY: all clean