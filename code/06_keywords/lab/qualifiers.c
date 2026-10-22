/*
 * qualifiers.c — Lab 5.2: const ve volatile'ın işaretçilerle birlikte okunması.
 *
 * Her bildirimi sağdan sola oku. Hatalı satırlar QUAL_ERRORS tanımlıyken derlenir;
 * derleyicinin verdiği hataları tahminlerinle karşılaştır:
 *   make qual_errors
 */
#include <stdint.h>

uint32_t a = 1, b = 2;

const uint32_t *p1 = &a;                 /* p1: const uint32_t'ye işaretçi           */
uint32_t *const p2 = &a;                 /* p2: uint32_t'ye const işaretçi           */
const uint32_t *const p3 = &a;           /* p3: const uint32_t'ye const işaretçi     */

/* Donanım: salt okunur bir durum register'ı ve yeri değişmeyen bir veri register'ı */
#define USART2_BASE 0x40004400u
volatile const uint32_t *const USART2_SR_P = (volatile const uint32_t *)(USART2_BASE + 0x00u);
volatile uint32_t *const       USART2_DR_P = (volatile uint32_t *)(USART2_BASE + 0x04u);

void legal(void)
{
    p1 = &b;                             /* işaretçi değişebilir      */
    *p2 = 5;                             /* gösterilen değer değişebilir */
    uint32_t sr = *USART2_SR_P;          /* okumak serbest             */
    *USART2_DR_P = sr & 0xFFu;           /* yazmak serbest             */
}

#ifdef QUAL_ERRORS
void illegal(void)
{
    *p1 = 5;                             /* (1) */
    p2 = &b;                             /* (2) */
    *p3 = 5;                             /* (3) */
    p3 = &b;                             /* (4) */
    *USART2_SR_P = 0;                    /* (5) */
    USART2_DR_P = 0;                     /* (6) */
}
#endif
