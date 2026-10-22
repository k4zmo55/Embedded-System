/*
 * usart_regs.c — Lab 7.3 çözümü: RM0090 30.6'dan USART register yapısı.
 *
 * Register'lar ve ofsetleri (RM0090 Rev 22, Bölüm 30.6, Tablo 149):
 *   SR 0x00, DR 0x04, BRR 0x08, CR1 0x0C, CR2 0x10, CR3 0x14, GTPR 0x18
 *
 *   make usart_regs   (ARM için derlenir; ofsetler _Static_assert ile doğrulanır)
 * Bölüm 22'de bu yapı drivers/stm32f407xx.h'ye taşınacak.
 */
#include <stdint.h>
#include <stddef.h>
#include "../../drivers/stm32f407xx.h"

typedef struct {
    __IO uint32_t SR;      /* 0x00 durum: TXE, RXNE, TC ...      */
    __IO uint32_t DR;      /* 0x04 veri                          */
    __IO uint32_t BRR;     /* 0x08 baud hızı                     */
    __IO uint32_t CR1;     /* 0x0C kontrol 1: UE, TE, RE, M ...  */
    __IO uint32_t CR2;     /* 0x10 kontrol 2: STOP ...           */
    __IO uint32_t CR3;     /* 0x14 kontrol 3: DMAT, DMAR ...     */
    __IO uint32_t GTPR;    /* 0x18 guard time ve prescaler       */
} USART_TypeDef;

_Static_assert(offsetof(USART_TypeDef, SR)   == 0x00u, "SR");
_Static_assert(offsetof(USART_TypeDef, DR)   == 0x04u, "DR");
_Static_assert(offsetof(USART_TypeDef, BRR)  == 0x08u, "BRR");
_Static_assert(offsetof(USART_TypeDef, CR1)  == 0x0Cu, "CR1");
_Static_assert(offsetof(USART_TypeDef, CR2)  == 0x10u, "CR2");
_Static_assert(offsetof(USART_TypeDef, CR3)  == 0x14u, "CR3");
_Static_assert(offsetof(USART_TypeDef, GTPR) == 0x18u, "GTPR");

#define USART2_BASE   (APB1PERIPH_BASE + 0x4400u)     /* RM0090 Tablo 1 */
#define USART2        ((USART_TypeDef *)USART2_BASE)

#define USART_SR_TXE_Pos   7u
#define USART_SR_TXE_Msk   (1u << USART_SR_TXE_Pos)

/* Örnek: bir byte gönder (yoklamalı). Ayrıntısı Bölüm 22'de. */
void usart2_putc(char c)
{
    while ((USART2->SR & USART_SR_TXE_Msk) == 0u) {
    }
    USART2->DR = (uint8_t)c;
}
