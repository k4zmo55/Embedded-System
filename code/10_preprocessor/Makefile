# Bölüm 10 — önişlemci, makrolar ve inline fonksiyonlar.
#
#   make                         host programları
#   make pre_demo.i              önişlemci çıktısı (BOARD_DISCOVERY)
#   make pre_nucleo pre_none     kart seçimi ve #error
#   make macro_traps.i           makro açılımları
#   make dowhile_bad             { } makrosunun if/else hatası
#   make arm_macros              ARM derleyicisinin hazır makroları
#   make inline_vs_macro.lst inline_warn
#   make attrs                   GCC öznitelikleri: semboller ve bölümler

CC       = gcc
CFLAGS   = -std=c11 -Wall -Wextra -O2
ARMCC    = arm-none-eabi-gcc
ARMFLAGS = -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16 -O2 -std=c11 -Wall -Wextra -ffreestanding

HOST = macro_traps dowhile stringify

all: $(HOST)

$(HOST): %: %.c
	$(CC) $(CFLAGS) $< -o $@

pre_demo.i: pre_demo.c board.h
	$(CC) -E -P -DBOARD_DISCOVERY pre_demo.c -o $@
	cat $@

pre_nucleo:
	$(CC) -E -P -DBOARD_NUCLEO -DDEBUG_BUILD=1 pre_demo.c | tail -6

pre_none:
	$(CC) -fsyntax-only pre_demo.c

macro_traps.i: macro_traps.c
	$(CC) -E -P macro_traps.c | grep -E "SQUARE|DOUBLE|int m =|int sq =|\? \(" | grep -v define

dowhile_bad:
	$(CC) $(CFLAGS) -DSHOW_BAD -fsyntax-only dowhile.c

arm_macros:
	echo | $(ARMCC) $(ARMFLAGS) -dM -E - | \
	  grep -E " __ARM_ARCH | __ARM_ARCH_7EM__| __ARM_FP | __thumb2__| __ARM_FEATURE_DSP| __ARMEL__| __SOFTFP__| __VFP_FP__| __GNUC__ " | sort

inline_warn:
	$(ARMCC) $(ARMFLAGS) -Wsign-conversion -DSHOW_WARN -fsyntax-only inline_vs_macro.c

attrs: attrs.c
	$(ARMCC) $(ARMFLAGS) -c attrs.c -o attrs.o
	arm-none-eabi-nm -n attrs.o
	arm-none-eabi-objdump -h attrs.o | grep -E "ramfunc|\.bss|\.rodata|\.text"
	arm-none-eabi-objdump -d --no-show-raw-insn attrs.o | grep -A3 "<get_msp>:"

%.lst: %.c
	$(ARMCC) $(ARMFLAGS) -c $< -o $*.o
	arm-none-eabi-objdump -d --no-show-raw-insn $*.o > $@

clean:
	rm -f $(HOST) *.exe *.o *.i *.lst

.PHONY: all pre_nucleo pre_none dowhile_bad arm_macros inline_warn attrs clean
