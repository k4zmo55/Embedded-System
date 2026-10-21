# linkage — extern, static ve bağlantı hataları (kart gerekmez).
#
#   make              doğru örnek: counter.c + main.c
#   make nm           sembollerin bağlantı türleri (B: global, b: static)
#   make try_private  başka dosyanın static değişkenine erişmeye çalışır -> hata
#   make bad          başlıkta tanım -> "multiple definition" hatası

COMMON   = ../common
CC       = arm-none-eabi-gcc
CFLAGS   = -mcpu=cortex-m4 -mthumb -O0 -g -Wall -Wextra -ffreestanding
LDFLAGS  = -nostdlib -T $(COMMON)/linker.ld

app.elf: main.c counter.c counter.h
	$(CC) $(CFLAGS) $(LDFLAGS) main.c counter.c $(COMMON)/startup.c -o $@

nm: app.elf
	arm-none-eabi-nm -n app.elf | grep -E "counter|peak|event|calls"

try_private:
	$(CC) $(CFLAGS) $(LDFLAGS) -DTRY_PRIVATE main.c counter.c $(COMMON)/startup.c -o try.elf

bad:
	$(CC) $(CFLAGS) $(LDFLAGS) bad/main.c bad/uart.c $(COMMON)/startup.c -o bad.elf

clean:
	rm -f *.elf

.PHONY: nm try_private bad clean
