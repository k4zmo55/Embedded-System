/*
 * rcc_helper.h — RCC çalışma notunun yardımcıları (notes/01_rcc/01_rcc.md).
 *
 * Kitabın saat sürücüsünün (code/drivers/rcc.{h,c}) üstüne oturur; onu değiştirmez.
 * Sürücü saat ağacını kurar ve çevre birimi saatini açar. Bu dosya sonraki
 * çevre birimlerini yazarken sık gereken şeyleri ekler:
 *
 *   Donanıma dokunmayan (rcc_helper_calc.c, host'ta test edilir):
 *     rcc_pll_find()             hedef SYSCLK için M, N, P, Q bulur
 *     rcc_periph_bus()           çevre birimi hangi bus'ta?
 *     rcc_periph_clock()         çevre biriminin giriş saati (UART baud, SPI hızı için)
 *     rcc_timer_clock()          zamanlayıcı saati: APB bölücü 1 değilse ×2
 *     rcc_reset_cause()          RCC_CSR bayraklarından reset sebebi
 *
 *   Donanıma dokunan (rcc_helper.c):
 *     rcc_reset_flags_take()     RCC_CSR'yi oku ve bayrakları temizle
 *     rcc_is_enabled()           çevre biriminin saati açık mı?
 *     rcc_lsi_on(), rcc_lse_on() düşük hızlı osilatörler (IWDG, RTC)
 *     rcc_mco1()                 PA8'e saat çıkışı (osiloskopla ölçmek için)
 *     rcc_css_on(), rcc_css_nmi() Clock Security System
 *     rcc_snapshot()             önemli RCC register'larını GDB için kopyala
 *
 * Derleme: rcc_helper.c, rcc_helper_calc.c + kitabın rcc.c, rcc_calc.c
 *          -I notes/common -I code/drivers
 */
#ifndef RCC_HELPER_H
#define RCC_HELPER_H

#include <stdbool.h>
#include <stdint.h>
#include "bm.h"
#include "rcc.h"

/* ------------------------------------------------------------------ */
/* PLL hesabı                                                          */
/* ------------------------------------------------------------------ */
typedef struct {
    uint32_t m, n, p, q;            /* RCC_PLLCFGR'ye yazılacak gerçek değerler */
    uint32_t vco_in_hz;             /* giriş / M : 1..2 MHz (2 MHz önerilir) */
    uint32_t vco_hz;                /* vco_in × N : 100..432 MHz */
    uint32_t sysclk_hz;             /* vco / P */
    uint32_t usb_hz;                /* vco / Q : USB için tam 48 MHz olmalı */
} rcc_pll_t;

/* in_hz kaynağından tam sysclk_hz üretecek ayarı arar. Yoksa BM_EINVAL. */
bm_status_t rcc_pll_find(uint32_t in_hz, uint32_t sysclk_hz, rcc_pll_t *out);

/* ------------------------------------------------------------------ */
/* Çevre birimi saatleri                                               */
/* ------------------------------------------------------------------ */
rcc_bus_t rcc_periph_bus(rcc_periph_t periph);
uint32_t  rcc_periph_clock(rcc_periph_t periph, const rcc_clocks_t *clk);

/* Zamanlayıcı saati: APB bölücü 1 ise PCLK, değilse 2 × PCLK (RM0090 Figure 21) */
uint32_t rcc_timer_clock(uint32_t pclk_hz, uint32_t apb_div);
/* Register değerlerinden: bus RCC_BUS_APB1 ya da RCC_BUS_APB2 */
uint32_t rcc_timer_clock_from_regs(uint32_t cfgr, uint32_t pllcfgr, rcc_bus_t bus);

bool rcc_is_enabled(rcc_periph_t periph);

/* ------------------------------------------------------------------ */
/* Reset sebebi (RCC_CSR bit 31:25)                                    */
/* ------------------------------------------------------------------ */
#define RCC_CSR_BORRSTF    BM_BIT(25)
#define RCC_CSR_PINRSTF    BM_BIT(26)
#define RCC_CSR_PORRSTF    BM_BIT(27)
#define RCC_CSR_SFTRSTF    BM_BIT(28)
#define RCC_CSR_IWDGRSTF   BM_BIT(29)
#define RCC_CSR_WWDGRSTF   BM_BIT(30)
#define RCC_CSR_LPWRRSTF   BM_BIT(31)
#define RCC_CSR_RSTF_MASK  0xFE000000u

typedef enum {
    RCC_RESET_UNKNOWN = 0,          /* bayrak yok (zaten temizlenmiş) */
    RCC_RESET_POWER_ON,             /* POR/PDR: besleme yeni geldi */
    RCC_RESET_BROWN_OUT,            /* BOR: besleme eşiğin altına düştü */
    RCC_RESET_PIN,                  /* NRST pini (karttaki siyah buton, debugger) */
    RCC_RESET_SOFTWARE,             /* SCB_AIRCR SYSRESETREQ (NVIC_SystemReset) */
    RCC_RESET_IWDG,                 /* bağımsız watchdog */
    RCC_RESET_WWDG,                 /* pencereli watchdog */
    RCC_RESET_LOW_POWER             /* düşük güç modu hatası (option byte'lara bağlı) */
} rcc_reset_t;

uint32_t    rcc_reset_flags_take(void);         /* oku + RMVF ile temizle */
rcc_reset_t rcc_reset_cause(uint32_t csr);      /* saf: en belirleyici sebep */
const char *rcc_reset_name(rcc_reset_t cause);  /* "POR", "IWDG"... */

/* ------------------------------------------------------------------ */
/* Düşük hızlı osilatörler                                             */
/* ------------------------------------------------------------------ */
bm_status_t rcc_lsi_on(void);                   /* ~32 kHz iç RC: IWDG, RTC */
bm_status_t rcc_lse_on(bool bypass);            /* 32.768 kHz kristal (kartta yok) */

/* ------------------------------------------------------------------ */
/* Saat çıkışı ve güvenlik                                             */
/* ------------------------------------------------------------------ */
typedef enum {                      /* RCC_CFGR MCO1[1:0] kodları */
    RCC_MCO1_HSI = 0,
    RCC_MCO1_LSE = 1,
    RCC_MCO1_HSE = 2,
    RCC_MCO1_PLL = 3
} rcc_mco1_src_t;

bm_status_t rcc_mco1(rcc_mco1_src_t src, uint32_t div);   /* div 1..5, çıkış PA8 */

void rcc_css_on(void);
bool rcc_css_nmi(void);             /* NMI_Handler içinde çağır: CSS ise bayrağı temizler */

/* ------------------------------------------------------------------ */
/* Hata ayıklama                                                       */
/* ------------------------------------------------------------------ */
typedef struct {
    uint32_t cr, pllcfgr, cfgr, cir;
    uint32_t ahb1enr, apb1enr, apb2enr;
    uint32_t bdcr, csr;
    uint32_t flash_acr;
} rcc_snapshot_t;

void rcc_snapshot(rcc_snapshot_t *s);           /* GDB: p/x snap */

#endif /* RCC_HELPER_H */
