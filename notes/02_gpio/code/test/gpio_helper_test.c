/*
 * gpio_helper_test.c — GPIO yardımcılarının host testleri (notes/02_gpio/02_gpio.md).
 *
 * Gerçek port yerine bellekte bir GPIO_TypeDef kullanılır: gpio_apply_many saat açmadığı
 * için sahte port üzerinde çalışır ve register'lara ne yazdığı doğrudan görülür.
 *   mingw32-make test
 */
#include <stdio.h>
#include <string.h>
#include "gpio_helper.h"

static int fails;

#define EXPECT_EQ(a, b) do {                                                     \
    unsigned long _a = (unsigned long)(a), _b = (unsigned long)(b);              \
    if (_a != _b) { printf("  HATA %s:%d  %s = 0x%lX, beklenen 0x%lX\n",         \
                           __FILE__, __LINE__, #a, _a, _b); fails++; }           \
} while (0)

static void dump(const char *title, const GPIO_TypeDef *g)
{
    printf("%-12s MODER=%08lX OTYPER=%04lX OSPEEDR=%08lX PUPDR=%08lX AFRL=%08lX\n",
           title, (unsigned long)g->MODER, (unsigned long)g->OTYPER,
           (unsigned long)g->OSPEEDR, (unsigned long)g->PUPDR, (unsigned long)g->AFR[0]);
}

static void test_masks(void)
{
    uint16_t leds = GPIO_PIN(12) | GPIO_PIN(13) | GPIO_PIN(14) | GPIO_PIN(15);

    EXPECT_EQ(gpio_mask2(leds), 0xFF000000u);
    EXPECT_EQ(gpio_rep2(leds, GPIO_MODE_OUTPUT), 0x55000000u);
    EXPECT_EQ(gpio_mask2(GPIO_PIN(0)), 0x3u);
    EXPECT_EQ(gpio_mask4(0x0Cu), 0x0000FF00u);              /* pin 2 ve 3 */
    EXPECT_EQ(gpio_rep4(0x0Cu, 7u), 0x00007700u);           /* USART2 PA2/PA3: AF7 */

    EXPECT_EQ(gpio_bsrr_value(0xF000u, 0x5000u), 0xA0005000u);  /* 12,14 = 1; 13,15 = 0 */
    EXPECT_EQ(gpio_bsrr_value(0x0000u, 0xFFFFu), 0u);           /* maske boş: etkisiz */

    /* GPIOD ODR bit 12 (0x4002 0C14) */
    EXPECT_EQ(gpio_bitband_addr(0x40020C14u, 12u), 0x424182B0u);           /* 0x42000000 + 0x20C14×32 + 12×4 */
    EXPECT_EQ(gpio_bitband_addr(0x50000000u, 0u), 0u);           /* AHB2: bölge dışı */
}

static void test_apply(void)
{
    GPIO_TypeDef port;
    memset(&port, 0, sizeof port);

    /* Bölüm 15'teki LED ayarı, dört pine birden */
    const gpio_config_t out = { .mode = GPIO_MODE_OUTPUT };
    EXPECT_EQ(gpio_apply_many(&port, 0xF000u, &out), BM_OK);
    dump("PD12-15 OUT", &port);
    EXPECT_EQ(port.MODER, 0x55000000u);

    /* USART2 TX/RX: AF7, PA3'e pull-up */
    memset(&port, 0, sizeof port);
    port.MODER = 0xA8000000u;                               /* GPIOA reset: SWD pinleri AF */
    port.PUPDR = 0x64000000u;
    const gpio_config_t uart = { .mode = GPIO_MODE_AF, .speed = GPIO_SPEED_HIGH,
                                 .pull = GPIO_PULL_UP, .af = 7u };
    EXPECT_EQ(gpio_apply_many(&port, GPIO_PIN(2) | GPIO_PIN(3), &uart), BM_OK);
    dump("PA2/3 AF7", &port);
    EXPECT_EQ(port.MODER, 0xA80000A0u);                     /* SWD bitleri korundu */
    EXPECT_EQ(port.PUPDR, 0x64000050u);
    EXPECT_EQ(port.AFR[0], 0x00007700u);

    /* I2C1 SCL/SDA: PB6/PB7 open-drain, AF4 */
    memset(&port, 0, sizeof port);
    const gpio_config_t i2c = { .mode = GPIO_MODE_AF, .otype = GPIO_OTYPE_OPENDRAIN,
                                .af = 4u };
    EXPECT_EQ(gpio_apply_many(&port, GPIO_PIN(6) | GPIO_PIN(7), &i2c), BM_OK);
    dump("PB6/7 AF4 OD", &port);
    EXPECT_EQ(port.OTYPER, 0xC0u);
    EXPECT_EQ(port.AFR[0], 0x44000000u);

    /* Geçersiz ayar: register'a dokunmadan reddedilir */
    const gpio_config_t bad = { .mode = GPIO_MODE_AF, .af = 16u };
    uint32_t before = port.MODER;
    EXPECT_EQ(gpio_apply_many(&port, GPIO_PIN(0), &bad), BM_EINVAL);
    EXPECT_EQ(port.MODER, before);
}

static void test_decode(void)
{
    /* GPIOA reset değerleri (RM0090 8.4.1-8.4.4): PA13 SWDIO, PA14 SWCLK */
    gpio_snapshot_t s = { .moder = 0xA8000000u, .ospeedr = 0x0C000000u,
                          .pupdr = 0x64000000u };
    const uint32_t pins[] = { 0u, 13u, 14u, 15u };

    for (unsigned i = 0; i < 4u; i++) {
        gpio_config_t c = gpio_decode(&s, pins[i]);
        printf("PA%-2lu  mod=%-3s tip=%s hız=%lu pull=%lu af=%lu\n", (unsigned long)pins[i],
               gpio_mode_name(c.mode), c.otype ? "OD" : "PP", (unsigned long)c.speed,
               (unsigned long)c.pull, (unsigned long)c.af);
    }
    gpio_config_t c13 = gpio_decode(&s, 13u);
    EXPECT_EQ(c13.mode, GPIO_MODE_AF);
    EXPECT_EQ(c13.speed, GPIO_SPEED_VERYHIGH);
    EXPECT_EQ(c13.pull, GPIO_PULL_UP);
    EXPECT_EQ(gpio_decode(&s, 14u).pull, GPIO_PULL_DOWN);
}

static void test_parse(void)
{
    uint32_t port = 99u, pin = 99u;

    EXPECT_EQ(gpio_parse("PD12", &port, &pin), BM_OK);
    EXPECT_EQ(port, 3u);
    EXPECT_EQ(pin, 12u);
    EXPECT_EQ(gpio_parse("pa0", &port, &pin), BM_OK);
    EXPECT_EQ(port, 0u);
    EXPECT_EQ(gpio_parse("PJ1", &port, &pin), BM_EINVAL);    /* F407'de GPIOJ yok */
    EXPECT_EQ(gpio_parse("PA16", &port, &pin), BM_EINVAL);
    EXPECT_EQ(gpio_parse("PA", &port, &pin), BM_EINVAL);
    EXPECT_EQ(gpio_parse("PA1x", &port, &pin), BM_EINVAL);
}

int main(void)
{
    test_masks();
    test_apply();
    puts("");
    test_decode();
    test_parse();

    printf("\n%s (%d hata)\n", fails ? "BAŞARISIZ" : "Tüm testler geçti", fails);
    return fails != 0;
}
