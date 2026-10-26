/*
 * gpio_helper.c — GPIO yardımcılarının register'a dokunan kısmı (notes/02_gpio/02_gpio.md).
 *
 * gpio_apply_many saat açmaz; bu yüzden host testinde sahte bir GPIO_TypeDef ile
 * de çalışır. Kartta gpio_init_many kullanılır.
 *
 * Kaynak: RM0090 Rev 22, 8.4.1-8.4.10; LCKR dizisi 8.4.8 (s. 286-287)
 * Derleme (ARM): -I notes/common -I code/drivers
 */
#include "gpio_helper.h"
#include "rcc.h"

#define LCKR_LCKK   BM_BIT(16)

bm_status_t gpio_apply_many(GPIO_TypeDef *g, uint16_t pins, const gpio_config_t *cfg)
{
    BM_CHECK(g != 0 && cfg != 0 && pins != 0u, BM_EINVAL);
    BM_CHECK(cfg->mode <= GPIO_MODE_ANALOG && cfg->otype <= GPIO_OTYPE_OPENDRAIN &&
             cfg->speed <= GPIO_SPEED_VERYHIGH && cfg->pull <= GPIO_PULL_DOWN &&
             cfg->af <= 15u, BM_EINVAL);

    uint32_t m2 = gpio_mask2(pins);

    /* AF numarası moddan önce: pin AF'ye geçtiği anda doğru birime bağlı olsun */
    if (cfg->mode == GPIO_MODE_AF) {
        uint8_t lo = (uint8_t)(pins & 0xFFu), hi = (uint8_t)(pins >> 8);
        g->AFR[0] = (g->AFR[0] & ~gpio_mask4(lo)) | gpio_rep4(lo, cfg->af);    /* AFRL */
        g->AFR[1] = (g->AFR[1] & ~gpio_mask4(hi)) | gpio_rep4(hi, cfg->af);    /* AFRH */
    }
    g->OTYPER  = (g->OTYPER & ~(uint32_t)pins)
               | (cfg->otype == GPIO_OTYPE_OPENDRAIN ? pins : 0u);             /* OTy */
    g->OSPEEDR = (g->OSPEEDR & ~m2) | gpio_rep2(pins, cfg->speed);             /* OSPEEDRy */
    g->PUPDR   = (g->PUPDR & ~m2) | gpio_rep2(pins, cfg->pull);                /* PUPDRy */
    g->MODER   = (g->MODER & ~m2) | gpio_rep2(pins, cfg->mode);                /* MODERy: en son */
    return BM_OK;
}

bm_status_t gpio_init_many(GPIO_TypeDef *g, uint16_t pins, const gpio_config_t *cfg)
{
    int idx = gpio_port_index(g);
    BM_CHECK(idx >= 0, BM_EINVAL);
    rcc_enable((rcc_periph_t)(RCC_GPIOA + (uint32_t)idx));     /* GPIOxEN = 1 */
    return gpio_apply_many(g, pins, cfg);
}

/*
 * Kilit dizisi: LCKK=1+pinler, LCKK=0+pinler, LCKK=1+pinler, oku, LCKK'yi oku.
 * Arada başka bir erişim diziyi bozabilir: kesmeler kapalı yapılır.
 * Kilit sadece reset ile kalkar.
 */
bm_status_t gpio_lock(GPIO_TypeDef *g, uint16_t pins)
{
    uint32_t key = LCKR_LCKK | pins;

    uint32_t k = bm_irq_save();
    g->LCKR = key;                                  /* WR LCKK=1 + LCK[15:0] */
    g->LCKR = pins;                                 /* WR LCKK=0 + LCK[15:0] */
    g->LCKR = key;                                  /* WR LCKK=1 + LCK[15:0] */
    (void)g->LCKR;                                  /* RD LCKR */
    uint32_t done = g->LCKR & LCKR_LCKK;            /* RD LCKK: 1 ise kilitli */
    bm_irq_restore(k);

    return done ? BM_OK : BM_EBUSY;
}

/* SWD pinleri (PA13 SWDIO, PA14 SWCLK) analog yapılırsa hata ayıklayıcı bağlanamaz */
bm_status_t gpio_unused_to_analog(GPIO_TypeDef *g, uint16_t pins)
{
    if (g == GPIOA) {
        BM_CHECK((pins & (GPIO_PIN(13) | GPIO_PIN(14))) == 0u, BM_EINVAL);
    }
    const gpio_config_t an = { .mode = GPIO_MODE_ANALOG };    /* pull yok, Schmitt kapalı */
    return gpio_init_many(g, pins, &an);
}

void gpio_snapshot(const GPIO_TypeDef *g, gpio_snapshot_t *s)
{
    s->moder   = g->MODER;
    s->otyper  = g->OTYPER;
    s->ospeedr = g->OSPEEDR;
    s->pupdr   = g->PUPDR;
    s->idr     = g->IDR;
    s->odr     = g->ODR;
    s->lckr    = g->LCKR;
    s->afr[0]  = g->AFR[0];
    s->afr[1]  = g->AFR[1];
}
