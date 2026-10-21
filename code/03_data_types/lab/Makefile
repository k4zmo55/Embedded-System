# Bölüm 3 lab çözümleri (bilgisayarda çalışır).
#
#   make          hepsini derler
#   make test     test içeren çözümleri çalıştırır

CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2

PROGS = predict sign_extend bugs bugs_fixed q15

all: $(PROGS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

test: sign_extend q15
	./sign_extend
	./q15

clean:
	rm -f $(PROGS) *.exe

.PHONY: all test clean
