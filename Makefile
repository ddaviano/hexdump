CC = gcc
CFLAGS = -Wall -Wextra -g

hexdump: hexdump.c
	$(CC) $(CFLAGS) -o hexdump hexdump.c

.PHONY: clean
clean:
	rm -f hexdump
