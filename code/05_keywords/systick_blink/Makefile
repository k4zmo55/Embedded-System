# systick_blink — Bölüm 5 mini projesi.
#
#   make                    blink_ok.elf ve blink_bug.elf
#   make lst                iki programın wait_ms() fonksiyonu (blink_ok.lst, blink_bug.lst)
#   make flash P=blink_ok   karta yükler

COMMON   = ../common
CC       = arm-none-eabi-gcc
CFLAGS   = -mcpu=cortex-m4 -mthumb -O2 -g -Wall -Wextra -ffreestanding
LDFLAGS  = -nostdlib -T $(COMMON)/linker.ld
SRCS     = main.c $(COMMON)/startup.c

all: blink_ok.elf blink_bug.elf

blink_ok.elf: $(SRCS) $(COMMON)/linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@
	arm-none-eabi-size $@

blink_bug.elf: $(SRCS) $(COMMON)/linker.ld
	$(CC) $(CFLAGS) -DNO_VOLATILE $(LDFLAGS) $(SRCS) -o $@
	arm-none-eabi-size $@

%.lst: %.elf
	arm-none-eabi-objdump -d --no-show-raw-insn $< > $@

lst: blink_ok.lst blink_bug.lst

flash: $(P).elf
	openocd -f board/stm32f4discovery.cfg -c "program $(P).elf verify reset exit"

clean:
	rm -f *.elf *.lst

.PHONY: all lst flash clean
