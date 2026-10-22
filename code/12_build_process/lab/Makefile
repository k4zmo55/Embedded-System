# Bölüm 12 lab dosyaları (sadece ARM için derlenir, kart gerekmez).
#
#   make bitband_calc   Lab 12.1: bit-band adresleri _Static_assert ile doğrulanır
#   make warn_fixed     Lab 12.3: ek uyarılar ve -Werror ile uyarısız derlenir

CC  = arm-none-eabi-gcc
CPU = -mcpu=cortex-m4 -mthumb

all: bitband_calc warn_fixed

bitband_calc:
	$(CC) $(CPU) -Wall -Wextra -c bitband_calc.c -o bitband_calc.o

warn_fixed:
	$(CC) $(CPU) -O2 -Wall -Wextra -Wshadow -Wconversion -Wdouble-promotion -Werror \
	    -c warn_fixed.c -o warn_fixed.o

clean:
	rm -f *.o

.PHONY: all bitband_calc warn_fixed clean
