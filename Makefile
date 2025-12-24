# Compiler
CC = gcc

# Compiler Flags
CFLAGS = -Wall -Wextra -std=c11 -g

# Executable Name
TARGET = finance_manager

# Source Files
SRCS = main.c finance.c transaction.c file_io.c 

# Object Files
OBJS = $(SRCS:.c=.o)

# Default Rule
all: $(TARGET)

# Build Executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Compile .c into .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Run the Program
run: all
	./$(TARGET)

# Debug Build (runs GDB)
debug: all
	gdb ./$(TARGET)

# Valgrind Memory Check
valgrind: all
	valgrind --leak-check=full ./$(TARGET)

# Clean Build Files
clean:
	rm -f $(OBJS) $(TARGET)

# Phony Targets
.PHONY: all clean run debug valgrind
