/*
 * gpio_helper_calc.c — GPIO yardımcılarının donanıma dokunmayan kısmı.
 *
 * Kartta ve host'ta aynı derlenir. Test: notes/02_gpio/code/test/gpio_helper_test.c
 *   mingw32-make test
 *
 * Kaynak: RM0090 Rev 22, Bölüm 8.4 (GPIO register'ları), PM0214 Rev 10, 2.2.5 (bit-band)
 */
#include "gpio_helper.h"

#define PERIPH_BASE      0x40000000u
#define PERIPH_BB_BASE   0x42000000u
#define PERIPH_BB_SIZE   0x00100000u       /* bit-band bölgesi: 1 MB */

/* ------------------------------------------------------------------ */
/* Alan maskeleri                                                      */
/* ------------------------------------------------------------------ */
uint32_t gpio_mask2(uint16_t pins)
{
    uint32_t m = 0u;
    for (uint32_t y = 0; y < 16u; y++) {
        if (pins & (1u << y)) {
            m |= 3u << (2u * y);                    /* MODERy, OSPEEDRy, PUPDRy */
        }
    }
    return m;
}

uint32_t gpio_rep2(uint16_t pins, uint32_t code)
{
    uint32_t v = 0u;
    for (uint32_t y = 0; y < 16u; y++) {
        if (pins & (1u << y)) {
            v |= (code & 3u) << (2u * y);
        }
    }
    return v;
}

uint32_t gpio_mask4(uint8_t pins8)
{
    uint32_t m = 0u;
    for (uint32_t y = 0; y < 8u; y++) {
        if (pins8 & (1u << y)) {
            m |= 0xFu << (4u * y);                  /* AFRy */
        }
    }
    return m;
}

uint32_t gpio_rep4(uint8_t pins8, uint32_t af)
{
    uint32_t v = 0u;
    for (uint32_t y = 0; y < 8u; y++) {
        if (pins8 & (1u << y)) {
            v |= (af & 0xFu) << (4u * y);
        }
    }
    return v;
}

uint32_t gpio_bsrr_value(uint16_t mask, uint16_t value)
{
    uint32_t set = (uint32_t)(mask & value);                /* BSy: 1 olacaklar */
    uint32_t clr = (uint32_t)(mask & (uint16_t)~value);     /* BRy: 0 olacaklar */
    return (clr << 16) | set;
}

/* PM0214 2.2.5: alias = bb_base + (ofset × 32) + (bit × 4) */
uint32_t gpio_bitband_addr(uint32_t reg_addr, uint32_t bit)
{
    if (reg_addr < PERIPH_BASE || reg_addr >= PERIPH_BASE + PERIPH_BB_SIZE || bit > 31u) {
        return 0u;                                  /* bölge dışı (ör. AHB2, 0x5000 0000) */
    }
    return PERIPH_BB_BASE + (reg_addr - PERIPH_BASE) * 32u + bit * 4u;
}

/* ------------------------------------------------------------------ */
/* Çözümleme                                                           */
/* ------------------------------------------------------------------ */
gpio_config_t gpio_decode(const gpio_snapshot_t *s, uint32_t pin)
{
    uint32_t p2 = 2u * pin;
    uint32_t p4 = 4u * (pin % 8u);
    gpio_config_t c = {
        .mode  = (gpio_mode_t)((s->moder >> p2) & 3u),
        .otype = (gpio_otype_t)((s->otyper >> pin) & 1u),
        .speed = (gpio_speed_t)((s->ospeedr >> p2) & 3u),
        .pull  = (gpio_pull_t)((s->pupdr >> p2) & 3u),
        .af    = (uint8_t)((s->afr[pin / 8u] >> p4) & 0xFu),
    };
    return c;
}

const char *gpio_mode_name(gpio_mode_t m)
{
    static const char *const name[4] = { "IN", "OUT", "AF", "AN" };
    return name[(uint32_t)m & 3u];
}

bm_status_t gpio_parse(const char *name, uint32_t *port, uint32_t *pin)
{
    BM_CHECK(name != 0 && port != 0 && pin != 0, BM_EINVAL);
    BM_CHECK(name[0] == 'P' || name[0] == 'p', BM_EINVAL);

    char c = name[1];
    if (c >= 'a' && c <= 'z') {
        c = (char)(c - 'a' + 'A');                  /* küçük harfi büyüğe çevir */
    }
    BM_CHECK(c >= 'A' && c <= 'I', BM_EINVAL);      /* STM32F407: GPIOA..GPIOI */

    uint32_t n = 0u;
    const char *d = &name[2];
    BM_CHECK(*d >= '0' && *d <= '9', BM_EINVAL);    /* en az bir rakam */
    while (*d >= '0' && *d <= '9') {
        n = n * 10u + (uint32_t)(*d - '0');
        BM_CHECK(n <= 15u, BM_EINVAL);
        d++;
    }
    BM_CHECK(*d == '\0', BM_EINVAL);                /* sonda fazlalık yok */

    *port = (uint32_t)(c - 'A');
    *pin = n;
    return BM_OK;
}
