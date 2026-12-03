# Variables
CC = gcc                 # Use GCC compiler
CFLAGS = -Wall -Wextra -std=c11 -g # Best practice flags (warnings, standard)
TARGET = gadget          # Name of the executable

# Targets

.PHONY: all clean install

all: $(TARGET)

$(TARGET): gadget.c
	$(CC) $(CFLAGS) gadget.c -o $(TARGET)

clean:
	rm -f $(TARGET) *.o
