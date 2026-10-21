/*
 * volatile_demo.c — volatile olmadan derleyicinin -O2'de ne yaptığını gösterir
 * (Bölüm 5.2). Sadece ARM için derlenir; listeyi görmek için: make
 *
 * Her örnek iki kez yazıldı: _plain (volatile yok) ve _vol (volatile var).
 */
#include <stdint.h>

/* 1) Bir bayrağı beklemek (ISR veya donanım kurar) */
uint32_t ready_plain;
volatile uint32_t ready_vol;

void wait_plain(void) { while (ready_plain == 0u) { } }
void wait_vol(void)   { while (ready_vol == 0u) { } }

/* 2) Bir register'a art arda iki değer yazmak (ör. kilit açma dizisi) */
#define REG_PLAIN  (*(uint32_t *)0x40023C04u)          /* FLASH_KEYR */
#define REG_VOL    (*(volatile uint32_t *)0x40023C04u)

void unlock_plain(void) { REG_PLAIN = 0x45670123u; REG_PLAIN = 0xCDEF89ABu; }
void unlock_vol(void)   { REG_VOL   = 0x45670123u; REG_VOL   = 0xCDEF89ABu; }

/* 3) Boş bekleme döngüsü */
void delay_plain(uint32_t n) { for (uint32_t i = 0; i < n; i++) { } }
void delay_vol(uint32_t n)   { for (volatile uint32_t i = 0; i < n; i++) { } }

/* 4) Bir durum register'ını iki kez okumak */
#define SR_PLAIN   (*(uint32_t *)0x40004400u)          /* USART2_SR */
#define SR_VOL     (*(volatile uint32_t *)0x40004400u)

uint32_t read_twice_plain(void) { uint32_t a = SR_PLAIN; uint32_t b = SR_PLAIN; return a + b; }
uint32_t read_twice_vol(void)   { uint32_t a = SR_VOL;   uint32_t b = SR_VOL;   return a + b; }
