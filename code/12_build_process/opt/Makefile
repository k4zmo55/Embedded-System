# Bölüm 12 — GCC bayrakları.
#
#   make sizes    opt.c'yi -O0, -Og, -O2, -Os ile derleyip boyutları karşılaştırır
#   make gc       kullanılmayan fonksiyonu --gc-sections ile atar (gc.map'te görülür)
#   make warn     -Wall -Wextra'nın yakalamadıklarını ek uyarılarla yakalar
#   make clean

TEMPLATE = ../../02_build_system/template
CC       = arm-none-eabi-gcc
CPU      = -mcpu=cortex-m4 -mthumb
CFLAGS   = $(CPU) -g -Wall -Wextra -ffreestanding
LDFLAGS  = $(CPU) -nostdlib -T $(TEMPLATE)/linker.ld
SRCS     = opt.c $(TEMPLATE)/startup.c

sizes:
	$(CC) $(CFLAGS) -O0 $(LDFLAGS) $(SRCS) -o opt_O0.elf
	$(CC) $(CFLAGS) -Og $(LDFLAGS) $(SRCS) -o opt_Og.elf
	$(CC) $(CFLAGS) -O2 $(LDFLAGS) $(SRCS) -o opt_O2.elf
	$(CC) $(CFLAGS) -Os $(LDFLAGS) $(SRCS) -o opt_Os.elf
	arm-none-eabi-size opt_O0.elf opt_Og.elf opt_O2.elf opt_Os.elf

gc:
	$(CC) $(CFLAGS) -Os $(LDFLAGS) $(SRCS) -o nogc.elf
	$(CC) $(CFLAGS) -Os -ffunction-sections -fdata-sections $(LDFLAGS) \
	    -Wl,--gc-sections -Wl,-Map=gc.map $(SRCS) -o gc.elf
	arm-none-eabi-size nogc.elf gc.elf

warn:
	$(CC) $(CPU) -O2 -Wall -Wextra -Wshadow -Wconversion -Wdouble-promotion -c warn.c -o warn.o

clean:
	rm -f *.elf *.o *.map

.PHONY: sizes gc warn clean
