/*
 * bitops_arm.c — Bit işlemleri Cortex-M4'te hangi komutlara dönüşür? (Bölüm 4.4)
 * Sadece ARM için derlenir; çıktıyı listelemek için: make bitops_arm.lst
 */
#include <stdint.h>

uint32_t set_bit(uint32_t r)      { return r | (1u << 3); }      /* ORR */
uint32_t clear_bit(uint32_t r)    { return r & ~(1u << 5); }     /* BIC */
uint32_t toggle_bit(uint32_t r)   { return r ^ (1u << 12); }     /* EOR */
uint32_t check_bit(uint32_t r)    { return (r >> 7) & 1u; }      /* UBFX */

/* 4 bitlik alan (bit 11:8): temizle + yaz */
uint32_t field_write(uint32_t r, uint32_t v)
{
    return (r & ~(0xFu << 8)) | ((v & 0xFu) << 8);               /* BFI */
}

uint32_t field_read(uint32_t r)   { return (r >> 8) & 0xFu; }    /* UBFX */

/* GPIO'ya yazmanın üç yolu */
#define GPIOD_ODR    (*(volatile uint32_t *)0x40020C14u)
#define GPIOD_BSRR   (*(volatile uint32_t *)0x40020C18u)
/* Bit-band alias: 0x4200 0000 + (0x0002 0C14 x 32) + (12 x 4) */
#define PD12_BB      (*(volatile uint32_t *)(0x42000000u + 0x00020C14u * 32u + 12u * 4u))

void led_on_odr(void)  { GPIOD_ODR |= (1u << 12); }   /* oku-değiştir-yaz: 3 komut */
void led_on_bsrr(void) { GPIOD_BSRR = (1u << 12); }   /* tek yazma            */
void led_on_bb(void)   { PD12_BB = 1u; }              /* tek yazma, tek bit    */
