# Bölüm 7 lab dosyaları (bilgisayarda derlenir ve çalışır).
#
#   make            hepsini derler
#   make ptr_bugs   hatalı dosyayı derler: uyarılara bak (çalıştırılmaz)

CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2

all: predict list ptr_fixed decl ptr_bugs

predict list ptr_fixed: %: %.c
	$(CC) $(CFLAGS) $< -o $@

# typeof ve __builtin_types_compatible_p için GNU C
decl: decl.c
	$(CC) -std=gnu11 -Wall -Wextra $< -o $@

ptr_bugs: ptr_bugs.c
	$(CC) $(CFLAGS) -Wwrite-strings -c $< -o ptr_bugs.o

clean:
	rm -f predict list ptr_fixed decl *.exe *.o

.PHONY: all ptr_bugs clean
