# Not 2 — GPIO: Genel Amaçlı Giriş/Çıkış

> <b>Bu notta:</b>
> - Kaynakların GPIO'yu nasıl öğrettiği ve bare-metal GPIO kodunun dört adımı
> - Bir pinin içi: giriş yolu, çıkış yolu, Schmitt tetikleyici, pull dirençleri
> - On register'ın hepsi: reset değerleri (A ve B portu neden farklı?), bit kodları, kilit dizisi
> - Atomik yazma: ODR'nin tuzağı, BSRR ve bit-band
> - Alternate function seçimi, kart pinleri, elektriksel sınırlar, kullanılmayan pinler
> - GPIO yardımcı kodu: grup yapılandırma, grup yazma, kilit, pin dökümü, pin adı çözümleme
> - Teorik, kodlama ve mülakat soruları; beş proje
>
> <b>Ön koşul:</b> [Not 1 — RCC](../01_rcc/01_rcc.md) (saat açmak, `bm.h`) ve kitapta [Bölüm 15](../../chapters/15_gpio.md) (GPIO sürücüsü).
>
> <b>Kod:</b> `notes/02_gpio/code/`, ortak `notes/common/bm.h`

---

## 1. Bare-Metal GPIO Nasıl Yazılır?

### 1.1 Dört adım

Bütün kaynaklarda GPIO kodu aynı dört adımdan oluşur:

1. <b>Saati aç:</b> `RCC_AHB1ENR` içindeki GPIOxEN biti (Not 1, kural 1).
2. <b>Pini yapılandır:</b> mod (MODER), çıkış tipi (OTYPER), hız (OSPEEDR), pull (PUPDR), gerekiyorsa AF numarası (AFRL/AFRH).
3. <b>Kullan:</b> okumak için IDR, yazmak için BSRR (ya da ODR).
4. <b>Doğrula:</b> register'ları geri oku, pini ölç.

Fark, bu adımların ne kadar iyi paketlendiğindedir.

### 1.2 Kaynaklar ne öğretiyor?

| Kaynak | Yaklaşım | Bu nottaki karşılığı |
|---|---|---|
| Udemy — <b>Mastering Microcontroller and Embedded Driver Development</b> (FastBit, MCU1) | GPIO sürücüsü ilk yazılan sürücüdür. Bir <b>handle</b> (port taban adresi + `PinConfig` struct'ı: pin numarası, mod, hız, pull, çıkış tipi, AF) alır. API: `PeriClockControl`, `Init`, `DeInit` (RSTR ile), `ReadFromInputPin`, `ReadFromInputPort`, `WriteToOutputPin`, `ToggleOutputPin`, `IRQConfig`, `IRQHandling`. | Kitaptaki `gpio_t`/`gpio_config_t`; burada grup sürümleri (11) |
| YouTube/web — <b>ControllersTech</b>, "GPIO output config using registers" | RCC'de saat → MODER = 01 → OTYPER = 0 → OSPEEDR → PUPDR → BSRR/ODR. Kodlar 2 bitlik alanları tek tek kaydırarak yazar. | 10. bölüm |
| GitHub — <b>cpq/bare-metal-programming-guide</b> | `PIN('A', 5)` ile tek sayıda port + pin, `gpio_set_mode()`, `gpio_write()` BSRR ile. | `gpio_parse()` (11) |
| ST Community | BSRR iki 16 bitlik yarıdır: alt yarı kurar, üst yarı temizler. Aynı pinde ikisi birden 1 ise kurma kazanır. | 6.2 |
| ST AN4899 "GPIO configuration for STM32 MCUs" | Hiçbir pin boşta (floating) kalmamalı. Kullanılmayan pin analog moda alınır: giriş Schmitt tetikleyicisi kapanır, akım azalır. | 9. bölüm, `gpio_unused_to_analog()` |
| Üniversite ders notları, HOVS Substack | Register listesi ve LED/buton örnekleri. | 4–5. bölümler |
| Genel kaynaklar (EmbeddedRelated, satıcı belgeleri) | Push-pull iki transistörle iki yönü de sürer. Open-drain sadece aşağı çeker; hattı direnç yukarı çeker. Paylaşılan hatlar (I2C) bu yüzden open-drain'dir. | 3.2 |

> [!NOTE]
> Kurs içerikleri zamanla değişir. Kesin bilgi RM0090 Bölüm 8, DS8626 (elektriksel değerler, AF tablosu) ve UM1472'dir (kart).

### 1.3 Not 1'den gelenler

- `bm.h`: `bm_field_write`, `BM_CHECK`, `bm_status_t`. Bu notta bir ekleme var: `bm_irq_save()` / `bm_irq_restore()`. Kısa kritik bölgeler için (kilit dizisi, ODR'ye RMW) kesmeleri kapatıp eski durumu geri yükler.
- `rcc_enable(RCC_GPIOx)`: port saatini açar ve errata 2.2.13 için geri okur.

---

## 2. Bir Pinin İçi

RM0090 Figure 25'in (s. 270) sadeleştirilmiş hali:

```text
                                   ┌──────────── Analog (ADC/DAC) ◄────────┐
                                   │                                       │
   Giriş yolu    IDR ◄── Schmitt tetikleyici ◄──┬─────────────────────────┤
                 AF girişi ◄───────────┘        │                          │
                                         pull-up (≈40 kΩ, PUPDR=01)        │
                                         pull-down (≈40 kΩ, PUPDR=10)      │
                                                │                          │
   Çıkış yolu    BSRR ─► ODR ─┐                 │                          │
                 AF çıkışı ───┴─► çıkış kontrol ─┬─► P-MOS (VDD'ye) ──────┤─── PIN
                                 (MODER, OTYPER) └─► N-MOS (VSS'e) ───────┘
                                                     koruma diyotları
```

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.3, Figure 25 "Basic structure of a 5 V-tolerant I/O port bit", s. 270</sub>

Bu şemadan çıkan dört sonuç:

1. <b>Giriş yolu hep bağlıdır.</b> Pin çıkışken de IDR okunabilir: IDR pindeki gerçek seviyeyi verir, ODR ise senin yazdığın değeri. Open-drain çıkış 1 yazıldığı halde IDR 0 okuyorsa hattı başka biri aşağı çekiyordur.
2. <b>Schmitt tetikleyici</b> girişte gürültüye karşı histerezis sağlar. Analog modda kapanır. Bu yüzden analog mod en az akım çeken moddur.
3. <b>Pull dirençleri zayıftır:</b> yaklaşık 40 kΩ (DS8626 Table 48: 30–50 kΩ). Uzun kablo, I2C hızı ya da gürültülü ortam için yetmez; dış direnç gerekir.
4. <b>IDR her AHB1 saat çevriminde örneklenir</b> (RM0090 8.3.1). Hızlı değişen bir sinyali okumak sorun değil; ama yazdığın değerin IDR'de görünmesi bir iki çevrim sürer.

---

## 3. Dört Mod ve Bileşimleri

### 3.1 MODER

| MODER | Mod | Kullanım |
|---|---|---|
| 00 | Giriş (input) | Buton, sensör çıkışı, dijital sinyal. <b>Resetten sonra çoğu pin buradadır.</b> |
| 01 | Genel amaçlı çıkış | LED, röle, chip select, reset hattı |
| 10 | Alternate function | Pini bir çevre birimine bağlar: USART TX/RX, SPI, I2C, TIM kanalı, MCO, SWD |
| 11 | Analog | ADC girişi, DAC çıkışı, <b>kullanılmayan pin</b> |

### 3.2 Bileşimler (RM0090 Table 36'nın özeti)

| MODER | OTYPER | PUPDR | Sonuç | Örnek |
|---|---|---|---|---|
| 00 | — | 00 | Giriş, boşta (floating) | Dışarıdan sürülen hat |
| 00 | — | 01 / 10 | Giriş, pull-up / pull-down | Butonun öbür ucu GND / VDD ise |
| 01 | 0 | 00 | Push-pull çıkış | LED, CS |
| 01 | 1 | 00 / 01 | Open-drain çıkış (dış ya da iç pull-up ile) | Yazılımla I2C, wired-AND hat, 5 V'luk karşı taraf |
| 10 | 0 | 00 | AF push-pull | USART TX, SPI SCK/MOSI, PWM |
| 10 | 1 | 01 ya da dış direnç | AF open-drain | I2C SCL/SDA |
| 11 | — | 00 | Analog | ADC, DAC, kullanılmayan pin |

> [!IMPORTANT]
> <b>Push-pull ile open-drain farkı:</b> Push-pull hem 1'i (P-MOS) hem 0'ı (N-MOS) sürer. Open-drain sadece 0'ı sürer; 1 yazınca pin "bırakılır" ve seviyeyi pull-up belirler. İki push-pull çıkışı aynı hatta bağlayıp biri 1, öbürü 0 sürerse VDD'den GND'ye kısa devre olur. Open-drain'de bu olmaz: herkes sadece aşağı çeker, hattın seviyesi bütün çıkışların VE'sidir (wired-AND).

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.3, Table 36 "Port bit configuration table", s. 270–271</sub>

---

## 4. Register Haritası

Her port 0x400 byte'lık bir bloktur. GPIOA `0x4002 0000`'dadır; GPIOx = `0x4002 0000 + x × 0x400` (A = 0 … I = 8). Hepsi AHB1'de, HCLK ile çalışır.

| Ofset | Register | Pin başına | Görevi |
|---|---|---|---|
| 0x00 | `GPIOx_MODER` | 2 bit | Mod |
| 0x04 | `GPIOx_OTYPER` | 1 bit (bit 15:0) | 0 push-pull, 1 open-drain |
| 0x08 | `GPIOx_OSPEEDR` | 2 bit | Çıkış kenar hızı |
| 0x0C | `GPIOx_PUPDR` | 2 bit | 00 yok, 01 pull-up, 10 pull-down, 11 ayrılmış |
| 0x10 | `GPIOx_IDR` | 1 bit (salt okunur) | Pindeki gerçek seviye |
| 0x14 | `GPIOx_ODR` | 1 bit | Çıkış verisi |
| 0x18 | `GPIOx_BSRR` | 2 bit (salt yazılır) | Bit 15:0 kur (BSy), bit 31:16 temizle (BRy) |
| 0x1C | `GPIOx_LCKR` | 1 bit + LCKK (bit 16) | Yapılandırma kilidi |
| 0x20 | `GPIOx_AFRL` | 4 bit | Pin 0–7 için AF numarası |
| 0x24 | `GPIOx_AFRH` | 4 bit | Pin 8–15 için AF numarası |

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.4.1–8.4.11, s. 283–289</sub>

### 4.1 Reset değerleri: A ve B portu neden farklı?

| Register | Port A | Port B | Diğerleri |
|---|---|---|---|
| MODER | `0xA800 0000` | `0x0000 0280` | 0 |
| OSPEEDR | `0x0C00 0000` | `0x0000 00C0` | 0 |
| PUPDR | `0x6400 0000` | `0x0000 0100` | 0 |

Çöz: `0xA800 0000` = PA15, PA14, PA13'ün MODER alanları 10 (AF). `0x280` = PB4 ve PB3 AF. Bunlar <b>JTAG/SWD hata ayıklama pinleridir</b>: PA13 SWDIO, PA14 SWCLK, PA15 JTDI, PB3 JTDO/SWO, PB4 NJTRST (RM0090 Table 37). PUPDR değerleri de JTAG'ın istediği pull'lardır: PA15 ve PA13 pull-up, PA14 pull-down, PB4 pull-up. PA13'ün hızı (OSPEEDR) en yüksektir.

> [!WARNING]
> Bütün portu `GPIOA->MODER = 0x0000 0001;` gibi `=` ile yazarsan PA13/PA14'ün AF ayarını silersin. Program çalışmaya devam eder ama <b>hata ayıklayıcı bir daha bağlanamaz</b>. Kurtarmak için BOOT0'ı 1 yapıp ya da "connect under reset" ile bağlanıp Flash'ı silmen gerekir. Her zaman sadece kendi pininin alanını yaz.

---

## 5. Register Ayrıntıları

### 5.1 MODER, OTYPER, PUPDR

2 bitlik alanlar: pin y'nin alanı bit `2y+1 : 2y`'dir. PD13'ü çıkış yapmak:

```c
GPIOD->MODER = (GPIOD->MODER & ~(3u << 26)) | (1u << 26);   /* MODER13 = 01 */
```

Grup halinde (PD12–PD15 dördü birden) `gpio_mask2()` ve `gpio_rep2()` maskeleri üretir:

```c
uint16_t leds = 0xF000u;                                        /* pin 12..15 */
GPIOD->MODER = (GPIOD->MODER & ~gpio_mask2(leds))               /* 0xFF000000 */
             | gpio_rep2(leds, GPIO_MODE_OUTPUT);               /* 0x55000000 */
```

Dört ayrı RMW yerine tek RMW: daha kısa, ve dört pin aynı anda çıkış olur.

### 5.2 OSPEEDR: hız ne demek?

OSPEEDR frekansı değil, çıkışın <b>kenar dikliğini</b> (yükselme/düşme süresi) seçer. Hızlı kenar yüksek frekansı mümkün kılar ama gürültü (EMI), çınlama (ringing) ve akım darbesi getirir.

| OSPEEDR | Ad | En yüksek frekans (VDD > 2.7 V) |
|---|---|---|
| 00 | Low | 4 MHz (50 pF), 8 MHz (10 pF) |
| 01 | Medium | 25 MHz (50 pF), 50 MHz (10 pF) |
| 10 | High (Fast) | 50 MHz (40 pF), 100 MHz (10 pF) |
| 11 | Very high | 100 MHz (30 pF), 180 MHz (10 pF) |

<sub>Kaynak: DS8626 Rev 12, Table 50 "I/O AC characteristics", s. 119–120</sub>

Kural: <b>işi gören en düşük hız.</b> LED ve buton için Low. 115200 baud UART için Low/Medium. 10–40 MHz SPI için High. MCO ve SDIO için Very high.

### 5.3 IDR ve ODR

- <b>IDR</b> salt okunur. Pindeki gerçek seviyeyi verir (giriş, çıkış ya da AF modunda).
- <b>ODR</b> okunur/yazılır. Çıkışa ne yazdığını tutar. ODR'ye `^=` ya da `|=` yazmak bir <b>read-modify-write</b>'tır (bkz. 6.1).

### 5.4 BSRR: atomik kur/temizle

```text
 bit 31 ........ 16 | 15 ........ 0
     BR15 ... BR0   |  BS15 ... BS0
     1 = ODRy'yi 0  |  1 = ODRy'yi 1        0 yazılan bitler etkisiz
```

- Sadece yazılır; okununca 0 döner.
- Aynı pinde hem BSy hem BRy 1 ise <b>BSy (kurma) kazanır</b>.
- Tek bir 32 bit yazmayla istediğin pinleri 1, istediklerini 0 yaparsın; diğerlerine dokunulmaz.

```c
GPIOD->BSRR = 1u << 12;                 /* PD12 = 1 */
GPIOD->BSRR = 1u << (12 + 16);          /* PD12 = 0 */
GPIOD->BSRR = gpio_bsrr_value(0xF000u, 0x5000u);   /* PD12,14 = 1; PD13,15 = 0: tek yazma */
```

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.4.7 "GPIO port bit set/reset register (GPIOx_BSRR)", s. 286</sub>

### 5.5 LCKR: yapılandırmayı kilitlemek

Kilitlenen pinin MODER, OTYPER, OSPEEDR, PUPDR ve AFR alanları bir sonraki resete kadar değiştirilemez. ODR/BSRR ile çıkış değeri değiştirilebilir; kilit sadece <b>yapılandırmayı</b> dondurur. Amacı: kaçak bir işaretçinin ya da hatalı kodun kritik bir pini (motor sürücüsü, güç anahtarı) yanlışlıkla giriş yapmasını engellemek.

Kilit dizisi (sadece 32 bit erişim, LCK[15:0] dizi boyunca aynı kalmalı):

```text
WR LCKR = LCKK(1) + LCK[15:0]
WR LCKR = LCKK(0) + LCK[15:0]
WR LCKR = LCKK(1) + LCK[15:0]
RD LCKR
RD LCKR  -> LCKK = 1 ise kilit etkin
```

Dizideki herhangi bir hata kilidi iptal eder. Bu yüzden `gpio_lock()` diziyi kesmeler kapalıyken yapar.

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.4.8 "GPIO port configuration lock register (GPIOx_LCKR)", s. 286–287</sub>

### 5.6 AFRL / AFRH

Pin başına 4 bit: AF0..AF15. Pin 0–7 AFRL'de (`AFR[0]`), 8–15 AFRH'de (`AFR[1]`). Pin y için alan: `AFR[y / 8]`, konum `4 × (y % 8)`.

> [!TIP]
> Sıralama: <b>önce AFR, sonra MODER = 10</b>. Önce MODER'ı AF yaparsan pin, AFR'de o an hangi numara varsa (resette AF0) kısa bir süre o birime bağlanır. Kitaptaki `gpio_init` ve buradaki `gpio_apply_many` AFR'yi önce yazar.

---

## 6. Atomik Erişim

### 6.1 ODR'nin tuzağı

```c
GPIOD->ODR ^= (1u << 12);      /* main: LED'i değiştir */
```

Bu satır üç komuttur: oku (LDR), değiştir (EOR), yaz (STR). Okuma ile yazma arasında bir kesme gelip aynı portta PD14'ü 1 yaparsa, main elindeki <b>eski</b> değeri geri yazar ve PD14'ün değişikliği kaybolur.

```text
main:  LDR r0, ODR       (r0 = 0x0000)
       ---- kesme: ODR |= 1<<14  -> ODR = 0x4000 ----
main:  EOR r0, #0x1000   (r0 = 0x1000)
main:  STR r0, ODR       (ODR = 0x1000: PD14 sessizce 0'a döndü)
```

### 6.2 Üç güvenli yol

| Yol | Nasıl | Ne zaman |
|---|---|---|
| <b>BSRR</b> | Tek yazma; okuma yok | Her zaman ilk tercih. Toggle için ODR'yi oku, BSRR'ye yaz (kitaptaki `gpio_toggle`): okuma eski olsa bile başka pinler etkilenmez. |
| <b>Bit-band</b> | Her bit için ayrı bir 32 bitlik takma adres. Takma adrese 1/0 yazmak donanımda atomik bir RMW yapar. | Tek bit, BSRR'si olmayan register'lar (ör. bir çevre biriminin CR biti) |
| <b>Kritik bölge</b> | `k = bm_irq_save(); ... ; bm_irq_restore(k);` | Birden çok register'ı birlikte değiştirmek gerektiğinde |

### 6.3 Bit-band

Cortex-M4'te `0x4000 0000–0x400F FFFF` çevre birimi bölgesinin her biti, `0x4200 0000`'dan başlayan bölgede bir kelimeye eşlenir:

```text
takma adres = 0x4200 0000 + (register_adresi − 0x4000 0000) × 32 + bit × 4
GPIOD_ODR (0x4002 0C14), bit 12  ->  0x4200 0000 + 0x20C14 × 32 + 48 = 0x4241 82B0
```

```c
#define PD12_BB  (*(volatile uint32_t *)gpio_bitband_addr(0x40020C14u, 12u))
PD12_BB = 1u;                  /* sadece ODR bit 12 değişir, atomik */
```

GPIO AHB1'de ama bölgenin içinde (0x4002 xxxx). AHB2'deki birimler (USB OTG FS, 0x5000 0000) bu bölgenin dışındadır. `gpio_bitband_addr()` bölge dışı adres için 0 döndürür.

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.2.5 "Bit-banding", Table 15, s. 32</sub>

---

## 7. Alternate Function

### 7.1 AF numarası nasıl bulunur?

AF numarası RM0090'da değil, <b>datasheet'te</b>dir: DS8626 Table 9 "Alternate function mapping" (s. 64–). Satır pin, sütun AF0..AF15'tir. Hücre o pinde o AF numarasıyla hangi sinyalin çıktığını söyler. Kural olarak bir çevre birimi ailesi hep aynı AF'yi kullanır:

| AF | Birimler |
|---|---|
| AF0 | Sistem: MCO1/2, SWD/JTAG, RTC_REFIN |
| AF1 | TIM1, TIM2 |
| AF2 | TIM3, TIM4, TIM5 |
| AF3 | TIM8, TIM9, TIM10, TIM11 |
| AF4 | I2C1, I2C2, I2C3 |
| AF5 | SPI1, SPI2 (I2S2) |
| AF6 | SPI3 (I2S3) |
| AF7 | USART1, USART2, USART3 |
| AF8 | UART4, UART5, USART6 |
| AF9 | CAN1, CAN2, TIM12–14 |
| AF10 | OTG_FS, OTG_HS |
| AF11 | ETH |
| AF12 | FSMC, SDIO, OTG_HS (FS modu) |
| AF13 | DCMI |
| AF15 | EVENTOUT |

### 7.2 Sık kullanılan eşlemeler (STM32F407)

| Sinyal | Pin | AF | MB997'de dikkat |
|---|---|---|---|
| USART2 TX / RX | PA2 / PA3 | 7 | Boş: ilk UART için en iyi seçim |
| USART1 TX / RX | PB6 / PB7 | 7 | PA9/PA10 de olur ama PA9 USB VBUS'a bağlı |
| USART3 TX / RX | PD8 / PD9 | 7 | PB10/PB11 de olur; PB10 mikrofonun saati |
| SPI1 SCK / MISO / MOSI | PA5 / PA6 / PA7 | 5 | Karttaki ivmeölçere bağlı (CS = PE3) |
| SPI2 SCK / MISO / MOSI | PB13 / PB14 / PB15 | 5 | Boş |
| I2C1 SCL / SDA | PB6 / PB9 ya da PB8 / PB9 | 4 | PB6/PB9 ses çipinin I2C'si (open-drain gerekir) |
| I2C2 SCL / SDA | PB10 / PB11 | 4 | PB10 mikrofon saati |
| TIM4 CH1..CH4 | PD12..PD15 | 2 | Dört LED: PWM ile parlaklık |
| TIM2 CH1 | PA0 / PA5 / PA15 | 1 | PA0 kullanıcı butonu |
| CAN1 RX / TX | PD0 / PD1 ya da PB8 / PB9 | 9 | Dış transceiver gerekir |
| MCO1 / MCO2 | PA8 / PC9 | 0 | Not 1, 11.3 |

<sub>Kaynak: DS8626 Rev 12, Table 9 "Alternate function mapping", s. 64–72; UM1472 Rev 9, Table 7, s. 26–</sub>

### 7.3 Örnek: USART2 pinleri

```c
const gpio_config_t uart = { .mode = GPIO_MODE_AF, .speed = GPIO_SPEED_HIGH,
                             .pull = GPIO_PULL_UP, .af = 7u };
gpio_init_many(GPIOA, GPIO_PIN(2) | GPIO_PIN(3), &uart);
/* Sonuç (host testinin gerçek çıktısı, GPIOA reset değerinden başlayarak):
   MODER=A80000A0  OSPEEDR=000000A0  PUPDR=64000050  AFRL=00007700
   SWD pinlerinin bitleri (A8.., 64..) korundu. */
```

RX hattına pull-up: karşı taraf bağlı değilken hat boşta kalmasın, UART sahte başlangıç biti görmesin.

---

## 8. Elektriksel Sınırlar

| Büyüklük | Değer | Belge |
|---|---|---|
| Pin başına akım (vermek ya da çekmek) | En çok <b>25 mA</b> | DS8626 Table 12 |
| Bütün pinlerin toplamı (VDD'den / VSS'e) | En çok <b>240 mA</b> | DS8626 Table 12 |
| Pull-up / pull-down direnci | 30–50 kΩ (tipik 40) | DS8626 Table 48 |
| 5 V toleransı | "FT" pinler 5 V'a dayanır; <b>analog modda ve osilatör pinlerinde (PC14, PC15, PH0, PH1) değil</b> | DS8626 Table 7 dipnotu |
| Enjeksiyon akımı (FT pin) | −5 / +0 mA | DS8626 Table 12 |

<sub>Kaynak: DS8626 Rev 12, Table 12 "Current characteristics", s. 81 ve Table 48 "I/O static characteristics", s. 116</sub>

Pratik sonuçlar:

- LED'i pinden doğrudan değil, seri dirençle sür. 3.3 V, kırmızı LED (≈2 V), 5 mA: R = (3.3 − 2) / 0.005 ≈ 270 Ω. Kartın LED'lerinde dirençler var.
- Röle, motor, büyük yük: transistör ya da MOSFET sürücüsü. Pin sadece kapıyı sürer.
- 5 V'luk bir sinyali okumak: FT pini <b>dijital giriş</b> olarak kullan. 5 V'luk bir hattı sürmek: open-drain + 5 V'a dış pull-up (pin FT olmalı). Pin hiçbir zaman 5 V'a push-pull ile 1 sürmez; çıkışı 3.3 V'tur.
- Uzun kablo, ESD: seri direnç (100 Ω–1 kΩ) ve TVS diyodu.

---

## 9. Kart Pinleri (MB997) ve Kullanılmayan Pinler

| Pin | Kartta | Not |
|---|---|---|
| PA0 | Kullanıcı butonu B1 (mavi) | Basılıyken 1; kartta aşağı çekme direnci var |
| PD12 / PD13 / PD14 / PD15 | LED yeşil / turuncu / kırmızı / mavi | 1 = yanık; TIM4 CH1..4 |
| PA13 / PA14 | SWDIO / SWCLK | <b>Dokunma</b> |
| PB3 | SWO (ST-LINK) | İzleme çıkışı |
| PA9, PA11, PA12, PA10 | USB OTG FS: VBUS, DM, DP, ID | PA9'da yeşil VBUS LED'i |
| PC0 / PD5 | USB güç anahtarı / aşırı akım (kırmızı LED) | |
| PA5 / PA6 / PA7, PE3, PE0 / PE1 | İvmeölçer: SPI1, CS, INT1 / INT2 | |
| PD4, PB6 / PB9, PC7 / PC10 / PC12 / PA4 | Ses çipi: reset, I2C, I2S | |
| PB10, PC3 | MEMS mikrofon: saat, veri | |
| PH0 / PH1 | HSE 8 MHz | Osilatör pini, FT değil |
| PC14 / PC15 | LSE (X3 takılı değil) | Osilatör pini, FT değil |

Tam liste: UM1472 Table 7'de "Free I/O" sütunu. Kendi devren için boş pinleri oradan seç.

<b>Kullanılmayan pinler (AN4899):</b> Boşta (floating) bir giriş, gürültüyle 0 ile 1 arasında gidip gelir. Giriş tamponunun iki transistörü aynı anda kısmen iletime geçer ve gereksiz akım çeker. Çözüm: pini <b>analog moda</b> al (Schmitt tetikleyicisi kapanır) ya da pull ile sabit bir seviyeye bağla. `gpio_unused_to_analog()` bunu yapar ve PA13/PA14'ü reddeder.

---

## 10. Adım Adım Örnekler

```c
/* LED: push-pull çıkış, düşük hız */
const gpio_config_t led = { .mode = GPIO_MODE_OUTPUT };
gpio_init(LED_GREEN, &led);
gpio_write(LED_GREEN, 1);                                   /* BSRR */

/* Buton: giriş. Kartta dış pull-down var; dış direnç yoksa .pull = GPIO_PULL_DOWN */
const gpio_config_t btn = { .mode = GPIO_MODE_INPUT };
gpio_init(BUTTON_USER, &btn);
int pressed = gpio_read(BUTTON_USER);                       /* IDR */

/* I2C1: open-drain AF4. İç pull-up 40 kΩ ancak düşük hız denemesine yeter */
const gpio_config_t i2c = { .mode = GPIO_MODE_AF, .otype = GPIO_OTYPE_OPENDRAIN,
                            .speed = GPIO_SPEED_HIGH, .pull = GPIO_PULL_UP, .af = 4u };
gpio_init_many(GPIOB, GPIO_PIN(6) | GPIO_PIN(9), &i2c);

/* Dört LED'e aynı anda 4 bitlik değer */
gpio_write_group(GPIOD, 0xF000u, (uint16_t)(value << 12));

/* Kullanılmayan pinler */
gpio_unused_to_analog(GPIOE, GPIO_PIN(7) | GPIO_PIN(8) | GPIO_PIN(9));
```

> [!NOTE]
> Butonun sıçraması (bounce) birkaç milisaniye sürer; tek basış onlarca kenar üretir. Kitaptaki `debounce` sürücüsü (Bölüm 15.7) her ~1 ms okuyup 20 ardışık aynı okumada durumu değiştirir. Proje 1 bunu kullanır.

---

## 11. Yardımcı Kod

### 11.1 Dosyalar

| Dosya | İçerik |
|---|---|
| `notes/common/bm.h` | Ortak yardımcılar; bu notta `bm_irq_save/restore` eklendi |
| `notes/02_gpio/code/gpio_helper.h` | API |
| `notes/02_gpio/code/gpio_helper_calc.c` | Maskeler, BSRR değeri, bit-band adresi, çözümleme, pin adı (donanımsız) |
| `notes/02_gpio/code/gpio_helper.c` | Grup yapılandırma, kilit, analog, döküm |
| `notes/02_gpio/code/test/gpio_helper_test.c` | Host testleri (sahte port ile) |
| `notes/02_gpio/code/examples/led_counter/` | Proje 1 |
| `notes/02_gpio/code/examples/lock_inspect/` | Proje 2 |

Yardımcılar kitabın `gpio.{h,c}` sürücüsünü değiştirmez. `gpio_config_t`, `gpio_init`, `gpio_write`, `gpio_read`, `gpio_toggle` ondan gelir.

### 11.2 API

| Fonksiyon | Donanım | İş |
|---|---|---|
| `GPIO_PIN(n)`, `GPIO_PINS_ALL` | — | Pin maskesi |
| `gpio_mask2(pins)` / `gpio_rep2(pins, kod)` | Hayır | 2 bitlik alanlar (MODER, OSPEEDR, PUPDR) için maske ve değer |
| `gpio_mask4(pins8)` / `gpio_rep4(pins8, af)` | Hayır | AFRL/AFRH için |
| `gpio_bsrr_value(mask, value)` | Hayır | Maskeli değeri tek BSRR kelimesine çevirir |
| `gpio_bitband_addr(adres, bit)` | Hayır | Bit-band takma adresi; bölge dışında 0 |
| `gpio_decode(&snap, pin)` | Hayır | Register değerlerinden pinin `gpio_config_t`'si |
| `gpio_parse("PD12", &port, &pin)` | Hayır | Pin adını çözer (komut satırı, yapılandırma dosyası) |
| `gpio_mode_name(mod)` | Hayır | "IN", "OUT", "AF", "AN" |
| `gpio_apply_many(g, pins, &cfg)` | Register | Aynı ayarı birçok pine; register başına tek RMW; saat açmaz |
| `gpio_init_many(g, pins, &cfg)` | Evet | Saati açar + `gpio_apply_many` |
| `gpio_write_group(g, mask, value)` | Evet | Tek BSRR yazması |
| `gpio_read_group(g, mask)` | Evet | `IDR & mask` |
| `gpio_lock(g, pins)` | Evet | LCKR dizisi; `BM_OK` ya da `BM_EBUSY` |
| `gpio_unused_to_analog(g, pins)` | Evet | Analog mod; PA13/PA14'ü reddeder |
| `gpio_snapshot(g, &snap)` | Evet | Port register'larının kopyası |

### 11.3 Derleme ve test

```bash
cd notes/02_gpio/code
mingw32-make test                # host: gcc
mingw32-make all                 # test + iki örnek
mingw32-make flash APP=led_counter
```

Host testinin gerçek çıktısı. `gpio_apply_many` saat açmadığı için bellekteki bir `GPIO_TypeDef` üzerinde çalışır ve register'lara ne yazdığı görülür:

```text
PD12-15 OUT  MODER=55000000 OTYPER=0000 OSPEEDR=00000000 PUPDR=00000000 AFRL=00000000
PA2/3 AF7    MODER=A80000A0 OTYPER=0000 OSPEEDR=000000A0 PUPDR=64000050 AFRL=00007700
PB6/7 AF4 OD MODER=0000A000 OTYPER=00C0 OSPEEDR=00000000 PUPDR=00000000 AFRL=44000000

PA0   mod=IN  tip=PP hız=0 pull=0 af=0
PA13  mod=AF  tip=PP hız=3 pull=1 af=0
PA14  mod=AF  tip=PP hız=0 pull=2 af=0
PA15  mod=AF  tip=PP hız=0 pull=1 af=0

Tüm testler geçti (0 hata)
```

İkinci blok, GPIOA'nın reset değerlerinin `gpio_decode()` ile çözümü: 4.1'deki JTAG/SWD ayarı.

```text
arm-none-eabi-size led_counter.elf
   text    data     bss     dec     hex filename
   1532       0       8    1540     604 led_counter.elf
arm-none-eabi-size lock_inspect.elf
   text    data     bss     dec     hex filename
   1824       0     240    2064     810 lock_inspect.elf
```

> [!NOTE]
> Testi yazarken bit-band adresinin beklenen değerini elle yanlış hesapladım (0x42418290). Test başarısız oldu; kod doğruydu: 0x20C14 × 32 = 0x418280, +12 × 4 = 0x4182B0. Saf fonksiyon ile test bu tür hataları kartı açmadan yakalar. Hatanın kodda mı testte mi olduğuna formülle tekrar bakarak karar verilir.

---

## 12. Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Pin hiç değişmiyor, register'lar 0 | Port saati kapalı | `rcc_enable(RCC_GPIOx)` ya da `gpio_init` |
| Kod yüklendikten sonra hata ayıklayıcı bağlanamıyor | PA13/PA14 MODER'ı `=` ile ezildi | Sadece kendi alanını yaz. Kurtarma: "connect under reset" ya da BOOT0 = 1 ile Flash'ı sil |
| Buton bazen tek basışta birkaç kez sayıyor | Sıçrama (bounce) | Debounce (Bölüm 15.7) |
| Buton girişi rastgele 0/1 okuyor | Pin boşta, pull yok | PUPDR ile pull-up/down ya da dış direnç |
| Bir LED değişince başka bir LED geri dönüyor | ODR'ye RMW + kesme yarışı | BSRR, bit-band ya da kritik bölge |
| UART/SPI pini sinyal vermiyor | MODER AF değil ya da AF numarası yanlış | DS8626 Table 9; `gpio_decode()` ile kontrol |
| I2C hattı hep 0 ya da kenarları çok yavaş | Push-pull seçilmiş ya da pull-up yok/zayıf | Open-drain + 2.2–10 kΩ dış pull-up |
| Open-drain çıkışa 1 yazdım, pin 0 kalıyor | Pull-up yok ya da hattı başka biri çekiyor | Pull-up ekle; IDR ile hattı oku |
| PC14/PC15 ya da PH0/PH1 GPIO olarak çalışmıyor | Kartta osilatör/kristal bağlantısı, LSE/HSE açık | UM1472 7.11; osilatörü kapat |
| Pin ısınıyor, MCU resetleniyor | Pin akım sınırı (25 mA) ya da toplam (240 mA) aşıldı | Seri direnç, transistör |
| Analog mod ayarladım ama ADC yanlış okuyor | Pull açık bırakılmış | Analog modda PUPDR = 00 |
| Kilitlediğim pinin ayarı değişti | Kilit dizisi bozuldu (arada başka yazma, 16 bit erişim) | Diziyi kesmesiz yap, LCKK'yi oku |
| Kilitli pini yeniden yapılandıramıyorum | Kilit tasarım gereği sadece resetle kalkar | Reset at |
| Hızlı sinyalde çınlama, EMI testinden kalma | OSPEEDR gereğinden yüksek | En düşük yeterli hız |

---

## 13. Sorular

### 13.1 Teorik sorular

1. GPIO port saatinin açık olup olmadığını register'a bakarak nasıl anlarsın? Saat kapalıyken MODER okunursa ne gelir?
2. Resetten sonra GPIOA_MODER neden `0xA800 0000`'dır? Bu değeri `=` ile ezmenin sonucu nedir?
3. Push-pull ve open-drain çıkışın iç yapısını ve kullanım yerlerini karşılaştır. Wired-AND nedir?
4. IDR ile ODR arasındaki fark nedir? Bir çıkış pininin IDR'si ODR'den farklı olabilir mi? Ne zaman?
5. OSPEEDR neyi değiştirir? Bir LED için neden "very high" seçilmez?
6. BSRR'nin yapısını anlat. Aynı pin için BS ve BR birlikte 1 yazılırsa ne olur?
7. `GPIOD->ODR ^= 1 << 12;` satırı neden atomik değildir? Bir kesme senaryosuyla açıkla.
8. Bit-band takma adresi nasıl hesaplanır? GPIOD_ODR bit 15'in adresi nedir?
9. Bir pinin AF numarası hangi belgededir? USART2_TX için pin ve AF nedir?
10. AF modunda MODER ile AFR'nin yazılma sırası neden önemlidir?
11. LCKR kilit dizisini yaz. Kilit neyi kilitler, neyi kilitlemez? Nasıl açılır?
12. Kullanılmayan bir pini neden boşta bırakmamalıyız? AN4899 ne önerir?
13. Dahili pull-up kaç kΩ'dur? I2C için neden çoğu zaman yetmez?
14. "FT" pin ne demektir? Hangi durumlarda 5 V'a dayanmaz?

### 13.2 Kodlama soruları

<b>K1.</b> `void gpio_set_mode(GPIO_TypeDef *g, uint32_t pin, uint32_t mode)`: sadece o pinin MODER alanını değiştirsin. Geçersiz parametrede hiçbir şey yapmasın.

<b>Çözüm:</b>

```c
void gpio_set_mode(GPIO_TypeDef *g, uint32_t pin, uint32_t mode)
{
    if (pin > 15u || mode > 3u) {
        return;
    }
    bm_field_write(&g->MODER, 3u << (2u * pin), 2u * pin, mode);    /* MODERy */
}
```

<b>K2.</b> Butona basılınca LED'i değiştiren kodu ODR kullanmadan, BSRR ile yaz. Toggle için ne okunmalı?

<b>Çözüm:</b>

```c
void led_toggle_bsrr(GPIO_TypeDef *g, uint32_t pin)
{
    uint32_t m = 1u << pin;
    g->BSRR = (g->ODR & m) ? (m << 16) : m;     /* 1 ise temizle, 0 ise kur */
}
```

ODR okunur (IDR değil): çıkışın "istenen" değeri ODR'dedir. Open-drain bir pinde IDR, hattı başka biri çektiği için ODR'den farklı olabilir. ODR okuması eski kalsa bile yazma sadece bu pini etkiler.

<b>K3.</b> 8 bitlik bir değeri PE8..PE15'e (paralel veri yolu) atomik olarak yazan `void bus_write8(uint8_t v)` yaz. PE0..PE7'ye dokunmamalı.

<b>Çözüm:</b>

```c
void bus_write8(uint8_t v)
{
    GPIOE->BSRR = gpio_bsrr_value(0xFF00u, (uint16_t)((uint16_t)v << 8));
}
```

Tek bir yazma: sekiz pin aynı anda değişir, karşı taraf ara değer görmez. ODR ile yazmak (`ODR = (ODR & 0x00FF) | (v << 8)`) hem RMW'dir hem de aynı anda değişmeyen bir okuma-yazma penceresi bırakır.

<b>K4.</b> 4×4 tuş takımı (keypad) tarayıcı: satırlar PB12..PB15 çıkış (open-drain), sütunlar PB0..PB3 giriş (pull-up). Basılı tuşun numarasını (0..15) ya da −1 döndüren `int keypad_scan(void)` yaz.

<b>Çözüm:</b>

```c
int keypad_scan(void)
{
    for (uint32_t r = 0; r < 4u; r++) {
        uint16_t row = GPIO_PIN(12u + r);
        gpio_write_group(GPIOB, 0xF000u, (uint16_t)(0xF000u & ~row));  /* sadece bu satır 0 */
        for (volatile int d = 0; d < 20; d++) { }                      /* hat otursun */
        uint16_t cols = (uint16_t)(~gpio_read_group(GPIOB, 0x000Fu) & 0x000Fu);
        if (cols != 0u) {
            gpio_write_group(GPIOB, 0xF000u, 0xF000u);                 /* hepsini bırak */
            return (int)(r * 4u + (uint32_t)__builtin_ctz(cols));      /* en düşük sütun */
        }
    }
    gpio_write_group(GPIOB, 0xF000u, 0xF000u);
    return -1;
}
```

Satırlar open-drain: iki tuşa birden basılınca iki çıkış birbirine kısa devre olmaz. Kısa bekleme, hattın kapasitesinin pull-up ile dolması için. Karmaşıklık: 4 satır × sabit iş.

<b>K5.</b> `gpio_decode()`'u kullanarak bir portun 16 pinini "PD12 OUT PP L - af0" biçiminde yazdıran host fonksiyonu yaz.

<b>Çözüm:</b>

```c
void gpio_print(char port, const gpio_snapshot_t *s)
{
    static const char *const pull[4] = { "-", "PU", "PD", "??" };
    static const char spd[4] = { 'L', 'M', 'H', 'V' };
    for (uint32_t y = 0; y < 16u; y++) {
        gpio_config_t c = gpio_decode(s, y);
        printf("P%c%-2lu %-3s %s %c %-2s af%lu\n", port, (unsigned long)y,
               gpio_mode_name(c.mode), c.otype ? "OD" : "PP", spd[c.speed],
               pull[c.pull], (unsigned long)c.af);
    }
}
```

Kartta `gpio_snapshot()` ile alınan kopya GDB'den host'a aktarılabilir. UART bölümünden sonra aynı fonksiyon karttan da yazdırılır.

<b>K6.</b> Yazılımla open-drain hat sürmek: bir pini "bırak" (1) ve "çek" (0) yapan iki fonksiyon yaz. Pin open-drain değil, <b>giriş/çıkış arasında geçiş</b> yaparak çalışsın (bazı MCU'larda open-drain yoktur).

<b>Çözüm:</b>

```c
void line_release(gpio_pin_t p)          /* hat = pull-up'ın seviyesi */
{
    bm_field_write(&p.port->MODER, 3u << (2u * p.pin), 2u * p.pin, GPIO_MODE_INPUT);
}

void line_pull_low(gpio_pin_t p)         /* hat = 0 */
{
    p.port->BSRR = GPIO_BSRR_BR(p.pin);   /* 1. ODR = 0 */
    bm_field_write(&p.port->MODER, 3u << (2u * p.pin), 2u * p.pin,
                   GPIO_MODE_OUTPUT);     /* 2. sonra çıkış */
}
```

Sıra önemli: önce ODR'yi 0 yap, sonra çıkışa geç. Ters sırada pin bir an 1 sürer: hattı başka biri çekiyorsa kısa devre olur.

### 13.3 Mülakat soruları

<b>M1. "Bir LED'i yakmak için register seviyesinde ne yaparsın?"</b>

<b>İdeal cevap:</b> RCC_AHB1ENR'de portun saatini açarım (errata için geri okurum). MODERy = 01 (çıkış), OTYPERy = 0 (push-pull), OSPEEDRy = 00 (düşük), PUPDRy = 00. Sonra BSRR'nin BSy bitine 1 yazarım. Her alan RMW ile; diğer pinler, özellikle PA13/PA14 korunur.
<b>Sık yapılan hata:</b> Saati unutmak; MODER'ı `=` ile yazmak; `|=` ile 2 bitlik alanı yazmak.
<b>Mülakatçı neyi ölçüyor?</b> Temel akışı ve "diğer bitlere dokunma" alışkanlığını.

<b>M2. "Push-pull ile open-drain'i anlat. I2C neden open-drain?"</b>

<b>İdeal cevap:</b> Push-pull iki transistörle hem 1 hem 0 sürer. Open-drain sadece aşağı çeker, 1'i dış direnç verir. I2C'de birden çok cihaz aynı hatta; biri 1, biri 0 sürerse push-pull'da kısa devre olur. Open-drain'de hat herkesin VE'sidir: bu sayede arbitration ve clock stretching mümkün olur. Ayrıca pull-up farklı gerilime bağlanarak seviye dönüştürme yapılabilir.
<b>Sık yapılan hata:</b> "Open-drain daha az güç harcar" demek. Asıl sebep paylaşım.

<b>M3. "ODR'ye `^=` yazmak ile BSRR kullanmak arasındaki fark nedir?"</b>

<b>İdeal cevap:</b> `^=` oku-değiştir-yazdır; arada kesme aynı portta başka bir pini değiştirirse o değişiklik kaybolur. BSRR tek yazmadır, okuma yoktur, sadece 1 yazılan bitler etkilenir. Alternatifler: bit-band, kritik bölge.
<b>Mülakatçı neyi ölçüyor?</b> Eşzamanlılık ve donanımın sunduğu atomik araçları bilmek.

<b>M4. "Butona basınca sayaç birden fazla artıyor. Neden, nasıl çözersin?"</b>

<b>İdeal cevap:</b> Mekanik kontak sıçrar; 1–10 ms boyunca çok sayıda kenar oluşur. Çözüm: yazılımda sabit aralıkla örnekleyip N ardışık aynı okuma bekleyen sayaç (ya da kaydırma register'ı), veya donanımda RC + Schmitt. Kesmeyle çalışıyorsan kesmede debounce yapma; zaman damgası al ve zamanlayıcıyla süz.
<b>Sık yapılan hata:</b> Kesme içinde `delay(20)`.

<b>M5. "Kodu yükledim, artık debugger bağlanmıyor. Ne olmuş olabilir?"</b>

<b>İdeal cevap:</b> PA13/PA14 (SWD) GPIO ya da analog yapılmış olabilir (`MODER = ...` ile ezilmiş). Ya da düşük güç moduna erken giriliyor, ya da saat ayarı hatalı. Kurtarma: "connect under reset" (NRST basılıyken bağlan) ya da BOOT0 = 1 ile sistem bootloader'dan açıp Flash'ı silmek.
<b>Mülakatçı neyi ölçüyor?</b> Pratik deneyim.

<b>M6. "Kullanılmayan pinleri nasıl ayarlarsın, neden?"</b>

<b>İdeal cevap:</b> Analog moda alırım (ya da pull ile sabit seviyeye bağlarım). Boşta giriş gürültüyle salınır, giriş tamponu iki transistörü aynı anda kısmen iletime sokar: fazladan akım ve gürültü. Analog modda Schmitt tetikleyicisi kapanır. Debug pinlerine dokunmam.

<b>M7. "GPIO'dan en hızlı ne kadar sinyal üretebilirsin?"</b>

<b>İdeal cevap:</b> İki sınır var. Yazılım: döngüde BSRR yazmak birkaç çevrim sürer; 168 MHz'de onlarca MHz civarı, ama döngü ve Flash bekleme durumu bunu düşürür. Donanım: OSPEEDR ve yük kapasitesi. Very high + 10 pF'ta datasheet 180 MHz'e kadar verir. Kesin, kararlı frekans için yazılım değil zamanlayıcı (PWM) ya da MCO kullanılır.
<b>Sık yapılan hata:</b> Sadece OSPEEDR'ye bakmak ya da sadece CPU frekansına bakmak.

<b>M8 (canlı kodlama). "Pin adı ('PD12') verilen bir string'i port ve pine çeviren fonksiyon yaz. Kenar durumları?"</b>

<b>İdeal cevap:</b> Notun `gpio_parse()` fonksiyonu (11.2). Kenar durumları: NULL işaretçi, küçük harf ("pd12"), olmayan port (STM32F407'de GPIOJ yok), pin > 15, rakamsız ("PA"), sonda fazlalık ("PA1x"), taşma (rakamları toplarken her adımda sınırı kontrol et). Karmaşıklık O(n), n en çok 4 karakter. libc yoksa (`-nostdlib`) `strtol` kullanamazsın; rakamları kendin çevirirsin.
<b>Mülakatçı neyi ölçüyor?</b> Girdi doğrulama disiplini ve bare-metal kısıtlarını bilmek.

---

## 14. Projeler

### Proje 1 — LED'lerde 4 bitlik sayaç (kodu hazır)

<b>Gereksinim:</b> Mavi butona her basışta sayaç bir artar (0..15) ve dört LED'de ikili gösterilir: PD12 bit 0 … PD15 bit 3. Dört LED tek BSRR yazmasıyla aynı anda değişir. Buton debounce edilir.

<b>Kod:</b> `notes/02_gpio/code/examples/led_counter/main.c` (`gpio_init_many`, `gpio_write_group`, kitabın `debounce`)

<b>Test:</b> 16 basışta 0000 → 1111 → 0000. GDB'de `p count`. Butona hızlı art arda bas: her basış tek sayılmalı.

<b>Geliştir:</b> Uzun basışta (1 s) sayacı sıfırla. Sayaç değerini Gray koduyla göster (her adımda tek LED değişir).

### Proje 2 — Pin kilidi ve pin dökümü (kodu hazır)

<b>Gereksinim:</b> LED pinlerini çıkış yap, GPIOA ve GPIOD'nin bütün pinlerini `gpio_decode()` ile çöz, LED pinlerini kilitle, sonra birini giriş yapmayı dene. Kilit tuttuysa yeşil LED yanıp söner, tutmadıysa kırmızı yanar. Kullanılmayan GPIOB pinlerini (PB3/SWO hariç) analog moda al.

<b>Kod:</b> `notes/02_gpio/code/examples/lock_inspect/main.c`

<b>Test:</b> GDB'de `p pa[13]` (AF, very high, pull-up), `p/x snap_d`, `p lock_status`. Reset atınca kilit kalkar.

<b>Geliştir:</b> Akım ölçerle analog mod öncesi ve sonrası kartın akımını karşılaştır (IDD jumper'ı, UM1472).

### Proje 3 — Open-drain ile wired-AND hat

<b>Gereksinim:</b> PB11 ve PB12'yi bir kabloyla birbirine bağla (ikisi de boş pin). İkisini de open-drain çıkış + iç pull-up yap. Doğruluk tablosunu üret: her iki pine 0/1 yaz, IDR'den hattı oku, sonucu LED'lerde göster.

<b>Beklenen:</b> Hat sadece ikisi de 1 iken 1 (VE). Sonra ikisini push-pull yapıp birine 1, öbürüne 0 yaz ve akımı düşün: <b>bunu yapma</b>. Neden yapılmaması gerektiğini nota yaz.

<b>İpucu:</b> İç pull-up 40 kΩ; hattın 0→1 geçişi yavaştır. Okumadan önce kısa bekle ya da kenar süresini osiloskopla ölç.

### Proje 4 — 4×4 tuş takımı

<b>Gereksinim:</b> K4'teki taramayı her 5 ms'de çalıştır, her tuş için debounce uygula, basılan tuşun numarasını LED'lerde ikili göster.

<b>İpuçları:</b> Satırları open-drain yap ki iki tuş birden basıldığında kısa devre olmasın. "Ghosting" (üç tuş basılıyken dördüncünün hayalet görünmesi) için diyot gerekir; yazılım tek başına çözemez. Pinleri UM1472 Table 7'nin "Free I/O" sütunundan seç.

### Proje 5 — Toggle hızı ölçümü

<b>Gereksinim:</b> Aynı pini üç yöntemle 1000 kez değiştir ve süreyi ölç: (a) `ODR ^=`, (b) BSRR ile kur/temizle, (c) bit-band. Süreyi DWT çevrim sayacıyla (`DWT_CYCCNT`) ölç ve osiloskopla doğrula. SYSCLK 16 MHz (HSI) ve 168 MHz (PLL, Not 1) için tekrarla.

<b>İpuçları:</b> `-O2` ile derle; `arm-none-eabi-objdump -d` ile döngünün komutlarına bak. Flash bekleme durumları 168 MHz'de sonucu etkiler; ART önbelleği açık ve kapalıyken karşılaştır. Tabloyu nota ekle.

---

## 15. Cevap Anahtarı (13.1)

1. `RCC_AHB1ENR`'de GPIOxEN biti (A = bit 0 … I = bit 8). Saat kapalıyken GPIO register'ları okunursa 0 gelir, yazmalar etkisiz kalır.
2. PA13/PA14/PA15 JTAG/SWD için AF modunda başlar (10 10 10 → 0xA8 üst byte). Ezilirse hata ayıklayıcı bağlanamaz.
3. Push-pull: P-MOS + N-MOS, iki yönü de güçlü sürer; LED, SPI, UART TX. Open-drain: sadece N-MOS; 1'i pull-up verir; I2C, paylaşılan kesme hatları, farklı gerilim seviyesi. Wired-AND: open-drain çıkışların bağlı olduğu hat, hepsi bırakınca 1, herhangi biri çekince 0.
4. IDR pindeki gerçek seviye, ODR yazılan değer. Evet: open-drain çıkışta hattı başka bir cihaz çekiyorsa, aşırı yükte ya da pin kısa devreyse.
5. Kenar dikliğini (yükselme/düşme süresi). Yüksek hız gereksiz EMI, çınlama ve akım darbesi getirir; LED'in buna ihtiyacı yok.
6. Bit 15:0 BSy (1 = ODRy'yi kur), bit 31:16 BRy (1 = ODRy'yi temizle); salt yazılır, 0 yazılan bitler etkisiz. İkisi birden 1 ise BS kazanır.
7. LDR/EOR/STR üç ayrı komuttur. Okuma ile yazma arasında kesme aynı portta başka bir biti değiştirirse, ana kod eski değeri geri yazar ve kesmenin değişikliği kaybolur (6.1).
8. 0x4200 0000 + (adres − 0x4000 0000) × 32 + bit × 4. GPIOD_ODR bit 15: 0x4200 0000 + 0x20C14 × 32 + 60 = 0x4241 82BC.
9. Datasheet'te (DS8626 Table 9). USART2_TX: PA2 (ya da PD5), AF7.
10. MODER önce AF yapılırsa pin, AFR'deki eski numaranın birimine kısa süre bağlanır ve istenmeyen bir sinyal çıkabilir. Önce AFR, sonra MODER.
11. WR LCKK=1+LCK, WR LCKK=0+LCK, WR LCKK=1+LCK, RD, RD (LCKK = 1). Kilitler: MODER, OTYPER, OSPEEDR, PUPDR, AFR alanları. Kilitlemez: ODR/BSRR (çıkış değeri). Sadece reset ile açılır.
12. Boşta giriş gürültüyle salınır, giriş tamponunda akım çeker ve gürültü üretir. AN4899: analog moda al ya da pull ile sabit seviyeye bağla.
13. 30–50 kΩ (tipik 40). I2C'de hattın kapasitesi × direnç yükselme süresini belirler; 400 kHz için genelde 2.2–4.7 kΩ gerekir.
14. Five-volt tolerant: giriş olarak 5 V'a dayanır. Analog modda ve osilatör işlevindeki PC14/PC15/PH0/PH1'de dayanmaz; çıkış hiçbir zaman 5 V vermez.

---

## 16. Kaynakça

<b>Resmî belgeler</b> (`sources/datasheets/`, metinleri `sources/text/`):

- RM0090 Rev 22: Bölüm 8 (GPIO): Figure 25 (s. 270), Table 36 (s. 270–271), Table 37 (SWJ pinleri), 8.4.1–8.4.11 (s. 283–289)
- DS8626 Rev 12: Table 9 "Alternate function mapping" (s. 64), Table 12 "Current characteristics" (s. 81), Table 48 "I/O static characteristics" (s. 116), Table 50 "I/O AC characteristics" (s. 119)
- PM0214 Rev 10: 2.2.5 "Bit-banding", Table 15 (s. 32)
- UM1472 Rev 9: Table 7 "STM32 pin description versus board functions" (s. 26–)
- ST AN4899, "GPIO configuration for STM32 MCUs": https://www.st.com/resource/en/application_note/an4899-stm32-gpio-configuration-for-hardware-settings-and-lowpower-consumption-stmicroelectronics.pdf

<b>Kitap:</b> [Bölüm 15](../../chapters/15_gpio.md) (GPIO sürücüsü, debounce), [Bölüm 14](../../chapters/14_rcc.md), [Bölüm 17](../../chapters/17_exti.md) (pin kesmeleri).

<b>Araştırılan kaynaklar:</b>

- ControllersTech, "STM32 GPIO output config using registers": https://controllerstech.com/stm32-gpio-output-config-using-registers/
- FastBit (Udemy), "Mastering Microcontroller and Embedded Driver Development": https://www.udemy.com/course/mastering-microcontroller-with-peripheral-driver-development/
- cpq, "Bare metal programming guide" (GitHub): https://github.com/cpq/bare-metal-programming-guide
- ST Community, "STM32F4 bit set/reset register": https://community.st.com/t5/stm32-mcus-products/stm32f4-bit-set-reset-register/td-p/546890
- ST Community, "AN4899 unused pins procedures": https://community.st.com/stm32-mcus-products-25/an4899-un-used-pins-procedures-145241
- HOVS Substack, "Getting Started with STM32 GPIO": https://hovs.substack.com/p/getting-started-with-stm32-gpio-basics
- EmbeddedRelated, "GPIO" sözlüğü: https://embeddedrelated.com/glossary/gpio
- Università di Catania, "Digital I/O on STM32" ders notları: https://www.dmi.unict.it/santoro/teaching/lap1/slides_pic/DigitalSTM32.pdf
