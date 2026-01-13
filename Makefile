## Short makefile to compile my Go engine

## You SHOULD NOT modify the parameters below

## Compiler to use - do not change
CC = gcc

## Compiler flags - do not change
CFLAGS = -static -Wall -Wextra -Werror -pedantic -O3

## Linking flags - do not change
LDFLAGS = $(CFLAGS)

## The name of the binary (executable) file - do not change
TARGET ?= goteam

## Build the target by default
all: $(TARGET)

## You can change everything below to make your target compile,
## link, clean or do anything else you'd like.

#grab all source files from src
SERCS = $(wildcard src/*.c)
OBJS = $(SRCS:.c=.o)

#link the executable
$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) -o $@ $^

#compile rule
src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) src/*.o
