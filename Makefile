CC = gcc
CFLAGS = -Wall -Wextra -g -Iinclude
TARGET = library.exe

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
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
