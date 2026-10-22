# Bölüm 12 mini proje: Bölüm 2'nin şablonuna debug ve release yapılandırması.
#
#   make                  debug derleme   -> build/debug/blink.elf
#   make MODE=release     release derleme -> build/release/blink.elf
#   make sizes            ikisini de derleyip boyutlarını karşılaştırır
#   make flash [MODE=...] karta yükler
#   make clean

# ---- projeye göre değişenler -------------------------------------------------
PROG     = blink
SRCS     = src/main.c src/led.c startup.c
INCS     = -Iinc
LDSCRIPT = linker.ld

# ---- yapılandırma ----------------------------------------------------------------
MODE ?= debug

ifeq ($(MODE),release)
  OPT     = -Os -g -DNDEBUG -ffunction-sections -fdata-sections
  LDOPT   = -Wl,--gc-sections
else ifeq ($(MODE),debug)
  OPT     = -O0 -g3 -DDEBUG
  LDOPT   =
else
  $(error MODE debug veya release olmalı)
endif

# ---- araçlar ve bayraklar ----------------------------------------------------------
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

CPU      = -mcpu=cortex-m4 -mthumb
WARNINGS = -Wall -Wextra -Wshadow -Wconversion -Wdouble-promotion
CFLAGS   = $(CPU) $(OPT) $(WARNINGS) -ffreestanding $(INCS) -MMD -MP
LDFLAGS  = $(CPU) -nostdlib -T $(LDSCRIPT) $(LDOPT) -Wl,-Map=$(BUILD)/$(PROG).map

# ---- kurallar --------------------------------------------------------------------
BUILD = build/$(MODE)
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

sizes:
	@$(MAKE) --no-print-directory MODE=debug
	@$(MAKE) --no-print-directory MODE=release
	$(SIZE) build/debug/$(PROG).elf build/release/$(PROG).elf

flash: $(BUILD)/$(PROG).elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -rf build

-include $(DEPS)

.PHONY: all sizes flash clean
