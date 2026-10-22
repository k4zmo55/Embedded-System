# Bölüm 13 mini proje: .noinit ile reset sayacı.
#
#   make          resetcount.elf
#   make flash

COMMON  = ../common
CC      = arm-none-eabi-gcc
CPU     = -mcpu=cortex-m4 -mthumb
CFLAGS  = $(CPU) -O2 -g -Wall -Wextra -ffreestanding
LDFLAGS = $(CPU) -nostdlib -T $(COMMON)/linker.ld -Wl,-Map=resetcount.map

resetcount.elf: main.c $(COMMON)/startup.c $(COMMON)/linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) main.c $(COMMON)/startup.c -o $@
	arm-none-eabi-size $@
	arm-none-eabi-nm $@ | grep g_boot

flash: resetcount.elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -f *.elf *.map

.PHONY: flash clean
