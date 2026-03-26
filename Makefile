CC = clang
CFLAGS = -Wall -Wextra -Werror -Iinclude
LDFLAGS = -lm

SRC = src/vector.c src/matrix.c
TESTS = tests/test_main.c
TARGET = test_llmath

all: $(TARGET)

$(TARGET): $(SRC) $(TESTS)
	$(CC) $(CFLAGS) $(SRC) $(TESTS) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)