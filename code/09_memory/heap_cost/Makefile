# heap_cost — malloc'un bedeli (Bölüm 8.4).
#
#   make        static.elf ve heap.elf; boyutlarını karşılaştırır
#   make syms   heap.elf'e malloc yüzünden giren fonksiyonlar

COMMON   = ../../06_keywords/common
CC       = arm-none-eabi-gcc
CFLAGS   = -mcpu=cortex-m4 -mthumb -O2 -g -std=c11 -Wall -Wextra
LDFLAGS  = -T ../common/linker.ld -nostartfiles --specs=nano.specs -Wl,--gc-sections

all: static.elf heap.elf

static.elf: main.c $(COMMON)/startup.c ../common/linker.ld
	$(CC) $(CFLAGS) -ffreestanding -nostdlib -T ../common/linker.ld -Wl,--defsym=HEAP_SIZE=0 main.c $(COMMON)/startup.c -o $@
	arm-none-eabi-size $@

heap.elf: main.c sbrk.c $(COMMON)/startup.c ../common/linker.ld
	$(CC) $(CFLAGS) -DUSE_HEAP $(LDFLAGS) main.c sbrk.c $(COMMON)/startup.c -o $@
	arm-none-eabi-size $@

syms: heap.elf
	arm-none-eabi-nm --size-sort -S heap.elf | tail -8

clean:
	rm -f *.elf

.PHONY: all syms clean
