# Bölüm 5 — bit işlemleri. Programlar bilgisayarda çalışır; Cortex-M4'e
# derlenmiş halleri .lst dosyalarında incelenir.
#
#   make                        host programlarını derler
#   make shifts-san             kaydırma tuzaklarını UBSan ile derler (tanımsız davranışta durur)
#   make bitops_arm.lst puzzles_arm.lst   ARM için derleyip assembly listesini üretir

CC       = gcc
CFLAGS   = -std=c11 -Wall -Wextra -O2
ARMCC    = arm-none-eabi-gcc
ARMFLAGS = -mcpu=cortex-m4 -mthumb -O2 -std=c11 -Wall -Wextra

HOST = bitops_demo shifts puzzles

all: $(HOST)

bitops_demo: bitops_demo.c bitops.h
	$(CC) $(CFLAGS) $< -o $@

shifts puzzles: %: %.c
	$(CC) $(CFLAGS) $< -o $@

shifts-san: shifts.c
	$(CC) -std=c11 -O0 -DSHOW_UB -fsanitize=undefined -fsanitize-undefined-trap-on-error $< -o $@

bitops_arm.lst: bitops_arm.c
	$(ARMCC) $(ARMFLAGS) -c $< -o bitops_arm.o
	arm-none-eabi-objdump -d --no-show-raw-insn bitops_arm.o > $@

puzzles_arm.lst: puzzles.c
	$(ARMCC) $(ARMFLAGS) -c $< -o puzzles_arm.o
	arm-none-eabi-objdump -d --no-show-raw-insn puzzles_arm.o > $@

clean:
	rm -f $(HOST) shifts-san *.exe *.o *.lst

.PHONY: all clean
