/*
 * packed.c — Paketlenmiş yapının bedeli (Bölüm 7.3).
 *
 * Aynı fonksiyon Cortex-M4 ve Cortex-M0 için derlenir:
 *   make packed.lst packed_m0.lst
 * M4 hizasız LDR yapabilir; M0 yapamaz, derleyici byte byte okuyup birleştirir.
 */
#include <stdint.h>

struct __attribute__((packed)) frame {
    uint8_t  type;
    uint32_t timestamp;          /* ofset 1: hizasız */
    uint16_t value;              /* ofset 5: hizasız */
};

struct normal_frame {
    uint8_t  type;
    uint32_t timestamp;          /* ofset 4: hizalı */
    uint16_t value;
};

uint32_t get_ts_packed(const struct frame *f)
{
    return f->timestamp;
}

uint32_t get_ts_normal(const struct normal_frame *f)
{
    return f->timestamp;
}

#ifdef SHOW_WARNING
/* Paketli yapının alanının adresini almak: işaretçi hizalı olduğunu varsayar */
uint32_t *ts_ptr(struct frame *f)
{
    return &f->timestamp;
}
#endif
