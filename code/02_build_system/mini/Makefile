# button — Bölüm 2 mini proje. Proje şablonundan (../template) kuruldu;
# sadece "projeye göre değişenler" kısmı değişti.
#
#   make          derler: build/button.elf, build/button.bin, build/button.map
#   make flash    OpenOCD ile karta yükler ve çalıştırır
#   make clean    build/ klasörünü siler

# ---- projeye göre değişenler -------------------------------------------------
PROG     = button
SRCS     = src/main.c src/led.c src/button.c startup.c
INCS     = -Iinc
LDSCRIPT = linker.ld

# ---- araçlar ve bayraklar ------------------------------------------------------
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

CPU     = -mcpu=cortex-m4 -mthumb
CFLAGS  = $(CPU) -O0 -g -Wall -Wextra -ffreestanding $(INCS) -MMD -MP
LDFLAGS = $(CPU) -nostdlib -T $(LDSCRIPT) -Wl,-Map=$(BUILD)/$(PROG).map

# ---- kurallar --------------------------------------------------------------------
BUILD = build
OBJS  = $(SRCS:%.c=$(BUILD)/%.o)
DEPS  = $(OBJS:.o=.d)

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
