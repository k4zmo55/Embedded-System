# Bölüm 16 lab dosyaları (sadece derlenir ve listelenir; karta yüklenmez).
#
#   make ticks64.lst        Lab 16.2: Cortex-M4
#   make ticks64_m0.lst     aynı dosya Cortex-M0 için (LDRD yok)
#   make basepri.lst        Lab 16.3

DRIVERS = ../../drivers
CC      = arm-none-eabi-gcc
CPU     = -mcpu=cortex-m4 -mthumb
CFLAGS  = -g -std=c11 -Wall -Wextra -ffreestanding -I$(DRIVERS)

all: ticks64.lst ticks64_m0.lst basepri.lst

%.o: %.c
	$(CC) $(CPU) $(CFLAGS) -O2 -c $< -o $@

ticks64_m0.o: ticks64.c
	$(CC) -mcpu=cortex-m0 -mthumb $(CFLAGS) -O2 -c $< -o $@

%.lst: %.o
	arm-none-eabi-objdump -d $< > $@

# .o dosyaları silinmesin (make ara dosyaları kendiliğinden siler)
.PRECIOUS: %.o

clean:
	rm -f *.o *.lst

.PHONY: all clean
