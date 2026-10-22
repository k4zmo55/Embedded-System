# Bölüm 13 — C kütüphanesini eklemek.
#
#   make sizes    aynı programı tam newlib ve newlib-nano ile derler, boyutları yazar
#
#   -nostartfiles       kütüphanenin kendi açılış kodu (crt0) yerine bizim startup.c
#   --specs=nano.specs  newlib-nano: küçük printf/scanf, küçük malloc
#   syscalls.c          newlib'in beklediği _sbrk, _write... (işletim sistemi yok)
#   HEAP_SIZE=1K        linker.ld'deki heap alanı

COMMON  = ../common
CC      = arm-none-eabi-gcc
CPU     = -mcpu=cortex-m4 -mthumb
CFLAGS  = $(CPU) -Os -g -Wall -Wextra -ffunction-sections -fdata-sections
LDFLAGS = $(CPU) -nostartfiles -T $(COMMON)/linker.ld -Wl,--defsym=HEAP_SIZE=1K -Wl,--gc-sections
SRCS    = main.c $(COMMON)/startup.c $(COMMON)/syscalls.c

sizes:
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o libc_full.elf
	$(CC) $(CFLAGS) $(LDFLAGS) --specs=nano.specs $(SRCS) -o libc_nano.elf
	arm-none-eabi-size libc_full.elf libc_nano.elf

clean:
	rm -f *.elf

.PHONY: sizes clean
