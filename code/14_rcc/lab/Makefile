# Bölüm 14 lab dosyaları.
#
#   make mco.elf        Lab 14.1: SYSCLK / 4 -> PC9 (kart)
#   make pll_search     Lab 14.2: PLL ayarı arayıcı (host)
#   make clock_test     Lab 14.3: saat hesabının birim testi (host)
#   make flash

PLATFORM = ../../platform
DRIVERS  = ../../drivers
CPU      = -mcpu=cortex-m4 -mthumb
ARMFLAGS = $(CPU) -O2 -g -std=c11 -Wall -Wextra -ffreestanding -I$(DRIVERS)
HOSTCC   = gcc
HOSTFLAGS = -O2 -std=c11 -Wall -Wextra -I$(DRIVERS)

all: mco.elf pll_search clock_test

mco.elf: mco.c $(DRIVERS)/rcc.c $(DRIVERS)/rcc_calc.c $(PLATFORM)/startup.c
	arm-none-eabi-gcc $(ARMFLAGS) -nostdlib -T $(PLATFORM)/linker.ld $^ -o $@
	arm-none-eabi-size $@

pll_search: pll_search.c
	$(HOSTCC) $(HOSTFLAGS) $< -o $@

clock_test: clock_test.c $(DRIVERS)/rcc_calc.c
	$(HOSTCC) $(HOSTFLAGS) $^ -o $@

flash: mco.elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -f *.elf pll_search clock_test *.exe

.PHONY: all flash clean
