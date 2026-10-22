# Bölüm 14 mini proje: saat sürücüsü + LED ile hız farkı.
#
#   make          rcc_demo.elf
#   make flash

PLATFORM = ../../platform
DRIVERS  = ../../drivers
# rcc_v1: Bölüm 14'teki sürücü sürümü; genelleştirilmiş hali Bölüm 15'te code/drivers/
RCCV1    = ../rcc_v1
CC       = arm-none-eabi-gcc
CPU      = -mcpu=cortex-m4 -mthumb
CFLAGS   = $(CPU) -O2 -g -std=c11 -Wall -Wextra -ffreestanding -ffunction-sections -I$(RCCV1) -I$(DRIVERS)
LDFLAGS  = $(CPU) -nostdlib -T $(PLATFORM)/linker.ld -Wl,--gc-sections
SRCS     = main.c $(RCCV1)/rcc.c $(RCCV1)/rcc_calc.c $(PLATFORM)/startup.c

rcc_demo.elf: $(SRCS) $(RCCV1)/rcc.h $(DRIVERS)/stm32f407xx.h
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@
	arm-none-eabi-size $@

flash: rcc_demo.elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -f *.elf

.PHONY: flash clean
