/*
 * regdump.c — Lab 9.4: X-macro ile register listesi ve döküm fonksiyonu.
 *
 * GPIO register'larının adı ve ofseti tek bir listede. Liste üç şeyi üretir:
 *   1) her ofsetin GPIO_TypeDef ile aynı olduğunu doğrulayan _Static_assert'ler
 *   2) ad/ofset tablosu
 *   3) bir GPIO portunun bütün register'larını yazdıran döküm fonksiyonu
 * Bilgisayarda gerçek GPIO yerine bellekte bir GPIO_TypeDef nesnesi kullanılır.
 *
 * Derleme: make regdump    Çalıştırma: ./regdump
 */
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include "../../drivers/stm32f407xx.h"

/*         ad        ofset (RM0090 Tablo 40) */
#define GPIO_REG_LIST(X)  \
    X(MODER,   0x00)      \
    X(OTYPER,  0x04)      \
    X(OSPEEDR, 0x08)      \
    X(PUPDR,   0x0C)      \
    X(IDR,     0x10)      \
    X(ODR,     0x14)      \
    X(BSRR,    0x18)      \
    X(LCKR,    0x1C)

/* 1) Liste ile yapı aynı mı? */
#define X_CHECK(name, ofs) \
    _Static_assert(offsetof(GPIO_TypeDef, name) == (ofs), "GPIO " #name " ofseti tutmuyor");
GPIO_REG_LIST(X_CHECK)
#undef X_CHECK

/* 2) Ad ve ofset tablosu */
static const struct { const char *name; uint32_t ofs; } s_regs[] = {
#define X_ENTRY(name, ofs) { #name, (ofs) },
    GPIO_REG_LIST(X_ENTRY)
#undef X_ENTRY
};

/* 3) Döküm: her register'ı adıyla okur (volatile erişim) */
static void gpio_dump(const char *port_name, GPIO_TypeDef *port)
{
    printf("%s @ taban + ofset:\n", port_name);
#define X_PRINT(name, ofs) \
    printf("  %-8s +0x%02X = 0x%08X\n", #name, (unsigned)(ofs), (unsigned)port->name);
    GPIO_REG_LIST(X_PRINT)
#undef X_PRINT
}

int main(void)
{
    GPIO_TypeDef fake = { 0 };
    *(volatile uint32_t *)&fake.MODER = 0x55000000u;   /* PD12..15 çıkış */
    *(volatile uint32_t *)&fake.ODR   = 0x00001000u;   /* PD12 yanık */
    gpio_dump("GPIOD (sahte)", &fake);
    printf("%zu register listede\n", sizeof(s_regs) / sizeof(s_regs[0]));
    return 0;
}
