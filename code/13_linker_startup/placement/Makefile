# Bölüm 13 — özel yerleşimler (.noinit, .ccmram, .ramfunc).
#
#   make          placement.elf ve placement.map
#   make syms     sembollerin adresleri
#   make HEAP=8K  heap ayırarak derle (önce make clean); linker.ld'deki ASSERT'i denemek için
#   make flash

COMMON  = ../common
CC      = arm-none-eabi-gcc
CPU     = -mcpu=cortex-m4 -mthumb
CFLAGS  = $(CPU) -O2 -g -Wall -Wextra -ffreestanding
HEAP   ?= 0
# --no-warn-rwx-segments: RAM bölgesinde kod (.ramfunc) olduğu için ld "RWX segment" uyarısı verir;
# bu bilinçli bir tercih.
LDFLAGS = $(CPU) -nostdlib -T $(COMMON)/linker.ld -Wl,-Map=placement.map -Wl,--no-warn-rwx-segments \
          -Wl,--defsym=HEAP_SIZE=$(HEAP) -Wl,--print-memory-usage

placement.elf: main.c $(COMMON)/startup.c $(COMMON)/linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) main.c $(COMMON)/startup.c -o $@
	arm-none-eabi-size -Ax $@ | grep -E "section|isr|text|data|bss|noinit|ccm"

syms: placement.elf
	arm-none-eabi-nm -n placement.elf | grep -E "s_|led_toggle_ram|main$$|_sidata|_sdata"

flash: placement.elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -f *.elf *.map

.PHONY: syms flash clean
