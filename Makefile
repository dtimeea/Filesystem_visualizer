CC = gcc
CFLAGS = -Wall -Wextra -g -Wno-format-truncation
LIBS = -lncurses -ltinfo

TARGET = filesystem_visualizer
SOURCES = main.c user_interface.c navigator.c file_operations.c utils.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LIBS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run