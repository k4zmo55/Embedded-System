# chaser — Bölüm 1 mini projesi. startup.c ve linker.ld blink'tekiyle aynı.
#
#   make          derler
#   make flash    karta yükler

PROG    = chaser
SRCS    = main.c ../blink/startup.c
LDSCRIPT = ../blink/linker.ld

CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

CFLAGS  = -mcpu=cortex-m4 -mthumb -O0 -g -Wall -Wextra -ffreestanding
LDFLAGS = -nostdlib -T $(LDSCRIPT) -Wl,-Map=$(PROG).map

all: $(PROG).bin

$(PROG).elf: $(SRCS) $(LDSCRIPT)
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@
	$(SIZE) $@

$(PROG).bin: $(PROG).elf
	$(OBJCOPY) -O binary $< $@

flash: $(PROG).elf
	openocd -f board/stm32f4discovery.cfg -c "program $(PROG).elf verify reset exit"

clean:
	rm -f $(PROG).elf $(PROG).bin $(PROG).map

.PHONY: all flash clean
