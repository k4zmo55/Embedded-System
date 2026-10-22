# Bölüm 18 lab dosyaları (hepsi host'ta çalışır).
#
#   make reload_test       Lab 18.1: RELOAD hesabı
#   make timeout_test      Lab 18.2: taşmaya dayanıklı zaman aşımı
#   make sched_test        Lab 18.3: görev zamanlayıcısı testi

DRIVERS   = ../../drivers
HOSTCC    = gcc
HOSTFLAGS = -O2 -std=c11 -Wall -Wextra -I$(DRIVERS)

all: reload_test timeout_test sched_test

reload_test: reload_test.c $(DRIVERS)/systick.h
	$(HOSTCC) $(HOSTFLAGS) $< -o $@

timeout_test: timeout_test.c
	$(HOSTCC) $(HOSTFLAGS) $< -o $@

sched_test: sched_test.c $(DRIVERS)/sched.c $(DRIVERS)/sched.h
	$(HOSTCC) $(HOSTFLAGS) $(filter %.c,$^) -o $@

clean:
	rm -f reload_test timeout_test sched_test *.exe

.PHONY: all clean
