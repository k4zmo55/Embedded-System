/*
 * pllcfgr.c — Lab 4.3 çözümü: RCC_PLLCFGR register'ının alanları için maske
 * makroları, değer üreten ve çözen fonksiyonlar (RM0090 7.3.2).
 *
 *   f(VCO)  = f(giriş) x PLLN / PLLM      (VCO girişi 1-2 MHz, VCO 100-432 MHz)
 *   f(SYS)  = f(VCO) / PLLP               (PLLP = 2, 4, 6, 8; alanda 00..11)
 *   f(USB)  = f(VCO) / PLLQ               (48 MHz olmalı)
 *
 * Bölüm 14'te bu değeri gerçek register'a yazıp kartı 168 MHz'e çıkaracağız.
 *
 * Derleme: make pllcfgr    Çalıştırma: ./pllcfgr
 */
#include <stdio.h>
#include <stdint.h>
#include <assert.h>

#define RCC_PLLCFGR_PLLM_Pos    0u
#define RCC_PLLCFGR_PLLM_Msk    (0x3Fu << RCC_PLLCFGR_PLLM_Pos)      /* [5:0]   */
#define RCC_PLLCFGR_PLLN_Pos    6u
#define RCC_PLLCFGR_PLLN_Msk    (0x1FFu << RCC_PLLCFGR_PLLN_Pos)     /* [14:6]  */
#define RCC_PLLCFGR_PLLP_Pos    16u
#define RCC_PLLCFGR_PLLP_Msk    (0x3u << RCC_PLLCFGR_PLLP_Pos)       /* [17:16] */
#define RCC_PLLCFGR_PLLSRC_Pos  22u
#define RCC_PLLCFGR_PLLSRC      (1u << RCC_PLLCFGR_PLLSRC_Pos)       /* [22]    */
#define RCC_PLLCFGR_PLLQ_Pos    24u
#define RCC_PLLCFGR_PLLQ_Msk    (0xFu << RCC_PLLCFGR_PLLQ_Pos)       /* [27:24] */

#define RCC_PLLCFGR_RESET       0x24003010u

/* Ayrılmış bitleri korumak için: mevcut değerden başla, sadece kendi alanlarını değiştir */
uint32_t pllcfgr_make(uint32_t reg, unsigned m, unsigned n, unsigned p, unsigned q, int hse)
{
    reg &= ~(RCC_PLLCFGR_PLLM_Msk | RCC_PLLCFGR_PLLN_Msk | RCC_PLLCFGR_PLLP_Msk |
             RCC_PLLCFGR_PLLSRC | RCC_PLLCFGR_PLLQ_Msk);
    reg |= ((uint32_t)m << RCC_PLLCFGR_PLLM_Pos) & RCC_PLLCFGR_PLLM_Msk;
    reg |= ((uint32_t)n << RCC_PLLCFGR_PLLN_Pos) & RCC_PLLCFGR_PLLN_Msk;
    reg |= ((uint32_t)(p / 2u - 1u) << RCC_PLLCFGR_PLLP_Pos) & RCC_PLLCFGR_PLLP_Msk;
    reg |= ((uint32_t)q << RCC_PLLCFGR_PLLQ_Pos) & RCC_PLLCFGR_PLLQ_Msk;
    if (hse) {
        reg |= RCC_PLLCFGR_PLLSRC;
    }
    return reg;
}

struct pll_freq {
    uint32_t vco_in, vco, sys, usb;   /* Hz */
};

struct pll_freq pllcfgr_decode(uint32_t reg, uint32_t hsi_hz, uint32_t hse_hz)
{
    unsigned m = (reg & RCC_PLLCFGR_PLLM_Msk) >> RCC_PLLCFGR_PLLM_Pos;
    unsigned n = (reg & RCC_PLLCFGR_PLLN_Msk) >> RCC_PLLCFGR_PLLN_Pos;
    unsigned p = (((reg & RCC_PLLCFGR_PLLP_Msk) >> RCC_PLLCFGR_PLLP_Pos) + 1u) * 2u;
    unsigned q = (reg & RCC_PLLCFGR_PLLQ_Msk) >> RCC_PLLCFGR_PLLQ_Pos;
    uint32_t in = (reg & RCC_PLLCFGR_PLLSRC) ? hse_hz : hsi_hz;
    struct pll_freq f;

    f.vco_in = in / m;
    f.vco = f.vco_in * n;              /* önce böl (1-2 MHz), sonra çarp: 32 bitte taşmaz */
    f.sys = f.vco / p;
    f.usb = q ? f.vco / q : 0u;
    return f;
}

int main(void)
{
    /* Reset değeri: HSI / 16 x 192 / 2 = 96 MHz (PLL kapalı olduğu için kullanılmıyor) */
    struct pll_freq r = pllcfgr_decode(RCC_PLLCFGR_RESET, 16000000u, 8000000u);
    printf("reset   0x%08lX: VCO in %lu Hz, VCO %lu Hz, SYS %lu Hz, USB %lu Hz\n",
           (unsigned long)RCC_PLLCFGR_RESET, (unsigned long)r.vco_in, (unsigned long)r.vco,
           (unsigned long)r.sys, (unsigned long)r.usb);

    /* 168 MHz: HSE 8 MHz / M=4 (2 MHz) x N=168 (336 MHz) / P=2 = 168 MHz, / Q=7 = 48 MHz */
    uint32_t v = pllcfgr_make(RCC_PLLCFGR_RESET, 4, 168, 2, 7, 1);
    struct pll_freq f = pllcfgr_decode(v, 16000000u, 8000000u);
    printf("168MHz  0x%08lX: VCO in %lu Hz, VCO %lu Hz, SYS %lu Hz, USB %lu Hz\n",
           (unsigned long)v, (unsigned long)f.vco_in, (unsigned long)f.vco,
           (unsigned long)f.sys, (unsigned long)f.usb);

    assert(v == 0x27402A04u);          /* bit 29 (ayrılmış) reset değerinden korundu */
    assert(f.sys == 168000000u && f.usb == 48000000u && f.vco_in == 2000000u);
    assert(r.sys == 96000000u);
    printf("OK\n");
    return 0;
}
