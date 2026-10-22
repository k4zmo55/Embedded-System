# Makefile — son hâli (Bölüm 2.4): build/ klasörü, otomatik başlık bağımlılıkları,
# .bin üretimi ve yardımcı hedefler.
#
#   make          derler: build/blink.elf, build/blink.bin, build/blink.map
#   make flash    OpenOCD ile karta yükler ve çalıştırır
#   make clean    build/ klasörünü siler

PROG     = blink
SRCS     = main.c led.c startup.c
LDSCRIPT = linker.ld
BUILD    = build

CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

CPU     = -mcpu=cortex-m4 -mthumb
CFLAGS  = $(CPU) -O0 -g -Wall -Wextra -ffreestanding -MMD -MP
LDFLAGS = $(CPU) -nostdlib -T $(LDSCRIPT) -Wl,-Map=$(BUILD)/$(PROG).map

OBJS = $(SRCS:%.c=$(BUILD)/%.o)
DEPS = $(OBJS:.o=.d)

all: $(BUILD)/$(PROG).bin

$(BUILD)/$(PROG).elf: $(OBJS) $(LDSCRIPT)
	$(CC) $(LDFLAGS) $(OBJS) -o $@
	$(SIZE) $@

$(BUILD)/$(PROG).bin: $(BUILD)/$(PROG).elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

flash: $(BUILD)/$(PROG).elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -rf $(BUILD)

-include $(DEPS)

.PHONY: all flash clean
