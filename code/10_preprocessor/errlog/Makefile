# errlog — Bölüm 10 mini projesi: X-macro hata kodları ve derleme anında filtrelenen loglar.
#
#   make                 bilgisayar sürümü (LOG_LEVEL=3)     ./errlog
#   make debug           LOG_LEVEL=4 (debug satırları da)    ./errlog_debug
#   make arm_sizes       sensor.c'nin ARM boyutu: LOG_LEVEL 4, 3 ve 1

CC       = gcc
CFLAGS   = -std=c11 -Wall -Wextra -O2
ARMCC    = arm-none-eabi-gcc
ARMFLAGS = -mcpu=cortex-m4 -mthumb -O2 -std=c11 -Wall -Wextra -ffreestanding
SRCS     = main_host.c errors.c log_host.c sensor.c

errlog: $(SRCS) errors.h log.h sensor.h
	$(CC) $(CFLAGS) $(SRCS) -o $@

debug: $(SRCS) errors.h log.h sensor.h
	$(CC) $(CFLAGS) -DLOG_LEVEL=4 $(SRCS) -o errlog_debug

arm_sizes:
	$(ARMCC) $(ARMFLAGS) -DLOG_LEVEL=4 -c sensor.c -o sensor_dbg.o
	$(ARMCC) $(ARMFLAGS) -DLOG_LEVEL=3 -c sensor.c -o sensor_inf.o
	$(ARMCC) $(ARMFLAGS) -DLOG_LEVEL=1 -c sensor.c -o sensor_err.o
	arm-none-eabi-size sensor_dbg.o sensor_inf.o sensor_err.o

clean:
	rm -f errlog errlog_debug *.exe *.o

.PHONY: debug arm_sizes clean
