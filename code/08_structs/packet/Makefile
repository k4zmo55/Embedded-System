# packet — Bölüm 8 mini projesi (1): sensör paketi ayrıştırıcı.
#
#   make              testleri derler      ./test_packet
#   make packet_arm.lst   iki ayrıştırıcının Cortex-M4 kodu

CC       = gcc
CFLAGS   = -std=c11 -Wall -Wextra -O2
ARMCC    = arm-none-eabi-gcc
ARMFLAGS = -mcpu=cortex-m4 -mthumb -O2 -std=c11 -Wall -Wextra

test_packet: test_packet.c packet.c packet.h
	$(CC) $(CFLAGS) test_packet.c packet.c -o $@

packet_arm.lst: packet.c packet.h
	$(ARMCC) $(ARMFLAGS) -c packet.c -o packet_arm.o
	arm-none-eabi-size packet_arm.o
	arm-none-eabi-objdump -d --no-show-raw-insn packet_arm.o > $@

clean:
	rm -f test_packet test_packet.exe *.o *.lst

.PHONY: clean
