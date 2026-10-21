# led_overlay — Bölüm 7 mini projesi (2): struct overlay'li LED sürücüsü.
#
#   make            led_overlay.elf
#   make flash      karta yükler

COMMON   = ../../05_keywords/common
CC       = arm-none-eabi-gcc
CFLAGS   = -mcpu=cortex-m4 -mthumb -O2 -g -std=c11 -Wall -Wextra -ffreestanding
LDFLAGS  = -nostdlib -T $(COMMON)/linker.ld
SRCS     = main.c $(COMMON)/startup.c

led_overlay.elf: $(SRCS) ../../drivers/stm32f407xx.h
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@
	arm-none-eabi-size $@

flash: led_overlay.elf
	openocd -f board/stm32f4discovery.cfg -c "program led_overlay.elf verify reset exit"

clean:
	rm -f *.elf

.PHONY: flash clean
