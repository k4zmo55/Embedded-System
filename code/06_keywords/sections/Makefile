# sections — değişkenlerin bellek bölümleri (kart gerekmez).
#
#   make          derler ve size çıktısını gösterir
#   make nm       sembolleri adrese göre sıralar
#   make headers  bölüm başlıklarını (VMA/LMA) gösterir

PROG     = sections
COMMON   = ../common
CC       = arm-none-eabi-gcc
CFLAGS   = -mcpu=cortex-m4 -mthumb -O1 -g -Wall -Wextra -ffreestanding
LDFLAGS  = -nostdlib -T $(COMMON)/linker.ld -Wl,-Map=$(PROG).map

$(PROG).elf: $(PROG).c $(COMMON)/startup.c $(COMMON)/linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) $(PROG).c $(COMMON)/startup.c -o $@
	arm-none-eabi-size $@

nm: $(PROG).elf
	arm-none-eabi-nm -n -S $< | grep -v -E " [aU] |_Handler|vector_table"

headers: $(PROG).elf
	arm-none-eabi-objdump -h $< | grep -E -A1 "isr_vector|text|rodata|data|bss"

clean:
	rm -f $(PROG).elf $(PROG).map

.PHONY: nm headers clean
