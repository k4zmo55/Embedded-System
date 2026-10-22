# mempool — Bölüm 9 mini projesi: sabit boyutlu blok havuzu.
#
#   make              birim testleri    ./test_pool
#   make pool_arm.lst Cortex-M4 kodu ve boyutu (POOL_CHECK_DOUBLE_FREE=0)

CC       = gcc
CFLAGS   = -std=c11 -Wall -Wextra -O2
ARMCC    = arm-none-eabi-gcc
ARMFLAGS = -mcpu=cortex-m4 -mthumb -O2 -std=c11 -Wall -Wextra -ffreestanding

test_pool: test_pool.c pool.c pool.h
	$(CC) $(CFLAGS) test_pool.c pool.c -o $@

pool_arm.lst: pool.c pool.h
	$(ARMCC) $(ARMFLAGS) -DPOOL_CHECK_DOUBLE_FREE=0 -c pool.c -o pool_arm.o
	arm-none-eabi-size pool_arm.o
	arm-none-eabi-objdump -d --no-show-raw-insn pool_arm.o > $@

clean:
	rm -f test_pool test_pool.exe *.o *.lst

.PHONY: clean
