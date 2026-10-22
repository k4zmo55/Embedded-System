# Bölüm 7 — işaretçiler. Programlar bilgisayarda çalışır; register erişimi ve
# memset tuzağı Cortex-M4 için derlenip assembly listesinde incelenir.
#
#   make                        host programlarını derler
#   make regaccess.lst          register'a işaretçiyle erişim (ARM)
#   make memset_arm.lst memset_arm_fixed.lst   memset tuzağı (ARM)
#   make analyze                dangers.c'yi GCC'nin statik analizörüyle tarar
#   make vectors                Bölüm 6'daki programın vektör tablosu (fonksiyon işaretçileri)

CC       = gcc
CFLAGS   = -std=c11 -Wall -Wextra -O2
ARMCC    = arm-none-eabi-gcc
ARMFLAGS = -mcpu=cortex-m4 -mthumb -O2 -std=c11 -Wall -Wextra -ffreestanding

HOST = basics decay mystring fnptr dangers

all: $(HOST)

basics decay fnptr: %: %.c
	$(CC) $(CFLAGS) $< -o $@

# Kendi memcpy/memset döngülerimiz gerçekten döngü olarak kalsın (6.3)
mystring: mystring.c
	$(CC) $(CFLAGS) -fno-tree-loop-distribute-patterns $< -o $@

# Uyarıları görmek için -O2; dangling işaretçinin -O2'deki hali (6.9)
dangers: dangers.c
	$(CC) $(CFLAGS) $< -o $@

# GCC'nin statik analizörü: -Wall'un kaçırdığı başıboş işaretçiyi de bulur
analyze: dangers.c
	$(CC) -std=c11 -O0 -fanalyzer -c $< -o dangers_an.o

%.lst: %.c
	$(ARMCC) $(ARMFLAGS) -c $< -o $*.o
	arm-none-eabi-objdump -d --no-show-raw-insn $*.o > $@

# memset tuzağı: sıradan (hosted) derleme seçenekleriyle, -ffreestanding OLMADAN
MSFLAGS = -mcpu=cortex-m4 -mthumb -O2 -std=c11 -Wall -Wextra

memset_arm.lst: memset_arm.c
	$(ARMCC) $(MSFLAGS) -c $< -o memset_arm.o
	arm-none-eabi-objdump -d --no-show-raw-insn memset_arm.o > $@

memset_arm_fixed.lst: memset_arm.c
	$(ARMCC) $(MSFLAGS) -fno-tree-loop-distribute-patterns -c $< -o memset_arm_fixed.o
	arm-none-eabi-objdump -d --no-show-raw-insn memset_arm_fixed.o > $@

BLINK = ../06_keywords/systick_blink/blink_ok.elf
vectors:
	$(MAKE) -C ../06_keywords/systick_blink blink_ok.elf
	arm-none-eabi-objdump -s -j .isr_vector $(BLINK)
	arm-none-eabi-nm -n $(BLINK) | grep -E "Handler|_estack"

clean:
	rm -f $(HOST) *.exe *.o *.lst

.PHONY: all analyze vectors clean
