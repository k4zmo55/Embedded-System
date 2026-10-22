# modes — Bölüm 11 mini projesi: Thread/Handler, MSP/PSP, yetkili/yetkisiz, EXC_RETURN.
#
#   make            modes.elf
#   make lst        assembly listesi (modes.lst)
#   make flash      karta yükler
#   make debug      OpenOCD'yi başlatır; başka bir terminalde: make gdb

STARTUP  = ../../06_keywords/common/startup.c
LDSCRIPT = ../../09_memory/common/linker.ld
CC       = arm-none-eabi-gcc
CFLAGS   = -mcpu=cortex-m4 -mthumb -O2 -g -std=c11 -Wall -Wextra -ffreestanding
LDFLAGS  = -nostdlib -T $(LDSCRIPT) -Wl,--defsym=HEAP_SIZE=0

modes.elf: main.c ../core_regs.h $(STARTUP) $(LDSCRIPT)
	$(CC) $(CFLAGS) $(LDFLAGS) main.c $(STARTUP) -o $@
	arm-none-eabi-size $@

lst: modes.elf
	arm-none-eabi-objdump -d --no-show-raw-insn modes.elf > modes.lst

flash: modes.elf
	openocd -f board/stm32f4discovery.cfg -c "program modes.elf verify reset exit"

debug:
	openocd -f board/stm32f4discovery.cfg

gdb: modes.elf
	arm-none-eabi-gdb -ex "target extended-remote :3333" -ex "monitor reset halt" modes.elf

clean:
	rm -f *.elf *.lst

.PHONY: lst flash debug gdb clean
