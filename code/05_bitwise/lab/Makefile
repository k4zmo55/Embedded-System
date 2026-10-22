# Bölüm 5 lab çözümleri (bilgisayarda çalışır).
#
#   make          hepsini derler
#   make test     testli çözümleri çalıştırır

CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2

PROGS = mask_bugs mask_fixed pllcfgr fields lookup

all: $(PROGS)

%: %.c
	$(CC) $(CFLAGS) $< -o $@

test: mask_fixed pllcfgr fields lookup
	./mask_fixed
	./pllcfgr
	./fields
	./lookup

clean:
	rm -f $(PROGS) *.exe

.PHONY: all test clean
