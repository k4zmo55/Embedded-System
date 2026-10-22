# Bölüm 10 lab dosyaları (bilgisayarda derlenir ve çalışır).
#
#   make min_safe && ./min_safe
#   make seconds && ./seconds          (taşma uyarısına bak)
#   make array_size && ./array_size
#   make array_size_bad                işaretçiyle ARRAY_SIZE derleme hatası
#   make regdump && ./regdump

CC     = gcc
CFLAGS = -std=gnu11 -Wall -Wextra -O2

all: min_safe seconds array_size regdump

min_safe seconds array_size regdump: %: %.c
	$(CC) $(CFLAGS) $< -o $@

array_size_bad:
	$(CC) $(CFLAGS) -DSHOW_BAD -fsyntax-only array_size.c

clean:
	rm -f min_safe seconds array_size regdump *.exe

.PHONY: all array_size_bad clean
