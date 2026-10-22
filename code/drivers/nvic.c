/*
 * nvic.c — Kesme denetleyicisi sürücüsü (Bölüm 16).
 *
 * ISER/ICER/ISPR/ICPR "1 yazan biti etkiler, 0 yazılanlara dokunmaz" türündendir:
 * oku-değiştir-yaz gerekmez, tek yazma yeter (PM0214 4.3.2-4.3.5).
 * Her register 32 IRQ taşır: IRQ n -> register n / 32, bit n % 32.
 */
#include "nvic.h"
#include "cm4.h"

#define REG(irq)   ((uint32_t)(irq) >> 5)           /* n / 32 */
#define BIT(irq)   (1u << ((uint32_t)(irq) & 31u))  /* n % 32 */

static int valid_irq(IRQn_t irq)
{
    return (int)irq >= 0 && (int)irq < NVIC_IRQ_COUNT;
}

/* Önceliği ayarlanabilen sistem istisnaları (PM0214 Table 17); NMI ve HardFault sabit */
static int valid_sys(IRQn_t irq)
{
    return irq == MemoryManagement_IRQn || irq == BusFault_IRQn || irq == UsageFault_IRQn ||
           irq == SVCall_IRQn || irq == DebugMonitor_IRQn || irq == PendSV_IRQn ||
           irq == SysTick_IRQn;
}

/* Sistem istisnası -> SHP indeksi: istisna numarası = irq + 16, SHP[0] istisna 4 */
#define SHP_INDEX(irq)   ((uint32_t)((int)(irq) + 16 - 4))

nvic_status_t nvic_set_priority(IRQn_t irq, uint32_t priority)
{
    if (priority > NVIC_PRIO_LOWEST) {
        return NVIC_ERR_PARAM;
    }
    uint8_t value = (uint8_t)(priority << (8u - NVIC_PRIO_BITS));   /* bit 7:4 */

    if (valid_irq(irq)) {
        NVIC->IP[irq] = value;                              /* IP[n]: 1 byte */
    } else if (valid_sys(irq)) {
        SCB->SHP[SHP_INDEX(irq)] = value;                   /* PRI_n: 1 byte */
    } else {
        return NVIC_ERR_PARAM;                              /* NMI, HardFault: sabit öncelik */
    }
    return NVIC_OK;
}

uint32_t nvic_get_priority(IRQn_t irq)
{
    if (valid_irq(irq)) {
        return (uint32_t)NVIC->IP[irq] >> (8u - NVIC_PRIO_BITS);
    }
    if (valid_sys(irq)) {
        return (uint32_t)SCB->SHP[SHP_INDEX(irq)] >> (8u - NVIC_PRIO_BITS);
    }
    return 0u;
}

nvic_status_t nvic_irq_init(IRQn_t irq, const nvic_irq_config_t *cfg)
{
    if (!valid_irq(irq) || cfg->priority > NVIC_PRIO_LOWEST) {
        return NVIC_ERR_PARAM;
    }
    nvic_disable(irq);                                      /* ayar sırasında gelmesin */
    nvic_clear_pending(irq);                                /* eskiden kalan istek silinsin */
    (void)nvic_set_priority(irq, cfg->priority);
    if (cfg->enable) {
        nvic_enable(irq);
    }
    return NVIC_OK;
}

void nvic_enable(IRQn_t irq)
{
    if (valid_irq(irq)) {
        NVIC->ISER[REG(irq)] = BIT(irq);                    /* SETENA: 1 yaz */
    }
}

void nvic_disable(IRQn_t irq)
{
    if (valid_irq(irq)) {
        NVIC->ICER[REG(irq)] = BIT(irq);                    /* CLRENA: 1 yaz */
        __DSB();                                            /* yazma tamamlansın */
        __ISB();                                            /* sonraki komut kesmesiz başlasın */
    }
}

void nvic_set_pending(IRQn_t irq)
{
    if (valid_irq(irq)) {
        NVIC->ISPR[REG(irq)] = BIT(irq);                    /* SETPEND: 1 yaz */
    }
}

void nvic_clear_pending(IRQn_t irq)
{
    if (valid_irq(irq)) {
        NVIC->ICPR[REG(irq)] = BIT(irq);                    /* CLRPEND: 1 yaz */
    }
}

int nvic_is_pending(IRQn_t irq)
{
    return valid_irq(irq) && (NVIC->ISPR[REG(irq)] & BIT(irq)) != 0u;
}

int nvic_is_active(IRQn_t irq)
{
    return valid_irq(irq) && (NVIC->IABR[REG(irq)] & BIT(irq)) != 0u;
}
