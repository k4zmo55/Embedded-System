<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 10 — Önişlemci, Makrolar ve Inline Fonksiyonlar

> <b>Bu bölümde:</b>
> - Önişlemcinin derleyiciden önce ne yaptığını `gcc -E` çıktısında göreceksin.
> - Makro yazmanın üç klasik tuzağını ve çok satırlı makroların neden `do { } while (0)` ile yazıldığını öğreneceksin.
> - `#` ve `##` operatörlerini ve tek bir listeden enum ile tablo üreten X-macro tekniğini öğreneceksin.
> - Koşullu derlemeyi, include guard'ı ve makro yerine ne zaman `static inline` fonksiyon yazılacağını göreceksin.
> - Gömülü yazılımda sık kullanılan GCC özniteliklerini (`weak`, `section`, `aligned`, `used`) tanıyacaksın.
> - Hata kodları ve derleme anında filtrelenen bir log sistemi yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 5](05_bitwise_operations.md) — bit makroları, [Bölüm 6](06_keywords.md) — `static`.

---

## 10.1 Önişlemcinin İşi

[Bölüm 2](02_build_system.md)'de her `.c` dosyasının ayrı derlendiğini gördük. Derlemeden hemen önce bir adım daha vardır: <b>önişlemci</b> (preprocessor) dosyayı bir metin olarak işler. `#include` edilen dosyaları içeri kopyalar, makroları açar, `#if` bloklarından seçilmeyenleri siler. Derleyicinin gördüğü şey bu işlemin sonucudur. Önişlemci C'yi bilmez: Tipleri, değişkenleri tanımaz, sadece metni değiştirir.

Bu çıktıyı `gcc -E` ile görürsün (`-P` satır işaretlerini gizler). [`pre_demo.c`](../code/10_preprocessor/pre_demo.c):

```c
#include "board.h"

#define LED_PIN        12u
#define LED_MASK       (1u << LED_PIN)
#define DELAY_LOOPS    (CPU_HZ / 1000u)          /* board.h'den gelen CPU_HZ */

unsigned delay_loops(void)
{
#if DEBUG_BUILD
    return DELAY_LOOPS * 10u;                    /* debug: daha yavaş yanıp sönsün */
#else
    return DELAY_LOOPS;
#endif
}
```

![make pre_demo.i: önişlemci çıktısında makrolar açılmış ve #else dalı seçilmiş; pre_nucleo ile DEBUG_BUILD=1 dalı; pre_none ile kart seçilmeyince #error mesajı](../images/preproc/01_pre_demo.png)

```bash
cd ~/Embedded_System/code/10_preprocessor
make pre_demo.i
make pre_nucleo
make pre_none
```

- Derleyiciye giden metinde `LED_MASK`, `CPU_HZ` gibi adlar <b>yok</b>; yerlerinde değerleri var.
- `#if DEBUG_BUILD` derleme anında değerlendirilir; seçilmeyen dal derleyiciye hiç ulaşmaz. `-DDEBUG_BUILD=1` komut satırından bir makro tanımlar.
- `board.h`'deki `#error` kart seçilmediğinde derlemeyi anlaşılır bir mesajla durdurur.

`#include "board.h"` (tırnak) önce dosyanın kendi klasöründe, sonra `-I` klasörlerinde arar; `#include <stdint.h>` (köşeli parantez) sadece `-I` ve sistem klasörlerinde. Projenin başlıkları için tırnak, kütüphane başlıkları için köşeli parantez.

---

## 10.2 Nesne ve Fonksiyon Benzeri Makrolar

İki tür makro vardır:

```c
#define LED_PIN      12u               /* nesne benzeri: bir değerin adı */
#define SQUARE(x)    ((x) * (x))       /* fonksiyon benzeri: parametreli metin şablonu */
```

Fonksiyon benzeri makro bir fonksiyon <b>değildir</b>: Argümanlar hesaplanıp aktarılmaz, metin olarak yerine konur. Bu basit kural üç tuzak doğurur ([`macro_traps.c`](../code/10_preprocessor/macro_traps.c)):

![macro_traps: SQUARE_BAD(1 + 2) açılımı 1 + 2 * 1 + 2 ve sonucu 5, 10 * DOUBLE_BAD(3) açılımı 10 * 3 + 3 ve sonucu 33; MIN(read_sensor(), 25) read_sensor'ı iki kez çağırıyor; SQUARE(i++) açılımı ((i++) * (i++))](../images/preproc/02_macro_traps.png)

```bash
make macro_traps.i
make macro_traps && ./macro_traps
```

<b>1. Parantez.</b> `#define SQUARE_BAD(x) x * x` için `SQUARE_BAD(1 + 2)`, `1 + 2 * 1 + 2` olur: 5. Kural: <b>her parametre ve bütün gövde parantez içinde</b>: `#define SQUARE(x) ((x) * (x))`.

<b>2. Çift değerlendirme.</b> `MIN(a, b)` makrosu kazanan argümanı <b>iki kez</b> yazar: `((read_sensor()) < (25) ? (read_sensor()) : (25))`. Sensör iki kez okunur; ilk okuma 10, ikincisi 20 döndürdüğü için sonuç 20 olur. Bir register okuması da aynı şekilde iki kez yapılır.

<b>3. Yan etkili argüman.</b> `SQUARE(i++)`, `((i++) * (i++))` olur: aynı değişken iki kez değiştiriliyor; tanımsız davranış.

Son iki sorunun makro içinde genel bir çözümü yoktur: Ya argüman olarak yan etkisiz bir ifade verirsin (`int v = read_sensor(); MIN(v, 25)`), ya da makro yerine bir `static inline` fonksiyon yazarsın ([10.6](#106-static-inline-fonksiyonlar-ve-makrolar)).

Yazım kuralları: Makro adları BÜYÜK HARF; fonksiyon benzeri makroda ad ile `(` arasında boşluk olmaz; makronun sonunda `;` olmaz, çağıran koyar.

---

## 10.3 Çok Satırlı Makrolar: `do { } while (0)`

Bir makro birden fazla deyim içeriyorsa basit bir `{ }` bloğu yetmez ([`dowhile.c`](../code/10_preprocessor/dowhile.c)):

```c
/* HATALI: { } bloğu */
#define LED_TOGGLE(pin)  { s_odr ^= (1u << (pin)); printf(...); }

if (error)
    LED_TOGGLE(14u);        /* kırmızı */
else
    LED_TOGGLE(12u);        /* yeşil */
```

![make dowhile_bad: else without a previous if derleme hatası; do-while(0) sürümü derlenip doğru çalışıyor](../images/preproc/04_dowhile.png)

```bash
make dowhile_bad
make dowhile && ./dowhile
```

Açılımda `if (error) { ... };` oluşur: Bloğun arkasındaki `;` ayrı bir boş deyimdir ve `if`'i bitirir; ardından gelen `else`'in bağlanacağı `if` kalmaz. Çözüm, makroyu sonunda `;` bekleyen <b>tek bir deyime</b> çevirmektir:

```c
#define LED_TOGGLE(pin)                                               \
    do {                                                              \
        s_odr ^= (1u << (pin));                                       \
        printf("PD%u -> %u\n", (pin), (unsigned)((s_odr >> (pin)) & 1u)); \
    } while (0)
```

`do { ... } while (0)` gövdeyi bir kez çalıştırır; derleyici döngüyü tamamen kaldırır. Satır sonlarındaki `\` makronun bir sonraki satırda devam ettiğini söyler.

---

## 10.4 `#` ve `##` Operatörleri; X-Macro

<b>`#`: metne çevirme.</b> Gövdede `#` ile başlayan bir parametre, argümanın yazıldığı haliyle bir metne dönüşür. Hata mesajlarında ifadenin kendisini yazdırmak için kullanılır:

```c
#define SHOW(expr)   printf("%s = %ld\n", #expr, (long)(expr))

SHOW(1u << 7);        /* "1u << 7 = 128" */
```

<b>`##`: birleştirme.</b> İki parçayı tek bir ad yapar:

```c
#define REG(periph, reg)    periph##_##reg
#define BIT_MSK(name)       (1u << name##_Pos)

REG(GPIOD, ODR)             /* GPIOD_ODR */
BIT_MSK(USART_SR_TXE)       /* (1u << USART_SR_TXE_Pos) */
```

![stringify: BIT_MSK açılımları 128 ve 160, REG(GPIOD, ODR), STR_(FW_MAJOR) "FW_MAJOR" ve STR(FW_MAJOR) "2", FW_VERSION "2.7", __FILE__, __LINE__ ve __func__](../images/preproc/05_stringify.png)

```bash
make stringify && ./stringify
```

### X-macro: tek liste, birden fazla çıktı

Gömülü projelerde sık görülen bir sorun: Bir `enum` (hata kodları, komutlar) ve ona paralel bir tablo (adlar, açıklamalar) ayrı ayrı tutulur. Biri güncellenip diğeri unutulunca tablo kayar: 5 numaralı hata 6 numaranın açıklamasıyla yazdırılır. <b>X-macro</b> bütün bilgiyi tek bir listede tutar ve her çıktıyı o listeden üretir:

```c
/*       ad              kod  açıklama */
#define ERROR_LIST(X)                                  \
    X(ERR_OK,             0,  "başarılı")              \
    X(ERR_TIMEOUT,        1,  "zaman aşımı")           \
    X(ERR_BUSY,           2,  "meşgul")

/* Çıktı 1: enum */
typedef enum {
#define X_ENUM(name, code, text) name = (code),
    ERROR_LIST(X_ENUM)
#undef X_ENUM
    ERR_COUNT
} err_t;

/* Çıktı 2: açıklama tablosu */
static const char *const s_texts[ERR_COUNT] = {
#define X_TEXT(name, code, text) [name] = text,
    ERROR_LIST(X_TEXT)
#undef X_TEXT
};
```

`ERROR_LIST` parametre olarak bir makro alır (`X`) ve her satır için onu çağırır. `X_ENUM` verirsen enum satırları, `X_TEXT` verirsen tablo satırları üretilir. Yeni bir hata eklemek listeye bir satır eklemektir; enum ve tablo birlikte güncellenir. Mini projede bu tekniği kullanacağız.

---

## 10.5 Koşullu Derleme

| Yönerge | Ne yapar? |
|---|---|
| `#if İFADE` | İfade sıfırdan farklıysa bloğu tut; tanımsız bir ad 0 sayılır |
| `#ifdef AD` / `#ifndef AD` | Makro tanımlı mı / değil mi |
| `#elif`, `#else`, `#endif` | Dallar |
| `#error "mesaj"` | Derlemeyi mesajla durdur |

`#if` derleme anında, `if` çalışma anında karar verir. `#if` ile çıkarılan kod derleyiciye hiç ulaşmaz; yazım hatası bile içerse fark edilmez. Bu yüzden mümkün olan yerlerde sabit koşullu normal bir `if` tercih edilir: Derleyici ölü dalı yine siler ama önce derleyip denetler.

Tipik kullanımlar: debug/release ayrımı (`-DDEBUG_BUILD=1`), kart veya MCU seçimi ([`board.h`](../code/10_preprocessor/board.h)) ve derleyicinin hazır makrolarına göre karar vermek. ARM derleyicisi hedefini anlatan makroları kendiliğinden tanımlar; örneğin FPU açıksa `__ARM_FP` tanımlıdır (`make arm_macros` ile hepsini görebilirsin).

### Include guard

Bir başlık aynı `.c` dosyasına iki kez eklenirse içindeki tanımlar iki kez görünür ve derleme hatası verir. Her başlık bir <b>include guard</b> ile korunur:

```c
#ifndef BOARD_H
#define BOARD_H
/* ... başlığın içeriği ... */
#endif /* BOARD_H */
```

İlk eklemede `BOARD_H` tanımsızdır, içerik işlenir ve `BOARD_H` tanımlanır; ikinci eklemede blok atlanır. `#pragma once` aynı işi tek satırla yapar ama standart değildir.

---

## 10.6 `static inline` Fonksiyonlar ve Makrolar

`inline`, derleyiciye "bu fonksiyonu çağırmak yerine gövdesini çağrı yerine koyabilirsin" diye bir öneridir. Makrodan farkı metin değiştirme olmamasıdır: Argümanlar bir kez hesaplanır, tipleri denetlenir; [10.2](#102-nesne-ve-fonksiyon-benzeri-makrolar)'deki tuzakların hiçbiri yoktur. Peki bedeli? [`inline_vs_macro.c`](../code/10_preprocessor/inline_vs_macro.c):

```c
#define MIN_MACRO(a, b)   ((a) < (b) ? (a) : (b))

static inline uint32_t min_u32(uint32_t a, uint32_t b)
{
    return (a < b) ? a : b;
}

uint32_t clamp_macro(uint32_t adc)  { return MIN_MACRO(adc, 4000u); }
uint32_t clamp_inline(uint32_t adc) { return min_u32(adc, 4000u); }
```

![inline_vs_macro.lst: clamp_macro ve clamp_inline aynı dört komuta derleniyor (cmp, it cs, movcs, bx lr); inline_warn: işaretli bir değeri min_u32'ye vermek -Wsign-conversion uyarısı veriyor](../images/preproc/07_inline.png)

```bash
make inline_vs_macro.lst inline_warn
```

İki fonksiyon <b>komutu komutuna aynı</b>: inline fonksiyonun çalışma anında hiçbir bedeli yok. Kazanç tip denetiminde: `min_u32`'ye işaretli bir değer vermek uyarı veriyor; makro aynı hatayı sessizce yutuyor.

Neden `static`? Başlıkta tanımlanan bir fonksiyon her `.c` dosyasına kopyalanır; `static` her kopyanın o dosyaya özel kalmasını sağlar, linker'da "multiple definition" hatası olmaz.

| | Makro | `static inline` fonksiyon |
|---|---|---|
| Argümanlar | Metin olarak, belki birden fazla kez | Bir kez hesaplanır |
| Tip denetimi | Yok | Var |
| Derleme anı sabiti (dizi boyutu, `#if`) | Evet | Hayır |
| `#`, `##`, çağıranın `__FILE__`/`__LINE__`'ı | Evet | Hayır |

Kural: <b>Yapabildiğin her şey için `static inline` fonksiyon</b>; sabitler, koşullu derleme, `#`/`##` ve çağıranın dosya/satır bilgisi gerektiğinde makro.

---

## 10.7 Derleme Anı ve Çalışma Anı Kontrolleri

<b>`_Static_assert`</b> ([Bölüm 8](08_structs.md)'de register ofsetlerini doğruladığımız) koşul yanlışsa derlemeyi durdurur; kod üretmez:

```c
_Static_assert(sizeof(struct pkt_header) == 3, "başlık 3 byte olmalı");
```

<b>`assert`</b> ise çalışma anında kontrol eder ve koşul yanlışsa dosya adını ve satırı bildirir. Bunu iki hazır makro mümkün kılar: `__FILE__` (dosya adı) ve `__LINE__` (satır numarası). Bunlar makronun <b>kullanıldığı</b> yerin bilgisini verir; bu yüzden `assert` ve log fonksiyonları makro olarak yazılır. Bare-metal'de standart `assert`'in yazacağı bir ekran yoktur; gömülü projeler kendi `ASSERT`'lerini yazar:

```c
void assert_failed(const char *file, int line);          /* bilgiyi kaydet, LED yak, dur */

#define ASSERT(cond)                                     \
    do {                                                 \
        if (!(cond)) {                                   \
            assert_failed(__FILE__, __LINE__);           \
        }                                                \
    } while (0)
```

---

## 10.8 GCC Öznitelikleri

Öznitelikler (attribute), derleyiciye C'nin ifade edemediği bilgiyi verir ([`attrs.c`](../code/10_preprocessor/attrs.c)):

```c
__attribute__((weak))                void board_init_hook(void) { }
__attribute__((section(".ramfunc"))) uint32_t fast_crc_step(uint32_t crc, uint8_t b);
__attribute__((aligned(32)))         uint8_t dma_buffer[64];
__attribute__((used)) static const char fw_version[] = "FW 2.7";
```

![make attrs: nm'de board_init_hook W (weak), dma_buffer .bss'te ve bölümü 32 byte hizalı, fast_crc_step .ramfunc bölümünde, fw_version kullanılmadığı halde mevcut, get_msp'nin gövdesi sadece mrs ve bx lr](../images/preproc/08_attrs.png)

```bash
make attrs
```

| Öznitelik | Ne yapar? | Nerede kullanılır? |
|---|---|---|
| `weak` | Başka yerde aynı adla bir tanım varsa o kullanılır (`nm`'de `W`) | Startup'taki kesme işleyicileri ([2.7](02_build_system.md#27-startupc-resetten-maine)) |
| `section(".ad")` | Nesneyi adı verilen section'a koyar | Vektör tablosu, RAM'de çalışacak kod |
| `aligned(N)` | En az N byte hizalama | DMA tamponları |
| `packed` | Dolguyu kaldırır | Kablodaki düzen ([Bölüm 8](08_structs.md)) |
| `used` | Hiçbir yerden kullanılmasa da silme | Vektör tablosu, sürüm bilgisi |
| `naked` | Fonksiyon giriş/çıkış kodu üretme | Tamamen assembly olan fonksiyonlar ([Bölüm 11](11_cortex_m4.md)) |

Çıktıdan: `board_init_hook` `W` (weak); `dma_buffer` 32 byte hizalı; `fast_crc_step` `.text`'te değil kendi `.ramfunc` section'ında; `fw_version` hiç kullanılmadığı halde duruyor (`used` olmasaydı silinirdi).

Öznitelikler GCC'ye (ve Clang'a) özgüdür; başka derleyiciler farklı yazımlar kullanır. Taşınabilir kod için CMSIS'teki gibi makrolarla (`__WEAK`, `__PACKED`, `__ALIGNED(x)`) sarmalanırlar.

---

## 10.9 Özet

- Önişlemci derlemeden önce çalışan bir metin değiştiricidir. Çıktısını `gcc -E -P` ile gör.
- Fonksiyon benzeri makrolarda her parametre ve bütün gövde parantez içinde olmalı. Makro argümanları birden fazla kez değerlendirilebilir; yan etkili argüman verme.
- Çok satırlı makrolar `do { ... } while (0)` ile tek bir deyime çevrilir.
- `#` argümanı metne, `##` iki parçayı tek ada çevirir. X-macro tek bir listeden enum ve tablo üretir.
- `#if` derleme anında karar verir. Her başlık include guard ile korunur.
- `static inline` fonksiyonlar makrolarla aynı kodu üretir, tip denetimi ve tek değerlendirme sağlar. Makroyu sabitler, `#if`, `#`/`##` ve `__FILE__`/`__LINE__` için kullan.
- `_Static_assert` derleme anında, `ASSERT` çalışma anında doğrular. `weak`, `section`, `aligned`, `used` linker ve donanımla konuşmanın yoludur.

| Akılda kalsın | |
|---|---|
| Önişlemci çıktısı | `gcc -E -P dosya.c` |
| Güvenli makro | `#define SQ(x) ((x) * (x))` |
| Çok satırlı makro | `do { ... } while (0)` |
| Tek listeden çok çıktı | X-macro: `#define LIST(X) X(a, 1) X(b, 2)` |

---

## 10.10 Mini Proje

### Gereksinim

Bir sürücü projesi için hata kodu ve log altyapısı kur:

- Hata kodları tek bir listede tanımlansın; enum, ad tablosu (`"ERR_TIMEOUT"`) ve açıklama tablosu bu listeden üretilsin.
- Hata dönen bir çağrıyı tek satırda kontrol eden, hata durumunda ifadenin metniyle loglayıp aynı hatayla dönen bir `TRY(expr)` makrosu olsun.
- Log makroları (`LOG_ERR`, `LOG_WRN`, `LOG_INF`, `LOG_DBG`) dosya adını ve satırı otomatik eklesin.
- Log seviyesi derleme anında seçilsin; kapalı seviyelerin kodu ve metinleri programa hiç girmesin.

Dosyalar: [`code/10_preprocessor/errlog/`](../code/10_preprocessor/errlog/).

### Hata kodları

[`errors.h`](../code/10_preprocessor/errlog/errors.h)'deki `ERROR_LIST` [10.4](#104--ve--operatörleri-x-macro)'teki gibi. [`errors.c`](../code/10_preprocessor/errlog/errors.c) aynı listeden ad tablosunu da üretiyor:

```c
static const char *const s_names[ERR_COUNT] = {
#define X_NAME(name, code, text) [name] = #name,       /* # : ERR_TIMEOUT -> "ERR_TIMEOUT" */
    ERROR_LIST(X_NAME)
#undef X_NAME
};
```

### `TRY`: hata yayma

```c
#define TRY(expr)                                                         \
    do {                                                                  \
        err_t e_ = (expr);                                                \
        if (e_ != ERR_OK) {                                               \
            LOG_ERR("%s -> %s (%s)", #expr, err_text(e_), err_name(e_));  \
            return e_;                                                    \
        }                                                                 \
    } while (0)
```

Bu bir fonksiyon olarak yazılamaz: Çağıranın fonksiyonundan `return` etmesi ve ifadenin <b>metnini</b> (`#expr`) kullanması gerekiyor. Kullanımı ([`sensor.c`](../code/10_preprocessor/errlog/sensor.c)):

```c
err_t sensor_init(void)
{
    uint8_t id;
    TRY(bus_read(0x0F, &id));
    if (id != 0x3F) {
        LOG_WRN("beklenmeyen kimlik 0x%02X", id);
        return ERR_HW;
    }
    TRY(bus_write(0x20, 0x67));                   /* 100 Hz, üç eksen */
    LOG_INF("sensör hazır (kimlik 0x%02X)", id);
    return ERR_OK;
}
```

### Log makroları

[`log.h`](../code/10_preprocessor/errlog/log.h):

```c
#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_INF
#endif

#define LOG_FILE  __FILE__              /* dosya adı (log.h'de GCC 12+ için __FILE_NAME__) */

void log_write(int level, const char *file, int line, const char *fmt, ...);

#define LOG_AT(level, ...)                                            \
    do {                                                              \
        if ((level) <= LOG_LEVEL) {                                   \
            log_write((level), LOG_FILE, __LINE__, __VA_ARGS__);      \
        }                                                             \
    } while (0)

#define LOG_ERR(...)  LOG_AT(LOG_LEVEL_ERR, __VA_ARGS__)
#define LOG_DBG(...)  LOG_AT(LOG_LEVEL_DBG, __VA_ARGS__)
```

- `...` ve `__VA_ARGS__`: değişken sayıda argümanı olduğu gibi `log_write`'a geçirir.
- `if ((level) <= LOG_LEVEL)`: İki taraf da sabit olduğu için derleyici kapalı dalı tamamen siler.

`log_write` platforma özgüdür: [`log_host.c`](../code/10_preprocessor/errlog/log_host.c) ekrana yazar; Bölüm 22'de kart sürümü UART'a yazacak.

### Çalıştırma

![errlog: hata tablosu ERROR_LIST'ten; normal açılışta [I] sensör hazır; okuma zaman aşımında [E] sensor.c:40 bus_read(0x0F, &id) -> zaman aşımı (ERR_TIMEOUT); yazma CRC hatası; debug sürümünde [D] satırları da görünüyor](../images/preproc/09_errlog.png)

```bash
cd ~/Embedded_System/code/10_preprocessor/errlog
make && ./errlog
make debug && ./errlog_debug
```

Hata mesajında hangi dosyanın hangi satırında, <b>hangi çağrının</b> (`bus_read(0x0F, &id)`), hangi hatayla başarısız olduğu yazıyor. Bu bilgilerin hepsi önişlemciden geliyor.

### Kapalı loglar gerçekten yok mu?

![make arm_sizes: sensor_dbg.o 387 byte, sensor_inf.o 263 byte, sensor_err.o 210 byte](../images/preproc/10_errlog_sizes.png)

```bash
make arm_sizes
```

Aynı `sensor.c` Cortex-M4 için üç log seviyesiyle derlendi: Debug loglarını kapatmak 124 byte, uyarı ve bilgi loglarını da kapatmak 53 byte daha kazandırdı. Kod ve metinler birlikte gitti. Sahadaki üründe sadece hata logları, geliştirme sırasında hepsi: tek bir `-DLOG_LEVEL=` farkıyla.

---

## 10.11 Teorik Değerlendirme Soruları

1. Önişlemci ne zaman çalışır? Çıktısını nasıl görürsün?
2. `#define SQUARE(x) x * x` için `SQUARE(a + 1)` neye açılır?
3. Makro argümanlarının birden fazla kez değerlendirilmesi neden tehlikelidir? Bir gömülü örnek ver.
4. Çok satırlı bir makro neden `{ }` yerine `do { } while (0)` ile yazılır?
5. X-macro tekniği hangi sorunu çözer?
6. `static inline` fonksiyonun makroya göre avantajları nelerdir? Hangi durumlarda makro gerekir?

### Cevap Anahtarı

1. Derlemeden önce: include, makro açma ve koşullu derleme. `gcc -E` (satır işaretleri olmadan `-E -P`).
2. `a + 1 * a + 1` (= 2a + 1). Doğrusu `((x) * (x))`.
3. Yan etkiler tekrarlanır: bir donanım register'ını veya sensörü iki kez okumak, `i++`'yı iki kez yapmak.
4. `{ }` makrodan sonra gelen `;` ile iki deyim olur; `if (c) MACRO(); else ...` yapısında `else` bağlanamaz. `do { } while (0)` sonunda `;` bekleyen tek bir deyimdir.
5. Paralel tutulan enum ve tabloların birbirinden kaymasını: Bütün bilgi tek listede, her çıktı ondan üretilir.
6. Argümanlar bir kez hesaplanır, tip denetimi yapılır, hata ayıklanabilir; makine kodu aynıdır. Makro gerekir: derleme anı sabitleri, `#if`, `#`/`##`, çağıranın `__FILE__`/`__LINE__`'ı, çağıranın fonksiyonundan `return` (`TRY`).

---

## 10.12 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/10_preprocessor/lab/`](../code/10_preprocessor/lab/). Hepsi bilgisayarda derlenip çalışır.

<b>Lab 10.1 — `MIN` makrosu.</b> Mülakat klasiği: "`MIN(a, b)` makrosu yaz ve sorunlarını söyle." Sonra argümanları bir kez değerlendiren bir çözüm yaz.

<b>Çözüm</b> ([`min_safe.c`](../code/10_preprocessor/lab/min_safe.c)): `#define MIN(a, b) ((a) < (b) ? (a) : (b))`. Sorunları: Argümanlar iki kez değerlendirilir, tip denetimi yok. Tek değerlendirmeli çözüm bir `static inline` fonksiyondur:

```c
static inline int min_int(int a, int b)
{
    return (a < b) ? a : b;
}
```

![min_safe: MIN_NAIVE sonucu 20 ve next_sample 2 kez çağrıldı; MIN_SAFE ve min_int sonucu 10, 1 kez çağrıldı](../images/preproc/11_lab_min.png)

(`min_safe.c`'de GCC eklentileriyle yazılmış, makro olup argümanı bir kez değerlendiren `MIN_SAFE` sürümü de var.)

<b>Lab 10.2 — Bir yıldaki saniye.</b> Bir yıldaki saniye sayısını veren bir makro yaz (artık yılı yok say). Sonra milisaniyeyi yaz.

![seconds: GCC 1000 * 60 * 60 * 24 * 365 için integer overflow in expression of type int results in 1471228928 uyarısı veriyor; MS_PER_YEAR_BAD 1471228928, doğru değer 31536000000](../images/preproc/12_lab_seconds.png)

```bash
make seconds && ./seconds
```

<b>Çözüm</b> ([`seconds.c`](../code/10_preprocessor/lab/seconds.c)): `#define SECONDS_PER_YEAR (60UL * 60UL * 24UL * 365UL)`. Sonda `;` yok; çarpım açık bırakılmış (derleyici hesaplar); `UL`: 16 bitlik `int`'li bir işlemcide çarpım taşardı. Milisaniye 32 bite de sığmaz: `1000 * 60 * 60 * 24 * 365` taşar (GCC uyarıyor). Doğrusu `(1000ULL * 60 * 60 * 24 * 365)`: İlk sabit 64 bit olunca bütün çarpım 64 bitte yapılır.

<b>Lab 10.3 — Makro hata avı.</b> Her makroda bir hata var; bul ve düzelt.

```c
#define BIT(n)           1 << n
#define IS_SET(r, n)     r & BIT(n) != 0
#define CLEAR(r, mask)   r &= ~mask;
#define LED_ON()         GPIOD->BSRR = (1u << 12)  GPIOD->BSRR = (1u << 13)
```

<b>Çözüm:</b>

1. `BIT(n)`: parantez yok ve `1` işaretli. `BIT(3) * 2` → `1 << 3 * 2` = 64. → `#define BIT(n) (1u << (n))`.
2. `IS_SET`: `!=`, `&`'den önce bağlanır. → `#define IS_SET(r, n) (((r) & BIT(n)) != 0u)`.
3. `CLEAR`: sonda `;` ve `~mask` parantezsiz (`CLEAR(r, A | B)` → `~A | B`). → `#define CLEAR(r, mask) ((r) &= ~(mask))`.
4. `LED_ON`: iki ifade arasında `;` yok (derlenmez). → `#define LED_ON() (GPIOD->BSRR = (1u << 12) | (1u << 13))`: tek yazmada iki bit.

---

## 10.13 Mülakat Soruları ve Cevapları

<b>S1. İki sayının küçüğünü veren bir `MIN` makrosu yaz. Kullanırken nelere dikkat edersin?</b>

<b>İdeal cevap:</b> `#define MIN(a, b) ((a) < (b) ? (a) : (b))`: Her argüman ve bütün ifade parantez içinde. Dikkat: Argümanlar iki kez değerlendirilebilir; `MIN(x++, y)` veya `MIN(read_reg(), 10)` yan etkiyi tekrarlar. Tip denetimi yoktur; `MIN(-1, 1u)` işaretli/işaretsiz dönüşüm yüzünden `1u` döndürür. Çözüm: yan etkisiz argümanlar veya tipli bir `static inline` fonksiyon.

<b>Mülakatçı neyi ölçüyor?</b> Makronun metin değiştirme olduğunu ve sonuçlarını bilmeni. Sadece makroyu yazmak yarım cevaptır.

---

<b>S2. Makro mu inline fonksiyon mu?</b>

<b>İdeal cevap:</b> Varsayılan olarak `static inline` fonksiyon: aynı makine kodunu üretir, argümanları bir kez hesaplar, tip denetimi yapar, hata ayıklanabilir. Makroyu sadece fonksiyonun yapamadığı işler için kullanırım: derleme anı sabitleri, koşullu derleme, `#`/`##`, çağıranın `__FILE__`/`__LINE__`'ı (log, assert), çağıranın fonksiyonundan `return`.

---

<b>S3. Bir yıldaki saniye sayısını veren bir önişlemci sabiti tanımla.</b>

<b>İdeal cevap:</b> `#define SECONDS_PER_YEAR (60UL * 60UL * 24UL * 365UL)`. Sonda `;` yok; çarpım açık; `UL`: 16 bitlik `int`'li bir sistemde 31 536 000 `int`'e sığmaz. Milisaniye için 32 bit de yetmez; `ULL` gerekir.

<b>Mülakatçı neyi ölçüyor?</b> Sözdizimi, taşma farkındalığı ve tip bilgisi.

---

<b>S4. Çok satırlı bir makroyu neden `do { ... } while (0)` içine alırız?</b>

<b>İdeal cevap:</b> Makroyu, sonuna `;` konan tek bir deyim gibi davranır hale getirmek için. Düz `{ }` ile yazılırsa `if (c) MACRO(); else ...` yapısında `else` bağlanamaz. Parantezsiz yazılırsa `if (c) MACRO();` sadece ilk deyimi koşula bağlar. `do-while(0)` döngüsünü derleyici tamamen kaldırır.

---

<b>S5. X-macro nedir?</b>

<b>İdeal cevap:</b> Bir veri listesini, parametre olarak makro alan tek bir makroda tutup, farklı makrolar vererek listeden farklı kodlar üretme tekniğidir. Örnek: `#define ERRORS(X) X(OK, "tamam") X(TIMEOUT, "zaman aşımı")`; bir makroyla enum, başka bir makroyla metin tablosu üretilir. Enum ile tablo birbirinden kayamaz, yeni öğe tek satırla eklenir.

---

<b>S6. `weak` sembol nedir? Startup kodunda neden kullanılır?</b>

<b>İdeal cevap:</b> Aynı adla güçlü bir tanım varsa linker'ın onu tercih ettiği bir tanımdır. Startup kodunda kesme işleyicileri `weak` ve `Default_Handler`'ın takma adı olarak tanımlanır: Uygulama `void USART2_IRQHandler(void)` yazınca vektör tablosu onu gösterir; yazmazsa `Default_Handler`'ı. Tuzak: İşleyici adını yanlış yazarsan (`USART2_IRQHandle`) hata almazsın; kesme geldiğinde program `Default_Handler`'da takılır.

---

## 10.14 Kaynakça

- GCC belgeleri: [The C Preprocessor](https://gcc.gnu.org/onlinedocs/cpp/) ("Macro Pitfalls", "Stringizing", "Concatenation"), [Common Function Attributes](https://gcc.gnu.org/onlinedocs/gcc/Common-Function-Attributes.html).
- ISO/IEC 9899:2011 (C11), taslak N1570. §6.10 (önişlemci yönergeleri), §6.10.3 (`#`, `##`, `__VA_ARGS__`).
- Brian W. Kernighan, Dennis M. Ritchie, <i>The C Programming Language</i>, 2. baskı, Bölüm 4.11 ("The C Preprocessor").
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions for Would-be Embedded Programmers"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/) (soru 1: `SECONDS_PER_YEAR`, soru 2: `MIN`).
- Randy Meyers, "The New C: X Macros", C/C++ Users Journal, Mayıs 2001.
- Michael Barr, <i>Embedded C Coding Standard (BARR-C:2018)</i>, Bölüm 6.3 (makrolar).

---

[← Bölüm 9: Bellek Yönetimi: Stack, Heap ve Statik Bellek](09_memory.md) · [İçindekiler](README.md) · [Bölüm 11: ARM Cortex-M4 Mimarisi →](11_cortex_m4.md)
