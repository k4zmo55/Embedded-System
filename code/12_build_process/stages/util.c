/*
 * util.c — Bölüm 12: main.c'nin çağırdığı fonksiyon ve paylaşılan sayaç.
 */
#include "util.h"

uint32_t g_calls;               /* .bss */

uint32_t scale(uint32_t x)
{
    g_calls++;
    return x * SCALE_NUM;
}
