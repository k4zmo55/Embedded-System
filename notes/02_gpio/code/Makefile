# GPIO çalışma notu: yardımcılar, host testi ve iki örnek proje (notes/02_gpio/02_gpio.md).
#
#   mingw32-make test               host'ta birim testleri (gcc)
#   mingw32-make led_counter.elf    Proje 1
#   mingw32-make lock_inspect.elf   Proje 2
#   mingw32-make all                hepsi
#   mingw32-make flash APP=led_counter

BOOK     = ../../../code
PLATFORM = $(BOOK)/platform
DRIVERS  = $(BOOK)/drivers
COMMON   = ../../common

# Host testi: gpio_apply_many sahte port üzerinde çalışır; saat açan fonksiyonlar çağrılmaz
HOSTCC    = gcc
HOSTFLAGS = -std=c11 -Wall -Wextra -I. -I$(COMMON) -I$(DRIVERS)
HOSTSRCS  = test/gpio_helper_test.c gpio_helper.c gpio_helper_calc.c \
            $(DRIVERS)/gpio.c $(DRIVERS)/rcc.c $(DRIVERS)/rcc_calc.c

CC       = arm-none-eabi-gcc
CPU      = -mcpu=cortex-m4 -mthumb
CFLAGS   = $(CPU) -O2 -g -std=c11 -Wall -Wextra -ffreestanding -ffunction-sections \
           -I. -I$(COMMON) -I$(DRIVERS) -I$(PLATFORM)
LDFLAGS  = $(CPU) -nostdlib -T $(PLATFORM)/linker.ld -Wl,--gc-sections
LIB      = gpio_helper.c gpio_helper_calc.c $(DRIVERS)/gpio.c $(DRIVERS)/rcc.c \
           $(DRIVERS)/rcc_calc.c $(DRIVERS)/debounce.c $(PLATFORM)/startup.c
HDRS     = gpio_helper.h $(COMMON)/bm.h $(wildcard $(DRIVERS)/*.h)
APP     ?= led_counter

all: test led_counter.elf lock_inspect.elf

test: $(HOSTSRCS) $(HDRS)
	$(HOSTCC) $(HOSTFLAGS) $(HOSTSRCS) -o test/gpio_helper_test.exe
	./test/gpio_helper_test.exe

%.elf: examples/%/main.c $(LIB) $(HDRS)
	$(CC) $(CFLAGS) $(LDFLAGS) $< $(LIB) -o $@
	arm-none-eabi-size $@

flash: $(APP).elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -f *.elf test/*.exe

.PHONY: all test flash clean
