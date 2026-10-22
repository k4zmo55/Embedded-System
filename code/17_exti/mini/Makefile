# Bölüm 17 mini proje: kesmeyle buton sayacı ve uzun basış.
#
#   make          button_irq.elf
#   make flash

PLATFORM = ../../platform
DRIVERS  = ../../drivers
CC       = arm-none-eabi-gcc
CPU      = -mcpu=cortex-m4 -mthumb
CFLAGS   = $(CPU) -O2 -g -std=c11 -Wall -Wextra -ffreestanding -ffunction-sections \
           -I$(DRIVERS) -I$(PLATFORM)
LDFLAGS  = $(CPU) -nostdlib -T $(PLATFORM)/linker.ld -Wl,--gc-sections
SRCS     = main.c $(addprefix $(DRIVERS)/, exti.c gpio.c nvic.c rcc.c rcc_calc.c debounce.c) \
           $(PLATFORM)/startup.c

button_irq.elf: $(SRCS) $(wildcard $(DRIVERS)/*.h) $(PLATFORM)/board.h
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@
	arm-none-eabi-size $@

flash: button_irq.elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -f *.elf

.PHONY: flash clean
