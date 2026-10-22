/*
 * util.h — Bölüm 12: iki dosyalı programın ikinci modülü.
 */
#ifndef UTIL_H
#define UTIL_H

#include <stdint.h>

#define SCALE_NUM   3u          /* önişlemci bu adı 3u ile değiştirir */

extern uint32_t g_calls;        /* util.c'de tanımlı */

uint32_t scale(uint32_t x);

#endif
