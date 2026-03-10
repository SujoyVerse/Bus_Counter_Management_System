# Compiler and flags
CC=gcc
CFLAGS=-Wall -g  # -g for debugging symbols

# Source files
SRC=main.c

# Object files (compiled .o files)
OBJ=$(SRC:.c=.o)

# Executable name
EXEC=myprogram

# Default target
all: $(EXEC)

# How to build the executable
$(EXEC): $(OBJ)
	$(CC) $(OBJ) -o $(EXEC)

# How to compile .c files into .o files
.c.o:
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up compiled files
clean:
	rm -f $(OBJ) $(EXEC)
