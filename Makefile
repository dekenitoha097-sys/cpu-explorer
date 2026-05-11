CC = gcc
CFLAGS = -Wall -Wextra -std=c11

prog:
	$(CC) src/*.c -o prog -I include $(CFLAGS)

run: prog
	./prog

clean:
	rm -f prog