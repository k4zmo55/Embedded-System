/*
 * bitfield.c — Bit-field ile register erişimi neden tehlikeli? (Bölüm 7.5)
 *
 * Sadece ARM için derlenir; çıktısı assembly listesidir:
 *   make bitfield.lst
 *
 * GPIOx_MODER'in ilk iki alanı bit-field olarak tanımlanıyor. Aynı işi maskeyle
 * yapan fonksiyonla karşılaştır: bit-field'da her alan ayrı bir oku-değiştir-yaz.
 */
#include <stdint.h>

typedef struct {
    uint32_t MODER0  : 2;        /* bit 1:0  -- hangi uçtan başlanacağı derleyiciye bağlı! */
    uint32_t MODER1  : 2;        /* bit 3:2 */
    uint32_t MODER2  : 2;
    uint32_t MODER3  : 2;
    uint32_t         : 24;       /* adsız alan: kalan bitler */
} moder_bits_t;

#define GPIOA_MODER_BITS (*(volatile moder_bits_t *)0x40020000u)
#define GPIOA_MODER      (*(volatile uint32_t *)0x40020000u)

/* PA0 ve PA1'i çıkış (01) yap: bit-field ile */
void set_outputs_bitfield(void)
{
    GPIOA_MODER_BITS.MODER0 = 1u;
    GPIOA_MODER_BITS.MODER1 = 1u;
}

/* Aynı iş maskeyle: tek oku-değiştir-yaz */
void set_outputs_mask(void)
{
    GPIOA_MODER = (GPIOA_MODER & ~0xFu) | 0x5u;
}
