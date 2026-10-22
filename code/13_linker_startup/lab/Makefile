# Bölüm 13 lab dosyaları.
#
#   make vtor_ram.elf     Lab 13.2: vektör tablosunu RAM'e taşımak
#   make systeminit.elf   Lab 13.3: kendi SystemInit'imiz (FPU açık, hard float)
#   make flash PROG=vtor_ram

COMMON  = ../common
CC      = arm-none-eabi-gcc
CPU     = -mcpu=cortex-m4 -mthumb
FPU     = -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CFLAGS  = -O2 -g -Wall -Wextra -ffreestanding
LDFLAGS = -nostdlib -T $(COMMON)/linker.ld
PROG   ?= vtor_ram

all: vtor_ram.elf systeminit.elf

vtor_ram.elf: vtor_ram.c $(COMMON)/startup.c $(COMMON)/linker.ld
	$(CC) $(CPU) $(CFLAGS) $(LDFLAGS) vtor_ram.c $(COMMON)/startup.c -o $@
	arm-none-eabi-size $@
	arm-none-eabi-nm $@ | grep -E "s_ram_vectors|vector_table"

systeminit.elf: systeminit.c $(COMMON)/startup.c $(COMMON)/linker.ld
	$(CC) $(CPU) $(FPU) $(CFLAGS) $(LDFLAGS) systeminit.c $(COMMON)/startup.c -o $@
	arm-none-eabi-nm $@ | grep -E "SystemInit"

flash: $(PROG).elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -f *.elf

.PHONY: all flash clean
