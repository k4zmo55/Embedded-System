<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 8 — Struct, Union, Bit-field ve Register Haritalama

> <b>Bu bölümde:</b>
> - Yapıları (struct) tanımlamayı, ilk değer vermeyi ve fonksiyonlara geçirmeyi öğreneceksin.
> - `sizeof`'un neden alanların toplamından büyük çıktığını (hizalama ve dolgu) ve alanları sıralayarak nasıl küçültüleceğini göreceksin.
> - Birlikleri (union) ve bit-field'ları, bit-field'ların register'lar için neden tehlikeli olduğunu öğreneceksin.
> - Register'lara bir struct ile erişmeyi (struct overlay) öğrenecek ve kendi `stm32f407xx.h` başlığını yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 5](05_bitwise_operations.md) — maskeler, [Bölüm 7](07_pointers.md) — işaretçiler ve register erişimi.

---

## 8.1 Yapılar ve `typedef`

Yapı (struct), farklı tiplerdeki değişkenleri tek bir isim altında toplar. Bir sensör ölçümünü düşün: kanal, zaman damgası ve değer. Üç ayrı değişken yerine:

```c
typedef struct {
    uint8_t  channel;
    uint32_t timestamp;
    int16_t  value;
} sample_t;
```

`typedef` yapıya kısa bir ad verir; her yerde `sample_t` yazılır. [`structs.c`](../code/08_structs/structs.c) temel işlemleri gösteriyor:

```c
sample_t a = { .channel = 2, .timestamp = 1000, .value = -5 };   /* adlı ilk değer */
sample_t b = a;                                                  /* bütün yapı kopyalanır */
sample_t *p = &b;
p->channel = 3;                                                  /* (*p).channel ile aynı */
```

- <b>Adlı ilk değer</b> (`.channel = 2`) alanları sırasından bağımsız ve okunur kılar; belirtilmeyen alanlar 0 olur.
- Yapılar `=` ile kopyalanabilir.
- `p->alan`, işaretçinin gösterdiği yapının alanıdır.

Bir yapıyı fonksiyona doğrudan vermek bütün yapıyı stack'e kopyalar. Gömülü kodda yapılar neredeyse her zaman `const` işaretçiyle geçirilir: Sadece 4 byte'lık adres taşınır.

```c
static void print_sample(const sample_t *s);
```

---

## 8.2 Hizalama ve Dolgu: `sizeof` Neden Büyük Çıkar?

`sample_t`'nin alanları 1 + 4 + 2 = 7 byte. `sizeof` ise 12 diyor:

![structs programının çıktısı: sizeof(sample_t) 12, alanların ofsetleri 0, 4 ve 8; memset ile farklı doldurulmuş iki yapının memcmp ile farklı, alan alan karşılaştırmayla eşit çıkması](../images/structs/01_structs.png)

```bash
cd ~/Embedded_System/code/08_structs
make structs
./structs
```

Sebep <b>hizalama</b>dır: İşlemci 4 byte'lık bir değeri 4'ün katı olan bir adreste en hızlı okur. Derleyici bu yüzden her alanı kendi hizasına oturtur (`uint16_t` 2'nin katına, `uint32_t` 4'ün katına) ve arada boşluk kalırsa <b>dolgu</b> (padding) byte'ları ekler. İki kural yeter:

1. Alanlar bildirildikleri sırayla yerleşir; derleyici sırayı değiştirmez.
2. Yapının boyutu, en büyük hizalı alanının hizasının katıdır; gerekirse sona da dolgu eklenir.

`sample_t` için:

```text
ofset 0      channel     (uint8_t)
ofset 1..3   dolgu       timestamp 4'ün katında başlamalı
ofset 4..7   timestamp   (uint32_t)
ofset 8..9   value       (int16_t)
ofset 10..11 dolgu       boyut 4'ün katı olmalı: 12
```

Neden sonda da dolgu var? Bir `sample_t` dizisi düşün: İkinci eleman 12. byte'ta başlar. Boyut 10 olsaydı ikinci elemanın `timestamp`'i 14. byte'a, hizasız bir adrese düşerdi.

### Alanları sırala

Aynı alanları <b>büyükten küçüğe</b> (4, 2, 1) sıralarsan dolgu azalır. Derleyiciye yerleşimi sordurabilirsin; GDB'nin `ptype /o` komutu her alanın ofsetini ve boşlukları gösterir (kart gerekmez):

![make layout: GDB ptype /o ile sample_bad (3 byte boşluk, 3 byte sondaki dolgu, 12 byte), sample_good (8 byte), with_double (7 byte boşluk, 16 byte) ve sample_packed (6 byte) yapılarının yerleşimi](../images/structs/02_layout.png)

```bash
make layout
```

`sample_bad` 12 byte, aynı alanları büyükten küçüğe sıralayan `sample_good` 8 byte. 1000 elemanlık bir tamponda bu 4 KB demektir.

Bir alanın yapının başından kaç byte uzakta olduğunu `<stddef.h>`'deki `offsetof(tip, alan)` makrosu verir. Register haritalamada ofsetleri doğrulamak için kullanacağız ([8.6](#86-kendi-stm32f407xxh-başlığımız)).

> [!WARNING]
> Dolgu byte'larının değeri belirsizdir. `structs` çıktısında alanları aynı iki yapı, dolgularındaki farklı byte'lar yüzünden `memcmp` ile "FARKLI" çıkıyor. Yapıları `memcmp` ile karşılaştırma; alan alan karşılaştır.

---

## 8.3 Paketleme

GCC'nin `__attribute__((packed))` özniteliği dolguyu tamamen kaldırır: Alanlar art arda dizilir. Bir haberleşme protokolünün byte'larını birebir tarif etmek için caziptir:

```c
struct __attribute__((packed)) payload_accel {
    int16_t  x, y, z;
    uint32_t time_ms;          /* ofset 6: hizasız */
};
```

Bedeli, alanlara hizasız erişimdir: Cortex-M4'te yavaştır, Cortex-M0'da derleyici her byte'ı ayrı okumak zorunda kalır, paketli bir alanın adresini bir işaretçiye vermek ise fault riski taşır. Paketli yapıları sadece <b>sınırda</b> kullan (dışarıdan gelen byte'ları tarif ederken); programın içinde veriyi normal yapılarda tut.

> [!WARNING]
> `packed` dolguyu kaldırır, <b>byte sırasını</b> değiştirmez. Big-endian bir protokolün üzerine oturtulan paketli yapı çok byte'lı alanları yanlış okur ([4.7](04_data_types.md#47-endianness-byte-sırası)).

---

## 8.4 Birlikler: Aynı Belleğe Farklı Bakış

Birlik (union), yapıya benzer ama bütün üyeleri <b>aynı adreste</b> başlar; boyutu en büyük üyesinin boyutudur. Aynı anda sadece bir üyenin değeri anlamlıdır. [`unions.c`](../code/08_structs/unions.c):

![unions programı: 1.0f'nin bitleri 0x3F800000, -2.5f'nin işaret, üs ve kesir alanları; 0x11223344'ün byte'ları 44 33 22 11; etiketli birlikle sıcaklık, ivme ve metin mesajları](../images/structs/05_unions.png)

```bash
make unions
./unions
```

<b>1. Aynı byte'lara iki tipte bakmak.</b> Bir `float`'ın bit desenini veya 32 bitlik bir değerin byte'larını görmek:

```c
typedef union {
    uint32_t word;
    uint8_t  bytes[4];
} word_bytes_t;

word_bytes_t w = { .word = 0x11223344u };   /* w.bytes: 44 33 22 11 (little-endian) */
```

Bir üyeye yazıp başka bir üyeden okumak C'de tanımlıdır. Ama sonuç işlemcinin byte sırasına bağlıdır.

<b>2. Etiketli birlik (tagged union).</b> Birlik hangi üyenin geçerli olduğunu bilmez; bu bilgiyi yanında bir `enum` taşır:

```c
typedef enum { MSG_TEMP, MSG_ACCEL } msg_kind_t;

typedef struct {
    msg_kind_t kind;                           /* hangi üye geçerli? */
    union {
        int16_t temp_centi;
        struct { int16_t x, y, z; } accel;
    };
} msg_t;
```

Farklı türde mesajları tek bir tiple taşımak için kullanılır (ör. bir RTOS kuyruğunda).

---

## 8.5 Bit-field'lar ve Register'lar

Bit-field, bir yapı alanının kaç bit kaplayacağını belirtir:

```c
typedef struct {
    uint32_t MODER0 : 2;     /* bit 1:0 ? */
    uint32_t MODER1 : 2;     /* bit 3:2 ? */
    uint32_t        : 28;    /* kalan bitler */
} moder_bits_t;
```

`MODER_BITS.MODER1 = 1;` maskelerden daha okunur görünür. Ama register'lar için neredeyse hiç kullanılmaz; iki sebebi var:

<b>1. Yerleşim derleyiciye bağlıdır.</b> C standardı bitlerin hangi uçtan başlayarak yerleşeceğini belirlemez. GCC ARM'da beklendiği gibi bit 0'dan başlar, ama başka bir derleyicide veya mimaride aynı başlık başka bitlere yazar.

<b>2. Her alan ayrı bir oku-değiştir-yaz'dır.</b> Aynı işi bit-field ile ve maskeyle yapan iki fonksiyona bak ([`bitfield.c`](../code/08_structs/bitfield.c)):

![bitfield.lst: bit-field ile iki alan yazmak iki ayrı oku-BFI-yaz dizisine derleniyor; maskeyle aynı iş tek okuma, BIC, ORR ve tek yazma](../images/structs/06_bitfield.png)

```bash
make bitfield.lst
```

Bit-field'lı sürüm iki alanı iki ayrı okuma-yazma ile değiştiriyor: Register bir an için ara bir değer görüyor. Maskeli sürüm tek okuma, tek yazma. Yazınca temizlenen (`rc_w1`) bitleri olan bir durum register'ında bit-field'a yazmak daha da kötüdür: Okunan 1'ler geri yazılır ve başka bayraklar da temizlenir.

Sonuç: Register'lar için <b>struct (32 bitlik alanlar) + maske makroları</b>. Bit-field'ları sadece program içi veriler (bayrak kümeleri) için kullan. CMSIS ve ST başlıkları da bit-field kullanmaz.

---

## 8.6 Kendi `stm32f407xx.h` Başlığımız

### Struct overlay

Bir çevre biriminin register'ları bellekte art arda dizilir. GPIO register haritası:

![RM0090 Tablo 40 (devamı): GPIO register haritası; ofset sütunu 0x0C'den 0x24'e ve 0x14'teki GPIOx_ODR satırı işaretli](../images/structs/rm_gpio_map.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.4.11, Tablo 40 "GPIO register map and reset values", s. 290</sub>

① Ofsetler 4'er artıyor: `0x00 MODER`, `0x04 OTYPER`, ... `0x20 AFRL`, `0x24 AFRH`. ② `ODR` ofset `0x14`'te ([7.7](07_pointers.md#77-tamsayıdan-adrese-registera-doğrudan-erişim)'de elle hesapladığımız değer).

Bu düzen, 32 bitlik alanlardan oluşan bir C yapısının düzeniyle birebir aynıdır (32 bitlik alanlar arasında dolgu olmaz). O halde bir yapı tanımlayıp onu çevre biriminin taban adresine "oturtabiliriz" (struct overlay):

```c
typedef struct {
    __IO uint32_t MODER;      /* 0x00 */
    __IO uint32_t OTYPER;     /* 0x04 */
    __IO uint32_t OSPEEDR;    /* 0x08 */
    __IO uint32_t PUPDR;      /* 0x0C */
    __I  uint32_t IDR;        /* 0x10 salt okunur */
    __IO uint32_t ODR;        /* 0x14 */
    __O  uint32_t BSRR;       /* 0x18 salt yazılır */
    __IO uint32_t LCKR;       /* 0x1C */
    __IO uint32_t AFR[2];     /* 0x20 AFRL, 0x24 AFRH */
} GPIO_TypeDef;

#define GPIOD   ((GPIO_TypeDef *)0x40020C00u)

GPIOD->ODR |= (1u << 12);     /* derleyici: 0x40020C00 + 0x14 = 0x40020C14 */
```

`__IO` = `volatile`, `__I` = `volatile const` (salt okunur), `__O` = `volatile` (salt yazılır); adlar CMSIS'ten geliyor ([6.4](06_keywords.md#64-const-salt-okunur)). Ofsetlerin hiçbir yerde yazılmadığına dikkat et: Derleyici `ODR`'nin 0x14'te olduğunu öncesindeki alanların boyutundan çıkarıyor. Bu yüzden alanların sırası ve boyutu <b>tam olarak</b> belgeyle aynı olmalı.

[`overlay.c`](../code/08_structs/overlay.c) makrolu erişimle struct'lı erişimi karşılaştırıyor:

![overlay.lst: led_on_macro 0x40020000 + 0xC14 ile 32 bitlik ldr.w/str.w kullanıyor, led_on_struct GPIOD tabanı + 20 ile 16 bitlik ldr/str kullanıyor; pin_set port + 0x18'e yazıyor; overlay_errors: salt okunur IDR'ye yazma ve olmayan ODRR alanı derleme hatası veriyor](../images/structs/07_overlay.png)

```bash
make overlay.lst overlay_errors
```

- Struct'lı erişim aynı makine kodunu üretiyor; çalışma anında bedeli yok.
- `pin_set(GPIO_TypeDef *port, uint32_t pin)`: Aynı fonksiyon her port için çalışıyor; port bir işaretçi parametresi.
- Salt okunur `IDR`'ye yazmak ve yanlış yazılmış bir register adı (`ODRR`) derleme hatası. Makrolarla yanlış adres sessizce derlenirdi.

### Boşluklu bir harita: RCC

Bu bölümden itibaren register'lara kendi başlığımızla erişeceğiz: [`code/drivers/stm32f407xx.h`](../code/drivers/stm32f407xx.h). GPIO'nun register'ları arasında boşluk yoktu. RCC'ninkinde var:

![RM0090 Tablo 35: RCC register haritası; 0x1C ayrılmış satırı, 0x28-0x2C ayrılmış satırları ve 0x30 RCC_AHB1ENR satırı ile GPIODEN biti işaretli](../images/structs/rm_rcc_map_full.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.24, Tablo 35 "RCC register map and reset values", s. 266</sub>

① `0x1C` ayrılmış: 4 byte boşluk. ② `0x28` ve `0x2C` ayrılmış: 8 byte boşluk. ③ `0x30` `RCC_AHB1ENR`; bit 3 `GPIODEN`.

Boşluklar yapıda <b>adı olan</b> doldurma alanlarıyla temsil edilir:

```c
typedef struct {
    __IO uint32_t CR;          /* 0x00 */
    __IO uint32_t PLLCFGR;     /* 0x04 */
    __IO uint32_t CFGR;        /* 0x08 */
    __IO uint32_t CIR;         /* 0x0C */
    __IO uint32_t AHB1RSTR;    /* 0x10 */
    __IO uint32_t AHB2RSTR;    /* 0x14 */
    __IO uint32_t AHB3RSTR;    /* 0x18 */
         uint32_t RESERVED0;   /* 0x1C ayrılmış */
    __IO uint32_t APB1RSTR;    /* 0x20 */
    __IO uint32_t APB2RSTR;    /* 0x24 */
         uint32_t RESERVED1[2];/* 0x28-0x2C ayrılmış */
    __IO uint32_t AHB1ENR;     /* 0x30 */
    ...
} RCC_TypeDef;
```

Bir `RESERVED` alanını unutmak, ondan sonraki <b>bütün</b> register'ların 4 byte kaymasına yol açar: `RCC->AHB1ENR`'ye yazdığını sanırken ayrılmış bir adrese yazarsın, GPIO saati hiç açılmaz ve hiçbir uyarı çıkmaz.

### Ofsetleri derleme anında doğrulamak

Bu hatayı yakalamak için her register'ın ofsetini belgeyle karşılaştırırız. `_Static_assert` koşul yanlışsa derlemeyi durdurur:

```c
_Static_assert(offsetof(RCC_TypeDef, AHB1ENR) == 0x30u, "RCC AHB1ENR");
_Static_assert(sizeof(GPIO_TypeDef)           == 0x28u, "GPIO boyut");
```

Çalışma anında hiçbir maliyeti yoktur. Başlıktaki her register için böyle bir satır var: Bir `RESERVED` alanı silinirse başlık derlenmez.

### Başlığın düzeni

```c
/* 1) Taban adresleri (RM0090 Tablo 1) */
#define PERIPH_BASE       0x40000000u
#define AHB1PERIPH_BASE   (PERIPH_BASE + 0x00020000u)
#define GPIOD_BASE        (AHB1PERIPH_BASE + 0x0C00u)
#define RCC_BASE          (AHB1PERIPH_BASE + 0x3800u)

/* 2) Register yapıları + _Static_assert'ler */

/* 3) Çevre birimi işaretçileri */
#define GPIOD   ((GPIO_TypeDef *)GPIOD_BASE)
#define RCC     ((RCC_TypeDef *)RCC_BASE)

/* 4) Bit alanları: <ÇEVRE>_<REGISTER>_<ALAN>_Pos / _Msk */
#define RCC_AHB1ENR_GPIODEN_Pos   3u
#define RCC_AHB1ENR_GPIODEN_Msk   (1u << RCC_AHB1ENR_GPIODEN_Pos)
```

Artık GPIOD'nin saatini açmak:

```c
RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN_Msk;
```

Bölüm 1'deki `*(volatile uint32_t *)0x40023830 |= (1u << 3);` ile aynı makine kodu; ama ne yaptığını kendisi söylüyor.

ST de her mikrodenetleyici için aynı adları ve düzeni kullanan bir CMSIS aygıt başlığı yayımlar (`stm32f407xx.h`, STM32CubeF4 paketinde). Gerçek projelerde onu kullanmak doğru tercihtir: Bütün çevre birimlerini ve bitleri içerir. Kitapta kendi başlığımızı yazmamızın sebebi, her satırın hangi tablodan, hangi ofsetten geldiğini bilmendir. Aynı adları kullandığımız için yazdığın sürücüler küçük değişikliklerle ST'nin başlığıyla da derlenir.

---

## 8.7 Özet

- Yapı alanları bildirim sırasıyla yerleşir; derleyici her alanı hizasına oturtur, araya ve sona dolgu ekler.
- Alanları büyükten küçüğe sırala. Yerleşimi `sizeof`, `offsetof` ve GDB'nin `ptype /o` komutuyla doğrula. Yapıları `memcmp` ile karşılaştırma.
- `packed` dolguyu kaldırır ama hizasız erişim getirir ve byte sırasını çözmez; sadece sınırda kullan.
- Union'da üyeler aynı adreste başlar. Etiketli birlik, geçerli üyeyi bir `enum` ile taşır.
- Bit-field'ların yerleşimi derleyiciye bağlıdır ve her alan ayrı oku-değiştir-yaz üretir: Register'lar için kullanma.
- Register haritalama: 32 bitlik `volatile` alanlardan oluşan struct, ayrılmış alanlar `RESERVEDn`, taban adresine çevrilmiş işaretçi, her ofset için `_Static_assert`.

| Akılda kalsın | |
|---|---|
| Sıralama | Büyükten küçüğe: 8, 4, 2, 1 |
| Register yapısı | `typedef struct { __IO uint32_t A; uint32_t RESERVED0; ... } X_TypeDef;` |
| Çevre birimi işaretçisi | `#define GPIOD ((GPIO_TypeDef *)GPIOD_BASE)` |
| Ofset kontrolü | `_Static_assert(offsetof(T, REG) == 0x30u, "...");` |

---

## 8.8 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| `sizeof` beklenenden büyük, RAM yetmiyor | Dolgu | Alanları büyükten küçüğe sırala |
| İçeriği aynı iki yapı `memcmp`'de farklı | Dolgu byte'ları farklı | Alan alan karşılaştır |
| Karşı tarafa gönderilen yapı yanlış okunuyor | Dolgu, farklı hizalama veya byte sırası | Paketi byte byte kur |
| Register yapısında bir alandan sonraki her şey yanlış adreste | `RESERVED` alanı eksik veya fazla | Her register için `_Static_assert(offsetof(...))` |
| Bit-field ile register'a yazınca başka bir ayar da değişiyor | Her bit-field ayrı oku-değiştir-yaz | Maske ile tek yazma |

---

## 8.9 Mini Proje

### Gereksinim

Kendi `stm32f407xx.h` başlığımızla, kodda tek bir sayısal adres olmadan dört LED'i sırayla yakan bir program yaz. Her LED bir port ve pin çifti olsun; bir LED'i başka bir pine taşımak tek satırı değiştirmek olsun.

### Kod

[`led_overlay/main.c`](../code/08_structs/led_overlay/main.c):

```c
typedef struct {
    GPIO_TypeDef *port;
    uint8_t       pin;
} led_t;

static const led_t leds[] = {                      /* Flash'ta */
    { GPIOD, 12 }, { GPIOD, 13 }, { GPIOD, 14 }, { GPIOD, 15 },
};

static void led_init(const led_t *led)
{
    led->port->MODER = (led->port->MODER & ~GPIO_MODER_Msk(led->pin))
                     | (GPIO_MODER_OUTPUT << GPIO_MODER_Pos(led->pin));
}

static void led_write(const led_t *led, int on)
{
    led->port->BSRR = on ? GPIO_BSRR_BS(led->pin) : GPIO_BSRR_BR(led->pin);
}

int main(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN_Msk;      /* GPIOD saati */
    (void)RCC->AHB1ENR;                           /* saat açıldıktan sonra kısa bekleme (ES0182 2.2.13) */
    ...
}
```

### Test

![make: led_overlay.elf 304 byte](../images/structs/10_led_overlay.png)

```bash
cd ~/Embedded_System/code/08_structs/led_overlay
make
make flash
```

Kartta yeşil, turuncu, kırmızı ve mavi LED yaklaşık 0,15 saniye arayla sırayla yanar. Kodda tek bir sayısal adres yok; her şey başlıktan geliyor. Harici bir LED'i PA5'e bağlamak tablodaki bir satırı değiştirmek ve GPIOA'nın saatini açmaktır.

---

## 8.10 Teorik Değerlendirme Soruları

1. `struct { uint8_t a; uint32_t b; uint16_t c; }` Cortex-M4'te kaç byte'tır? En küçük sıralama hangisidir?
2. Bir yapının sonunda neden dolgu olur?
3. İki yapıyı `memcmp` ile karşılaştırmak neden hatalı olabilir?
4. Union ile struct arasındaki fark nedir? Union'ın boyutu nasıl belirlenir?
5. Bit-field'ların register haritalamada kullanılmamasının iki sebebini yaz.
6. RCC yapısında `RESERVED0` alanı unutulursa ne olur? Bu hatayı derleme anında nasıl yakalarsın?

### Cevap Anahtarı

1. `a` 0, dolgu 1–3, `b` 4–7, `c` 8–9, sondaki dolgu 10–11: 12 byte. En küçüğü `b, c, a`: 4 + 2 + 1 = 7, sondaki dolguyla 8 byte.
2. Yapı dizisinde her elemanın alanları da hizalı olmalıdır; boyut hizanın katı olmazsa ikinci elemanın alanları hizasız adreslere düşer.
3. Dolgu byte'larının değeri belirsizdir; alanlar aynı olsa da dolgular farklı olabilir.
4. Struct'ta her üyenin kendi yeri var, union'da hepsi aynı adreste başlar ve aynı anda biri anlamlıdır. Boyut: en büyük üye (hizaya yuvarlanmış).
5. (1) Bitlerin yerleşimi derleyiciye bağlı. (2) Her alan ayrı oku-değiştir-yaz üretir; donanım ara değerleri görür, `rc_w1` bayrakları istemeden temizlenir.
6. Sonraki bütün alanlar 4 byte kayar; `RCC->AHB1ENR` aslında başka bir adrese yazar. Her register için `_Static_assert(offsetof(RCC_TypeDef, AHB1ENR) == 0x30u, ...)`.

---

## 8.11 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/08_structs/lab/`](../code/08_structs/lab/).

<b>Lab 8.1 — sizeof bilmecesi.</b> Cortex-M4 için her yapının boyutunu tahmin et. [`sizes.c`](../code/08_structs/lab/sizes.c)'deki `ANSWER_x` değerlerini kendi cevaplarınla değiştir ve `make sizes` ile derleyiciye kontrol ettir.

```c
struct a { char a; int b; char c; };
struct b { char a; char c; int b; };
struct c { char a; double d; };
struct d { short s; char c; };
struct e { int i; char c[5]; };
union  g { char c[5]; int i; };
struct __attribute__((packed)) h { char a; int b; };
```

![make sizes doğru cevaplarla sessizce geçiyor; make sizes_wrong (a) için 6 cevabıyla static assertion failed hatası veriyor](../images/structs/11_lab_sizes.png)

```bash
cd ~/Embedded_System/code/08_structs/lab
make sizes
```

<b>Çözüm:</b> (a) 12: 1 + 3 dolgu + 4 + 1 + 3 dolgu. (b) 8: iki `char` yan yana, 2 dolgu, `int`. (c) 16: `double`'ın hizası 8. (d) 4: 2 + 1 + 1 dolgu. (e) 12: 4 + 5 = 9, 4'ün katına 12. (g) 8: en büyük üye 5 byte, hiza 4 → 8. (h) 5: dolgu yok. (`sizes.c`'de bit-field'lı ve iç içe yapılı birkaç soru daha var.)

<b>Lab 8.2 — Yeniden sırala.</b> [`reorder.c`](../code/08_structs/lab/reorder.c)'deki 9 alanlı `config_bad` 28 byte. Alan eklemeden, silmeden ve `packed` kullanmadan en küçük hale getir.

<b>Çözüm:</b> Büyükten küçüğe sırala: iki `uint32_t`, iki `uint16_t`, beş 1 byte'lık alan: 4 + 4 + 2 + 2 + 5 = 17, 4'ün katına 20 byte. `make reorder` ile dosyadaki `_Static_assert`'ler iki boyutu doğrular.

<b>Lab 8.3 — USART register yapısı.</b> RM0090 Bölüm 30.6'daki USART register'larından (`SR`, `DR`, `BRR`, `CR1`, `CR2`, `CR3`, `GTPR`) bir `USART_TypeDef` yaz, ofsetleri `_Static_assert` ile doğrula ve USART2'nin taban adresini Tablo 1'den bularak `USART2` işaretçisini tanımla.

<b>Çözüm</b> ([`usart_regs.c`](../code/08_structs/lab/usart_regs.c)): Ofsetler 0x00'dan 0x18'e 4'er artar, arada boşluk yok. USART2 APB1'de, `0x4000 4400`'de:

```c
typedef struct {
    __IO uint32_t SR;      /* 0x00 */
    __IO uint32_t DR;      /* 0x04 */
    __IO uint32_t BRR;     /* 0x08 */
    __IO uint32_t CR1;     /* 0x0C */
    __IO uint32_t CR2;     /* 0x10 */
    __IO uint32_t CR3;     /* 0x14 */
    __IO uint32_t GTPR;    /* 0x18 */
} USART_TypeDef;

_Static_assert(offsetof(USART_TypeDef, GTPR) == 0x18u, "USART GTPR");

#define USART2_BASE   (APB1PERIPH_BASE + 0x4400u)
#define USART2        ((USART_TypeDef *)USART2_BASE)
```

Bölüm 22'de bu yapı `stm32f407xx.h`'ye taşınacak.

---

## 8.12 Mülakat Soruları ve Cevapları

<b>S1. Şu yapının `sizeof`'u kaçtır? Nasıl küçültürsün? `struct { char c; int i; short s; };`</b>

<b>İdeal cevap:</b> 32 bitlik ARM'da 12: `c` 0'da, 3 byte dolgu, `i` 4–7, `s` 8–9, yapının hizası 4 olduğu için 2 byte sondaki dolgu. Alanları büyükten küçüğe sıralarsam (`i`, `s`, `c`) 8 byte. `packed` ile 7 olur ama hizasız erişim getirir. Doğrulamak için `sizeof`, `offsetof` veya GDB'de `ptype /o`.

<b>Mülakatçı neyi ölçüyor?</b> Kuralı sebebiyle (hizalı erişim, dizi elemanları) bilmeni.

---

<b>S2. Dolgu neden var? Derleyici neden alanları kendisi yeniden sıralamıyor?</b>

<b>İdeal cevap:</b> İşlemciler hizalı adreslere tek erişimle ulaşır; hizasız erişim ya yavaştır ya da (Cortex-M0 gibi) hiç desteklenmez. Derleyici her alanı hizasına oturtmak için boşluk bırakır; sondaki dolgu dizide her elemanın hizalı kalması içindir. C standardı alanların bildirim sırasıyla yerleşmesini zorunlu kılar; böylece aynı yapı her yerde aynı düzendedir. Sıralamayı programcı yapar.

---

<b>S3. Register haritalamada bit-field kullanır mısın?</b>

<b>İdeal cevap:</b> Hayır. (1) Bitlerin yerleşimi standartta derleyiciye bırakılmıştır. (2) Her alan ataması ayrı bir oku-değiştir-yaz üretir: Donanım ara değeri görür; yazınca temizlenen bayraklı register'larda başka bayraklar da temizlenir. Bunun yerine 32 bitlik `volatile` alanlı struct ve `_Pos`/`_Msk` makroları kullanırım; CMSIS de böyle yapar.

<b>Sık yapılan hata:</b> "Bit-field daha okunur, kullanırım" deyip yerleşim ve erişim sorunlarından habersiz olmak.

---

<b>S4. Bir struct'ı olduğu gibi UART'tan göndermenin sakıncaları nelerdir?</b>

<b>İdeal cevap:</b> (1) Dolgu: Karşı taraf farklı derleyiciyle farklı düzen bekleyebilir; dolgu byte'ları belirsiz veri taşır. (2) Byte sırası: Little-endian bir MCU ile big-endian bir cihaz arasında çok byte'lı alanlar ters okunur. (3) Tip boyutları (`int`, `enum`) platforma göre değişir. Çözüm: Açıkça tanımlanmış bir paket formatı (alan sırası, boyut, byte sırası) ve byte byte paketleme/ayrıştırma.

<b>Mülakatçı neyi ölçüyor?</b> Bellek düzeninin sadece bir derleyici ve bir mimari için geçerli olduğunu bilmeni.

---

<b>S5. Union nedir? Gömülü sistemde nerede kullanırsın?</b>

<b>İdeal cevap:</b> Bütün üyeleri aynı adreste başlayan, boyutu en büyük üyesi kadar olan bir tiptir; aynı anda bir üye anlamlıdır. Kullanımlar: (1) Etiketli birlik: Bir `enum` ile farklı tipte mesajları tek bir tiple taşımak. (2) Aynı byte'lara farklı tipte bakmak (32 bitlik değerin byte'ları); sonuç byte sırasına bağlıdır. (3) Aynı anda kullanılmayan büyük tamponları paylaşarak bellek kazanmak.

---

<b>S6. HAL kullanmadan bir çevre biriminin register'larına C'de nasıl erişirsin?</b>

<b>İdeal cevap:</b> Reference manual'daki register haritasından bir struct tanımlarım: Her register `volatile uint32_t` bir alan, belgedeki sırayla; ayrılmış aralıklar `RESERVEDn` alanlarıyla doldurulur. Taban adresi bir işaretçiye çevrilir: `#define GPIOD ((GPIO_TypeDef *)0x40020C00u)`, erişim `GPIOD->ODR`. Her ofseti `_Static_assert(offsetof(...) == ...)` ile doğrularım. Bitler için `_Pos`/`_Msk` makroları. Avantajları: tip denetimi ve aynı sürücü fonksiyonunun port işaretçisi parametresiyle bütün portlarda çalışması.

---

## 8.13 Kaynakça

- STMicroelectronics, <i>RM0090</i>, Rev 22. Tablo 1 (taban adresleri), 7.3.24 Tablo 35 (RCC register haritası), 8.4.11 Tablo 40 (GPIO register haritası), 30.6 (USART register'ları).
- STMicroelectronics, [cmsis_device_f4](https://github.com/STMicroelectronics/cmsis_device_f4), `Include/stm32f407xx.h` (Apache-2.0).
- Arm, <i>AAPCS32</i>, IHI 0042, 2024Q3. Bölüm 5.3 (yapıların hizası ve boyutu).
- Eric S. Raymond, ["The Lost Art of Structure Packing"](http://www.catb.org/esr/structure-packing/).
- Michael Barr, <i>Embedded C Coding Standard (BARR-C:2018)</i>: bit-field ve union kullanımı.
- Jacob Beningo, <i>Reusable Firmware Development</i>, Apress, 2017. Bölüm 4–5 (register haritalama).

---

[← Bölüm 7: İşaretçiler ve Fonksiyon İşaretçileri](07_pointers.md) · [İçindekiler](README.md) · [Bölüm 9: Bellek Yönetimi: Stack, Heap ve Statik Bellek →](09_memory.md)
