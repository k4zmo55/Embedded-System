# regdecode — Bölüm 5 mini projesi (bilgisayarda çalışır).
#
#   make          derler
#   make demo     üç örnek register'ı çözer

CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra -O2

regdecode: regdecode.c
	$(CC) $(CFLAGS) $< -o $@

demo: regdecode
	./regdecode GPIOx_MODER 0xA8000000
	./regdecode RCC_PLLCFGR 0x24003010
	./regdecode USART_SR 0x000000C0

clean:
	rm -f regdecode regdecode.exe

.PHONY: demo clean
