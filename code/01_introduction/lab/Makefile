# Bölüm 1 lab çözümleri. Her labN_*.c ayrı bir program; startup ve linker blink'ten.
#
#   make                    hepsini derler
#   make lab1_red.elf       tek birini derler
#   make flash P=lab1_red   birini karta yükler

LABS     = $(basename $(wildcard lab*.c))
STARTUP  = ../blink/startup.c
LDSCRIPT = ../blink/linker.ld

CC      = arm-none-eabi-gcc
CFLAGS  = -mcpu=cortex-m4 -mthumb -O0 -g -Wall -Wextra -ffreestanding
LDFLAGS = -nostdlib -T $(LDSCRIPT)

all: $(addsuffix .elf,$(LABS))

%.elf: %.c $(STARTUP) $(LDSCRIPT)
	$(CC) $(CFLAGS) $(LDFLAGS) $< $(STARTUP) -o $@

flash: $(P).elf
	openocd -f board/stm32f4discovery.cfg -c "program $(P).elf verify reset exit"

clean:
	rm -f *.elf

.PHONY: all flash clean
