CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude
TARGET = bin/library.exe

# Create directories if they don't exist
$(shell if not exist bin mkdir bin)
$(shell if not exist data mkdir data)

SRCS = src/main.c \
       src/algorithms/statistics.c \
       src/data_structures/binary_tree.c \
       src/data_structures/doubly_linked_list.c \
       src/data_structures/queue.c \
       src/io/console_ui.c \
       src/io/file_io.c

OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
$(CC) $(OBJS) -o $(TARGET)

%.o: %.c
$(CC) $(CFLAGS) -c $< -o $@

clean:
del /Q $(OBJS) $(TARGET) 2>nul
del /Q bin\*.exe 2>nul

run: $(TARGET)
$(TARGET)

.PHONY: all clean run
