# Bölüm 8 lab dosyaları (bilgisayarda derlenir ve çalışır).
#
#   make arena && ./arena
#   make leak && ./leak            sızıntılı
#   make leak_fixed && ./leak_fixed

CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2

all: arena leak leak_fixed

arena leak: %: %.c
	$(CC) $(CFLAGS) $< -o $@

leak_fixed: leak.c
	$(CC) $(CFLAGS) -DFIXED $< -o $@

clean:
	rm -f arena leak leak_fixed *.exe

.PHONY: all clean
