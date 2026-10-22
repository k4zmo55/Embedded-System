# Bölüm 17 lab dosyaları.
#
#   make exti_map_test     Lab 17.2: hat -> kesme/EXTICR hesabı (host)
#   make swier.elf         Lab 17.3: yazılımla tetiklenen EXTI (kart)
#   make flash PROG=swier

PLATFORM  = ../../platform
DRIVERS   = ../../drivers
CPU       = -mcpu=cortex-m4 -mthumb
ARMFLAGS  = $(CPU) -O2 -g -std=c11 -Wall -Wextra -ffreestanding -ffunction-sections \
            -I$(DRIVERS) -I$(PLATFORM)
HOSTCC    = gcc
HOSTFLAGS = -O2 -std=c11 -Wall -Wextra -I$(DRIVERS)
PROG     ?= swier

all: exti_map_test swier.elf

exti_map_test: exti_map_test.c $(DRIVERS)/exti.h
	$(HOSTCC) $(HOSTFLAGS) $< -o $@

swier.elf: swier.c $(addprefix $(DRIVERS)/, exti.c gpio.c nvic.c rcc.c rcc_calc.c) $(PLATFORM)/startup.c
	arm-none-eabi-gcc $(ARMFLAGS) -nostdlib -T $(PLATFORM)/linker.ld -Wl,--gc-sections \
	    $(filter %.c,$^) -o $@
	arm-none-eabi-size $@

flash: $(PROG).elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -f *.elf exti_map_test *.exe

.PHONY: all flash clean
