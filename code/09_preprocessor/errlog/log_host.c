/*
 * log_host.c — log_write'ın bilgisayar gerçeklemesi: stdout'a yazar.
 * Kartta aynı fonksiyon UART'a yazacak (Bölüm 21).
 */
#include <stdio.h>
#include <stdarg.h>
#include "log.h"

void log_write(int level, const char *file, int line, const char *fmt, ...)
{
    static const char tag[] = "?EWID";
    char buf[128];
    va_list ap;

    va_start(ap, fmt);
    vsnprintf(buf, sizeof(buf), fmt, ap);      /* taşmaz: en çok sizeof(buf)-1 karakter */
    va_end(ap);
    printf("[%c] %s:%d %s\n", tag[(level >= 1 && level <= 4) ? level : 0], file, line, buf);
}
