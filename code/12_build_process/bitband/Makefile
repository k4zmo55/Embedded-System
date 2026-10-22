# Bölüm 12 — bit-banding ile LED.
#
#   make          bitband.elf
#   make lst      bitband.lst
#   make flash    OpenOCD ile karta yükler

TEMPLATE = ../../02_build_system/template
CC       = arm-none-eabi-gcc
CPU      = -mcpu=cortex-m4 -mthumb
CFLAGS   = $(CPU) -O2 -g -Wall -Wextra -ffreestanding
LDFLAGS  = $(CPU) -nostdlib -T $(TEMPLATE)/linker.ld

bitband.elf: main.c $(TEMPLATE)/startup.c $(TEMPLATE)/linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) main.c $(TEMPLATE)/startup.c -o $@
	arm-none-eabi-size $@

lst: bitband.elf
	arm-none-eabi-objdump -d --no-show-raw-insn bitband.elf > bitband.lst

flash: bitband.elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -f *.elf *.lst

.PHONY: lst flash clean
