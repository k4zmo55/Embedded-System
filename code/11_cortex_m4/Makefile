# Bölüm 11 — ARM Cortex-M4 mimarisi. Hepsi sadece ARM için derlenir (kart gerekmez).
#
#   make special_regs.lst      MRS/MSR, CONTROL, PRIMASK, BASEPRI
#   make aapcs.lst             çağrı kuralı: argümanlar, dönüş, korunan register'lar
#   make thumb.lst             16/32 bitlik Thumb-2 komutları (byte'larıyla)
#   make fpu_hard.lst fpu_soft.lst   FPU'lu ve FPU'suz kayan nokta

ARMCC    = arm-none-eabi-gcc
ARMFLAGS = -mcpu=cortex-m4 -mthumb -O2 -std=c11 -Wall -Wextra -ffreestanding
HARDFP   = -mfloat-abi=hard -mfpu=fpv4-sp-d16

all: special_regs.lst aapcs.lst thumb.lst fpu_hard.lst fpu_soft.lst

special_regs.lst aapcs.lst: %.lst: %.c core_regs.h
	$(ARMCC) $(ARMFLAGS) -c $< -o $*.o
	arm-none-eabi-objdump -d --no-show-raw-insn $*.o > $@

# Ham byte'larla: komut uzunluğu görünsün
thumb.lst: thumb.c
	$(ARMCC) $(ARMFLAGS) -c $< -o thumb.o
	arm-none-eabi-objdump -d thumb.o > $@

fpu_hard.lst: fpu.c
	$(ARMCC) $(ARMFLAGS) $(HARDFP) -c $< -o fpu_hard.o
	arm-none-eabi-objdump -d --no-show-raw-insn fpu_hard.o > $@

fpu_soft.lst: fpu.c
	$(ARMCC) $(ARMFLAGS) -mfloat-abi=soft -c $< -o fpu_soft.o
	arm-none-eabi-objdump -d --no-show-raw-insn fpu_soft.o > $@

clean:
	rm -f *.o *.lst

.PHONY: all clean
