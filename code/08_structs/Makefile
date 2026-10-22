# Bölüm 8 — struct, union, bit-field ve register haritalama.
#
#   make                       host programları (structs, unions)
#   make layout                yapıların yerleşimini GDB'ye sorar (ARM, kart gerekmez)
#   make padded                -Wpadded uyarıları (ARM)
#   make packed.lst packed_m0.lst   paketli yapının M4 ve M0'daki bedeli
#   make packed_warn           paketli alanın adresini almanın uyarısı
#   make bitfield.lst          bit-field ile maskenin karşılaştırması
#   make overlay.lst           struct overlay ile register erişimi
#   make overlay_errors        struct'ın tip denetimi

CC       = gcc
CFLAGS   = -std=c11 -Wall -Wextra -O2
ARMCC    = arm-none-eabi-gcc
ARMFLAGS = -mcpu=cortex-m4 -mthumb -O2 -std=c11 -Wall -Wextra -ffreestanding
GDB      = arm-none-eabi-gdb

HOST = structs unions

all: $(HOST)

$(HOST): %: %.c
	$(CC) $(CFLAGS) $< -o $@

layout.o: layout.c
	$(ARMCC) $(ARMFLAGS) -g -c $< -o $@

layout: layout.o
	$(GDB) -batch -ex "ptype /o struct sample_bad" -ex "ptype /o struct sample_good" \
	  -ex "ptype /o struct with_double" -ex "ptype /o struct sample_packed" layout.o

padded:
	$(ARMCC) $(ARMFLAGS) -Wpadded -c layout.c -o layout_padded.o

packed_m0.lst: packed.c
	$(ARMCC) -mcpu=cortex-m0 -mthumb -O2 -std=c11 -c $< -o packed_m0.o
	arm-none-eabi-objdump -d --no-show-raw-insn packed_m0.o > $@

packed_warn:
	$(ARMCC) $(ARMFLAGS) -DSHOW_WARNING -c packed.c -o packed_warn.o

overlay_errors:
	$(ARMCC) $(ARMFLAGS) -DSHOW_ERRORS -fsyntax-only overlay.c

%.lst: %.c
	$(ARMCC) $(ARMFLAGS) -c $< -o $*.o
	arm-none-eabi-objdump -d --no-show-raw-insn $*.o > $@

clean:
	rm -f $(HOST) *.exe *.o *.lst

.PHONY: all layout padded packed_warn overlay_errors clean
