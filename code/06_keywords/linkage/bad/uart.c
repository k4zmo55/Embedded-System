/* uart.c — config.h'yi kullanan birinci modül (hatalı örnek) */
#include "config.h"

void uart_set_mode(uint8_t m)
{
    g_mode = m;
}
