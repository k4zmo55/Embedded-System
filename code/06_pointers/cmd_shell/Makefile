# cmd_shell — Bölüm 6 mini projesi: fonksiyon işaretçisi tablosuyla komut yorumlayıcı.
#
#   make shell             bilgisayar sürümü     ./shell < demo.txt
#   make shell.elf         kart sürümü (komutlar Flash'taki betikten)
#   make flash             karta yükler

CC       = gcc
CFLAGS   = -std=c11 -Wall -Wextra -O2

COMMON   = ../../05_keywords/common
ARMCC    = arm-none-eabi-gcc
ARMFLAGS = -mcpu=cortex-m4 -mthumb -O2 -g -std=c11 -Wall -Wextra -ffreestanding
LDFLAGS  = -nostdlib -T $(COMMON)/linker.ld

all: shell shell.elf

shell: main_host.c cmd.c port_host.c cmd.h port.h
	$(CC) $(CFLAGS) main_host.c cmd.c port_host.c -o $@

shell.elf: main_stm32.c cmd.c port_stm32.c $(COMMON)/startup.c cmd.h port.h
	$(ARMCC) $(ARMFLAGS) $(LDFLAGS) main_stm32.c cmd.c port_stm32.c $(COMMON)/startup.c -o $@
	arm-none-eabi-size $@

flash: shell.elf
	openocd -f board/stm32f4discovery.cfg -c "program shell.elf verify reset exit"

clean:
	rm -f shell shell.exe shell.elf

.PHONY: all flash clean
