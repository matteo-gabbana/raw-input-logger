CC = gcc
CFLAGS = -Wall -Wextra -std=c11

build/logger: src/main.c
	$(CC) $(CFLAGS) src/main.c -o build/logger

clean:
	rm -f build/logger