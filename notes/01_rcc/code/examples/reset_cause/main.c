/*
 * reset_cause/main.c — Proje 1: kart neden yeniden başladı? (notes/01_rcc/01_rcc.md)
 *
 * Açılışta RCC_CSR okunur, bayraklar temizlenir, sebep LED'lerle gösterilir:
 *   yeşil  POR    (USB kablosu yeni takıldı)
 *   turuncu PIN   (siyah RESET butonu B2 ya da debugger)
 *   kırmızı SOFTWARE (mavi butona basınca yazılım resetini bu program yapar)
 *   mavi   IWDG / WWDG / diğer
 * Sonra mavi butonu bekler; basılınca SCB_AIRCR SYSRESETREQ ile reset atar.
 *
 * Derleme (notes/01_rcc/code içinde):  mingw32-make reset_cause.elf
 */
#include "board.h"
#include "rcc_helper.h"

/* Hata ayıklayıcıyla bakmak için: GDB'de  p/x snap  ve  p cause */
volatile rcc_snapshot_t snap;
volatile rcc_reset_t cause;

static void delay(volatile uint32_t n)
{
    while (n--) { }
}

static void software_reset(void)
{
    bm_dsb();                                               /* bekleyen yazmalar bitsin */
    SCB->AIRCR = SCB_AIRCR_VECTKEY | BM_BIT(2);             /* VECTKEY + SYSRESETREQ */
    for (;;) { }                                            /* reset gelene kadar bekle */
}

int main(void)
{
    uint32_t flags = rcc_reset_flags_take();                /* önce oku: başka kod silmesin */
    cause = rcc_reset_cause(flags);
    rcc_snapshot((rcc_snapshot_t *)&snap);

    const gpio_config_t out = { .mode = GPIO_MODE_OUTPUT };
    const gpio_config_t in  = { .mode = GPIO_MODE_INPUT };  /* kartta aşağı çekme direnci var */
    rcc_enable(RCC_GPIOD);
    rcc_enable(RCC_GPIOA);
    gpio_init(LED_GREEN, &out);
    gpio_init(LED_ORANGE, &out);
    gpio_init(LED_RED, &out);
    gpio_init(LED_BLUE, &out);
    gpio_init(BUTTON_USER, &in);

    switch (cause) {
    case RCC_RESET_POWER_ON: gpio_write(LED_GREEN, 1);  break;
    case RCC_RESET_PIN:      gpio_write(LED_ORANGE, 1); break;
    case RCC_RESET_SOFTWARE: gpio_write(LED_RED, 1);    break;
    default:                 gpio_write(LED_BLUE, 1);   break;
    }

    while (!gpio_read(BUTTON_USER)) { }                     /* mavi butonu bekle */
    delay(200000u);                                         /* basit sıçrama önleme */
    software_reset();
}
