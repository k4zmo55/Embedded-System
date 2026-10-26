# Not 1 — RCC: Saat ve Reset Denetleyicisi

> <b>Bu notta:</b>
> - Bare-metal kodun nasıl yazıldığı: Udemy, YouTube, Wikipedia ve açık kaynak rehberlerin ortak yöntemi
> - Her çevre biriminde tekrar kullanacağın yardımcılar: `bm.h` ve bir sürücü şablonu
> - RCC'nin bütün işleri: saat kaynakları, PLL, bus bölücüler, Flash bekleme durumları, çevre birimi saatleri, reset sebebi, MCO, CSS, LSI/LSE
> - RCC yardımcı kodu: `rcc_pll_find()`, `rcc_periph_clock()`, `rcc_timer_clock()`, `rcc_reset_cause()` ve fazlası
> - Teorik, kodlama ve mülakat soruları; beş proje
>
> <b>Ön koşul:</b> Kitapta [Bölüm 14](../../chapters/14_rcc.md) (RCC) ve [Bölüm 15](../../chapters/15_gpio.md) (GPIO sürücüsü). Bu not onların yerine geçmez; tek yerde toplanmış bir başvuru ve çalışma notudur.
>
> <b>Kod:</b> `notes/common/bm.h`, `notes/01_rcc/code/`

---

## 1. Bare-Metal Kod Nasıl Yazılır?

### 1.1 Tanım

<b>Bare-metal</b>, işletim sistemi olmadan doğrudan donanım üzerinde çalışan programdır. Arada sürücü katmanı, kullanıcı/çekirdek ayrımı ya da sistem çağrısı yoktur. Program açılışta `Reset_Handler`'dan başlar, belleği hazırlar, `main()`'i çağırır. `main()` de genellikle hiç dönmeyen bir döngüdür (<b>superloop</b>). Kazancı hız, küçük bellek ve düşük güçtür. Bedeli ise taşınabilirliktir: kod belirli bir çipe bağlıdır.

Mikrodenetleyicide "bare-metal" denince genellikle bir şey daha kastedilir: <b>HAL/CubeMX gibi üretici kütüphanesi kullanmadan</b>, reference manual'deki register'lara doğrudan yazmak. Bu notta ikisi de geçerli.

### 1.2 Kaynaklar ne öğretiyor?

Aşağıdaki kaynakları taradım. Hepsi farklı sırayla anlatıyor ama aynı yöntemde birleşiyor.

| Kaynak | Yaklaşım | Bu nottaki karşılığı |
|---|---|---|
| Udemy — <b>Mastering Microcontroller and Embedded Driver Development</b> (FastBit, MCU1) | Önce bir aygıt başlığı (`stm32f407xx.h`: taban adresler, register struct'ları, bit makroları). Sonra her çevre birimi için `driver.h/.c`. Sürücü bir <b>handle</b> (register taban adresi) ve <b>config struct</b> alır. API hep aynı: `PeriClockControl`, `Init`, `DeInit`, okuma/yazma, IRQ. GPIO, SPI, I2C, USART sıfırdan yazılır. | Kitaptaki `code/drivers/` yapısı ve 1.6'daki şablon |
| Udemy — STM32 bare-metal ve CMSIS kursları (F3/F7 serileri vb.) | Register'lar CMSIS başlığındaki adlarla kullanılır. Önce RCC'de saat açılır, sonra MODER/ODR ayarlanır. Kullanılmayan birimin saati kapatılarak güç azaltılır. | 1.4 kural 1, 11.6 |
| YouTube — <b>ControllersTech</b>, "STM32 register based programming" | Saat kurulumunun sırası: HSE aç ve bekle → PWR saati, VOS → Flash (gecikme, önbellek) → bölücüler → PLL → PLL'i aç ve bekle → SW, SWS'yi bekle. | 10. bölüm |
| GitHub — <b>cpq/bare-metal-programming-guide</b> | Önce ham adres, sonra register struct'ı (`struct rcc { volatile uint32_t CR, PLLCFGR, ... }`), `BIT(x)` makrosu, `PIN('A', 5)` gibi pin kimliği. Saat `SystemInit()` içinde kurulur. Baud hızı gerçek bus frekansından hesaplanır. | 1.3, 9.4 |
| Memfault Interrupt — <b>From Zero to main()</b> serisi | Açılış: vektör tablosu, `.data` kopyalama, `.bss` sıfırlama, linker script. | Kitapta Bölüm 2 ve 13 |
| Wikipedia — <b>Bare machine</b> | Tanım, superloop, taşınabilirlik sorunu. | 1.1 |
| ST Community forumları | CMSIS başlığındaki adları kullan, kendi adını uydurma. Bir alana değeri <code>&#124;=</code> ile parça parça yazma. PLL giriş sınırlarına (M) dikkat et. | 1.4 kural 3, 13. bölüm |

> [!NOTE]
> Ders içerikleri zamanla değişir. Tablodaki özetler kursların ve sayfaların kamuya açık açıklamalarına dayanır. Kesin bilgi her zaman RM0090'dır.

### 1.3 Register erişiminin dört seviyesi

Aynı işi (GPIOD saatini açmak) dört farklı soyutlamayla yazabilirsin. Kaynakların çoğu bu sırayla öğretir.

```c
/* Seviye 1: ham adres. Sadece ilk denemede. */
*(volatile uint32_t *)0x40023830u |= (1u << 3);           /* RCC_AHB1ENR, GPIODEN */

/* Seviye 2: adres ve bit makrosu */
#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIODEN       (1u << 3)
RCC_AHB1ENR |= GPIODEN;

/* Seviye 3: register struct'ı + taban adres (kitaptaki stm32f407xx.h, CMSIS de böyle) */
RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN_Msk;

/* Seviye 4: sürücü fonksiyonu (kitaptaki rcc.h) */
rcc_enable(RCC_GPIOD);
```

Seviye 3, adres hesabını derleyiciye bırakır: `RCC->AHB1ENR`, `RCC_BASE + 0x30` olur. Struct'taki her alan RM0090'daki ofsete oturmalıdır. Kitap bunu `_Static_assert(offsetof(RCC_TypeDef, AHB1ENR) == 0x30u)` ile derleme anında denetler. Seviye 4 ise "hangi register, hangi bit" bilgisini tek yere toplar.

### 1.4 On kural

1. <b>Önce saat.</b> STM32'de çevre birimlerinin saati resetten sonra kapalıdır. Saati kapalı bir birimin register'ına yazarsan yazma kaybolur, okursan 0 gelir. Her sürücünün ilk satırı `rcc_enable(...)` olur.
2. <b>Saat açıldıktan sonra kısa bir gecikme.</b> ES0182 errata 2.2.13'e göre saat açma ile birimin hazır olması arasında AHB'de 2, APB'de 1 + (AHB/APB bölücü) çevrim geçebilir. Çözüm olarak ENR'yi geri oku ya da `DSB` kullan.
3. <b>Alanı `|=` ile yazma.</b> `RCC->CFGR |= 5u << 10` yazınca eski bitler 1 ise silinmez. Önce temizle, sonra yaz: `reg = (reg & ~mask) | (val << pos)`. Bu <b>read-modify-write</b>'tır (RMW).
4. <b>Register'lar `volatile`.</b> Derleyici bir durum bitini bir kez okuyup döngüde aynı değeri kullanmasın.
5. <b>Reset değerini bil.</b> `RCC_PLLCFGR`'nin reset değeri 0 değil, `0x2400 3010`'dur. Bütün register'ı `=` ile yazacaksan bütün alanları sen belirlersin.
6. <b>Bekle, ama sonsuza kadar değil.</b> `while (!(RCC->CR & HSERDY));` kristal yoksa sonsuza kadar döner. Her beklemenin bir süre sınırı ve bir hata kodu olmalı.
7. <b>Bit tipini oku.</b> RM0090 her bitin altına erişim tipini yazar: `rw` okunur/yazılır, `r` salt okunur, `w` salt yazılır, `rc_w1` 1 yazınca temizlenir, `rt_w` yazınca etkili olur. RCC_CSR'deki RMVF `rt_w` tipindedir; CIR'deki CSSC "1 yaz, bayrağı sil" mantığıyla çalışır.
8. <b>Ayrılmış (reserved) bitlere dokunma.</b> Reset değerinde kalmalıdır. Bütün register'ı `=` ile yazmak bu yüzden risklidir.
9. <b>Hesabı kodla karıştırma.</b> Bölen, PLL, baud gibi hesapları donanıma dokunmayan saf fonksiyonlarda yap. Böylece onları bilgisayarda test edersin (bkz. 12.3).
10. <b>Doğrula.</b> Yazdığını geri oku, durum bitine bak, mümkünse ölç (MCO, osiloskop, lojik analizör).

### 1.5 Her çevre birimi için iş akışı

Kitabın akışı <b>Belgeden oku → Hesapla → Kodla → Doğrula</b>'dır. Somut adımları şöyle:

| # | Adım | Nereye bakılır |
|---|---|---|
| 1 | Birim hangi bus'ta, saat biti hangisi? | RM0090 2.3 memory map, 7.3.10–7.3.14 (bkz. 8. bölüm) |
| 2 | Birimin giriş saati kaç Hz? | `rcc_periph_clock()`, zamanlayıcıysa `rcc_timer_clock()` |
| 3 | Hangi pinler, hangi AF? | DS8626 Table 9 "Alternate function mapping" |
| 4 | Blok şeması ve çalışma sırası | RM0090'da birimin "functional description" bölümü |
| 5 | Register tablosu ve reset değerleri | RM0090'da birimin "registers" bölümü, register map |
| 6 | Hesap: bölen, baud, PSC/ARR | Saf fonksiyon, host testi |
| 7 | Kod: saat aç → (gerekirse) reset → yapılandır → etkinleştir → durum bitini bekle | Sürücü şablonu (1.6) |
| 8 | Doğrula: register'ı geri oku, ölç | GDB `p/x`, MCO, osiloskop |
| 9 | Errata | ES0182'de birimin adını ara |

### 1.6 Sürücü şablonu

Sonraki çevre birimlerinin hepsi bu kalıpla başlar. `XXX` yerine birimin adını yaz. Kitaptaki GPIO, EXTI ve SysTick sürücüleri bu yapıdadır.

```c
/* xxx.h — XXX sürücüsü. Kaynak: RM0090 Rev 22, Bölüm N */
#ifndef XXX_H
#define XXX_H
#include <stdint.h>
#include "bm.h"
#include "stm32f407xx.h"

typedef struct {                    /* kullanıcı ne ister: gerçek birimlerle (Hz, bit, ms) */
    uint32_t speed_hz;
    /* ... */
} xxx_config_t;

typedef struct {                    /* handle: hangi örnek (XXX1, XXX2), saat kimliği, IRQ */
    XXX_TypeDef  *regs;
    rcc_periph_t  clock;
    IRQn_t        irq;
} xxx_t;

bm_status_t xxx_init(const xxx_t *dev, const xxx_config_t *cfg);
void        xxx_deinit(const xxx_t *dev);
#endif
```

```c
/* xxx.c */
#include "xxx.h"
#include "rcc.h"
#include "rcc_helper.h"

bm_status_t xxx_init(const xxx_t *dev, const xxx_config_t *cfg)
{
    /* 0. Parametreleri donanıma dokunmadan denetle */
    BM_CHECK(dev != 0 && cfg != 0, BM_EINVAL);

    /* 1. Saat aç (errata 2.2.13: rcc_enable geri okur) */
    rcc_enable(dev->clock);

    /* 2. Temiz başlangıç: birimi resetle */
    rcc_reset(dev->clock);

    /* 3. Hesap: giriş saatinden bölen */
    rcc_clocks_t clk;
    rcc_get_clocks(&clk);
    uint32_t in_hz = rcc_periph_clock(dev->clock, &clk);
    (void)in_hz;                    /* div = xxx_calc_div(in_hz, cfg->speed_hz); */

    /* 4. Yapılandır: birim kapalıyken, alan alan RMW */
    /* bm_field_write(&dev->regs->CR1, XXX_CR1_DIV_Msk, XXX_CR1_DIV_Pos, div); */

    /* 5. Etkinleştir ve hazır bitini süre sınırıyla bekle */
    /* bm_set(&dev->regs->CR1, XXX_CR1_EN); */
    /* return bm_wait_set(&dev->regs->SR, XXX_SR_READY, BM_TIMEOUT_LOOPS); */
    return BM_OK;
}
```

### 1.7 Ortak yardımcılar: `bm.h`

`notes/common/bm.h` sadece başlık dosyasıdır. Her çevre birimi notunda tekrar kullanılacak.

| Yardımcı | İş |
|---|---|
| `BM_BIT(n)` | `1u << n` |
| `BM_MASK(w, p)` | p'den başlayan w bitlik maske: `BM_MASK(2, 6) = 0xC0` |
| `BM_REG32(adr)` | Ham adresten register (ilk deneyler, kitapta tanımı olmayan birimler) |
| `bm_set` / `bm_clear` / `bm_is_set` | Maskedeki bitleri 1/0 yap, hepsi 1 mi bak |
| `bm_field_write(reg, mask, pos, val)` | Alanı temizle ve yaz (RMW, diğer bitler korunur) |
| `bm_field_get(val, mask, pos)` | Alanı oku |
| `bm_field_fits(mask, pos, val)` | Değer alana sığıyor mu? |
| `bm_wait(reg, mask, expect, loops)` | `(reg & mask) == expect` olana kadar en çok `loops` tur bekle; `BM_OK` ya da `BM_ETIMEOUT` |
| `bm_wait_set` / `bm_wait_clear` | Bitin 1 ya da 0 olmasını bekle |
| `bm_dsb()` | `DSB` bariyeri (host'ta boş) |
| `bm_irq_save()` / `bm_irq_restore(k)` | Kısa kritik bölge: kesmeleri kapat, eski PRIMASK'i geri yükle (Not 2'de eklendi) |
| `BM_CHECK(koşul, hata)` | Koşul tutmazsa hata koduyla dön |
| `bm_status_t` | `BM_OK`, `BM_ETIMEOUT`, `BM_EINVAL`, `BM_EBUSY` |

Fonksiyonlar register'ı `volatile uint32_t *` olarak alır. Kartta `&RCC->CR` verirsin; bilgisayarda düz bir değişkenin adresini. Testte böyle kullanılır:

```c
volatile uint32_t reg = 0xFFFFFFFFu;            /* sahte register */
bm_field_write(&reg, BM_MASK(2u, 6u), 6u, 1u);  /* MODER3 = 01 */
/* reg == 0xFFFFFF7F: sadece bit 7 değişti */
```

---

## 2. RCC Ne İş Yapar?

RCC (Reset and Clock Control) beş iş yapar:

1. <b>Saat üretir:</b> HSI, HSE, LSI, LSE osilatörleri ve iki PLL (ana PLL, PLLI2S).
2. <b>Saat seçer ve böler:</b> SYSCLK kaynağı (SW), AHB/APB bölücüler, MCO çıkışları, RTC saati.
3. <b>Saati çevre birimlerine dağıtır ya da keser</b> (clock gating): `RCC_xxxENR`. Uyku modu için ayrıca `RCC_xxxLPENR`.
4. <b>Çevre birimlerini resetler:</b> `RCC_xxxRSTR`.
5. <b>Reset sebebini tutar:</b> `RCC_CSR`'deki bayraklar.

Bunlara iki güvenlik özelliği eklenir: <b>CSS</b> (HSE bozulunca HSI'a geçiş) ve saat kesmeleri (`RCC_CIR`: "osilatör hazır" kesmeleri).

---

## 3. Saat Kaynakları

| Kaynak | Frekans | Kartta (MB997) | Nerede kullanılır | Not |
|---|---|---|---|---|
| <b>HSI</b> | 16 MHz RC | Var (çipin içinde) | Resetten sonra SYSCLK, PLL girişi, CSS yedeği | 25 °C'de fabrika ayarıyla ±%1, −10…85 °C arasında ±%4 (DS8626 Table 34). UART için sınırda olabilir. `HSITRIM` ile ince ayar yapılır. |
| <b>HSE</b> | 4–26 MHz kristal ya da harici saat | X2: 8 MHz kristal | PLL girişi, doğrudan SYSCLK, RTC (/RTCPRE) | Kristal hassas (ppm). `HSEBYP` = 1 ise kristal değil, hazır saat sinyali girilir (ST-LINK MCO gibi). |
| <b>LSI</b> | ~32 kHz RC (17–47 kHz) | Var | IWDG, RTC (hassas değil) | Çok değişken. Zaman ölçmek için değil, watchdog için. |
| <b>LSE</b> | 32.768 kHz kristal | <b>X3 takılı değil</b> (UM1472 7.11.2) | RTC | Yedek alanda (backup domain). Açmadan önce `PWR_CR` DBP = 1. Kalkışı 2 s'ye kadar sürer. |
| <b>PLL</b> | VCO 100–432 MHz | — | SYSCLK (/P), USB OTG FS, SDIO, RNG (/Q, 48 MHz) | Girişi HSI ya da HSE. |
| <b>PLLI2S</b> | — | — | I2S ses saati | Ses bölümünde. |

---

## 4. Saat Ağacı

RM0090 Figure 21'in (s. 217) sadeleştirilmiş hali:

```text
 PLL (RCC_PLLCFGR)
   HSI 16 MHz ─┐
               ├─ PLLSRC ─► /M ─► 1..2 MHz ─► ×N ─► VCO 100..432 MHz ─┬─► /P ─► PLLCLK
   HSE  8 MHz ─┘                                                    └─► /Q ─► 48 MHz
                                                                          (USB, SDIO, RNG)
 SYSCLK seçimi (RCC_CFGR SW)
   HSI ────┐
   HSE ────┼─► SYSCLK ≤168 MHz
   PLLCLK ─┘

 Dağıtım
   SYSCLK ─► /HPRE ─► HCLK ≤168 MHz ─┬─► çekirdek, bellek, AHB (GPIO, DMA)
                                     ├─► /8 ─► SysTick (seçmeli)
                                     ├─► /PPRE1 ─► PCLK1 ≤42 MHz ─► USART2, I2C, SPI2/3
                                     │      └─► TIM2-7, 12-14: ×1 ya da ×2 (≤84 MHz)
                                     └─► /PPRE2 ─► PCLK2 ≤84 MHz ─► USART1, SPI1, ADC
                                            └─► TIM1, 8-11: ×1 ya da ×2 (≤168 MHz)

 Düşük hız ve çıkışlar
   LSI ~32 kHz ─► IWDG, RTC             LSE 32.768 kHz ─► RTC
   MCO1 (PA8): HSI / LSE / HSE / PLL    MCO2 (PC9): SYSCLK / PLLI2S / HSE / PLL   (/1..5)
```

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.2, Figure 21 "Clock tree", s. 217</sub>

---

## 5. Sınırlar (STM32F407, VDD 2.7–3.6 V)

| Büyüklük | Sınır | Belge |
|---|---|---|
| SYSCLK / HCLK | ≤ 168 MHz | DS8626 |
| PCLK1 (APB1) | ≤ 42 MHz | DS8626 |
| PCLK2 (APB2) | ≤ 84 MHz | DS8626 |
| PLL girişi (VCO giriş = kaynak / M) | 0.95–2.10 MHz. Jitter az olsun diye <b>2 MHz</b> önerilir. | DS8626 Table 36, RM0090 7.3.2 |
| VCO çıkışı (giriş × N) | 100–432 MHz | DS8626 Table 36 |
| M | 2–63 | RM0090 7.3.2 |
| N | 50–432 (register'da 9 bit) | RM0090 7.3.2 |
| P | 2, 4, 6, 8 | RM0090 7.3.2 |
| Q | 2–15; USB için VCO / Q tam <b>48 MHz</b> olmalı | RM0090 7.3.2 |
| APB1 zamanlayıcıları | ≤ 84 MHz | RM0090 Figure 21 |
| APB2 zamanlayıcıları | ≤ 168 MHz | RM0090 Figure 21 |

---

## 6. Register Haritası

Taban adres: <b>`0x4002 3800`</b> (AHB1). Tam tablo RM0090 7.3.24 Table 35'te (s. 266).

| Ofset | Register | Görevi | Reset değeri |
|---|---|---|---|
| 0x00 | `RCC_CR` | Osilatör ve PLL açma, hazır bayrakları, CSS | `0x0000 XX83` |
| 0x04 | `RCC_PLLCFGR` | Ana PLL: M, N, P, Q, kaynak | `0x2400 3010` |
| 0x08 | `RCC_CFGR` | SW/SWS, AHB/APB bölücüler, MCO, RTCPRE | `0x0000 0000` |
| 0x0C | `RCC_CIR` | Saat kesmeleri: hazır bayrakları, CSS bayrağı | `0x0000 0000` |
| 0x10–0x18 | `RCC_AHB1RSTR`, `AHB2RSTR`, `AHB3RSTR` | Çevre birimi reseti | 0 |
| 0x20–0x24 | `RCC_APB1RSTR`, `APB2RSTR` | Çevre birimi reseti | 0 |
| 0x30–0x38 | `RCC_AHB1ENR`, `AHB2ENR`, `AHB3ENR` | Çevre birimi saati | AHB1ENR: `0x0010 0000` (CCMDATARAMEN) |
| 0x40–0x44 | `RCC_APB1ENR`, `APB2ENR` | Çevre birimi saati | 0 |
| 0x50–0x64 | `RCC_xxxLPENR` | Uyku (Sleep) modunda saat | Çoğu 1 |
| 0x70 | `RCC_BDCR` | LSE, RTC seçimi, yedek alan reseti | 0 (yalnız güç kesilince) |
| 0x74 | `RCC_CSR` | LSI, <b>reset bayrakları</b> | `0x0E00 0000` (açılışta) |
| 0x80 | `RCC_SSCGR` | Yayılı spektrum (EMI azaltma) | 0 |
| 0x84 | `RCC_PLLI2SCFGR` | PLLI2S | `0x2000 3000` |

> [!TIP]
> `RCC_PLLCFGR = 0x2400 3010`'u çöz: M = 0x10 = 16, N = 0xC0 = 192, P = 00 (/2), PLLSRC = 0 (HSI), Q = 4. Yani resetten sonra PLL, HSI'dan 16 / 16 × 192 / 2 = 96 MHz verecek biçimde hazırdır, ama kapalıdır.

---

## 7. Önemli Register'lar ve Bitleri

### 7.1 `RCC_CR` (0x00)

| Bit | Ad | Tip | Anlamı |
|---|---|---|---|
| 0 | HSION | rw | HSI'ı aç. Resette 1. |
| 1 | HSIRDY | r | HSI kararlı |
| 7:3 | HSITRIM | rw | HSI ince ayar (reset 16 = orta) |
| 15:8 | HSICAL | r | Fabrika kalibrasyonu |
| 16 | HSEON | rw | HSE'yi aç |
| 17 | HSERDY | r | HSE kararlı |
| 18 | HSEBYP | rw | Kristal yerine harici saat. Sadece HSEON = 0 iken değiştirilir. |
| 19 | CSSON | rw | Clock Security System |
| 24 | PLLON | rw | Ana PLL'i aç |
| 25 | PLLRDY | r | PLL kilitlendi |
| 26 / 27 | PLLI2SON / PLLI2SRDY | rw / r | PLLI2S |

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.1 "RCC clock control register (RCC_CR)", s. 225</sub>

### 7.2 `RCC_PLLCFGR` (0x04)

| Bit | Alan | Kodlama |
|---|---|---|
| 5:0 | PLLM | Değerin kendisi (2..63) |
| 14:6 | PLLN | Değerin kendisi (50..432) |
| 17:16 | PLLP | 00 = /2, 01 = /4, 10 = /6, 11 = /8 → kod = P/2 − 1 |
| 22 | PLLSRC | 0 = HSI, 1 = HSE |
| 27:24 | PLLQ | Değerin kendisi (2..15) |

Formül:

```text
f_VCO_in = f_kaynak / M          (1..2 MHz)
f_VCO    = f_VCO_in × N          (100..432 MHz)
SYSCLK   = f_VCO / P             (≤ 168 MHz)
f_48     = f_VCO / Q             (USB için tam 48 MHz)
```

> [!WARNING]
> PLL çalışırken (PLLON = 1) PLLCFGR'yi değiştirme. Önce SYSCLK'i HSI'a al, PLL'i kapat, PLLRDY'nin 0 olmasını bekle, sonra yaz.

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.2 "RCC PLL configuration register (RCC_PLLCFGR)", s. 227</sub>

### 7.3 `RCC_CFGR` (0x08)

| Bit | Alan | Kodlama |
|---|---|---|
| 1:0 | SW | Seçim: 00 HSI, 01 HSE, 10 PLL |
| 3:2 | SWS | Durum (donanım yazar): SW ile aynı kodlar. <b>SW'yi yazdıktan sonra SWS'yi bekle.</b> |
| 7:4 | HPRE | 0xxx /1, 1000 /2, 1001 /4, 1010 /8, 1011 /16, 1100 /64, 1101 /128, 1110 /256, 1111 /512 (/32 yok) |
| 12:10 | PPRE1 | 0xx /1, 100 /2, 101 /4, 110 /8, 111 /16 |
| 15:13 | PPRE2 | PPRE1 ile aynı |
| 20:16 | RTCPRE | HSE / RTCPRE = RTC için 1 MHz |
| 22:21 | MCO1 | 00 HSI, 01 LSE, 10 HSE, 11 PLL → PA8 |
| 23 | I2SSRC | I2S saati: PLLI2S ya da harici pin |
| 26:24 | MCO1PRE | 0xx /1, 100 /2, 101 /3, 110 /4, 111 /5 |
| 29:27 | MCO2PRE | MCO1PRE ile aynı |
| 31:30 | MCO2 | 00 SYSCLK, 01 PLLI2S, 10 HSE, 11 PLL → PC9 |

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.3 "RCC clock configuration register (RCC_CFGR)", s. 229</sub>

### 7.4 `RCC_CIR` (0x0C)

Her osilatör için üç bit vardır: hazır bayrağı (`xxxRDYF`, bit 0–5), kesme izni (`xxxRDYIE`, bit 8–13), temizleme (`xxxRDYC`, bit 16–21). CSS'in sadece bayrağı (CSSF, bit 7) ve temizleme biti (CSSC, bit 23) vardır; izni yoktur, çünkü CSS kesmesi doğrudan <b>NMI</b>'ye gider.

### 7.5 `RCC_xxxENR`, `RCC_xxxRSTR`, `RCC_xxxLPENR`

Üç register ailesi aynı bit düzenini kullanır. GPIOD her üçünde de AHB1'in 3. bitidir:

| Register | Bit 1 ise |
|---|---|
| `RCC_AHB1ENR` bit 3 (GPIODEN) | GPIOD'nin saati açık |
| `RCC_AHB1RSTR` bit 3 (GPIODRST) | GPIOD resette tutulur (1 yaz, sonra 0 yaz) |
| `RCC_AHB1LPENR` bit 3 (GPIODLPEN) | Uyku modunda da saat açık kalır |

Kitabın sürücüsü bu yüzden her birimi tek bir sayıyla tanır: `RCC_PERIPH(bus, bit) = bus × 32 + bit`. `rcc_enable`, `rcc_disable`, `rcc_reset` hepsi bu sayıdan register'ı ve biti bulur.

### 7.6 `RCC_BDCR` (0x70) ve `RCC_CSR` (0x74)

`RCC_BDCR` yedek alandadır (backup domain). Reset onu silmez; sadece güç tamamen kesilince ya da BDRST ile silinir. Yazmak için önce `RCC_APB1ENR` PWREN = 1, sonra `PWR_CR` DBP = 1 gerekir.

| BDCR bit | Ad | Anlamı |
|---|---|---|
| 0 / 1 / 2 | LSEON / LSERDY / LSEBYP | LSE aç / hazır / harici saat |
| 9:8 | RTCSEL | RTC saati: 00 yok, 01 LSE, 10 LSI, 11 HSE/RTCPRE |
| 15 | RTCEN | RTC saatini aç |
| 16 | BDRST | Yedek alanı resetle |

| CSR bit | Ad | Anlamı |
|---|---|---|
| 0 / 1 | LSION / LSIRDY | LSI aç / hazır |
| 24 | RMVF | 1 yaz: bütün reset bayraklarını sil |
| 25 | BORRSTF | POR/PDR ya da BOR reseti |
| 26 | PINRSTF | NRST pini |
| 27 | PORRSTF | POR/PDR |
| 28 | SFTRSTF | Yazılım reseti (SYSRESETREQ) |
| 29 | IWDGRSTF | Bağımsız watchdog |
| 30 | WWDGRSTF | Pencereli watchdog |
| 31 | LPWRRSTF | Düşük güç yönetimi reseti |

> [!IMPORTANT]
> Bayraklar birlikte gelir. Güç ilk verildiğinde POR, BOR ve PIN üçü birden 1 olur (`0x0E00 0000`). Yazılım resetinde SFT ve PIN birlikte gelir, çünkü iç reset NRST pinini de aşağı çeker. Bayraklar RMVF ile silinmezse bir sonraki resette de kalır. Sebebi bulmak için en belirleyiciden başla: LPWR → WWDG → IWDG → SFT → POR → BOR → PIN.

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.20 "RCC_BDCR", s. 260 ve 7.3.21 "RCC_CSR", s. 261</sub>

---

## 8. Çevre Birimi → Bus → Saat Biti

Yeni bir sürücü yazarken ilk bakacağın tablo bu. Bit numarası ENR, RSTR ve LPENR'de aynıdır.

| Bus | Saat | Birimler (bit) |
|---|---|---|
| <b>AHB1</b> (`RCC_AHB1ENR`, 0x30) | HCLK | GPIOA–GPIOI (0–8), CRC (12), BKPSRAM (18), CCMDATARAM (20), DMA1 (21), DMA2 (22), ETHMAC (25–28), OTGHS (29), OTGHSULPI (30) |
| <b>AHB2</b> (`RCC_AHB2ENR`, 0x34) | HCLK | DCMI (0), CRYP (4), HASH (5), RNG (6), OTGFS (7) |
| <b>AHB3</b> (`RCC_AHB3ENR`, 0x38) | HCLK | FSMC (0) |
| <b>APB1</b> (`RCC_APB1ENR`, 0x40) | PCLK1 ≤ 42 MHz | TIM2 (0), TIM3 (1), TIM4 (2), TIM5 (3), TIM6 (4), TIM7 (5), TIM12 (6), TIM13 (7), TIM14 (8), WWDG (11), SPI2 (14), SPI3 (15), USART2 (17), USART3 (18), UART4 (19), UART5 (20), I2C1 (21), I2C2 (22), I2C3 (23), CAN1 (25), CAN2 (26), PWR (28), DAC (29) |
| <b>APB2</b> (`RCC_APB2ENR`, 0x44) | PCLK2 ≤ 84 MHz | TIM1 (0), TIM8 (1), USART1 (4), USART6 (5), ADC1 (8), ADC2 (9), ADC3 (10), SDIO (11), SPI1 (12), SYSCFG (14), TIM9 (16), TIM10 (17), TIM11 (18) |

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.10–7.3.14, s. 243–249</sub>

> [!NOTE]
> Kitaptaki `rcc_periph_t` listesi şimdilik sadece kullanılan birimleri içeriyor. Yeni bir birim gerektiğinde bu tablodan bir satır eklenir: `RCC_TIM5 = RCC_PERIPH(RCC_BUS_APB1, 3)`.

> [!NOTE]
> IWDG'nin RCC'de saat biti yoktur. LSI ile kendi kendine çalışır; IWDG açılınca LSI donanım tarafından açılır. RTC'nin saati BDCR'deki RTCEN ile açılır.

---

## 9. Hesaplar

### 9.1 PLL: 8 MHz HSE'den 168 MHz

```text
M = 8 MHz / 2 MHz = 4          → VCO girişi 2 MHz (önerilen)
P = 2                          → VCO = 168 × 2 = 336 MHz (100..432 içinde)
N = 336 / 2 = 168
Q = 336 / 48 = 7               → 48 MHz, USB'ye uygun
```

Bu hesap her hedef için elle yapılmaz. `rcc_pll_find()` bütün geçerli M ve P değerlerini dener, N'yi bulur, Q'yu seçer. Tam 48 MHz veren ve VCO girişi 2 MHz'e yakın olan ayarı tercih eder. Gerçek çıktısı:

```text
HSE            8 MHz -> 168 MHz : M=4  N=168 P=2 Q=7   VCO=336 MHz  USB=48.000 MHz
HSE            8 MHz -> 120 MHz : M=4  N=120 P=2 Q=5   VCO=240 MHz  USB=48.000 MHz
HSE            8 MHz ->  84 MHz : M=4  N=168 P=4 Q=7   VCO=336 MHz  USB=48.000 MHz
HSI           16 MHz -> 168 MHz : M=8  N=168 P=2 Q=7   VCO=336 MHz  USB=48.000 MHz
HSE            8 MHz -> 100 MHz : M=4  N=100 P=2 Q=5   VCO=200 MHz  USB=40.000 MHz
HSE           25 MHz -> 168 MHz : M=25 N=336 P=2 Q=7   VCO=336 MHz  USB=48.000 MHz
```

100 MHz satırına dikkat et: SYSCLK tam çıkıyor ama 48 MHz çıkmıyor. VCO 200 ya da 400 MHz olabilir; ikisi de 48'e tam bölünmez. USB kullanacaksan 100 MHz seçilemez.

### 9.2 Bus bölücüleri

```text
HCLK  = SYSCLK / AHB    168 / 1 = 168 MHz
PCLK1 = HCLK / APB1     168 / 4 =  42 MHz   (sınır 42)
PCLK2 = HCLK / APB2     168 / 2 =  84 MHz   (sınır 84)
```

### 9.3 ×2 kuralı: zamanlayıcı saati

APB bölücüsü 1 ise zamanlayıcılar PCLK ile, değilse <b>2 × PCLK</b> ile çalışır. 168 MHz ayarında:

| Bus | PCLK | Bölücü | Zamanlayıcı saati |
|---|---|---|---|
| APB1 (TIM2–7, 12–14) | 42 MHz | /4 | <b>84 MHz</b> |
| APB2 (TIM1, 8–11) | 84 MHz | /2 | <b>168 MHz</b> |

PSC/ARR hesabını PCLK1 ile yaparsan zamanlayıcı iki kat hızlı çalışır. `rcc_timer_clock_from_regs(RCC->CFGR, RCC->PLLCFGR, RCC_BUS_APB1)` doğrudan 84 000 000 döndürür.

### 9.4 Çevre biriminin giriş saati

UART baud hızı, SPI bölücüsü, I2C zamanlaması hep birimin bus saatinden hesaplanır:

```c
rcc_clocks_t clk;
rcc_get_clocks(&clk);
uint32_t f = rcc_periph_clock(RCC_USART2, &clk);    /* APB1: 42 000 000 */
uint32_t brr = (f + 115200u / 2u) / 115200u;        /* 16x oversampling: USARTDIV × 16 */
```

USART1 APB2'de olduğu için aynı kod 84 MHz ile hesaplar. Bus'ı elle yazmak yerine sorarsın; birim değişirse hesap da doğru kalır.

### 9.5 Flash bekleme durumları (LATENCY)

Flash 168 MHz'de okunamaz. Çekirdek hızlandıkça her okumada bekleme durumu (wait state) eklenir:

| HCLK (2.7–3.6 V) | LATENCY |
|---|---|
| 0–30 MHz | 0 WS |
| 30–60 MHz | 1 WS |
| 60–90 MHz | 2 WS |
| 90–120 MHz | 3 WS |
| 120–150 MHz | 4 WS |
| 150–168 MHz | 5 WS |

Kural: `LATENCY = (HCLK − 1) / 30 MHz`. Kitapta `rcc_flash_latency()`. Kaybı ART hızlandırıcısı kapatır: `FLASH_ACR` PRFTEN (önden okuma), ICEN (komut önbelleği), DCEN (veri önbelleği). Besleme 2.7 V'tan düşükse tablo değişir; 1.8 V'ta 168 MHz için 7 WS gerekir.

<sub>Kaynak: RM0090 Rev 22, Bölüm 3.5.1, Table 11 "Number of wait states according to CPU clock (HCLK) frequency", s. 81</sub>

### 9.6 Voltaj ölçeği (VOS)

`PWR_CR` bit 14 (VOS): 1 = Scale 1, 0 = Scale 2. STM32F407'de <b>reset değeri zaten Scale 1'dir</b>; 168 MHz için ayrıca bir şey yazman gerekmez. Bazı rehberler (F446, F429 için yazılmış olanlar) PWR saatini açıp VOS'u ayarlar. Bu, o çiplerde çok seviyeli VOS ve over-drive olduğu içindir. F407'de zararı yok ama gerekli de değil.

<sub>Kaynak: RM0090 Rev 22, Bölüm 5.4.1 "PWR power control register (PWR_CR)", s. 141</sub>

---

## 10. Adım Adım: 168 MHz'e Geçiş

Bütün kaynaklarda sıra aynıdır. Ana fikir: <b>yeni saat hazır olmadan ona geçme, Flash hazır olmadan hızlanma.</b>

| # | İş | Register | Bekle |
|---|---|---|---|
| 1 | HSE'yi aç | `RCC_CR` HSEON = 1 | HSERDY = 1 (süre sınırıyla) |
| 2 | PLL'i kapat (SYSCLK PLL'deyse önce HSI'a geç) | `RCC_CR` PLLON = 0 | PLLRDY = 0 |
| 3 | PLL'i yapılandır | `RCC_PLLCFGR` = M, N, P, Q, PLLSRC | — |
| 4 | PLL'i aç | `RCC_CR` PLLON = 1 | PLLRDY = 1 |
| 5 | Flash'ı hazırla | `FLASH_ACR` LATENCY = 5, PRFTEN, ICEN, DCEN | LATENCY'yi geri oku |
| 6 | Bus bölücüleri | `RCC_CFGR` HPRE = /1, PPRE1 = /4, PPRE2 = /2 | — |
| 7 | Saat kaynağını değiştir | `RCC_CFGR` SW = 10 | SWS = 10 |

`bm.h` ile yazılmış kısa hali (kitaptaki `rcc_init()` aynı işi her ayar için yapar):

```c
bm_status_t clock_168mhz(void)
{
    bm_set(&RCC->CR, RCC_CR_HSEON_Msk);                                   /* 1. HSEON */
    BM_CHECK(bm_wait_set(&RCC->CR, RCC_CR_HSERDY_Msk, BM_TIMEOUT_LOOPS) == BM_OK, BM_ETIMEOUT);

    bm_clear(&RCC->CR, RCC_CR_PLLON_Msk);                                 /* 2. PLL kapalı */
    BM_CHECK(bm_wait_clear(&RCC->CR, RCC_CR_PLLRDY_Msk, BM_TIMEOUT_LOOPS) == BM_OK, BM_ETIMEOUT);

    RCC->PLLCFGR = (4u << RCC_PLLCFGR_PLLM_Pos)                           /* 3. M = 4  */
                 | (168u << RCC_PLLCFGR_PLLN_Pos)                         /*    N = 168 */
                 | (0u << RCC_PLLCFGR_PLLP_Pos)                           /*    P = /2  */
                 | RCC_PLLCFGR_PLLSRC_Msk                                 /*    HSE     */
                 | (7u << RCC_PLLCFGR_PLLQ_Pos);                          /*    Q = 7   */

    bm_set(&RCC->CR, RCC_CR_PLLON_Msk);                                   /* 4. PLLON */
    BM_CHECK(bm_wait_set(&RCC->CR, RCC_CR_PLLRDY_Msk, BM_TIMEOUT_LOOPS) == BM_OK, BM_ETIMEOUT);

    FLASH->ACR = (5u << FLASH_ACR_LATENCY_Pos)                            /* 5. 5 WS + ART */
               | FLASH_ACR_PRFTEN_Msk | FLASH_ACR_ICEN_Msk | FLASH_ACR_DCEN_Msk;
    BM_CHECK(bm_field_get(FLASH->ACR, FLASH_ACR_LATENCY_Msk, 0u) == 5u, BM_EBUSY);

    bm_field_write(&RCC->CFGR, RCC_CFGR_HPRE_Msk,  RCC_CFGR_HPRE_Pos,  0x0u);  /* 6. AHB /1  */
    bm_field_write(&RCC->CFGR, RCC_CFGR_PPRE1_Msk, RCC_CFGR_PPRE1_Pos, 0x5u);  /*    APB1 /4 */
    bm_field_write(&RCC->CFGR, RCC_CFGR_PPRE2_Msk, RCC_CFGR_PPRE2_Pos, 0x4u);  /*    APB2 /2 */

    bm_field_write(&RCC->CFGR, RCC_CFGR_SW_Msk, RCC_CFGR_SW_Pos, RCC_CFGR_SW_PLL);  /* 7. SW */
    return bm_wait(&RCC->CFGR, RCC_CFGR_SWS_Msk,
                   RCC_CFGR_SW_PLL << RCC_CFGR_SWS_Pos, BM_TIMEOUT_LOOPS);
}
```

### 10.1 Yavaşlarken sıra tersine döner

168 MHz'den 16 MHz'e inerken:

1. Önce SW'yi değiştir ve SWS'yi bekle.
2. <b>Sonra</b> Flash bekleme durumunu azalt. Önce azaltırsan çekirdek 168 MHz'de 0 WS ile Flash okur ve çöker.
3. Bus bölücülerini küçültmek (ör. APB1 /4 → /1) de yeni saate geçtikten sonra yapılmalı. Geçişten önce yaparsan PCLK1 kısa bir süre 168 MHz olur. ST'nin HAL'i bu yüzden geçişten önce APB bölücülerini en büyük değere (/16) çeker, geçişten sonra gerçek değeri yazar.

> [!WARNING]
> Kitaptaki `rcc_init()` hızlanırken doğru sırayı izler. Ama yavaşlarken bölücüleri SW'den <b>önce</b> yazar. 168 MHz'den 16 MHz'e /1 bölücüyle inerken APB1 birkaç çevrim boyunca sınırın üstünde çalışır. Pratikte genellikle sorun çıkmaz ama belgeye aykırıdır. Proje 2 (`clock_switch`) bu geçişi yapar; düzeltme 13. bölümde.

---

## 11. RCC'nin Diğer İşleri

### 11.1 Çevre birimi saati: aç, kapat, resetle

```c
rcc_enable(RCC_USART2);    /* APB1ENR bit 17 = 1, sonra geri okuma (errata 2.2.13) */
rcc_reset(RCC_USART2);     /* APB1RSTR bit 17: 1 sonra 0. Bütün register'lar reset değerine döner */
rcc_disable(RCC_USART2);   /* saat kesilir: güç azalır, register'lar korunur */
rcc_is_enabled(RCC_USART2);/* yardımcı: saat açık mı? Hata ayıklarken ilk soru */
```

<b>Reset ne zaman?</b> Sürücü `init` başında birimi bilinen bir duruma getirmek istediğinde ve bir birim kilitlendiğinde (ör. I2C'de BUSY bayrağı takılı kaldıysa).

### 11.2 Reset sebebi

Saha cihazında "neden yeniden başladı?" sorusunun cevabı `RCC_CSR`'dedir. Açılışta bir kez oku, kaydet, sil:

```c
uint32_t flags = rcc_reset_flags_take();    /* CSR & 0xFE000000, sonra RMVF = 1 */
rcc_reset_t r  = rcc_reset_cause(flags);    /* saf fonksiyon */
/* r == RCC_RESET_IWDG ise: watchdog yedi, bir görev kilitlenmiş */
```

Host testinin gerçek çıktısı:

```text
RCC_CSR = 0x0E000000  ->  POR
RCC_CSR = 0x04000000  ->  PIN
RCC_CSR = 0x14000000  ->  SOFTWARE
RCC_CSR = 0x24000000  ->  IWDG
RCC_CSR = 0x02000000  ->  BOR
```

### 11.3 MCO: saati dışarı çıkarmak

LED'in yanıp sönmesi sadece kodun çalıştığını gösterir, frekansı göstermez. Saati görmek için MCO pinine osiloskop ya da frekansmetre bağlarsın:

```c
rcc_mco1(RCC_MCO1_HSE, 1u);     /* PA8 = 8 MHz: kristal çalışıyor mu? */
rcc_mco1(RCC_MCO1_PLL, 4u);     /* PA8 = 168 / 4 = 42 MHz */
rcc_mco2_sysclk(4u);            /* kitaptaki sürücü: PC9 = SYSCLK / 4 */
```

Bölücüyü kullan. GPIO'nun çok yüksek hız ayarı bile 100 MHz'lik bir sinyali temiz çıkaramaz; ölçü aletin de çoğu zaman bu hızı göremez.

### 11.4 CSS: kristal bozulursa

`CSSON = 1` iken HSE durursa donanım şunları yapar: HSE'yi kapatır, HSE PLL'in kaynağıysa PLL'i de kapatır, SYSCLK'i HSI'a geçirir ve NMI üretir. NMI içinde CSSC = 1 yazılmazsa NMI sürekli tekrar gelir.

```c
void NMI_Handler(void)
{
    if (rcc_css_nmi()) {        /* CSSF varsa CSSC = 1 */
        /* artık HSI 16 MHz'teyiz: hataları kaydet, güvenli moda geç ya da PLL'i HSI'dan kur */
    }
}
```

### 11.5 LSI ve LSE

```c
rcc_lsi_on();                   /* IWDG ve RTC için ~32 kHz */
if (rcc_lse_on(false) != BM_OK) {
    /* MB997'de X3 takılı değil: buraya gelirsin. RTC'yi LSI ile kur. */
}
```

### 11.6 Güç: kullanmadığın saati aç(ma)

Her açık saat akım çeker. Resetten sonra AHB1ENR'de sadece CCMDATARAMEN açıktır. Kural: sadece kullandığın birimin saatini aç, işin bitince kapat. Uyku modunda (WFI) çalışmaya devam etmesi gerekmeyenlerin `LPENR` bitini 0 yap.

---

## 12. Yardımcı Kod

### 12.1 Dosyalar

| Dosya | İçerik |
|---|---|
| `notes/common/bm.h` | Ortak bare-metal yardımcıları (1.7) |
| `notes/01_rcc/code/rcc_helper.h` | API |
| `notes/01_rcc/code/rcc_helper_calc.c` | Donanıma dokunmayan hesaplar (host'ta test edilir) |
| `notes/01_rcc/code/rcc_helper.c` | Register'a dokunanlar |
| `notes/01_rcc/code/test/rcc_helper_test.c` | Host testleri |
| `notes/01_rcc/code/examples/reset_cause/` | Proje 1 |
| `notes/01_rcc/code/examples/clock_switch/` | Proje 2 |

Yardımcılar kitabın sürücüsünü (`code/drivers/rcc.{h,c}`, `rcc_calc.c`) <b>değiştirmez</b>, üstüne ekler.

### 12.2 API

| Fonksiyon | Donanım | İş |
|---|---|---|
| `rcc_pll_find(in, hedef, &pll)` | Hayır | Hedef SYSCLK için M, N, P, Q. Ulaşılamazsa `BM_EINVAL`. |
| `rcc_periph_bus(p)` | Hayır | `RCC_BUS_AHB1` … `RCC_BUS_APB2` |
| `rcc_periph_clock(p, &clk)` | Hayır | Birimin giriş saati (HCLK, PCLK1 ya da PCLK2) |
| `rcc_timer_clock(pclk, div)` | Hayır | ×2 kuralı |
| `rcc_timer_clock_from_regs(cfgr, pllcfgr, bus)` | Hayır | Register değerinden zamanlayıcı saati |
| `rcc_reset_cause(csr)` / `rcc_reset_name(r)` | Hayır | Reset sebebi ve adı |
| `rcc_reset_flags_take()` | Evet | CSR'yi oku, RMVF ile sil |
| `rcc_is_enabled(p)` | Evet | Saat biti açık mı? |
| `rcc_lsi_on()` / `rcc_lse_on(bypass)` | Evet | Düşük hızlı osilatörler |
| `rcc_mco1(kaynak, böl)` | Evet | PA8'e saat çıkışı |
| `rcc_css_on()` / `rcc_css_nmi()` | Evet | Clock Security System |
| `rcc_snapshot(&s)` | Evet | RCC ve FLASH_ACR'nin kopyası (GDB'de `p/x snap`) |

### 12.3 Derleme ve test

```bash
cd notes/01_rcc/code
mingw32-make test               # host: gcc ile derle, çalıştır
mingw32-make all                # test + iki örnek .elf
mingw32-make flash APP=clock_switch
```

```text
Tüm testler geçti (0 hata)
arm-none-eabi-size reset_cause.elf
   text    data     bss     dec     hex filename
   1244       0      48    1292     50c reset_cause.elf
arm-none-eabi-size clock_switch.elf
   text    data     bss     dec     hex filename
   2872       0      24    2896     b50 clock_switch.elf
```

> [!NOTE]
> İlk denemede `rcc_pll_find()` 64 bit çarpım kullanıyordu. Host'ta sorunsuz derlendi; kartta ise bağlayıcı `__aeabi_uldivmod` bulamadı. Cortex-M4'te 64 bit bölme komutu yoktur, derleyici libgcc'deki fonksiyonu çağırır; `-nostdlib` ile o da bağlanmaz. Çözüm: SYSCLK ≤ 168 MHz ve P ≤ 8 olduğundan VCO 32 bit'e sığar. Bare-metal'de "bu işlem hangi komuta dönüşüyor?" sorusunu her zaman sor.

---

## 13. Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Register'a yazıyorum, GDB'de hep 0 görünüyor | Birimin saati kapalı | `rcc_enable()`; `rcc_is_enabled()` ile bak |
| Saat açtıktan hemen sonraki ilk yazma kayboluyor | Errata 2.2.13: saat geç oturuyor | ENR'yi geri oku ya da `DSB` |
| Program HSE beklerken donuyor | Kristal yok, lehim sorunu, `HSEBYP` yanlış | Süre sınırlı bekle, hata kodu dön, HSI ile devam et |
| PLL'e geçince HardFault ya da rastgele çökme | Flash bekleme durumu az | LATENCY'yi geçişten önce artır |
| 168 MHz'den yavaşlayınca çöküyor | LATENCY geçişten önce azaltılmış | Önce SW, sonra LATENCY |
| UART baud yanlış, karakterler bozuk | PCLK1 yerine PCLK2 (ya da tersi) ile hesap; HSI sapması | `rcc_periph_clock()`; hassas iş için HSE |
| Zamanlayıcı beklenenden iki kat hızlı | ×2 kuralı unutulmuş | `rcc_timer_clock()` |
| Saat 168 değil başka bir değer | PLLP kodu yanlış (P=2 için 00 yazılır, 2 değil) | Kod = P/2 − 1 |
| PLLCFGR'ye yazılan değer tutmuyor | PLL açıkken yazılmış | Önce PLLON = 0, PLLRDY = 0 bekle |
| PLLSRC HSE seçilmesine rağmen HSI'dan çalışıyor | `2u << 22` gibi yanlış kaydırma (bit 23'e yazılır) | `1u << 22` ya da `RCC_PLLCFGR_PLLSRC_Msk` |
| AHB bölücüsü beklenmedik | HPRE alanının tek biti temizlenmiş | Bütün alanı (bit 7:4) temizle: `bm_field_write` |
| USB enumerate olmuyor | VCO / Q tam 48 MHz değil | `rcc_pll_find()`'ın `usb_hz` değerine bak |
| Reset sebebi hep POR görünüyor | Bayraklar hiç silinmemiş, birikmiş | Okuduktan sonra RMVF = 1 |
| NMI'den çıkılmıyor | CSS bayrağı silinmemiş | NMI'de CSSC = 1 |
| RTC/BDCR'ye yazılan değer tutmuyor | Yedek alan yazma korumalı | PWREN = 1, `PWR_CR` DBP = 1 |
| 64 bit hesap kartta bağlanmıyor (`__aeabi_uldivmod`) | `-nostdlib` ile libgcc yok | 32 bit'e sığdır ya da `-lgcc` ekle |

---

## 14. Sorular

### 14.1 Teorik sorular

1. Resetten sonra SYSCLK hangi kaynaktan ve kaç MHz'tir? Neden ST bunu seçmiştir?
2. HSI ile HSE'yi doğruluk, kalkış süresi ve maliyet açısından karşılaştır.
3. `HSEBYP` ne zaman 1 yapılır? MB997'de HSE'nin olası iki kaynağı nedir?
4. PLL'in M bölücüsü neden VCO girişini 1–2 MHz aralığına getirmek zorundadır? 2 MHz neden önerilir?
5. 8 MHz HSE ile 168 MHz SYSCLK ve 48 MHz USB saati için M, N, P, Q'yu hesapla.
6. HCLK 168 MHz iken APB1 ve APB2 bölücülerini neden /4 ve /2 seçeriz? TIM2 ve TIM1 kaç MHz ile sayar?
7. Flash LATENCY değeri ne işe yarar? 120 MHz için kaç olmalı? Hızlanırken ve yavaşlarken hangi sırayla değiştirilir?
8. `SW` ile `SWS` arasındaki fark nedir? Neden SWS beklenir?
9. `RCC_AHB1ENR`, `RCC_AHB1RSTR` ve `RCC_AHB1LPENR`'nin 3. bitleri neyi kontrol eder?
10. Açılışta `RCC_CSR = 0x0E00 0000` okundu. Hangi bayraklar 1? Sebep nedir? Bayrakları silmezsen ne olur?
11. CSS bir HSE arızasında hangi adımları otomatik yapar? Yazılımın yapması gereken tek zorunlu iş nedir?
12. Errata 2.2.13'ün anlattığı sorun nedir? İki çözümü nedir?
13. `RCC->CFGR |= (4u << 10);` satırı neden her zaman APB1 /2 yapmaz?
14. `RCC_BDCR` neden her register gibi doğrudan yazılamaz?

### 14.2 Kodlama soruları

<b>K1.</b> `RCC_CFGR` değerini alıp HCLK bölücüsünü (1, 2, 4 … 512) döndüren `uint32_t hpre_to_div(uint32_t cfgr)` yaz. /32'nin olmadığını unutma.

<b>Çözüm:</b>

```c
uint32_t hpre_to_div(uint32_t cfgr)
{
    static const uint16_t div[8] = { 2u, 4u, 8u, 16u, 64u, 128u, 256u, 512u };
    uint32_t hpre = bm_field_get(cfgr, RCC_CFGR_HPRE_Msk, RCC_CFGR_HPRE_Pos);
    return (hpre & 0x8u) ? div[hpre & 0x7u] : 1u;   /* 0xxx: bölme yok */
}
```

Tablo ile çözmek döngüden hem kısa hem doğrudur; /32 boşluğu tabloda kendiliğinden atlanır.

<b>K2.</b> `bool rcc_hse_works(void)`: HSE'yi açsın, en çok ~50 ms beklesin, hazır olmazsa HSE'yi kapatıp `false` döndürsün. SYSCLK'e dokunmasın.

<b>Çözüm:</b>

```c
bool rcc_hse_works(void)
{
    bm_set(&RCC->CR, RCC_CR_HSEON_Msk);                           /* HSEON = 1 */
    if (bm_wait_set(&RCC->CR, RCC_CR_HSERDY_Msk, 160000u) == BM_OK) {
        return true;                                              /* kristal salınıyor */
    }
    bm_clear(&RCC->CR, RCC_CR_HSEON_Msk);                         /* kapat: akım çekmesin */
    return false;
}
```

Döngü sayısı HSI 16 MHz'e göre seçildi. Daha kesin süre için SysTick kullanılır; ama saat henüz kurulmadığı için tur sayısıyla bekleme burada kabul edilebilir.

<b>K3.</b> Bir dizi çevre birimini tek çağrıda açan `void rcc_enable_list(const rcc_periph_t *list, size_t n)` yaz. Aynı bus'taki bitleri tek yazmada birleştir.

<b>Çözüm:</b>

```c
void rcc_enable_list(const rcc_periph_t *list, size_t n)
{
    uint32_t mask[4] = { 0 };
    volatile uint32_t *const enr[4] = { &RCC->AHB1ENR, &RCC->AHB2ENR,
                                        &RCC->APB1ENR, &RCC->APB2ENR };
    for (size_t i = 0; i < n; i++) {
        mask[(uint32_t)list[i] / 32u] |= BM_BIT((uint32_t)list[i] % 32u);
    }
    for (uint32_t b = 0; b < 4u; b++) {
        if (mask[b] != 0u) {
            bm_set(enr[b], mask[b]);        /* bus başına tek RMW */
            (void)*enr[b];                  /* errata 2.2.13 */
        }
    }
}
```

<b>K4.</b> `rcc_pll_find()`'ı kullanarak 8 MHz HSE ile 1 MHz adımlarla 24–168 MHz arasında <b>USB'ye uygun</b> (tam 48 MHz) bütün SYSCLK değerlerini listeleyen bir host programı yaz.

<b>Çözüm:</b>

```c
for (uint32_t mhz = 24u; mhz <= 168u; mhz++) {
    rcc_pll_t p;
    if (rcc_pll_find(8000000u, mhz * 1000000u, &p) == BM_OK && p.usb_hz == 48000000u) {
        printf("%3lu MHz  M=%lu N=%lu P=%lu Q=%lu\n", (unsigned long)mhz,
               (unsigned long)p.m, (unsigned long)p.n, (unsigned long)p.p, (unsigned long)p.q);
    }
}
```

Gerçek çıktı 18 değer verir: 24 30 32 36 40 42 48 54 56 60 64 72 84 96 108 120 144 168. Sebep: VCO hem P'nin hem de 48 MHz × Q'nun katı olmalı.

<b>K5.</b> HSE çalışmazsa PLL'i HSI'dan kurarak yine 168 MHz'e çıkan `rcc_status_t clock_init_fallback(void)` yaz. Hangi kaynağın kullanıldığını bir global değişkende sakla.

<b>Çözüm:</b>

```c
rcc_pllsrc_t clock_source;

rcc_status_t clock_init_fallback(void)
{
    rcc_config_t cfg = RCC_CONFIG_168MHZ;           /* HSE, M=4 */
    if (rcc_init(&cfg) == RCC_OK) {
        clock_source = RCC_PLLSRC_HSE;
        return RCC_OK;
    }
    rcc_pll_t p;
    if (rcc_pll_find(RCC_HSI_HZ, 168000000u, &p) != BM_OK) {
        return RCC_ERR_CONFIG;
    }
    cfg.pll_src = RCC_PLLSRC_HSI;
    cfg.pll_m = p.m;                                /* 8 */
    cfg.pll_n = p.n;
    cfg.pll_p = p.p;
    cfg.pll_q = p.q;
    clock_source = RCC_PLLSRC_HSI;
    return rcc_init(&cfg);
}
```

<b>K6.</b> Bölüm 10.1'deki sorunu düzelt: yavaşlarken APB bölücülerini önce /16'ya çeken, SWS'yi bekledikten sonra gerçek bölücüleri yazan bir `rcc_switch_safe(rcc_sysclk_t sw, uint32_t ppre1, uint32_t ppre2)` yaz (ppre değerleri register kodu).

<b>Çözüm:</b>

```c
bm_status_t rcc_switch_safe(rcc_sysclk_t sw, uint32_t ppre1, uint32_t ppre2)
{
    bm_field_write(&RCC->CFGR, RCC_CFGR_PPRE1_Msk, RCC_CFGR_PPRE1_Pos, 0x7u);  /* /16 */
    bm_field_write(&RCC->CFGR, RCC_CFGR_PPRE2_Msk, RCC_CFGR_PPRE2_Pos, 0x7u);  /* /16 */

    bm_field_write(&RCC->CFGR, RCC_CFGR_SW_Msk, RCC_CFGR_SW_Pos, (uint32_t)sw);
    BM_CHECK(bm_wait(&RCC->CFGR, RCC_CFGR_SWS_Msk, (uint32_t)sw << RCC_CFGR_SWS_Pos,
                     BM_TIMEOUT_LOOPS) == BM_OK, BM_ETIMEOUT);

    bm_field_write(&RCC->CFGR, RCC_CFGR_PPRE1_Msk, RCC_CFGR_PPRE1_Pos, ppre1);
    bm_field_write(&RCC->CFGR, RCC_CFGR_PPRE2_Msk, RCC_CFGR_PPRE2_Pos, ppre2);
    return BM_OK;
}
```

Flash LATENCY'yi ayrıca yönet: hızlanırken bu fonksiyondan önce artır, yavaşlarken sonra azalt.

### 14.3 Mülakat soruları

<b>M1. "Bir çevre birimine yazıyorsun ama hiçbir şey olmuyor. İlk neye bakarsın?"</b>

<b>İdeal cevap:</b> RCC'de birimin saat biti açık mı? Saati kapalı birim yazmaları yok sayar, okumada 0 döner. Sonra: doğru bus/bit mi (USART1 APB2, USART2 APB1), birim reset tutuluyor mu (RSTR), errata 2.2.13 gecikmesi, pin AF ayarı.
<b>Sık yapılan hata:</b> Doğrudan koda ya da kesme önceliğine dalmak.
<b>Mülakatçı neyi ölçüyor?</b> Sistemli hata ayıklama ve STM32'de saat kapılamanın bilinmesi.

<b>M2. "STM32'yi 168 MHz'e çıkarmanın adımlarını sırasıyla anlat."</b>

<b>İdeal cevap:</b> HSE aç, HSERDY bekle; PLL kapalıyken M=4, N=168, P=2, Q=7, kaynak HSE yaz; PLL aç, PLLRDY bekle; Flash LATENCY=5 ve önbellekleri aç; AHB /1, APB1 /4, APB2 /2; SW=PLL, SWS bekle. Her beklemede süre sınırı.
<b>Sık yapılan hata:</b> Flash LATENCY'yi unutmak ya da SW'den sonra ayarlamak. Beklemeleri sonsuz döngüyle yazmak.
<b>Mülakatçı neyi ölçüyor?</b> Sıralamanın sebebini bilip bilmediğin: "yeni saat hazır olmadan geçme, Flash hazır olmadan hızlanma".

<b>M3. "TIM2'yi 1 kHz kesme için ayarladın ama 2 kHz geliyor. Neden?"</b>

<b>İdeal cevap:</b> APB1 bölücüsü 1 değilse zamanlayıcı saati 2 × PCLK1'dir. 168 MHz ayarında PCLK1 42 MHz ama TIM2 84 MHz ile sayar. Hesap 42 MHz ile yapılmış.
<b>Sık yapılan hata:</b> PSC'nin +1'ini (PSC + 1 ile böler) bununla karıştırmak.

<b>M4. "Sahadaki cihaz ara sıra yeniden başlıyor. Yazılımdan sebebini nasıl anlarsın?"</b>

<b>İdeal cevap:</b> Açılışta `RCC_CSR`'yi oku, bayrakları (IWDG, WWDG, SFT, POR, BOR, PIN, LPWR) kalıcı bir yere (backup register, Flash log, UART) yaz, RMVF ile sil. Bayraklar birlikte gelir (POR+BOR+PIN), en belirleyiciden yorumla. IWDG ise kilitlenen görevi ara; BOR ise beslemeyi ölç. HardFault'ta registerları da kaydet.
<b>Sık yapılan hata:</b> Bayrakları silmemek; birikince her reset POR gibi görünür. Ya da sadece PINRSTF'e bakıp "biri butona bastı" demek.
<b>Mülakatçı neyi ölçüyor?</b> Saha deneyimi ve teşhis kültürü.

<b>M5. "HSI varken neden HSE kullanırız?"</b>

<b>İdeal cevap:</b> HSI RC'dir; 25 °C'de ±%1, sıcaklıkla ±%4'e kadar sapar. UART (±%2–3 tolerans), USB (±%0.25), CAN ve hassas zamanlama için yetmez. Kristal ppm seviyesindedir. Bedeli: maliyet, kart alanı, kalkış süresi ve arıza ihtimali (CSS bu yüzden var).
<b>Sık yapılan hata:</b> "HSE daha hızlıdır" demek. Hız PLL'den gelir; fark doğruluktadır.

<b>M6. "Bir alanı `|=` ile yazmanın sakıncası ne? Read-modify-write'ın başka riski var mı?"</b>

<b>İdeal cevap:</b> `|=` sadece 1 ekler; alandaki eski 1'leri silmez. Doğrusu: temizle ve yaz. RMW'nin başka riski de var: kesme, okuma ile yazma arasında aynı register'ı değiştirirse o değişiklik kaybolur. Çözüm: kritik bölge ya da atomik register (GPIO BSRR gibi).
<b>Mülakatçı neyi ölçüyor?</b> Bit işlemleri ve eşzamanlılık farkındalığı.

<b>M7. "Pil ile çalışan bir cihazda RCC tarafında güç için ne yaparsın?"</b>

<b>İdeal cevap:</b> Kullanılmayan birimlerin saatini kapatırım (ENR), uykuda gerekmeyenlerin LPENR bitini sıfırlarım. İşe yetecek en düşük SYSCLK'i ve büyük AHB/APB bölücüleri seçerim. Gerekirse VOS Scale 2'ye inerim. PLL'i kapatıp HSI ile çalışırım, aktif işi kısa sürede bitirip uyurum (race-to-sleep). Uyanma süresine HSE/PLL kalkış süresini eklerim.

<b>M8 (canlı kodlama). "Bir register'ın width bitlik bir alanını yazan güvenli bir fonksiyon yaz. Kenar durumları neler?"</b>

<b>İdeal cevap:</b>

```c
bm_status_t field_write(volatile uint32_t *reg, uint32_t pos, uint32_t width, uint32_t val)
{
    BM_CHECK(width >= 1u && width <= 32u && pos + width <= 32u, BM_EINVAL);
    uint32_t mask = BM_MASK(width, pos);
    BM_CHECK(val <= (mask >> pos), BM_EINVAL);      /* değer alana sığmalı */
    *reg = (*reg & ~mask) | (val << pos);
    return BM_OK;
}
```

Kenar durumları: `width = 32` iken `1u << 32` tanımsız davranıştır (`BM_MASK` bunu ayrıca ele alır); `pos + width > 32`; değerin alana sığmaması (sessizce kesmek yerine hata dön); `volatile` okuma bir kez yapılmalı; kesmeyle yarış (M6). Karmaşıklık O(1).
<b>Sık yapılan hata:</b> `(1 << width) - 1` yazmak: `1` işaretli `int`tir, width = 31'de taşar.

---

## 15. Projeler

### Proje 1 — Reset sebebi göstergesi (kodu hazır)

<b>Gereksinim:</b> Kart açılınca reset sebebini LED ile gösterir. Yeşil POR, turuncu PIN (siyah RESET butonu), kırmızı yazılım reseti, mavi diğerleri (watchdog). Mavi butona basınca yazılım reseti atar.

<b>Kod:</b> `notes/01_rcc/code/examples/reset_cause/main.c`. `rcc_reset_flags_take()`, `rcc_reset_cause()`, `rcc_snapshot()` ve `SCB_AIRCR` SYSRESETREQ kullanır.

<b>Test:</b>

1. USB'yi çıkar ve tak: yeşil.
2. Siyah RESET butonuna bas: turuncu.
3. Mavi butona bas: kırmızı.
4. GDB'de `p cause` ve `p/x snap` ile CSR'yi gör.

<b>Geliştir:</b> IWDG'yi aç ve beslemeyi bırak (ileride watchdog bölümünde); mavi LED yanmalı.

### Proje 2 — Çalışırken saat değiştirme (kodu hazır)

<b>Gereksinim:</b> Mavi butona her basışta HSI 16 → HSE 8 → PLL 84 → PLL 168 → HSI 16 sırasıyla geçer. Yeşil LED sabit sayılı bir döngüyle yanıp söner, yani hızı saatle değişir. PC9'dan SYSCLK/4 çıkar. PLL ayarları `rcc_pll_find()` ile hesaplanır; bus bölücüleri sınırlara göre otomatik seçilir. Hata olursa kırmızı LED yanar.

<b>Kod:</b> `notes/01_rcc/code/examples/clock_switch/main.c`

<b>Test:</b> Osiloskopla PC9'u ölç: 4, 2, 21, 42 MHz görmelisin. GDB'de `p now` ile hesaplanan frekansları karşılaştır.

<b>Geliştir:</b> K6'daki `rcc_switch_safe()` ile geçişi belgeye uygun hale getir.

### Proje 3 — HSI'ı HSE'ye göre kalibre et

<b>Gereksinim:</b> HSI'ın gerçek frekansını HSE'ye göre ölç ve `HSITRIM` ile düzelt.

<b>İpuçları:</b>
- SYSCLK = HSE (8 MHz) yap. MCO1'e HSI'ı ver (PA8).
- PA8'i bir zamanlayıcının input capture girişine bağla (ya da ölçü aletiyle oku). Zamanlayıcı bölümünden sonra tamamen yazılımla yapılabilir.
- `HSITRIM` 5 bittir (0..31, reset değeri 16). DS8626 Table 34 bir adımın en çok %1 olduğunu söyler; gerçek adımı ölçerek bul. Hata en az olana kadar artır/azalt.
- Sonucu oda sıcaklığında ve elinle ısıttığın çipte karşılaştır.

<b>Kabul ölçütü:</b> HSI hatası ±%0.5'in altında.

### Proje 4 — Güvenli açılış ve saat sağlığı monitörü

<b>Gereksinim:</b> Açılışta HSE'yi dene (K2). Çalışıyorsa PLL'i HSE'den, çalışmıyorsa HSI'dan kur (K5). CSS'i aç. NMI'de CSS gelirse PLL'i HSI'dan yeniden kur ve bir hata sayacını artır. LED'lerle durum: yeşil HSE-PLL, turuncu HSI-PLL, kırmızı CSS olayı oldu.

<b>İpuçları:</b> HSE arızasını MB997'de denemek zor; X2 kristalinin bir ucunu kısa süre GND'ye değdirmek tehlikelidir. Bunun yerine `HSEBYP` = 1 yapıp PH0'a harici sinyal ver ve sinyali kes. CSS sadece HSE hazır olduktan sonra devreye girer.

### Proje 5 — Derleme anında saat ayarı denetimi

<b>Gereksinim:</b> PLL değerlerini `#define` ile veren bir `clock_config.h` yaz. Ayar geçersizse kod derlenmesin.

<b>İpuçları:</b>

```c
#define HSE_HZ   8000000u
#define PLL_M    4u
#define PLL_N    168u
#define PLL_P    2u
#define PLL_Q    7u
#define VCO_IN   (HSE_HZ / PLL_M)
#define VCO      (VCO_IN * PLL_N)
_Static_assert(VCO_IN >= 1000000u && VCO_IN <= 2000000u, "PLL girişi 1..2 MHz olmalı");
_Static_assert(VCO >= 100000000u && VCO <= 432000000u, "VCO 100..432 MHz olmalı");
_Static_assert(VCO / PLL_P <= 168000000u, "SYSCLK en çok 168 MHz");
_Static_assert(VCO % PLL_Q == 0u && VCO / PLL_Q == 48000000u, "USB için 48 MHz gerekli");
```

Sonra APB sınırlarını ve Flash LATENCY'yi de derleme anında hesapla. Değerleri bozarak her `_Static_assert`'in tetiklendiğini göster.

---

## 16. Cevap Anahtarı (14.1)

1. HSI, 16 MHz. Dış bileşen gerektirmez ve hemen kararlı olur; kart kristalsiz de açılır.
2. HSI: ±%1 (25 °C), sıcaklıkla ±%4; kalkışı mikro saniyeler; ücretsiz. HSE: ppm seviyesinde doğru; kalkışı milisaniyeler; kristal ve kondansatör maliyeti, arıza ihtimali.
3. OSC_IN'e kristal değil hazır bir saat sinyali bağlandığında. MB997'de X2 8 MHz kristali (varsayılan) ya da ST-LINK'in (STM32F103) MCO'sundan gelen sabit 8 MHz (UM1472 7.11.1).
4. PLL'in faz karşılaştırıcısı belirli bir giriş aralığında çalışacak şekilde tasarlanmıştır (DS8626: 0.95–2.10 MHz). Giriş yükseldikçe jitter azalır; bu yüzden üst sınıra yakın 2 MHz önerilir.
5. M = 4 (2 MHz), N = 168 (VCO 336), P = 2 (168 MHz), Q = 7 (48 MHz).
6. PCLK1 en çok 42, PCLK2 en çok 84 MHz olabilir: 168/4 = 42, 168/2 = 84. Bölücü 1 olmadığı için zamanlayıcılar ×2: TIM2 84 MHz, TIM1 168 MHz.
7. Flash'tan okumaya eklenen bekleme çevrimi sayısı. 120 MHz için (120−1)/30 = 3 WS. Hızlanırken geçişten önce artırılır; yavaşlarken geçişten sonra azaltılır.
8. SW yazılımın isteğidir, SWS donanımın gerçekte kullandığı kaynaktır. Geçiş anında olmaz; yeni kaynak hazır değilse hiç olmaz. SWS'yi beklemeden saate bağlı işlem yapılmaz.
9. GPIOD'nin saati (GPIODEN), GPIOD'nin reseti (GPIODRST) ve uyku modunda saatinin açık kalması (GPIODLPEN).
10. BORRSTF, PINRSTF, PORRSTF: güç yeni verildi (POR). Silinmezse sonraki resetlerde de POR bayrağı görünür ve gerçek sebep anlaşılmaz.
11. HSE'yi kapatır, HSE PLL kaynağıysa PLL'i (ve PLLI2S'i) kapatır, SYSCLK'i HSI'a alır, TIM1/TIM8 break girişine olay gönderir, NMI üretir. Yazılım NMI içinde CSSC = 1 yazmalıdır; yoksa NMI sürekli tekrarlanır.
12. Saat açma biti yazıldıktan sonra birimin gerçekten saat alması AHB'de 2, APB'de 1 + bölücü çevrim sürebilir; hemen ardından yapılan erişim kaybolabilir. Çözüm: `DSB` ya da yeterli sayıda NOP (pratikte ENR'yi geri okumak).
13. `|=` sadece bit ekler. PPRE1'de önceden 101 (/4) varsa sonuç 101 | 100 = 101 kalır. Önce alan temizlenmelidir.
14. Yedek alan resetten etkilenmez ve yanlışlıkla bozulmasın diye yazma korumalıdır. Önce PWREN = 1, sonra `PWR_CR` DBP = 1 gerekir.

---

## 17. Kaynakça

<b>Resmî belgeler</b> (`sources/datasheets/`, metinleri `sources/text/`):

- RM0090 Rev 22 — STM32F405/415, F407/417, F427/437, F429/439 Reference Manual: Bölüm 3.5 (Flash), 5.4 (PWR_CR), 7 (RCC), Figure 21, Table 11, Table 35
- DS8626 Rev 12 — STM32F405xx/STM32F407xx Datasheet: Table 32 (HSE), 33 (LSE), 34 (HSI), 36 (PLL)
- ES0182 Rev 19 — STM32F40x/41x Errata: 2.2.13 "Delay after an RCC peripheral clock enabling"
- UM1472 Rev 9 — STM32F4DISCOVERY User Manual: 7.11 (saat kaynakları), Table 6 (solder bridge'ler)

<b>Kitap:</b> [Bölüm 14](../../chapters/14_rcc.md) (RCC), [Bölüm 15](../../chapters/15_gpio.md) (sürücü tasarımı), Bölüm 2 ve 13 (startup).

<b>Araştırılan kaynaklar:</b>

- Wikipedia, "Bare machine": https://en.wikipedia.org/wiki/Bare_machine
- cpq, "Bare metal programming guide" (GitHub): https://github.com/cpq/bare-metal-programming-guide
- ControllersTech, "STM32 Clock Setup using Registers": https://controllerstech.com/stm32-clock-setup-using-registers/
- ControllersTech video serisi, "Intro to STM32F4 register based programming": https://videos.controllerstech.com/v/1-intro-to-stm32f4-register-based-programming-clock-setup-led-blinking-no-hal
- FastBit (Udemy), "Mastering Microcontroller and Embedded Driver Development": https://www.udemy.com/course/mastering-microcontroller-with-peripheral-driver-development/
- Udemy, "The STM32 Crash Course: Bare Metal and CMSIS Core": https://www.udemy.com/course/the-stm32-crash-course-bare-metal-and-cmsis-core/
- Memfault Interrupt, "Zero to main()" serisi: https://interrupt.memfault.com/tag/zero-to-main/
- ST Community, "STM32F407 baremetal clock setting not working": https://community.st.com/stm32-mcus-products-25/stm32f407-baremetal-clock-setting-not-working-132193
- mbober1, "STM32 bare-metal templates" (GitHub): https://github.com/mbober1/STM32-bare-metal-templates
