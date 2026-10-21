/*
 * reorder.c — Lab 7.2: Aynı alanlarla en küçük yapıyı kur.
 *
 * struct config_bad 9 alanlı; sırayı değiştirerek boyutunu küçült (alan ekleme/silme
 * ve packed yok). Kontrol:  make reorder   (ARM için -Wpadded uyarılarına da bak)
 */
#include <stdint.h>
#include <stdbool.h>

struct config_bad {
    bool     enabled;
    uint32_t baudrate;
    uint8_t  parity;
    uint16_t timeout_ms;
    uint8_t  stop_bits;
    uint32_t rx_count;
    bool     echo;
    uint16_t crc;
    uint8_t  address;
};

/* Çözüm: büyükten küçüğe sırala */
struct config_good {
    uint32_t baudrate;
    uint32_t rx_count;
    uint16_t timeout_ms;
    uint16_t crc;
    uint8_t  parity;
    uint8_t  stop_bits;
    uint8_t  address;
    bool     enabled;
    bool     echo;
};

_Static_assert(sizeof(struct config_bad) == 28, "config_bad boyutu");
_Static_assert(sizeof(struct config_good) == 20, "config_good boyutu");

struct config_bad  g_bad;
struct config_good g_good;
