/*
 * overlay.c — Struct overlay ile register erişimi (Bölüm 7.6).
 *
 * Sadece ARM için derlenir; çıktısı assembly listesidir:
 *   make overlay.lst
 *
 * Bölüm 7'deki makrolu erişimle struct'lı erişim aynı kodu üretir; struct'ın
 * kazancı okunurluk, tip denetimi ve aynı fonksiyonun her port için çalışması.
 */
#include <stdint.h>
#include "../drivers/stm32f407xx.h"

#define GPIOD_ODR_MACRO   (*(volatile uint32_t *)0x40020C14u)

void led_on_macro(void)
{
    GPIOD_ODR_MACRO |= (1u << 12);
}

void led_on_struct(void)
{
    GPIOD->ODR |= (1u << 12);
}

/* Aynı fonksiyon her port ve pin için: port bir işaretçi parametresi */
void pin_set(GPIO_TypeDef *port, uint32_t pin)
{
    port->BSRR = GPIO_BSRR_BS(pin);
}

/* Pini çıkış yap: MODER'de 2 bitlik alanı temizle, sonra 01 yaz */
void pin_make_output(GPIO_TypeDef *port, uint32_t pin)
{
    port->MODER = (port->MODER & ~GPIO_MODER_Msk(pin))
                | (GPIO_MODER_OUTPUT << GPIO_MODER_Pos(pin));
}

#ifdef SHOW_ERRORS
/* Tip denetimi: salt okunur IDR'ye yazmak, olmayan bir alana erişmek */
void mistakes(void)
{
    GPIOA->IDR = 1u;
    GPIOA->ODRR = 1u;
}
#endif
