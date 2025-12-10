# Makefile for Student Database Management System

CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = student_db
SOURCE = student_db.c

# Default target
all: $(TARGET)

# Build the executable
$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)

# Clean build artifacts
clean:
	rm -f $(TARGET) $(TARGET).exe students.txt

# Run the program
run: $(TARGET)
	./$(TARGET)

# Windows-specific targets
windows: $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET).exe $(SOURCE)

.PHONY: all clean run windows

