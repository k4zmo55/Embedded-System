/*
 * gpio_helper.h — GPIO çalışma notunun yardımcıları (notes/02_gpio/02_gpio.md).
 *
 * Kitabın GPIO sürücüsünün (code/drivers/gpio.{h,c}) üstüne oturur; onu değiştirmez.
 * Sürücü tek pin yapılandırır ve tek pin okur/yazar. Bu dosya şunları ekler:
 *
 *   Donanıma dokunmayan (gpio_helper_calc.c, host'ta test edilir):
 *     gpio_mask2()              pin maskesinden 2 bitlik alan maskesi (MODER, OSPEEDR, PUPDR)
 *     gpio_rep2()               aynı 2 bitlik kodu birçok pine yayar
 *     gpio_mask4()/gpio_rep4()  AFRL/AFRH için 4 bitlik karşılıkları
 *     gpio_bsrr_value()         maskeli değer -> tek BSRR kelimesi (atomik grup yazma)
 *     gpio_bitband_addr()       bir register bitinin bit-band takma adresi
 *     gpio_decode()             register değerlerinden bir pinin gpio_config_t'si
 *     gpio_parse()              "PD12" -> port 3, pin 12
 *
 *   Register'a dokunan (gpio_helper.c):
 *     gpio_apply_many()         aynı ayarı birçok pine register başına tek RMW ile yazar
 *     gpio_init_many()          saati açar + gpio_apply_many()
 *     gpio_write_group()        maskedeki pinlere değer yazar (tek BSRR yazması)
 *     gpio_read_group()         maskedeki pinleri okur
 *     gpio_lock()               LCKR kilit dizisi
 *     gpio_unused_to_analog()   kullanılmayan pinleri analog moda alır (AN4899), SWD hariç
 *     gpio_snapshot()           portun register'larını GDB için kopyalar
 *
 * Derleme: gpio_helper.c, gpio_helper_calc.c + kitabın gpio.c, rcc.c, rcc_calc.c
 *          -I notes/common -I code/drivers
 */
#ifndef GPIO_HELPER_H
#define GPIO_HELPER_H

#include <stdbool.h>
#include <stdint.h>
#include "bm.h"
#include "gpio.h"

/* Pin numaralarından maske: GPIO_PINS(12) | GPIO_PINS(13) */
#define GPIO_PIN(n)          ((uint16_t)(1u << (n)))
#define GPIO_PINS_ALL        0xFFFFu

/* ------------------------------------------------------------------ */
/* Saf hesaplar                                                        */
/* ------------------------------------------------------------------ */
uint32_t gpio_mask2(uint16_t pins);                 /* pin y -> bit 2y+1:2y */
uint32_t gpio_rep2(uint16_t pins, uint32_t code);   /* code (0..3) her seçili pine */
uint32_t gpio_mask4(uint8_t pins8);                 /* AFR yarısı: 8 pin -> 4'er bit */
uint32_t gpio_rep4(uint8_t pins8, uint32_t af);     /* af (0..15) her seçili pine */

/* mask içindeki pinlerde value'daki 1'ler kurulur, 0'lar temizlenir; diğer pinlere dokunulmaz */
uint32_t gpio_bsrr_value(uint16_t mask, uint16_t value);

/* Bit-band: 0x4000 0000..0x400F FFFF içindeki bir register bitinin 32 bitlik takma adresi */
uint32_t gpio_bitband_addr(uint32_t reg_addr, uint32_t bit);

/* Port register değerlerinin kopyası (GDB ve host testi için) */
typedef struct {
    uint32_t moder, otyper, ospeedr, pupdr;
    uint32_t idr, odr, lckr;
    uint32_t afr[2];
} gpio_snapshot_t;

/* Bir pinin ayarını register değerlerinden çıkarır */
gpio_config_t gpio_decode(const gpio_snapshot_t *s, uint32_t pin);

/* "PA0", "pd12", "PI15" -> port (0..8), pin (0..15). Geçersizse BM_EINVAL. */
bm_status_t gpio_parse(const char *name, uint32_t *port, uint32_t *pin);

const char *gpio_mode_name(gpio_mode_t m);          /* "IN", "OUT", "AF", "AN" */

/* ------------------------------------------------------------------ */
/* Register işlemleri                                                  */
/* ------------------------------------------------------------------ */
bm_status_t gpio_apply_many(GPIO_TypeDef *g, uint16_t pins, const gpio_config_t *cfg);
bm_status_t gpio_init_many(GPIO_TypeDef *g, uint16_t pins, const gpio_config_t *cfg);

static inline void gpio_write_group(GPIO_TypeDef *g, uint16_t mask, uint16_t value)
{
    g->BSRR = gpio_bsrr_value(mask, value);         /* tek yazma: kesmeyle yarış yok */
}

static inline uint16_t gpio_read_group(const GPIO_TypeDef *g, uint16_t mask)
{
    return (uint16_t)(g->IDR & mask);               /* IDR: pinin gerçek seviyesi */
}

bm_status_t gpio_lock(GPIO_TypeDef *g, uint16_t pins);
bm_status_t gpio_unused_to_analog(GPIO_TypeDef *g, uint16_t pins);
void        gpio_snapshot(const GPIO_TypeDef *g, gpio_snapshot_t *s);

#endif /* GPIO_HELPER_H */
