CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = arrays_app

all: $(TARGET)

$(TARGET): src/main.c src/arrays.c src/arrays.h
	$(CC) $(CFLAGS) src/main.c src/arrays.c -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

test:
	sh tests/run_tests.sh

clean:
	rm -f $(TARGET) test_arrays