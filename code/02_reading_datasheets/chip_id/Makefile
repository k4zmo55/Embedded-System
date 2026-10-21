# chip_id — Bölüm 2 mini projesi. startup.c ve linker.ld Bölüm 1'deki blink'ten.
#
#   make          derler
#   make flash    karta yükler
#   make debug    OpenOCD'yi arka planda başlatıp GDB ile bağlanır

PROG     = chip_id
BLINK    = ../../01_introduction/blink
SRCS     = main.c $(BLINK)/startup.c
LDSCRIPT = $(BLINK)/linker.ld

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

debug: $(PROG).elf
	openocd -f board/stm32f4discovery.cfg & \
	arm-none-eabi-gdb $(PROG).elf -ex "target extended-remote :3333" -ex "monitor reset halt"; \
	kill %1

clean:
	rm -f $(PROG).elf $(PROG).bin $(PROG).map

.PHONY: all flash debug clean
