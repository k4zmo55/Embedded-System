# Bölüm 4 — veri tipleri. Programların çoğu bilgisayarda (host) çalışır;
# ARM'a özgü sonuçlar arm-none-eabi-gcc çıktısından okunur.
#
#   make                  host programlarını derler
#   make warnings         promotions.c'yi uyarılar açık derler (-Wsign-compare...)
#   make overflow-O0 overflow-O2   aynı kodun iki optimizasyon seviyesi
#   make arm-types        ARM derleyicisinin tip boyutlarını ve char'ın işaretini gösterir
#   make endian_arm.lst fpu_arm.lst   ARM için derleyip assembly'yi gösterir
#   make ub_mul-san       ub_mul.c'yi UBSan ile derler (tanımsız davranışta durur)
#   make stdint_arm_warn  int32_t'yi %d ile yazdırmanın ARM'daki uyarısı

CC       = gcc
CFLAGS   = -std=c11 -Wall -Wextra -O2
ARMCC    = arm-none-eabi-gcc
ARMFLAGS = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard -O2 -std=c11

HOST = promotions endian sensor stdint_demo overflow-O0 overflow-O2 ub_mul

all: $(HOST)

promotions endian sensor stdint_demo ub_mul: %: %.c
	$(CC) $(CFLAGS) -Wno-sign-compare -Wno-type-limits -Wno-overflow $< -o $@

warnings:
	$(CC) -std=c11 -Wall -Wextra -fsyntax-only promotions.c

overflow-O0: overflow.c
	$(CC) -std=c11 -O0 $< -o $@
overflow-O2: overflow.c
	$(CC) -std=c11 -O2 $< -o $@

ub_mul-san: ub_mul.c
	$(CC) -std=c11 -O2 -fsanitize=undefined -fsanitize-undefined-trap-on-error $< -o $@

arm-types:
	echo | $(ARMCC) -mcpu=cortex-m4 -mthumb -dM -E - | \
	  grep -E "__SIZEOF_(SHORT|INT|LONG|LONG_LONG|POINTER|DOUBLE)__ |__CHAR_UNSIGNED__|__INT32_TYPE__ "

%_arm.lst: %.c
	$(ARMCC) $(ARMFLAGS) -c $< -o $*_arm.o
	arm-none-eabi-objdump -d --no-show-raw-insn $*_arm.o > $@

stdint_arm_warn:
	$(ARMCC) -mcpu=cortex-m4 -mthumb -Wall -DSHOW_WARNING -fsyntax-only stdint_demo.c

clean:
	rm -f $(HOST) *.exe *.o *.lst

.PHONY: all warnings arm-types ub_mul-san stdint_arm_warn clean
