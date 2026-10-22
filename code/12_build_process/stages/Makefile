# Bölüm 12 — derleme aşamaları.
#
#   make stages   main.c'yi aşama aşama işler: main.i, main.s, main.o
#   make          prog.elf, prog.bin, prog.hex
#   make inspect  nesne dosyasının section'ları, sembolleri ve relocation'ları
#   make clean
#
# startup.c ve linker.ld Bölüm 2'nin proje şablonundan.

TEMPLATE = ../../02_build_system/template
CC       = arm-none-eabi-gcc
CPU      = -mcpu=cortex-m4 -mthumb
CFLAGS   = $(CPU) -O1 -Wall -Wextra -ffreestanding
LDFLAGS  = $(CPU) -nostdlib -T $(TEMPLATE)/linker.ld

all: prog.bin prog.hex

stages: main.i main.s main.o

main.i: main.c util.h
	$(CC) $(CFLAGS) -E -P main.c -o main.i

main.s: main.i
	$(CC) $(CFLAGS) -S main.i -o main.s

main.o: main.s
	$(CC) $(CFLAGS) -c main.s -o main.o

util.o: util.c util.h
	$(CC) $(CFLAGS) -c util.c -o util.o

startup.o: $(TEMPLATE)/startup.c
	$(CC) $(CFLAGS) -c $< -o $@

prog.elf: main.o util.o startup.o $(TEMPLATE)/linker.ld
	$(CC) $(LDFLAGS) main.o util.o startup.o -o $@
	arm-none-eabi-size $@

prog.bin: prog.elf
	arm-none-eabi-objcopy -O binary $< $@

prog.hex: prog.elf
	arm-none-eabi-objcopy -O ihex $< $@

inspect: main.o prog.elf
	arm-none-eabi-readelf -S main.o
	arm-none-eabi-nm main.o
	arm-none-eabi-objdump -dr main.o
	arm-none-eabi-objdump -d prog.elf

clean:
	rm -f *.i *.s *.o *.elf *.bin *.hex

.PHONY: all stages inspect clean
