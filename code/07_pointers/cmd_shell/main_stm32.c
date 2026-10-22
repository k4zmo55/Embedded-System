/*
 * main_stm32.c — Komut yorumlayıcıyı kartta çalıştırır. Henüz UART olmadığı için
 * komutlar Flash'taki bir "betik"ten okunur ve sırayla çalıştırılır.
 *
 *   make shell.elf        derler
 *   make flash            karta yükler
 */
#include <stdint.h>
#include "cmd.h"
#include "port.h"

void port_init(void);

static const char *const script[] = {
    "led green on",
    "blink red 3",
    "led orange toggle",
    "blink blue 2",
    "led orange off",
    "led green off",
};

#define SCRIPT_LEN (sizeof(script) / sizeof(script[0]))

int main(void)
{
    char line[32];

    port_init();
    for (;;) {
        for (uint32_t i = 0; i < SCRIPT_LEN; i++) {
            /* cmd_execute satırı yerinde değiştirir; Flash'taki metin değiştirilemez,
             * bu yüzden önce RAM'deki tampona kopyalanır */
            const char *src = script[i];
            char *dst = line;
            while (*src != '\0' && dst < &line[sizeof(line) - 1]) {
                *dst++ = *src++;
            }
            *dst = '\0';
            cmd_execute(line);
            port_delay_ms(500);
        }
    }
}
