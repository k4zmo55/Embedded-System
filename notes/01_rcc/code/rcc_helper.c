/*
 * rcc_helper.c — RCC yardımcılarının donanıma dokunan kısmı (notes/01_rcc/01_rcc.md).
 *
 * Kitabın stm32f407xx.h başlığında olmayan bitler aşağıda tanımlı. Her birinin
 * RM0090 Rev 22 bölümü yanında yazılı.
 *
 * Derleme (ARM): -I notes/common -I code/drivers
 */
#include "rcc_helper.h"
#include "stm32f407xx.h"

/* RCC_CIR (7.3.4) */
#define RCC_CIR_CSSF        BM_BIT(7)       /* CSS kesme bayrağı (salt okunur) */
#define RCC_CIR_CSSC        BM_BIT(23)      /* 1 yaz: CSSF'yi temizle */

/* RCC_BDCR (7.3.20) — yedek alanda; yazmadan önce PWR_CR DBP = 1 */
#define RCC_BDCR_LSEON      BM_BIT(0)
#define RCC_BDCR_LSERDY     BM_BIT(1)
#define RCC_BDCR_LSEBYP     BM_BIT(2)

/* RCC_CSR (7.3.21) */
#define RCC_CSR_LSION       BM_BIT(0)
#define RCC_CSR_LSIRDY      BM_BIT(1)
#define RCC_CSR_RMVF        BM_BIT(24)      /* 1 yaz: reset bayraklarını temizle */

/* PWR (5.4.1): APB1, 0x4000 7000 */
#define PWR_CR              BM_REG32(0x40007000u)
#define PWR_CR_DBP          BM_BIT(8)       /* yedek alan yazma korumasını kaldır */

/* LSE kristali 2 saniyeye kadar sürebilir (DS8626 Table 33, tSU(LSE)) */
#define LSE_TIMEOUT_LOOPS   8000000u

/* ------------------------------------------------------------------ */
bool rcc_is_enabled(rcc_periph_t periph)
{
    static volatile uint32_t *const enr[4] = {
        &RCC->AHB1ENR, &RCC->AHB2ENR, &RCC->APB1ENR, &RCC->APB2ENR
    };
    uint32_t bus = (uint32_t)periph / 32u;
    return bm_is_set(enr[bus & 3u], BM_BIT((uint32_t)periph % 32u));
}

/* ------------------------------------------------------------------ */
uint32_t rcc_reset_flags_take(void)
{
    uint32_t flags = RCC->CSR & RCC_CSR_RSTF_MASK;  /* bit 31:25 */
    bm_set(&RCC->CSR, RCC_CSR_RMVF);                 /* RMVF = 1: bayrakları sil */
    return flags;
}

/* ------------------------------------------------------------------ */
bm_status_t rcc_lsi_on(void)
{
    bm_set(&RCC->CSR, RCC_CSR_LSION);                /* LSION = 1 */
    return bm_wait_set(&RCC->CSR, RCC_CSR_LSIRDY, BM_TIMEOUT_LOOPS);
}

bm_status_t rcc_lse_on(bool bypass)
{
    rcc_enable(RCC_PWR);                             /* PWREN = 1: PWR_CR'ye erişim */
    bm_set(&PWR_CR, PWR_CR_DBP);                     /* DBP = 1: BDCR yazılabilir */

    if (bypass) {
        bm_set(&RCC->BDCR, RCC_BDCR_LSEBYP);         /* LSEBYP: LSEON'dan önce */
    }
    bm_set(&RCC->BDCR, RCC_BDCR_LSEON);              /* LSEON = 1 */
    if (bm_wait_set(&RCC->BDCR, RCC_BDCR_LSERDY, LSE_TIMEOUT_LOOPS) != BM_OK) {
        bm_clear(&RCC->BDCR, RCC_BDCR_LSEON);        /* kristal yok: kapat */
        return BM_ETIMEOUT;
    }
    return BM_OK;
}

/* ------------------------------------------------------------------ */
bm_status_t rcc_mco1(rcc_mco1_src_t src, uint32_t div)
{
    BM_CHECK((uint32_t)src <= 3u && div >= 1u && div <= 5u, BM_EINVAL);
    uint32_t pre = (div == 1u) ? 0u : (0x4u | (div - 2u));   /* 1 -> 0xx, 2..5 -> 100..111 */

    bm_field_write(&RCC->CFGR, RCC_CFGR_MCO1_Msk, RCC_CFGR_MCO1_Pos, (uint32_t)src);
    bm_field_write(&RCC->CFGR, RCC_CFGR_MCO1PRE_Msk, RCC_CFGR_MCO1PRE_Pos, pre);

    /* PA8: AF0 (MCO1), çok yüksek hız. GPIO ayrıntıları GPIO notunda. */
    rcc_enable(RCC_GPIOA);                                           /* GPIOAEN = 1 */
    bm_field_write(&GPIOA->MODER, GPIO_MODER_Msk(8u), GPIO_MODER_Pos(8u),
                   GPIO_MODER_AF);                                   /* MODER8 = 10 */
    bm_field_write(&GPIOA->OSPEEDR, BM_MASK(2u, 16u), 16u, 3u);      /* OSPEEDR8 = 11 */
    bm_field_write(&GPIOA->AFR[1], BM_MASK(4u, 0u), 0u, 0u);         /* AFRH8 = AF0 */
    return BM_OK;
}

/* ------------------------------------------------------------------ */
void rcc_css_on(void)
{
    bm_set(&RCC->CR, RCC_CR_CSSON_Msk);              /* CSSON = 1: HSE izlenir */
}

bool rcc_css_nmi(void)
{
    if ((RCC->CIR & RCC_CIR_CSSF) == 0u) {
        return false;                                /* NMI başka bir sebepten */
    }
    bm_set(&RCC->CIR, RCC_CIR_CSSC);                 /* CSSC = 1: yoksa NMI sonsuza dek tekrar */
    return true;
}

/* ------------------------------------------------------------------ */
void rcc_snapshot(rcc_snapshot_t *s)
{
    s->cr        = RCC->CR;
    s->pllcfgr   = RCC->PLLCFGR;
    s->cfgr      = RCC->CFGR;
    s->cir       = RCC->CIR;
    s->ahb1enr   = RCC->AHB1ENR;
    s->apb1enr   = RCC->APB1ENR;
    s->apb2enr   = RCC->APB2ENR;
    s->bdcr      = RCC->BDCR;
    s->csr       = RCC->CSR;
    s->flash_acr = FLASH->ACR;
}
