CC = gcc
CFLAGS = -Wall -Wextra -std=c11
SOURCES = $(wildcard src/*.c)
HEADERS = $(wildcard include/*.h)
TEST_PROGRAM = test-opcodes

prog: $(SOURCES) $(HEADERS)
	$(CC) $(SOURCES) -o prog -I include $(CFLAGS)

$(TEST_PROGRAM): tests/test_opcodes.c src/cpu.c src/instructions.c $(HEADERS)
	$(CC) tests/test_opcodes.c src/cpu.c src/instructions.c -o $(TEST_PROGRAM) -I include $(CFLAGS)

run: prog
	./prog

test: $(TEST_PROGRAM)
	./$(TEST_PROGRAM)

clean:
	rm -f prog $(TEST_PROGRAM)

.PHONY: run test clean