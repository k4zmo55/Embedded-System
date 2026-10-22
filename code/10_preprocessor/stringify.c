/*
 * stringify.c — # (metne çevirme) ve ## (birleştirme) operatörleri (Bölüm 9.4).
 *
 * Derleme: make stringify    Çalıştırma: ./stringify
 */
#include <stdio.h>
#include <stdint.h>

/* # : argümanı metin sabitine çevirir */
#define SHOW(expr)          printf("%-28s = %ld\n", #expr, (long)(expr))

/* İki seviyeli metne çevirme: önce argüman açılsın, sonra metin olsun */
#define STR_(x)             #x
#define STR(x)              STR_(x)

/* ## : iki parçayı tek bir ad yapar */
#define REG(periph, reg)    periph##_##reg
#define BIT_MSK(name)       (1u << name##_Pos)

#define FW_MAJOR            2
#define FW_MINOR            7
#define FW_VERSION          STR(FW_MAJOR) "." STR(FW_MINOR)

#define USART_SR_TXE_Pos    7u
#define USART_SR_RXNE_Pos   5u

static uint32_t GPIOD_ODR = 0x1000u;          /* REG(GPIOD, ODR) bu adı üretecek */

int main(void)
{
    SHOW(BIT_MSK(USART_SR_TXE));
    SHOW(BIT_MSK(USART_SR_RXNE) | BIT_MSK(USART_SR_TXE));
    SHOW(REG(GPIOD, ODR) >> 12);
    printf("STR_(FW_MAJOR) = \"%s\"   <- açılmadan metin oldu\n", STR_(FW_MAJOR));
    printf("STR(FW_MAJOR)  = \"%s\"\n", STR(FW_MAJOR));
    printf("FW_VERSION     = \"%s\"\n", FW_VERSION);
    printf("__FILE__ = %s, __LINE__ = %d, __func__ = %s\n", __FILE__, __LINE__, __func__);
    return 0;
}
