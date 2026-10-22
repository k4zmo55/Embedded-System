/*
 * regaccess.c — Bir tamsayıyı adrese çevirip register'a yazmak (Bölüm 6.7).
 *
 * Sadece ARM için derlenir; çıktısı assembly listesidir (kart gerekmez):
 *   make regaccess.lst
 *
 * GPIOD taban adresi 0x4002 0C00 (RM0090 Tablo 1), ODR ofseti 0x14 (RM0090 8.4.6).
 */
#include <stdint.h>

#define GPIOD_BASE      0x40020C00u
#define GPIOD_ODR_OFS   0x14u

/* 1) Makro: adresi volatile uint32_t işaretçisine çevir, sonra * ile nesneye eriş */
#define GPIOD_ODR   (*(volatile uint32_t *)(GPIOD_BASE + GPIOD_ODR_OFS))

void led_on_macro(void)
{
    GPIOD_ODR |= (1u << 12);                 /* PD12 (yeşil LED) = 1 */
}

/* 2) Aynı işi adı olan, sabit bir işaretçiyle yapmak */
static volatile uint32_t *const gpiod_odr =
    (volatile uint32_t *)(GPIOD_BASE + GPIOD_ODR_OFS);

void led_on_ptr(void)
{
    *gpiod_odr |= (1u << 12);
}

/* 3) HATA: önce işaretçiye çevirip SONRA ofset eklemek.
 *    uint32_t * + 0x14  =  0x14 eleman = 0x50 byte ileri -> 0x40020C50 */
void led_on_wrong(void)
{
    volatile uint32_t *odr = (volatile uint32_t *)GPIOD_BASE + GPIOD_ODR_OFS;
    *odr |= (1u << 12);
}

/* 4) Doğru alternatif: uint32_t dizisi gibi düşün, indeks = ofset / 4 */
void led_on_index(void)
{
    volatile uint32_t *gpiod = (volatile uint32_t *)GPIOD_BASE;
    gpiod[GPIOD_ODR_OFS / 4u] |= (1u << 12);
}

/* Mülakat klasiği: 0x20000000 adresine 16 bitlik 0xAA55 yaz */
void write_aa55(void)
{
    *(volatile uint16_t *)0x20000000u = 0xAA55u;
}
