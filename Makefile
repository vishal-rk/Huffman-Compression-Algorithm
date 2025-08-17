# Project: Huffman Compression Tool
# Makefile

CC = g++
CFLAGS = -std=c++11 -Wall
TARGET = huffman

all: $(TARGET)

$(TARGET): huffman.cpp
	$(CC) $(CFLAGS) -o $(TARGET) huffman.cpp

clean:
	rm -f $(TARGET)

.PHONY: all clean
