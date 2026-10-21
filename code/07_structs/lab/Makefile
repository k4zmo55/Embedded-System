# Bölüm 7 lab dosyaları.
#
#   make sizes        sizeof cevaplarını ARM derleyicisine kontrol ettirir
#   make reorder      yeniden sıralanmış yapı (ARM, -Wpadded)
#   make usart_regs   USART register yapısı (ARM)
#   make container_of && ./container_of

CC       = gcc
CFLAGS   = -std=c11 -Wall -Wextra -O2
ARMCC    = arm-none-eabi-gcc
ARMFLAGS = -mcpu=cortex-m4 -mthumb -O2 -std=c11 -Wall -Wextra -ffreestanding

all: sizes reorder usart_regs container_of

sizes:
	$(ARMCC) $(ARMFLAGS) -fsyntax-only sizes.c && echo "sizes.c: bütün cevaplar doğru"

sizes_wrong:
	$(ARMCC) $(ARMFLAGS) -DANSWER_A=6 -fsyntax-only sizes.c

reorder:
	$(ARMCC) $(ARMFLAGS) -Wpadded -c reorder.c -o reorder.o

usart_regs:
	$(ARMCC) $(ARMFLAGS) -c usart_regs.c -o usart_regs.o

container_of: container_of.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f container_of *.exe *.o

.PHONY: all sizes sizes_wrong reorder usart_regs clean
