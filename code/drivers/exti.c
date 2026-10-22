/*
 * exti.c — Harici kesme (EXTI) sürücüsü (Bölüm 17).
 *
 * Ayar sırası (RM0090 12.2.4 "Hardware interrupt selection"):
 *   SYSCFG saatini aç -> hattı maskele -> SYSCFG_EXTICR ile portu seç -> kenarları seç
 *   -> eski bekleyen isteği sil -> IMR ile aç -> NVIC'te aç
 *
 * İşleyiciler sürücüde: PR'den hangi hattın tetiklendiğini bulur, PR bitini temizler
 * (rc_w1: 1 yazarak), sonra o hattın callback'ini çağırır.
 *
 * Derleme: gpio.c, nvic.c, rcc.c ile birlikte; -I../../drivers
 */
#include "exti.h"
#include "cm4.h"
#include "nvic.h"
#include "rcc.h"

static exti_callback_t s_callback[EXTI_GPIO_LINES];
static void *s_ctx[EXTI_GPIO_LINES];

exti_status_t exti_init(gpio_pin_t pin, const exti_config_t *cfg)
{
    int port = gpio_port_index(pin.port);
    uint32_t line = pin.pin;
    uint32_t bit = 1u << line;

    if (port < 0 || line >= EXTI_GPIO_LINES || cfg->trigger > EXTI_TRIGGER_BOTH ||
        cfg->priority > NVIC_PRIO_LOWEST) {
        return EXTI_ERR_PARAM;
    }

    rcc_enable(RCC_SYSCFG);                                 /* SYSCFGEN = 1 (APB2) */

    uint32_t idx = exti_cr_index(line);
    uint32_t shift = exti_cr_shift(line);
    uint32_t current = (SYSCFG->EXTICR[idx] >> shift) & 0xFu;
    if ((EXTI->IMR & bit) && current != (uint32_t)port) {
        return EXTI_ERR_BUSY;                               /* hat başka portta kullanımda */
    }

    exti_mask(line);                                        /* ayar sırasında kesme gelmesin */
    s_callback[line] = cfg->callback;
    s_ctx[line] = cfg->ctx;

    SYSCFG->EXTICR[idx] = (SYSCFG->EXTICR[idx] & ~(0xFu << shift))
                        | ((uint32_t)port << shift);        /* EXTIx[3:0] = port */

    if (cfg->trigger & EXTI_TRIGGER_RISING) {
        EXTI->RTSR |= bit;                                  /* TRx = 1: yükselen kenar */
    } else {
        EXTI->RTSR &= ~bit;
    }
    if (cfg->trigger & EXTI_TRIGGER_FALLING) {
        EXTI->FTSR |= bit;                                  /* TRx = 1: düşen kenar */
    } else {
        EXTI->FTSR &= ~bit;
    }

    const nvic_irq_config_t irq = { .priority = cfg->priority, .enable = 1 };
    (void)nvic_irq_init(exti_irq_of_line(line), &irq);

    exti_unmask(line);                                      /* PRx sil, MRx = 1 */
    return EXTI_OK;
}

void exti_deinit(uint32_t line)
{
    if (line >= EXTI_GPIO_LINES) {
        return;
    }
    exti_mask(line);
    EXTI->RTSR &= ~(1u << line);
    EXTI->FTSR &= ~(1u << line);
    s_callback[line] = 0;
    /* Ortak vektörlerde (5..9, 10..15) diğer hatlar kullanıyor olabilir: NVIC'e dokunma */
    if (line <= 4u) {
        nvic_disable(exti_irq_of_line(line));
    }
}

/* IMR'ye oku-değiştir-yaz: başka bir hattın callback'i de IMR'yi değiştirebilir */
void exti_mask(uint32_t line)
{
    uint32_t key = crit_enter();
    EXTI->IMR &= ~(1u << line);                             /* MRx = 0 */
    crit_exit(key);
}

void exti_unmask(uint32_t line)
{
    uint32_t key = crit_enter();
    EXTI->PR = 1u << line;                                  /* PRx: 1 yazarak sil */
    EXTI->IMR |= 1u << line;                                /* MRx = 1 */
    crit_exit(key);
}

void exti_trigger_sw(uint32_t line)
{
    EXTI->SWIER = 1u << line;                               /* SWIERx = 1: PRx kurulur */
}

/* Ortak işleyici: first..last hatlarından bekleyenleri işle */
static void dispatch(uint32_t first, uint32_t last)
{
    uint32_t pending = EXTI->PR & EXTI->IMR;                /* maskelenmiş hatları atla */

    for (uint32_t line = first; line <= last; line++) {
        uint32_t bit = 1u << line;
        if (pending & bit) {
            EXTI->PR = bit;                     /* önce temizle, sonra callback */
            if (s_callback[line]) {
                s_callback[line](line, s_ctx[line]);
            }
        }
    }
}

void EXTI0_IRQHandler(void)     { dispatch(0u, 0u); }
void EXTI1_IRQHandler(void)     { dispatch(1u, 1u); }
void EXTI2_IRQHandler(void)     { dispatch(2u, 2u); }
void EXTI3_IRQHandler(void)     { dispatch(3u, 3u); }
void EXTI4_IRQHandler(void)     { dispatch(4u, 4u); }
void EXTI9_5_IRQHandler(void)   { dispatch(5u, 9u); }
void EXTI15_10_IRQHandler(void) { dispatch(10u, 15u); }
