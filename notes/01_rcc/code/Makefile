# RCC çalışma notu: yardımcılar, host testi ve iki örnek proje (notes/01_rcc/01_rcc.md).
#
#   mingw32-make test              host'ta birim testleri (gcc)
#   mingw32-make reset_cause.elf   Proje 1
#   mingw32-make clock_switch.elf  Proje 2
#   mingw32-make all               hepsi
#   mingw32-make flash APP=reset_cause

BOOK     = ../../../code
PLATFORM = $(BOOK)/platform
DRIVERS  = $(BOOK)/drivers
COMMON   = ../../common

# Host testi (Windows'ta CC = gcc yazılmalı; make'in hazır değeri cc)
HOSTCC   = gcc
HOSTFLAGS = -std=c11 -Wall -Wextra -I. -I$(COMMON) -I$(DRIVERS)

CC       = arm-none-eabi-gcc
CPU      = -mcpu=cortex-m4 -mthumb
CFLAGS   = $(CPU) -O2 -g -std=c11 -Wall -Wextra -ffreestanding -ffunction-sections \
           -I. -I$(COMMON) -I$(DRIVERS) -I$(PLATFORM)
LDFLAGS  = $(CPU) -nostdlib -T $(PLATFORM)/linker.ld -Wl,--gc-sections
LIB      = rcc_helper.c rcc_helper_calc.c $(DRIVERS)/rcc.c $(DRIVERS)/rcc_calc.c \
           $(DRIVERS)/gpio.c $(PLATFORM)/startup.c
HDRS     = rcc_helper.h $(COMMON)/bm.h $(wildcard $(DRIVERS)/*.h)
APP     ?= reset_cause

all: test reset_cause.elf clock_switch.elf

test: test/rcc_helper_test.c rcc_helper_calc.c $(DRIVERS)/rcc_calc.c $(HDRS)
	$(HOSTCC) $(HOSTFLAGS) test/rcc_helper_test.c rcc_helper_calc.c $(DRIVERS)/rcc_calc.c \
	    -o test/rcc_helper_test.exe
	./test/rcc_helper_test.exe

%.elf: examples/%/main.c $(LIB) $(HDRS)
	$(CC) $(CFLAGS) $(LDFLAGS) $< $(LIB) -o $@
	arm-none-eabi-size $@

flash: $(APP).elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -f *.elf test/*.exe

.PHONY: all test flash clean
