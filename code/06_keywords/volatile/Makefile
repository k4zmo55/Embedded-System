# volatile_demo — volatile'lı ve volatile'sız kodun -O2 assembly'si (kart gerekmez).
#
#   make          volatile_demo.lst üretir
#   make O=0      aynısını -O0 ile (fark kaybolur)

O       ?= 2
CC       = arm-none-eabi-gcc
CFLAGS   = -mcpu=cortex-m4 -mthumb -O$(O) -std=c11 -Wall -Wextra

volatile_demo.lst: volatile_demo.c
	$(CC) $(CFLAGS) -c $< -o volatile_demo.o
	arm-none-eabi-objdump -d --no-show-raw-insn volatile_demo.o > $@

clean:
	rm -f *.o *.lst

.PHONY: clean
