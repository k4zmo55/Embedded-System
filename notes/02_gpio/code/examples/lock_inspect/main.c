/*
 * lock_inspect/main.c — Proje 2: pin kilidi ve pin dökümü (notes/02_gpio/02_gpio.md)
 *
 * 1. PD12..PD15 çıkış yapılır, GPIOA ve GPIOD'nin register'ları kopyalanır.
 * 2. Her pinin ayarı gpio_decode() ile çözülür: GDB'de  p pa  ve  p pd  ile bakılır.
 * 3. PD12..PD15 kilitlenir (LCKR), sonra PD12 giriş yapılmaya çalışılır.
 *    Kilit çalışıyorsa MODER değişmez: yeşil LED yanıp söner.
 *    Değişirse (kilit tutmadıysa) kırmızı LED sürekli yanar.
 * 4. Bu örnekte kullanılmayan GPIOB pinleri analog moda alınır (AN4899). PB3 hariç:
 *    kartta ST-LINK'in SWO girişine bağlı (UM1472 Table 7).
 *
 * Derleme (notes/02_gpio/code içinde):  mingw32-make lock_inspect.elf
 */
#include "board.h"
#include "gpio_helper.h"
#include "rcc.h"

#define LED_PINS   (GPIO_PIN(12) | GPIO_PIN(13) | GPIO_PIN(14) | GPIO_PIN(15))

volatile gpio_snapshot_t snap_a, snap_d;                    /* GDB: p/x snap_d */
volatile gpio_config_t pa[16], pd[16];                      /* GDB: p pa[13] */
volatile bm_status_t lock_status;
volatile int lock_ok;

static void delay(volatile uint32_t n)
{
    while (n--) { }
}

int main(void)
{
    const gpio_config_t out = { .mode = GPIO_MODE_OUTPUT };
    const gpio_config_t in  = { .mode = GPIO_MODE_INPUT };

    gpio_init_many(GPIOD, LED_PINS, &out);
    rcc_enable(RCC_GPIOA);                                  /* sadece okumak için saat */

    gpio_snapshot(GPIOA, (gpio_snapshot_t *)&snap_a);
    gpio_snapshot(GPIOD, (gpio_snapshot_t *)&snap_d);
    for (uint32_t y = 0; y < 16u; y++) {
        pa[y] = gpio_decode((const gpio_snapshot_t *)&snap_a, y);
        pd[y] = gpio_decode((const gpio_snapshot_t *)&snap_d, y);
    }

    lock_status = gpio_lock(GPIOD, LED_PINS);
    uint32_t before = GPIOD->MODER;
    gpio_init(LED_GREEN, &in);                              /* kilitliyse etkisiz kalmalı */
    lock_ok = (lock_status == BM_OK) && (GPIOD->MODER == before);

    /* PB6/PB9 ses çipinin I2C'si, PB10 mikrofon saati: bu örnekte sürülmüyor, analog zararsız */
    gpio_unused_to_analog(GPIOB, (uint16_t)(GPIO_PINS_ALL & ~GPIO_PIN(3)));   /* PB3 = SWO */

    for (;;) {
        if (lock_ok) {
            gpio_toggle(LED_GREEN);
        } else {
            gpio_write(LED_RED, 1);
        }
        delay(800000u);
    }
}
