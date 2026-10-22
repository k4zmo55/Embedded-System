# Bölüm 15 mini proje: butonla LED modları.
#
#   make          led_modes.elf
#   make flash

PLATFORM = ../../platform
DRIVERS  = ../../drivers
CC       = arm-none-eabi-gcc
CPU      = -mcpu=cortex-m4 -mthumb
CFLAGS   = $(CPU) -O2 -g -std=c11 -Wall -Wextra -ffreestanding -ffunction-sections \
           -I$(DRIVERS) -I$(PLATFORM)
LDFLAGS  = $(CPU) -nostdlib -T $(PLATFORM)/linker.ld -Wl,--gc-sections
SRCS     = main.c $(DRIVERS)/gpio.c $(DRIVERS)/rcc.c $(DRIVERS)/rcc_calc.c \
           $(DRIVERS)/debounce.c $(PLATFORM)/startup.c
HDRS     = $(PLATFORM)/board.h $(wildcard $(DRIVERS)/*.h)

led_modes.elf: $(SRCS) $(HDRS)
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@
	arm-none-eabi-size $@

flash: led_modes.elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -f *.elf

.PHONY: flash clean
