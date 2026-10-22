# Bölüm 9 — bellek yönetimi: stack, heap ve statik bellek.
#
#   make                       host programları (heap_sim, watermark_test)
#   make stack_usage.su        fonksiyon başına stack kullanımı (ARM, -fstack-usage)
#   make stack_usage.lst       stack çerçevesi (ARM)
#   make stack_warn            -Wstack-usage=256 uyarıları (ARM)
#   make watermark.elf         stack boyama ile ölçüm, kartta çalışır

CC       = gcc
CFLAGS   = -std=c11 -Wall -Wextra -O2
ARMCC    = arm-none-eabi-gcc
ARMFLAGS = -mcpu=cortex-m4 -mthumb -O2 -std=c11 -Wall -Wextra -ffreestanding

HOST = heap_sim watermark_test

all: $(HOST)

heap_sim: heap_sim.c
	$(CC) $(CFLAGS) $< -o $@

watermark_test: watermark_test.c stack_watermark.c stack_watermark.h
	$(CC) $(CFLAGS) watermark_test.c stack_watermark.c -o $@

stack_usage.su: stack_usage.c
	$(ARMCC) $(ARMFLAGS) -fstack-usage -c $< -o stack_usage.o

stack_usage.lst: stack_usage.c
	$(ARMCC) $(ARMFLAGS) -c $< -o stack_usage.o
	arm-none-eabi-objdump -d --no-show-raw-insn stack_usage.o > $@

stack_warn:
	$(ARMCC) $(ARMFLAGS) -Wstack-usage=256 -c stack_usage.c -o stack_usage.o

# Kart için: stack boyama (Bölüm 6'in startup.c'si, Bölüm 9'in linker.ld'si).
# -fno-optimize-sibling-calls: GCC aksi halde sum_rec özyinelemesini döngüye çeviriyor;
# burada her düğüm için gerçekten bir stack çerçevesi açılsın.
watermark.elf: watermark_main.c stack_watermark.c stack_watermark.h common/linker.ld
	$(ARMCC) $(ARMFLAGS) -fno-optimize-sibling-calls -g -nostdlib -T common/linker.ld \
	  watermark_main.c stack_watermark.c ../06_keywords/common/startup.c -o $@
	arm-none-eabi-size $@

clean:
	rm -f $(HOST) *.exe *.o *.su *.lst *.elf

.PHONY: all stack_warn clean
