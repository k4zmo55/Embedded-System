# Bölüm 16 mini proje: iki kesmeyle iç içe geçme deneyi.
#
#   make          nesting.elf
#   make flash

PLATFORM = ../../platform
DRIVERS  = ../../drivers
CC       = arm-none-eabi-gcc
CPU      = -mcpu=cortex-m4 -mthumb
CFLAGS   = $(CPU) -O2 -g -std=c11 -Wall -Wextra -ffreestanding -ffunction-sections \
           -I$(DRIVERS) -I$(PLATFORM)
LDFLAGS  = $(CPU) -nostdlib -T $(PLATFORM)/linker.ld -Wl,--gc-sections
SRCS     = main.c $(DRIVERS)/nvic.c $(DRIVERS)/gpio.c $(DRIVERS)/rcc.c $(DRIVERS)/rcc_calc.c \
           $(PLATFORM)/startup.c

nesting.elf: $(SRCS) $(wildcard $(DRIVERS)/*.h) $(PLATFORM)/board.h
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@
	arm-none-eabi-size $@

flash: nesting.elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -f *.elf

.PHONY: flash clean
