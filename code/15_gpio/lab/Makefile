# Bölüm 15 lab dosyaları.
#
#   make mco1.elf          Lab 15.1: HSE -> PA8 (MCO1), pin ayarı gpio_init ile (kart)
#   make debounce_test     Lab 15.2: debounce birim testi (host)
#   make rcc_config_test   Lab 15.3: rcc_config_check birim testi (host)
#   make flash PROG=mco1

PLATFORM  = ../../platform
DRIVERS   = ../../drivers
CPU       = -mcpu=cortex-m4 -mthumb
ARMFLAGS  = $(CPU) -O2 -g -std=c11 -Wall -Wextra -ffreestanding -I$(DRIVERS) -I$(PLATFORM)
HOSTCC    = gcc
HOSTFLAGS = -O2 -std=c11 -Wall -Wextra -I$(DRIVERS)
PROG     ?= mco1

all: mco1.elf debounce_test rcc_config_test

mco1.elf: mco1.c $(DRIVERS)/gpio.c $(DRIVERS)/rcc.c $(DRIVERS)/rcc_calc.c $(PLATFORM)/startup.c
	arm-none-eabi-gcc $(ARMFLAGS) -nostdlib -T $(PLATFORM)/linker.ld $^ -o $@
	arm-none-eabi-size $@

debounce_test: debounce_test.c $(DRIVERS)/debounce.c
	$(HOSTCC) $(HOSTFLAGS) $^ -o $@

rcc_config_test: rcc_config_test.c $(DRIVERS)/rcc_calc.c
	$(HOSTCC) $(HOSTFLAGS) $^ -o $@

flash: $(PROG).elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -f *.elf debounce_test rcc_config_test *.exe

.PHONY: all flash clean
