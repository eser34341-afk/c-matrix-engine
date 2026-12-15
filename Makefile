CC = gcc
CFLAGS = -O3 -Wall -Wextra -Iinclude
TARGET = matrix_engine
SRCS = src/main.c src/matrix.c

all:
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) -lm

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe