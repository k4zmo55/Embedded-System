# Bölüm 10 lab dosyaları (sadece ARM için derlenir).
#
#   make aapcs_quiz.lst aapcs_quiz_hard.lst
#   make asm_test.elf asm_test.lst
#   make basepri.lst

ARMCC    = arm-none-eabi-gcc
ARMFLAGS = -mcpu=cortex-m4 -mthumb -O2 -g -std=c11 -Wall -Wextra -ffreestanding
STARTUP  = ../../05_keywords/common/startup.c
LDSCRIPT = ../../08_memory/common/linker.ld

all: aapcs_quiz.lst aapcs_quiz_hard.lst asm_test.lst basepri.lst

aapcs_quiz.lst basepri.lst: %.lst: %.c
	$(ARMCC) $(ARMFLAGS) -c $< -o $*.o
	arm-none-eabi-objdump -d --no-show-raw-insn $*.o > $@

aapcs_quiz_hard.lst: aapcs_quiz.c
	$(ARMCC) $(ARMFLAGS) -mfloat-abi=hard -mfpu=fpv4-sp-d16 -c $< -o aapcs_quiz_hard.o
	arm-none-eabi-objdump -d --no-show-raw-insn aapcs_quiz_hard.o > $@

asm_test.elf: asm_test.c asm_sum.S $(STARTUP) $(LDSCRIPT)
	$(ARMCC) $(ARMFLAGS) -nostdlib -T $(LDSCRIPT) -Wl,--defsym=HEAP_SIZE=0 \
	  asm_test.c asm_sum.S $(STARTUP) -o $@
	arm-none-eabi-size $@

asm_test.lst: asm_test.elf
	arm-none-eabi-objdump -d --no-show-raw-insn asm_test.elf > $@

clean:
	rm -f *.o *.lst *.elf

.PHONY: all clean
