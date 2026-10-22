/* main.c — config.h'yi kullanan ikinci modül (hatalı örnek) */
#include "config.h"

void uart_set_mode(uint8_t m);

int main(void)
{
    uart_set_mode(2);
    for (;;) {
        (void)g_mode;
    }
}
