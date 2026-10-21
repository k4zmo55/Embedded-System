# hexdump — Bölüm 3 mini projesi (bilgisayarda çalışır).
#
#   make          derler
#   make run      derleyip çalıştırır

CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2

hexdump: hexdump.c
	$(CC) $(CFLAGS) $< -o $@

run: hexdump
	./hexdump

clean:
	rm -f hexdump hexdump.exe

.PHONY: run clean
