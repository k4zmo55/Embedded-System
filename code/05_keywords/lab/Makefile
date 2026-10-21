# Bölüm 5 lab dosyaları (sadece ARM için derlenir, kart gerekmez).
#
#   make square.lst ticks64.lst   assembly listeleri
#   make qual_errors              const/volatile hatalarını derleyiciye gösterir

CC     = arm-none-eabi-gcc
CFLAGS = -mcpu=cortex-m4 -mthumb -O2 -std=c11 -Wall -Wextra

all: square.lst ticks64.lst ticks64_m0.lst

# Aynı kod Cortex-M0 için: 64 bitlik okuma iki ayrı LDR olur
ticks64_m0.lst: ticks64.c
	$(CC) -mcpu=cortex-m0 -mthumb -O2 -std=c11 -c $< -o ticks64_m0.o
	arm-none-eabi-objdump -d --no-show-raw-insn ticks64_m0.o > $@

%.lst: %.c
	$(CC) $(CFLAGS) -c $< -o $*.o
	arm-none-eabi-objdump -d --no-show-raw-insn $*.o > $@

qual_errors:
	$(CC) $(CFLAGS) -DQUAL_ERRORS -fsyntax-only qualifiers.c

clean:
	rm -f *.o *.lst

.PHONY: all qual_errors clean
