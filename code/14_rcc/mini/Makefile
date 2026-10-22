# Bölüm 14 mini proje: saat sürücüsü + LED ile hız farkı.
#
#   make          rcc_demo.elf
#   make flash

PLATFORM = ../../platform
DRIVERS  = ../../drivers
CC       = arm-none-eabi-gcc
CPU      = -mcpu=cortex-m4 -mthumb
CFLAGS   = $(CPU) -O2 -g -std=c11 -Wall -Wextra -ffreestanding -ffunction-sections -I$(DRIVERS)
LDFLAGS  = $(CPU) -nostdlib -T $(PLATFORM)/linker.ld -Wl,--gc-sections
SRCS     = main.c $(DRIVERS)/rcc.c $(DRIVERS)/rcc_calc.c $(PLATFORM)/startup.c

rcc_demo.elf: $(SRCS) $(DRIVERS)/rcc.h $(DRIVERS)/stm32f407xx.h
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@
	arm-none-eabi-size $@

flash: rcc_demo.elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -f *.elf

.PHONY: flash clean
