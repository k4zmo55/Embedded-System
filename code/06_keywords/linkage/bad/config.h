/*
 * config.h — HATALI başlık: değişken TANIMI içeriyor (Bölüm 5.6).
 * Bu başlığı iki .c dosyası include edince her ikisinde de g_mode tanımlanır
 * ve linker "multiple definition" hatası verir. Doğrusu ../counter.h'deki gibi
 * başlıkta "extern uint8_t g_mode;", tek bir .c dosyasında "uint8_t g_mode;".
 */
#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>

uint8_t g_mode;                     /* YANLIŞ: başlıkta tanım */

#endif
