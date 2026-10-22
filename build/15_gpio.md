<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 15 — GPIO Sürücüsü ve Sürücü Tasarımı

> <b>Bu bölümde:</b>
> - GPIO'nun dört yapılandırma register'ını (MODER, OTYPER, OSPEEDR, PUPDR) belgeden okuyacaksın.
> - Push-pull ile open-drain, pull-up ile pull-down arasındaki farkı ve ne zaman hangisinin seçileceğini öğreneceksin.
> - Genel kapsamlı bir sürücünün nasıl tasarlandığını göreceksin: yapılandırma struct'ı, enum'lar, durum kodları, katmanlar.
> - [Bölüm 14](14_rcc.md)'teki saat sürücüsünü bu kurallarla yeniden yazacak, ardından GPIO sürücüsünü yazacaksın.
> - Butonu okuyup sıçramasını (bounce) süzecek, butonla LED modları arasında geçen bir program yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 3](03_reading_datasheets.md) — GPIO'nun iç yapısı ve AF tablosu, [Bölüm 8](08_structs.md) — struct'lar, [Bölüm 14](14_rcc.md) — saat sürücüsü.

---

Kitabın başından beri LED'i `GPIOD->MODER = ...` gibi satırlarla yaktık. Her yeni programda aynı satırları yeniden yazdık; her seferinde bir bit kaydırmayı yanlış yapma riski vardı. Bu bölümde bunu bir kez ve doğru yapan bir <b>sürücü</b> yazacağız. Ama asıl konu GPIO değil, <b>sürücünün nasıl tasarlandığı</b>: Burada koyacağımız kurallar UART, SPI, I2C, zamanlayıcı ve DMA sürücülerinde aynen tekrar edecek.

## 15.1 GPIO'yu Hatırla

GPIO'nun iç yapısını [3.4](03_reading_datasheets.md#34-reference-manualın-anatomisi)'te RM0090 Figure 25 üzerinde gördük. Kısaca:

```text
         ┌─────────── çıkış sürücüsü (P-MOS + N-MOS) ◄── ODR ◄── BSRR
 pin ────┤
         ├─ pull-up / pull-down dirençleri (açılıp kapatılabilir)
         └─────────── giriş (Schmitt trigger) ──► IDR
```

Her portta (A–I) 16 pin var; her pinin ayarı aynı register'ların farklı bitlerindedir. Bir pin için beş soru cevaplanır:

| Soru | Register | Alan genişliği |
|---|---|---|
| Giriş mi, çıkış mı, başka bir birime mi bağlı (AF), analog mu? | `MODER` | 2 bit |
| Çıkış push-pull mu, open-drain mi? | `OTYPER` | 1 bit |
| Çıkışın kenarları ne kadar hızlı? | `OSPEEDR` | 2 bit |
| İç pull-up veya pull-down açık mı? | `PUPDR` | 2 bit |
| AF modundaysa hangi birim? | `AFRL` / `AFRH` | 4 bit |

AF numarasının datasheet'teki tablodan nasıl bulunduğunu [3.2](03_reading_datasheets.md#32-datasheetin-anatomisi)'de, `BSRR`'yi [3.5](03_reading_datasheets.md#35-register-açıklamasını-okumak)'te gördük.

---

## 15.2 Yapılandırma Register'ları

Dört register'ın alan açıklamaları RM0090'de art arda gelir:

![RM0090 8.4.1-8.4.4: MODERy (00 giriş, 01 çıkış, 10 alternate function, 11 analog), OTy (0 push-pull, 1 open-drain), OSPEEDRy (00 düşük, 01 orta, 10 yüksek, 11 çok yüksek hız), PUPDRy (00 yok, 01 pull-up, 10 pull-down, 11 ayrılmış)](../images/gpio/rm_gpio_cfg.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.4.1–8.4.4, s. 283–285</sub>

- ① <b>MODER</b>: `00` giriş (reset durumu), `01` çıkış, `10` alternate function, `11` analog (ADC/DAC pinleri, Bölüm 21).
- ② <b>OTYPER</b>: `0` push-pull (reset durumu), `1` open-drain.
- ③ <b>OSPEEDR</b>: Çıkışın 0'dan 1'e ne kadar hızlı geçtiği.
- ④ <b>PUPDR</b>: `00` dirençsiz (reset durumu), `01` pull-up, `10` pull-down, `11` kullanılmaz.

Her alanın `0` değerinin <b>reset durumu</b> olduğuna dikkat et. Sürücüyü tasarlarken bu gözlemi kullanacağız ([15.4](#154-genel-kapsamlı-sürücü-tasarımı)).

### Push-pull ve open-drain

| | Push-pull | Open-drain |
|---|---|---|
| 1 yazınca | P-MOS pini V<sub>DD</sub>'ye çeker: pin 3 V | Hiçbir transistör açık değil: pin <b>boşta</b> (bir dirençle yukarı çekilmeli) |
| 0 yazınca | N-MOS pini toprağa çeker | N-MOS pini toprağa çeker |
| Kullanım | LED, çoğu dijital çıkış | I2C (Bölüm 25), birden fazla çıkışın aynı hatta bağlandığı durumlar, 5 V'a çekilen hat |

Open-drain'de pin sadece 0'a çekebilir; 1'i dışarıdaki bir pull-up direnci üretir. Bu yüzden iki cihaz aynı hatta çakışmadan bağlanabilir: Biri 0 yazarsa hat 0 olur, kimse kısa devre yapmaz.

### Pull-up ve pull-down

Bir giriş pini hiçbir yere bağlı değilse <b>boşta</b> (floating) kalır: Okunan değer gürültüyle 0 ile 1 arasında rastgele değişir. Butonlu bir girişte bu yüzden pin bir dirençle kararlı bir seviyeye çekilir:

- <b>Pull-up</b>: Pin normalde 1; buton pini toprağa bağlar, basınca 0 okunur.
- <b>Pull-down</b>: Pin normalde 0; buton pini V<sub>DD</sub>'ye bağlar, basınca 1 okunur.

Kartın kullanıcı butonu B1 (PA0) için dirençler kartta var ([1.5](01_introduction.md#15-stm32f4discovery-kartını-tanımak)'teki şematik): 220 kΩ'luk pull-down. İç dirence gerek yok; basılıyken 1 okunur.

### Hız

`OSPEEDR` frekansı değil, kenarın dikliğini seçer. Dik kenar yüksek frekanslı sinyaller (SPI saati, MCO) için gerekir, ama gürültü (EMI) yayar ve hatta yansımalara yol açar. Kural: <b>İhtiyacın olan en düşük hız.</b> LED için düşük hız yeter.

---

## 15.3 Okumak ve Yazmak

| İş | Register | Not |
|---|---|---|
| Pini oku | `IDR` | Bit y = pin y'nin o anki seviyesi |
| Pini 1 yap | `BSRR` bit y | Tek yazma; diğer pinlere dokunmaz |
| Pini 0 yap | `BSRR` bit y+16 | Tek yazma |
| Çıkışta ne yazdığını oku | `ODR` | Pinin gerçek seviyesi değil, istenen değer |

[5.6](05_bitwise_operations.md#56-okudeğiştiryaz-atomik-değildir)'da `ODR |= mask`'ın oku-değiştir-yaz olduğunu ve bir kesmenin araya girip aynı porttaki başka bir pini bozabileceğini gördük. `BSRR`'ye yazmak tek bir yazmadır; araya bir şey giremez. Sürücümüz pinleri hep `BSRR` ile değiştirecek.

---

## 15.4 Genel Kapsamlı Sürücü Tasarımı

[Bölüm 14](14_rcc.md)'te `rcc_init_168mhz()` yazdık. Çalışıyor, ama tek bir iş yapıyor: 120 MHz istersen yeni bir fonksiyon yazman gerekir. Bir GPIO sürücüsünü de böyle yazsaydık `led_init()`, `button_init()`, `mco_pin_init()`... diye uzayıp giderdi. <b>Genel kapsamlı</b> bir sürücü, donanımın sunduğu bütün seçenekleri tek bir arayüzle verir; hangi seçeneğin kullanılacağına uygulama karar verir.

### Katmanlar

```text
uygulama   main.c            "butona basılınca yeşil LED'i yak"
               │
kart       board.h           LED_GREEN = PD12, BUTTON_USER = PA0
               │
sürücü     gpio.c, rcc.c     gpio_init(), gpio_write(), rcc_enable()
               │
aygıt      stm32f407xx.h     GPIOD->BSRR, RCC->AHB1ENR
               │
donanım    register'lar
```

Her katman sadece bir altındakini bilir. Uygulamada tek bir register adresi geçmez; sürücü hangi LED'in hangi pinde olduğunu bilmez. Kart değişirse sadece `board.h` değişir; yonga değişirse sadece sürücü ve aygıt başlığı.

### Sekiz kural

| # | Kural | Neden? |
|---|---|---|
| 1 | Ayar bir <b>struct</b>'tır | Altı parametreli bir fonksiyonda sırayı karıştırmak kolaydır; struct'ta her alanın adı var. Yeni bir alan eklemek eski kodu bozmaz. |
| 2 | Seçenekler <b>enum</b>'dır | `GPIO_PULL_UP` yazmak `1` yazmaktan okunaklıdır. Enum değerleri register kodlarıyla aynı seçilir: sürücü çeviri yapmadan yazar. |
| 3 | Her enum'ın <b>0 değeri reset durumudur</b> | Yazılmayan alan 0 olur ve güvenli varsayılanı alır (aşağıda). |
| 4 | Ayar <b>`const` işaretçiyle</b> verilir | Struct kopyalanmaz, sürücü onu değiştiremez. `const` bir ayar Flash'ta durur, RAM harcamaz ([Lab 13.1](13_linker_startup.md#1310-uygulamalı-lab-ve-kodlama-soruları)). |
| 5 | Kullanıcı <b>gerçek değerleri</b> yazar | `.apb1_div = 4` yazılır, register kodu `101`'i sürücü üretir. Kodlama kuralı tek bir yerde kalır. |
| 6 | Önce <b>doğrula</b>, sonra donanıma dokun; <b>durum kodu</b> döndür | Geçersiz bir ayar yarım uygulanmaz. Hata sessizce yutulmaz. |
| 7 | Her ad modülün <b>ön ekiyle</b> başlar | `gpio_init`, `GPIO_MODE_OUTPUT`, `rcc_enable`: C'de isim alanı yok; çakışmayı ön ek önler. |
| 8 | <b>Hesabı</b> donanımdan ayır | Register'a dokunmayan kısım bilgisayarda test edilebilir ([14.6](14_rcc.md#146-adım-adım-168-mhz)'daki `rcc_calc.c` gibi). |

### Yapılandırma struct'ı ve adlı ilk değer verme

C99'dan beri bir struct'a alanların <b>adıyla</b> ilk değer verilebilir (designated initializer):

```c
const gpio_config_t led = {
    .mode  = GPIO_MODE_OUTPUT,
    .speed = GPIO_SPEED_LOW,
};
```

Yazılmayan alanlar (`otype`, `pull`, `af`) <b>0</b> olur. Kural 3 sayesinde 0 her alanda reset durumudur: push-pull, dirençsiz. Yani en kısa yazım bile güvenli sonuç verir:

```c
const gpio_config_t led = { .mode = GPIO_MODE_OUTPUT };   /* push-pull, düşük hız, pull yok */
```

Alanların sırası önemli değildir ve struct'a ileride yeni bir alan eklenirse bu satır değişmeden derlenmeye devam eder.

> [!TIP]
> Bir sürücünün tasarımını değerlendirmenin kolay yolu: <b>Kullanım örneğini önce yaz.</b> `gpio_init(LED_GREEN, &led); gpio_write(LED_GREEN, 1);` okunaklıysa API iyidir. Sürücünün içi ancak bundan sonra yazılır.

---

## 15.5 RCC Sürücüsünü Genelleştirmek

[Bölüm 14](14_rcc.md)'teki saat sürücüsünü bu kurallarla yeniden yazalım. İki iş var: saat ağacını ayarlamak ve çevre birimi saatlerini açmak. Yeni sürücü `code/drivers/`'ta; Bölüm 14'ün sürümü karşılaştırma için [`code/14_rcc/rcc_v1/`](../code/14_rcc/rcc_v1/)'de duruyor.

### Saat ağacı ayarı bir struct

[`code/drivers/rcc.h`](../code/drivers/rcc.h):

```c
typedef enum {
    RCC_SYSCLK_HSI = 0,             /* RCC_CFGR SW kodlarıyla aynı sıra */
    RCC_SYSCLK_HSE = 1,
    RCC_SYSCLK_PLL = 2
} rcc_sysclk_t;

typedef struct {
    rcc_sysclk_t sysclk;            /* sistem saatinin kaynağı */
    rcc_pllsrc_t pll_src;           /* PLL kullanılıyorsa girişi */
    uint32_t pll_m;                 /* 2..63, VCO girişi 1..2 MHz */
    uint32_t pll_n;                 /* 50..432, VCO 100..432 MHz */
    uint32_t pll_p;                 /* 2, 4, 6, 8 */
    uint32_t pll_q;                 /* 2..15, USB için VCO / Q = 48 MHz */
    uint32_t ahb_div;               /* 1, 2, 4, 8, 16, 64, 128, 256, 512 */
    uint32_t apb1_div;              /* 1, 2, 4, 8, 16 */
    uint32_t apb2_div;              /* 1, 2, 4, 8, 16 */
} rcc_config_t;

extern const rcc_config_t RCC_CONFIG_168MHZ;    /* HSE + PLL: 168 / 42 / 84 MHz */

rcc_status_t rcc_init(const rcc_config_t *cfg);
rcc_status_t rcc_config_check(const rcc_config_t *cfg, rcc_clocks_t *clk);
```

Bölüm 14'teki ayar artık bir veri, bir fonksiyon değil:

```c
const rcc_config_t RCC_CONFIG_168MHZ = {
    .sysclk   = RCC_SYSCLK_PLL,
    .pll_src  = RCC_PLLSRC_HSE,
    .pll_m    = 4u,
    .pll_n    = 168u,
    .pll_p    = 2u,                 /* register'a 00 yazılır: kodlamayı sürücü yapar */
    .pll_q    = 7u,
    .ahb_div  = 1u,
    .apb1_div = 4u,                 /* register'a 101 */
    .apb2_div = 2u,                 /* register'a 100 */
};
```

`rcc_init_168mhz()` geriye uyumluluk için kaldı; tek satırdır: `return rcc_init(&RCC_CONFIG_168MHZ);`.

### rcc_init: aynı altı adım, her ayar için

[`code/drivers/rcc.c`](../code/drivers/rcc.c)'deki `rcc_init`, [14.6](14_rcc.md#146-adım-adım-168-mhz)'daki sırayı izler; farklar genelleştirmeden gelir:

```text
0. rcc_config_check()   geçersizse RCC_ERR_CONFIG; donanıma hiç dokunma
1. HSE gerekiyorsa      HSEON, HSERDY'yi bekle
2. PLL kullanılacaksa   PLL çalışırken ayarı değişmez: önce HSI'a geç, PLL'i kapat,
                        RCC_PLLCFGR'yi yaz, aç, PLLRDY'yi bekle
3. Hızlanıyorsa         LATENCY'yi ÖNCE artır     (rcc_flash_latency(hclk))
4. Bölücüler            gerçek değer -> register kodu (hpre_code, ppre_code)
5. SW                   SWS'yi bekle
6. Yavaşladıysa         LATENCY'yi SONRA azalt
```

Bekleme durumu artık sabit `5` değil, hedef HCLK'tan hesaplanıyor. RM0090 Table 11'in 2,7–3,6 V sütunu basit bir kurala uyuyor: her 30 MHz için bir bekleme durumu.

```c
uint32_t rcc_flash_latency(uint32_t hclk)
{
    return (hclk == 0u) ? 0u : (hclk - 1u) / 30000000u;    /* 0-30 -> 0 ... 150-168 -> 5 */
}
```

### Doğrulama: ayar karta gitmeden

`rcc_config_check()` ([`rcc_calc.c`](../code/drivers/rcc_calc.c)) register'lara dokunmaz. Struct'taki her alanı RM0090'deki sınırlarla karşılaştırır ve frekansları hesaplar:

```c
        uint32_t vin = in / cfg->pll_m;
        uint32_t vco = vin * cfg->pll_n;
        if (vin < 1000000u || vin > 2000000u || vco < 100000000u || vco > 432000000u) {
            return RCC_ERR_CONFIG;                          /* RM0090 7.3.2'deki aralıklar */
        }
        clk->sysclk = vco / cfg->pll_p;
    ...
    if (clk->sysclk > SYSCLK_MAX || clk->pclk1 > PCLK1_MAX || clk->pclk2 > PCLK2_MAX) {
        return RCC_ERR_CONFIG;                              /* DS8626 Table 14 sınırları */
    }
```

Bilgisayarda birkaç ayarı deneyelim (Lab 15.3):

![./rcc_config_test: 168 MHz ve 120 MHz HSE+PLL, HSI 16 MHz ve M=8 84 MHz ayarları RCC_OK, frekanslar ve bekleme durumları; M=2 VCO girişi 4 MHz, APB1 /2, AHB /3 ve boş struct RCC_ERR_CONFIG; Hepsi geçti](../images/gpio/02_rcc_config.png)

Son satır önemli: `{ 0 }` ile bırakılmış bir struct'ın bölenleri 0'dır; `rcc_config_check` onu reddeder. Doğrulama olmasaydı `hclk / 0` ile sıfıra bölme olurdu.

### Çevre birimi saati: tek bir kimlik

[14.7](14_rcc.md#147-çevre-birimi-saatini-açmak)'de her çevre biriminin saatini açmak için hangi register'ı ve hangi biti kullanacağını bilmen gerekiyordu. Sürücü bu bilgiyi tek bir sayıda saklar: `kimlik = bus × 32 + bit`.

```c
#define RCC_PERIPH(bus, bit)   ((uint32_t)(bus) * 32u + (bit))

typedef enum {
    RCC_GPIOA  = RCC_PERIPH(RCC_BUS_AHB1, 0),
    RCC_GPIOD  = RCC_PERIPH(RCC_BUS_AHB1, 3),
    RCC_USART2 = RCC_PERIPH(RCC_BUS_APB1, 17),
    RCC_SPI1   = RCC_PERIPH(RCC_BUS_APB2, 12),
    ...
} rcc_periph_t;

void rcc_enable(rcc_periph_t periph)
{
    volatile uint32_t *reg = enr_reg((uint32_t)periph / 32u);   /* AHB1ENR, APB1ENR... */
    *reg |= 1u << ((uint32_t)periph % 32u);                 /* xxxEN = 1 */
    (void)*reg;                                             /* errata 2.2.13: saat otursun */
}
```

Uygulama artık `rcc_enable(RCC_USART2);` yazar. Bus'ı ve bit numarasını bir kez, enum'da, RM0090'ye bakarak yazdık. Errata'daki boş okuma da bir kez, sürücüde yazıldı: Unutulması imkânsız. Aynı kimlikle `rcc_disable()` ve `rcc_reset()` da çalışır (`RSTR` register'larında bitler aynı yerde).

---

## 15.6 GPIO Sürücüsü

### Arayüz

[`code/drivers/gpio.h`](../code/drivers/gpio.h):

```c
typedef struct {
    GPIO_TypeDef *port;             /* GPIOA ... GPIOI */
    uint8_t pin;                    /* 0..15 */
} gpio_pin_t;

typedef enum {                      /* MODER kodlarıyla aynı (RM0090 8.4.1) */
    GPIO_MODE_INPUT  = 0,
    GPIO_MODE_OUTPUT = 1,
    GPIO_MODE_AF     = 2,
    GPIO_MODE_ANALOG = 3
} gpio_mode_t;

/* gpio_otype_t, gpio_speed_t, gpio_pull_t aynı düzende */

typedef struct {
    gpio_mode_t  mode;
    gpio_otype_t otype;
    gpio_speed_t speed;
    gpio_pull_t  pull;
    uint8_t      af;                /* 0..15, sadece GPIO_MODE_AF'de (DS8626 Table 9) */
} gpio_config_t;

gpio_status_t gpio_init(gpio_pin_t p, const gpio_config_t *cfg);
void gpio_toggle(gpio_pin_t p);

static inline void gpio_write(gpio_pin_t p, int value)
{
    p.port->BSRR = value ? GPIO_BSRR_BS(p.pin) : GPIO_BSRR_BR(p.pin);   /* atomik */
}

static inline int gpio_read(gpio_pin_t p)
{
    return (int)((p.port->IDR >> p.pin) & 1u);                          /* IDRy */
}
```

İki tasarım kararı:

- <b>Pin bir değer olarak geçiyor</b> (`gpio_pin_t p`, işaretçi değil). İki alanlı küçük bir struct iki register'a sığar ([11.8](11_cortex_m4.md#118-aapcs-çağrı-kuralı)); kopyalamak işaretçiden pahalı değildir ve `gpio_write(LED_GREEN, 1)` yazımı mümkün olur. Büyük ayar struct'ı ise işaretçiyle geçiyor (kural 4).
- <b>`gpio_write` ve `gpio_read` `static inline`</b>: Başlıkta tanımlı; derleyici çağrının yerine gövdeyi koyar. Sık çağrılan, tek satırlık fonksiyonlarda fonksiyon çağrısının maliyeti ortadan kalkar ([Bölüm 10](10_preprocessor.md)).

### gpio_init

[`code/drivers/gpio.c`](../code/drivers/gpio.c):

```c
gpio_status_t gpio_init(gpio_pin_t p, const gpio_config_t *cfg)
{
    int idx = port_index(p.port);
    if (idx < 0 || p.pin > 15u || cfg->af > 15u ||
        cfg->mode > GPIO_MODE_ANALOG || cfg->otype > GPIO_OTYPE_OPENDRAIN ||
        cfg->speed > GPIO_SPEED_VERYHIGH || cfg->pull > GPIO_PULL_DOWN) {
        return GPIO_ERR_PARAM;
    }

    rcc_enable((rcc_periph_t)(RCC_GPIOA + (uint32_t)idx));  /* GPIOxEN = 1 */

    GPIO_TypeDef *g = p.port;
    uint32_t pos2 = 2u * p.pin;                             /* 2 bitlik alanların konumu */

    /* AF numarasını moddan önce yaz: pin AF moduna geçtiği anda doğru birime bağlansın */
    if (cfg->mode == GPIO_MODE_AF) {
        uint32_t pos4 = 4u * (p.pin % 8u);                  /* AFRL: pin 0-7, AFRH: 8-15 */
        g->AFR[p.pin / 8u] = (g->AFR[p.pin / 8u] & ~(0xFu << pos4))
                           | ((uint32_t)cfg->af << pos4);   /* AFRy */
    }
    g->OTYPER  = (g->OTYPER & ~(1u << p.pin))
               | ((uint32_t)cfg->otype << p.pin);           /* OTy */
    g->OSPEEDR = (g->OSPEEDR & ~(3u << pos2))
               | ((uint32_t)cfg->speed << pos2);            /* OSPEEDRy */
    g->PUPDR   = (g->PUPDR & ~(3u << pos2))
               | ((uint32_t)cfg->pull << pos2);             /* PUPDRy */
    g->MODER   = (g->MODER & ~(3u << pos2))
               | ((uint32_t)cfg->mode << pos2);             /* MODERy: en son */
    return GPIO_OK;
}
```

- <b>Saati sürücü açıyor.</b> Kullanıcı `rcc_enable(RCC_GPIOD)`'yi unutamaz. Port numarası adresten hesaplanıyor: portlar `0x400` arayla dizili (RM0090 Table 1), `RCC_GPIOA`..`RCC_GPIOI` de art arda bitlerde.
- <b>Sıra bilinçli:</b> Önce AF, tip, hız ve direnç; mod en son. Mod değiştiği anda pin yeni ayarlarla çalışmaya başlar; arada yanlış bir birime veya yanlış seviyeye bağlı kalmaz.
- <b>Sadece bu pinin alanları değişiyor:</b> Her satır oku-değiştir-yaz ([5.3](05_bitwise_operations.md#53-çok-bitli-alanlar-okudeğiştiryaz)). `GPIOA` için bu hayati: PA13/PA14 debugger pinleri ([3.6](03_reading_datasheets.md#36-register-haritası-ve-adres-hesabı)).

### gpio_toggle

```c
void gpio_toggle(gpio_pin_t p)
{
    uint32_t mask = 1u << p.pin;
    /* ODR'yi oku, BSRR'ye yaz: diğer pinlerin ODR bitleri bu yazmadan etkilenmez */
    p.port->BSRR = (p.port->ODR & mask) ? (mask << 16) : mask;
}
```

`ODR ^= mask` yerine `BSRR` kullanılıyor: Okuma ile yazma arasında bir kesme aynı porttaki başka bir pini değiştirse bile bu yazma o pini geri almaz.

### Kart başlığı

Hangi LED'in hangi pinde olduğu sürücünün değil kartın bilgisidir. [`code/platform/board.h`](../code/platform/board.h):

```c
#define LED_GREEN    ((gpio_pin_t){ GPIOD, 12u })   /* LD4 */
#define LED_ORANGE   ((gpio_pin_t){ GPIOD, 13u })   /* LD3 */
#define LED_RED      ((gpio_pin_t){ GPIOD, 14u })   /* LD5 */
#define LED_BLUE     ((gpio_pin_t){ GPIOD, 15u })   /* LD6 */

#define BUTTON_USER  ((gpio_pin_t){ GPIOA, 0u })
```

`(gpio_pin_t){ GPIOD, 12u }` bir <b>bileşik değişmez</b>dir (compound literal): adı olmayan, yerinde oluşturulan bir struct değeri. Kaynak: UM1472 7.5 ve 7.6.

### Kullanım ve doğrulama

```c
const gpio_config_t out = { .mode = GPIO_MODE_OUTPUT };

gpio_init(LED_GREEN, &out);
gpio_write(LED_GREEN, 1);
```

Sürücü, register'a elle yazmaktan yavaş mı? Mini projenin makine koduna bakalım:

![make: led_modes.elf 2356 byte; nm --size-sort: gpio_toggle 0x20, rcc_enable 0x24, debounce_update 0x30, gpio_init 0xdc, rcc_config_check 0x130, rcc_init 0x1e8 byte; objdump -dS: gpio_write(leds[step % 4u], 1) satırı altı komuta açılmış, sonuncusu str r3, [r2, #24] BSRR'ye tek yazma](../images/gpio/03_mini.png)

```bash
cd ~/Embedded_System/code/15_gpio/mini
make
arm-none-eabi-nm --size-sort -S led_modes.elf | grep -E 'gpio|rcc|debounce'
arm-none-eabi-objdump -dS led_modes.elf | grep -A6 'gpio_write(leds\[step'
```

- `gpio_write` listede yok: inline olduğu için ayrı bir fonksiyon olarak var olmuyor. Çağrı, diziden port ve pin numarasını alan birkaç komut ile <b>tek bir `str`</b>'a dönüşmüş: `[r2, #24]`, yani `BSRR` (ofset `0x18`). Elle yazacağımız kodla aynı.
- `rcc_init` ve `rcc_config_check` en büyük fonksiyonlar (toplam ~800 byte) ama bir kez, açılışta çalışırlar.

---

## 15.7 Buton ve Debounce

Mekanik bir butonun kontakları kapanırken birkaç milisaniye boyunca birbirine çarpıp ayrılır. Pin bu sürede 0 ile 1 arasında gidip gelir:

```text
          basış                                     bırakış
ham:   ___|‾|_|‾‾|_|‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾|_|‾|__|‾|________
           sıçrama (1-10 ms)                         sıçrama
süzülmüş: ______________|‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾|______
```

Ham sinyali sayan bir program tek basışta birden fazla "basış" görür. <b>Debounce</b> (sıçrama süzme) bu kısa değişimleri yok sayar.

### Algoritma: kararlılık sayacı

Sabit aralıkla (her 1 ms) pin okunur. Okuma kabul edilmiş durumdan farklıysa sayaç artar, aynıysa sıfırlanır. Sayaç bir eşiğe (20) ulaşınca yeni durum kabul edilir. Sıçrama sırasında okumalar gidip geldiği için sayaç hep sıfırlanır ve eşiğe ulaşamaz.

[`code/drivers/debounce.c`](../code/drivers/debounce.c):

```c
typedef struct {
    uint8_t state;                  /* kararlı durum: 0 veya 1 */
    uint8_t count;                  /* farklı okumaların art arda sayısı */
    uint8_t threshold;              /* durum değişimi için gereken sayı */
} debounce_t;

debounce_event_t debounce_update(debounce_t *d, int raw)
{
    uint8_t in = raw ? 1u : 0u;

    if (in == d->state) {
        d->count = 0u;                  /* kararlı durumla aynı: saymaya baştan başla */
        return DEBOUNCE_NONE;
    }
    if (++d->count < d->threshold) {
        return DEBOUNCE_NONE;           /* henüz yeterince uzun değil */
    }
    d->state = in;                      /* yeni kararlı durum */
    d->count = 0u;
    return in ? DEBOUNCE_PRESSED : DEBOUNCE_RELEASED;
}
```

Bu modül GPIO'yu hiç bilmiyor: Ham değeri parametre olarak alıyor (kural 8). Her buton kendi `debounce_t`'sini taşır; aynı kod istenen sayıda butonla çalışır. Bu, sürücülerde sık göreceğin bir desen: <b>durum bir struct'ta, fonksiyonlar o struct'ın işaretçisini alır</b>. UART sürücüsünde (Bölüm 22) aynı desenle her UART için bir "handle" struct'ı kullanacağız.

Bilgisayarda, sıçrayan bir sinyalle test edelim (Lab 15.2):

![./debounce_test: 39 ms PRESSED, 87 ms RELEASED; ham 0->1 geçişi 8, süzülmüş basış 1, bırakış 1; Geçti](../images/gpio/01_debounce.png)

Ham sinyalde 8 tane 0→1 geçişi var; süzülmüş çıktıda tek basış ve tek bırakış. Olay, sıçrama bittikten 20 ms sonra geliyor: Debounce'un bedeli bu gecikmedir. 20 ms bir insan için fark edilmez.

---

## 15.8 Elektriksel Sınırlar

Sürücü doğru olsa da pinin elektriksel sınırları aşılırsa devre çalışmaz veya yanar. Ayrıntıları [3.3](03_reading_datasheets.md#33-elektriksel-karakteristikler)'te gördük; sürücü yazarken akılda tutulacaklar:

| Sınır | Değer | Pratikte |
|---|---|---|
| Pin başına akım | 8 mA (seviyeleri koruyarak), 25 mA mutlak sınır | LED'i dirençle sür; röle, motor için transistör |
| Toplam akım | 240 mA | Çok sayıda LED aynı anda |
| 5 V toleransı | Sadece FT pinler, sadece dijital modda | 5 V'luk bir hatta open-drain + FT pin |

<b>LED direnci.</b> `R = (V_pin − V_LED) / I`. Kırmızı bir LED (yaklaşık 2,0 V) için 3,0 V'tan 5 mA: `R = (3,0 − 2,0) / 0,005 = 200 Ω`; standart değer 220 Ω. Kartın LED'leri 510 Ω ile yaklaşık 2 mA çekiyor.

---

## 15.9 Özet

- GPIO pini dört register'la ayarlanır: `MODER` (giriş/çıkış/AF/analog), `OTYPER` (push-pull/open-drain), `OSPEEDR` (kenar hızı), `PUPDR` (iç direnç); AF modunda `AFRL`/`AFRH`.
- Her alanın 0 değeri reset durumudur. Pinler `BSRR` ile atomik olarak değiştirilir; `IDR` okunur.
- Open-drain sadece 0'a çeker; 1'i dış direnç verir (I2C, ortak hat). Boşta kalan giriş pull-up/down ister. Hız: gereken en düşük.
- Sürücü tasarımı: katmanlar (uygulama → kart → sürücü → aygıt başlığı); ayar struct'ı + enum'lar; 0 = reset durumu; `const` işaretçi; gerçek değerler; önce doğrula, durum kodu döndür; ön ekler; hesabı donanımdan ayır.
- `rcc_init(&ayar)` her geçerli saat ayarını uygular; `rcc_config_check` ayarı karta gitmeden doğrular; `rcc_enable(RCC_xxx)` bus ve biti kendisi bilir.
- `gpio_init` portun saatini açar, alanları sırayla (mod en son) ve sadece o pin için yazar. `gpio_write`/`gpio_read` inline: tek komut.
- Debounce: her 1 ms okuma, kararlı durumdan farklı okuma eşiğe kadar art arda gelirse durum değişir.

| Akılda kalsın | |
|---|---|
| Çıkış pini | `{ .mode = GPIO_MODE_OUTPUT }` |
| AF pini | `{ .mode = GPIO_MODE_AF, .af = N }`, AF numarası DS8626 Table 9 |
| Atomik yazma | `BSRR`: alt 16 bit kur, üst 16 bit temizle |
| Saati aç | `rcc_enable(RCC_GPIOx)` (gpio_init kendisi yapar) |
| Saat ayarı | `rcc_init(&RCC_CONFIG_168MHZ)` |
| Debounce | 1 ms aralık, eşik 20 |

---

## 15.10 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Buton rastgele basılı/bırakılmış okunuyor | Giriş boşta (floating) | Dış direnç yoksa `GPIO_PULL_UP`/`DOWN` |
| Bir basışta birden fazla olay | Debounce yok | [15.7](#157-buton-ve-debounce)'deki sayaç |
| LED'i yakınca aynı porttaki başka bir pin değişiyor | `ODR` ile oku-değiştir-yaz, araya kesme girdi | `BSRR` (`gpio_write`, `gpio_toggle`) |
| GPIOA'yı ayarladıktan sonra debugger bağlanamıyor | `MODER`'a `=` ile yazıldı, PA13/PA14 bozuldu | Sadece ilgili pinin alanını değiştir |
| Open-drain çıkış hiç 1 olmuyor | Pull-up direnci yok | Dış direnç veya `GPIO_PULL_UP` (zayıf, ~40 kΩ) |
| AF pininde sinyal yok | AF numarası yanlış, pin 8+ için `AFRL` kullanıldı | `AFR[pin / 8]` |
| `rcc_init` `RCC_ERR_CONFIG` döndürüyor | Struct'ta bir alan sınır dışında veya unutulmuş (0) | `rcc_config_check`'i host'ta dene |
| Yüksek hızlı pin çevredeki devreleri bozuyor | Gereksiz `VERYHIGH` hız, EMI | En düşük yeterli hız |

---

## 15.11 Mini Proje

### Gereksinim

Kullanıcı butonuyla LED modları arasında geçiş: Her basış bir sonraki moda geçsin.

| Mod | Davranış |
|---|---|
| KAPALI | Bütün LED'ler sönük |
| YEŞİL | Yeşil LED 250 ms'de bir yanıp söner |
| DÖNEN | LED'ler sırayla, her biri 250 ms yanar |
| HEPSİ | Dört LED birlikte yanıp söner |

Kodda tek bir register adresi geçmesin: sadece `board.h` ve sürücüler. Kart 168 MHz'de çalışsın.

### Tasarım

Bir <b>durum makinesi</b>: Program her an bir moddadır; bir olay (basış) onu sonraki moda geçirir. Modlar bir enum'dur; son elemanı `MODE_COUNT` mod sayısını verir:

```c
typedef enum {
    MODE_OFF = 0,
    MODE_GREEN,
    MODE_CHASE,
    MODE_ALL,
    MODE_COUNT                          /* mod sayısı: sona eklenen her mod otomatik sayılır */
} led_mode_t;
```

Ana döngü her 1 ms'de bir döner: butonu debounce'tan geçirir, 250 ms'de bir animasyonu bir adım ilerletir. Zaman tabanı şimdilik kaba bir bekleme döngüsü; [Bölüm 18](18_systick.md)'de SysTick ile kesinleşecek.

### Kod

[`code/15_gpio/mini/main.c`](../code/15_gpio/mini/main.c):

```c
/* Startup main'den önce çağırır (Bölüm 13.3): FPU ve 168 MHz */
void SystemInit(void)
{
    SCB_CPACR |= (0xFu << 20);                          /* CP10, CP11 = 11: FPU */
    __asm__ volatile("dsb\n\tisb");
    (void)rcc_init(&RCC_CONFIG_168MHZ);                 /* başarısızsa HSI ile devam */
}

int main(void)
{
    const gpio_pin_t leds[4] = { LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE };
    const gpio_config_t out = { .mode = GPIO_MODE_OUTPUT };     /* push-pull, düşük hız */
    const gpio_config_t in  = { .mode = GPIO_MODE_INPUT };      /* kartta dış pull-down var */

    rcc_clocks_t clk;
    rcc_get_clocks(&clk);
    s_loops_per_ms = clk.hclk / 1000u / 6u;             /* döngü başına ~6 çevrim (kaba) */

    for (uint32_t i = 0; i < 4u; i++) {
        (void)gpio_init(leds[i], &out);
    }
    (void)gpio_init(BUTTON_USER, &in);

    debounce_t button;
    debounce_init(&button, DEBOUNCE_MS, (uint8_t)gpio_read(BUTTON_USER));

    led_mode_t mode = MODE_OFF;
    uint32_t ms = 0, step = 0;

    for (;;) {
        delay_ms(1u);

        if (debounce_update(&button, gpio_read(BUTTON_USER)) == DEBOUNCE_PRESSED) {
            mode = (led_mode_t)((mode + 1u) % MODE_COUNT);      /* sonraki mod */
            ms = 0;
            step = 0;
            leds_off(leds);
        }

        if (++ms >= STEP_MS) {
            ms = 0;
            show(mode, step++, leds);
        }
    }
}
```

`show()` modu bir `switch` ile işler (`MODE_CHASE`'te `gpio_write(leds[step % 4u], 1)`). Bekleme döngüsünün sayısı sabit değil, `rcc_get_clocks()`'tan hesaplanıyor: Saat ayarı başarısız olup 16 MHz'de kalınsa bile süreler kabaca doğru kalır.

### Test

```bash
cd ~/Embedded_System/code/15_gpio/mini
make flash
```

Beklenen davranış: Açılışta LED'ler sönük. Her B1 basışında mod değişir; tek basış asla iki mod atlatmaz. Butonu basılı tutmak modu değiştirmez (sadece basma kenarı sayılıyor). Süreler kaba: 250 ms yerine 200–300 ms görülebilir.

---

## 15.12 Teorik Değerlendirme Soruları

1. `MODER`'da bir pinin alanı hangi bitlerdedir? Pin 9'u alternate function moduna almak için hangi değer nereye yazılır?
2. Open-drain bir çıkışa 1 yazınca pin neden 1 olmayabilir?
3. Bir sürücünün ayar struct'ında her enum'ın 0 değerinin reset durumu olması neden önemlidir?
4. `rcc_periph_t` değeri `RCC_USART2 = 2 × 32 + 17 = 81`. `rcc_enable()` bu sayıdan register'ı ve biti nasıl bulur?
5. `gpio_write` neden `static inline`, `gpio_init` neden değil?
6. Debounce eşiği 20 ve okuma aralığı 1 ms ise bir basış en erken ne zaman algılanır? Eşik çok küçük veya çok büyük seçilirse ne olur?

### Cevap Anahtarı

1. Bit `2y+1:2y`; pin 9 için bit 19:18. `MODER9 = 10`: `MODER = (MODER & ~(3u << 18)) | (2u << 18)`. Ayrıca `AFRH`'nin 4–7. bitlerine AF numarası yazılır.
2. Open-drain'de P-MOS hiç açılmaz; 1 yazmak sadece N-MOS'u kapatır ve pin boşta kalır. Seviyeyi bir pull-up direnci belirler; direnç yoksa pin rastgele bir değerde kalır.
3. Adlı ilk değer vermede (designated initializer) yazılmayan alanlar 0 olur. 0 reset durumuysa, kullanıcının belirtmediği her seçenek güvenli ve beklenen değeri alır; yeni bir alan eklendiğinde eski kod da güvenli kalır.
4. `81 / 32 = 2` → bus 2 = APB1 → `RCC_APB1ENR`. `81 % 32 = 17` → bit 17 (`USART2EN`).
5. `gpio_write` tek bir register yazmasıdır ve sık çağrılır; inline olunca çağrı maliyeti kalkar ve kod elle yazılmış register erişimine eşit olur. `gpio_init` büyüktür ve nadiren çağrılır; inline olsaydı her çağrıldığı yere kopyalanıp kodu büyütürdü.
6. Sıçrama bittikten 20 ms sonra (20 ardışık aynı okuma). Çok küçük eşik sıçramanın bir parçasını basış sanar; çok büyük eşik tepkiyi yavaşlatır ve kısa basışları kaçırır. 10–50 ms yaygın bir aralıktır.

---

## 15.13 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/15_gpio/lab/`](../code/15_gpio/lab/).

<b>Lab 15.1 — Sürücüyle MCO1.</b> HSE'yi (8 MHz) MCO1 pininden (PA8) dışarı ver. Pin ayarını [14.8](14_rcc.md#148-saati-ölçmek-mco)'deki gibi elle değil, `gpio_init` ile yap. DS8626 Table 9'da PA8'in MCO1 işlevi hangi AF'de?

<b>Çözüm</b> ([`mco1.c`](../code/15_gpio/lab/mco1.c), `make mco1.elf`): AF0.

```c
const gpio_config_t mco = {
    .mode  = GPIO_MODE_AF,
    .speed = GPIO_SPEED_VERYHIGH,       /* 8 MHz kare dalga: kenarlar keskin olsun */
    .af    = 0u,                        /* AF0: MCO1 (DS8626 Table 9) */
};

RCC->CR |= RCC_CR_HSEON_Msk;                            /* HSEON = 1 */
while (!(RCC->CR & RCC_CR_HSERDY_Msk)) {                /* deneme programı: kısa yol */
}
RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_MCO1_Msk | RCC_CFGR_MCO1PRE_Msk))
          | (0x2u << RCC_CFGR_MCO1_Pos);                /* MCO1 = 10: HSE, bölme yok */

(void)gpio_init(MCO1_PIN, &mco);
```

Beş satırlık elle pin ayarı tek bir struct ve tek bir çağrıya indi; GPIOA'nın saatini açmayı unutmak artık mümkün değil. Beklenen: PA8'de 8 MHz.

<b>Lab 15.2 — Debounce'u test et.</b> `debounce.c`'yi bilgisayarda test eden bir program yaz: Kenarlarında sıçrayan bir basış-bırakış sinyalini milisaniye milisaniye ver; tam bir PRESSED ve bir RELEASED olayı beklensin. Süzülmemiş sinyalde kaç 0→1 geçişi olduğunu da yazdır.

<b>Çözüm</b> ([`debounce_test.c`](../code/15_gpio/lab/debounce_test.c), `make debounce_test`):

```c
/* 0-1 dizisi: her karakter 1 ms. Basışta 6 ms, bırakışta 5 ms sıçrama var. */
static const char *const SIGNAL =
    "0000000000"
    "1010011010"            /* basış: sıçrama */
    "1111111111111111111111111111111111111111"
    "0101100100"            /* bırakış: sıçrama */
    "0000000000000000000000000000000000000000";

    for (int ms = 0; SIGNAL[ms] != '\0'; ms++) {
        int raw = SIGNAL[ms] == '1';
        ...
        debounce_event_t ev = debounce_update(&btn, raw);
```

```bash
cd ~/Embedded_System/code/15_gpio/lab
make debounce_test
./debounce_test
```

Çıktı [15.7](#157-buton-ve-debounce)'deki görüntüde. Test sinyalini bir metin olarak yazmak, yeni bir senaryo (ör. uzun sıçrama, çok kısa basış) eklemeyi tek satıra indirir.

<b>Lab 15.3 — Saat ayarlarını doğrula.</b> `rcc_config_check()`'i bilgisayarda test et: 168 MHz, 120 MHz, HSI ve 84 MHz geçerli olsun; VCO girişi 4 MHz olan, APB1'i 84 MHz yapan, var olmayan bir bölen (/3) kullanan ve boş bırakılmış (`{ 0 }`) ayarlar reddedilsin.

<b>Çözüm</b> ([`rcc_config_test.c`](../code/15_gpio/lab/rcc_config_test.c), `make rcc_config_test`):

```c
const rcc_config_t mhz120 = {           /* Lab 14.2'de bulunan ayar */
    .sysclk = RCC_SYSCLK_PLL, .pll_src = RCC_PLLSRC_HSE,
    .pll_m = 4, .pll_n = 120, .pll_p = 2, .pll_q = 5,
    .ahb_div = 1, .apb1_div = 4, .apb2_div = 2,
};

rcc_config_t bad_apb1 = mhz168;
bad_apb1.apb1_div = 2;                  /* PCLK1 = 84 MHz > 42 */

check("120 MHz (HSE+PLL)", &mhz120, RCC_OK);
check("APB1 /2", &bad_apb1, RCC_ERR_CONFIG);
```

```bash
make rcc_config_test
./rcc_config_test
```

Çıktı [15.5](#155-rcc-sürücüsünü-genelleştirmek)'teki görüntüde. 120 MHz için bekleme durumu otomatik olarak 3 hesaplandı. Bir ayarın karta yüklenmeden reddedilmesi, kartta "neden açılmıyor?" diye saatler harcamaktan iyidir.

---

## 15.14 Mülakat Soruları ve Cevapları

<b>S1. Open-drain çıkış ne zaman kullanılır?</b>

<b>İdeal cevap:</b> Open-drain çıkış hattı sadece 0'a çekebilir; 1'i bir pull-up direnci verir. Üç tipik kullanım: (1) Birden fazla cihazın aynı hattı paylaştığı durumlar (I2C'nin SDA/SCL'si, ortak kesme hattı): Biri 0 çekerse hat 0 olur, kısa devre olmaz ("wired-AND"). (2) Seviye çevirme: Pull-up farklı bir gerilime (ör. 5 V) bağlanır; pin 5 V toleranslı (FT) olmalıdır. (3) Bir hattı sadece "aktif düşük" olarak sürmek gerektiğinde. Dezavantajı: 0→1 geçişi dirençle olduğu için yavaştır.

<b>Mülakatçı neyi ölçüyor?</b> Yazılımcının pinin elektriksel tarafını bilip bilmediğini.

---

<b>S2. Bir pini atomik olarak nasıl değiştirirsin?</b>

<b>İdeal cevap:</b> STM32'de `BSRR` register'ıyla: Alt 16 bite yazılan 1'ler pinleri kurar, üst 16 bite yazılanlar temizler; 0 yazılan bitler etkilenmez. Tek bir yazma olduğu için araya kesme giremez. `ODR |= mask` ise oku-değiştir-yaz'dır: Okuma ile yazma arasında bir kesme aynı porttaki başka bir pini değiştirirse ana kod eski değeri geri yazar. Cortex-M3/M4'te bit-banding de bir seçenektir.

<b>Sık yapılan hata:</b> `volatile`'ın atomiklik sağladığını düşünmek.

---

<b>S3. (Canlı kodlama) Her 1 ms'de çağrılan bir buton debounce fonksiyonu yaz.</b>

<b>İdeal cevap:</b> Kararlılık sayacı:

```c
typedef struct { uint8_t state, count, threshold; } debounce_t;

/* 1: basıldı, -1: bırakıldı, 0: değişiklik yok */
int debounce_update(debounce_t *d, int raw)
{
    uint8_t in = raw ? 1u : 0u;
    if (in == d->state) { d->count = 0; return 0; }
    if (++d->count < d->threshold) return 0;
    d->state = in;
    d->count = 0;
    return in ? 1 : -1;
}
```

Her çağrı O(1) zaman, buton başına 3 byte bellek. Kenar durumları: Başlangıç durumu pinden okunmalı (açılışta basılıysa sahte bir olay üretilmesin); eşik 0 olmamalı; sayaç taşmaz çünkü eşikte sıfırlanıyor. Alternatifler: kaydırma register'ı (`hist = (hist << 1) | raw; if (hist == 0xFF)...`), donanımda RC filtre + Schmitt trigger, kesme ile ilk kenarı yakalayıp zamanlayıcıyla bekleme.

<b>Mülakatçı neyi ölçüyor?</b> Durumu bir struct'ta tutup çok sayıda butonla çalışabilen, test edilebilir bir çözüm yazabilmeni.

---

<b>S4. Bir sürücünün init fonksiyonu için parametre listesi mi, yapılandırma struct'ı mı kullanırsın?</b>

<b>İdeal cevap:</b> Üç-dört parametreyi geçince struct. Sebepler: Alanlar adlıdır (designated initializer), sıra karışmaz; yeni bir seçenek eklemek imzayı değiştirmez, eski kod derlenmeye devam eder; aynı ayar birden fazla yerde kullanılabilir ve `const` olarak Flash'ta durur; doğrulama tek bir yerde yapılır. Struct `const` işaretçiyle geçirilir. Enum'ların 0 değerini reset durumu seçerim ki yazılmayan alanlar güvenli olsun. Pin gibi iki alanlı küçük bir değeri ise değer olarak geçirmek daha okunaklı ve aynı hızdadır.

---

<b>S5. Donanıma bağlı bir sürücüyü kart olmadan nasıl test edersin?</b>

<b>İdeal cevap:</b> Önce hesap ve karar mantığını register erişiminden ayırırım: saat frekansı hesabı, baud rate böleni, ayar doğrulama, debounce, protokol ayrıştırma saf fonksiyonlar olur ve bilgisayarda normal birim testleriyle çalışır. Register'a dokunan ince katman için iki yol var: register struct'larının bir RAM kopyasını sahte çevre birimi olarak verip yazılan değerleri kontrol etmek, ya da donanım erişimini bir fonksiyon işaretçisi/arayüz arkasına almak. Kalan kısım kartta, otomatik test donanımıyla (HIL) doğrulanır.

<b>Mülakatçı neyi ölçüyor?</b> Test edilebilir tasarım düşüncesini; Bölüm 34'te birim test çatısıyla genişleteceğiz.

---

<b>S6. Bir giriş pinini boşta bırakmanın sakıncası nedir?</b>

<b>İdeal cevap:</b> Boşta (floating) bir giriş elektriksel gürültüyle rastgele 0 ve 1 okunur; okunan değer anlamsızdır. Ayrıca giriş tamponu ara gerilimde kaldığında iki transistörü de yarı açık kalır ve gereksiz akım çeker; düşük güç tasarımlarında bu ölçülebilir bir kayıptır. Kullanılan girişlere dış veya iç pull-up/down verilir; kullanılmayan pinler analog moda alınır (en düşük tüketim) ya da bir seviyeye çekilir.

---

## 15.15 Kaynakça

- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 8.3 (GPIO işlevsel tanımı), 8.4 (GPIO register'ları), 7.3 (RCC register'ları).
- STMicroelectronics, <i>DS8626</i>, Rev 12. Table 9 (alternate function), Bölüm 6.3.16 (I/O karakteristikleri).
- STMicroelectronics, <i>UM1472</i>, Rev 9. Bölüm 7.5 (LED'ler), 7.6 (butonlar).
- Jack G. Ganssle, ["A Guide to Debouncing"](https://www.ganssle.com/debouncing.htm) (sıçramanın ölçümleri ve yazılım/donanım çözümleri).
- Elecia White, <i>Making Embedded Systems</i>, 2. baskı, O'Reilly. Katmanlı tasarım, sürücü arayüzleri ve test edilebilirlik.
- James W. Grenning, <i>Test-Driven Development for Embedded C</i>, Pragmatic Bookshelf. Donanımdan ayrılmış kodu test etmek.

---

[← Bölüm 14: RCC: Saat Ağacı ve Çevre Birimi Saatleri](14_rcc.md) · [İçindekiler](README.md) · [Bölüm 16: İstisnalar, Kesmeler ve NVIC →](16_nvic.md)
