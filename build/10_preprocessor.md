<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 10 — Önişlemci, Makrolar ve Inline Fonksiyonlar

> <b>Bu bölümde:</b>
> - Önişlemcinin derleyiciden önce ne yaptığını `gcc -E` çıktısında göreceksin; kart seçimi ve debug/release ayrımını koşullu derlemeyle yapacaksın.
> - Makro yazmanın üç klasik tuzağını (parantez, yan etkili argüman, çift değerlendirme) gerçek açılımlarıyla göreceksin; çok satırlı makroların neden `do { } while (0)` ile yazıldığını derleme hatasıyla öğreneceksin.
> - `#` ve `##` operatörlerini C standardından okuyacak, X-macro tekniğiyle tek bir listeden enum, tablo ve doğrulama kodu üreteceksin.
> - `static inline` fonksiyonlarla makroları aynı Cortex-M4 koduna bakarak karşılaştıracaksın.
> - `_Static_assert`, `__FILE__`, `__LINE__` ve ARM derleyicisinin hazır makrolarını; gömülü yazılımda sık kullanılan GCC özniteliklerini (`weak`, `section`, `aligned`, `used`, `naked`...) `nm` ve `objdump` ile göreceksin.
> - X-macro ile tanımlanan hata kodları ve derleme anında filtrelenen, kapalı seviyeleri ikili dosyaya hiç girmeyen bir log sistemi yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 5](05_bitwise_operations.md) — bit makroları, [Bölüm 6](06_keywords.md) — `static`, `inline`, [Bölüm 8](08_structs.md) — register yapıları.

---

## 10.1 Önişlemcinin İşi

C derleyicisi kaynak dosyayı doğrudan derlemez. Önce <b>önişlemci</b> (preprocessor) dosyayı bir metin olarak işler: `#include` edilen dosyaları içeri kopyalar, makroları açar, `#if` bloklarından seçilmeyenleri siler, yorumları kaldırır. Derleyicinin gördüğü şey bu işlemin sonucudur. Önişlemci C'yi bilmez: tipleri, değişkenleri, kapsamı tanımaz, sadece kelimeleri (token) değiştirir.

Bu çıktıyı görmek için `gcc -E` (önişlemeden sonra dur) kullanılır; `-P` satır işaretlerini (`# 12 "board.h"`) gizler. [`pre_demo.c`](../code/10_preprocessor/pre_demo.c) bir kart başlığını include ediyor ve birkaç makro kullanıyor:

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

Üç şey dikkat çekiyor:

- Derleyiciye giden metinde `LED_MASK`, `LED_PIN`, `CPU_HZ` gibi adlar <b>yok</b>; yerlerinde değerleri var. Makrolar ikili dosyada hiçbir iz bırakmaz, hata ayıklayıcı onları göremez (`const` değişkenlerden farkı, [Bölüm 6](06_keywords.md)).
- `#if DEBUG_BUILD` derleme anında değerlendirilir; seçilmeyen dal derleyiciye hiç ulaşmaz. `-DDEBUG_BUILD=1` komut satırından bir makro tanımlar.
- `board.h`'deki `#error` kart seçilmediğinde derlemeyi anlaşılır bir mesajla durdurur. Yanlış yapılandırmayla sessizce derlenen bir projeden çok daha iyidir.

### Derleme dört aşamada

```text
main.c ──(önişlemci: cpp)──> main.i ──(derleyici: cc1)──> main.s ──(assembler: as)──> main.o
                                                                                         │
startup.o, diğer .o'lar, kütüphaneler ──────────────────────(linker: ld)─────────────> program.elf
```

`gcc` bu adımların hepsini sırayla çalıştıran bir sürücüdür. Her aşamanın çıktısını ayrı ayrı görmek mümkündür: `-E` (önişlemci), `-S` (assembly), `-c` (nesne dosyası). Bölüm 12'de bu zinciri adım adım izleyeceğiz.

### `#include`: `"..."` ve `<...>`

`#include "board.h"` önce kaynak dosyanın klasöründe, sonra `-I` ile verilen klasörlerde arar. `#include <stdint.h>` sadece `-I` klasörlerinde ve sistem klasörlerinde arar. Kural: projenin kendi başlıkları için tırnak, derleyici ve kütüphane başlıkları için köşeli parantez.

---

## 10.2 Nesne ve Fonksiyon Benzeri Makrolar

İki tür makro vardır:

```c
#define LED_PIN      12u               /* nesne benzeri: bir değerin adı */
#define SQUARE(x)    ((x) * (x))       /* fonksiyon benzeri: parametreli metin şablonu */
```

Fonksiyon benzeri makro bir fonksiyon <b>değildir</b>: argümanlar hesaplanıp aktarılmaz, metin olarak yerine konur. Bu basit kural üç tuzak doğurur. [`macro_traps.c`](../code/10_preprocessor/macro_traps.c) hepsini gösteriyor; önce önişlemcinin ne ürettiğine, sonra programın ne yazdırdığına bakalım:

![macro_traps: SQUARE_BAD(1 + 2) açılımı 1 + 2 * 1 + 2 ve sonucu 5, 10 * DOUBLE_BAD(3) açılımı 10 * 3 + 3 ve sonucu 33; MIN(read_sensor(), 25) read_sensor'ı iki kez çağırıyor; SQUARE(i++) açılımı ((i++) * (i++))](../images/preproc/02_macro_traps.png)

```bash
make macro_traps.i
make macro_traps && ./macro_traps
```

<b>1. Parantez.</b> `#define SQUARE_BAD(x) x * x` için `SQUARE_BAD(1 + 2)`, `1 + 2 * 1 + 2` olur: 5. `#define DOUBLE_BAD(x) x + x` için `10 * DOUBLE_BAD(3)`, `10 * 3 + 3` olur: 33. Kural: <b>her parametre ve bütün gövde parantez içinde</b>.

```c
#define SQUARE(x)    ((x) * (x))
#define DOUBLE(x)    ((x) + (x))
#define GPIOA_IDR    (*(volatile uint32_t *)(0x40020000u + 0x10u))   /* Lab 6.6 */
```

<b>2. Çift değerlendirme.</b> `MIN(a, b)` makrosu doğru parantezlense bile kazanan argümanı <b>iki kez</b> yazar: `((read_sensor()) < (25) ? (read_sensor()) : (25))`. Sensör iki kez okunur; ilk okuma 10, ikincisi 20 döndürdüğü için sonuç 10 değil 20. Bir register okuması, bir FIFO'dan veri çekme veya bir sayaç artırma da aynı şekilde iki kez yapılır.

<b>3. Yan etkili argüman.</b> `SQUARE(i++)`, `((i++) * (i++))` olur: aynı değişken araya bir sıralama noktası girmeden iki kez değiştiriliyor. Bu tanımsız davranıştır ([Bölüm 4](04_data_types.md)); GCC bu durumu fark edip uyarıyor:

![make macro_traps: GCC operation on i may be undefined uyarısı veriyor ve hatanın SQUARE makrosunun tanımından geldiğini gösteriyor](../images/preproc/03_seqpoint.png)

Bu iki sorunun makro içinde genel bir çözümü yoktur. Ya argüman olarak yan etkisiz bir ifade verirsin (`int v = read_sensor(); MIN(v, 25)`), ya da makro yerine bir `static inline` fonksiyon yazarsın ([10.6](#106-static-inline-fonksiyonlar-ve-makrolar)). GCC'nin ifade-deyim eklentisiyle tek değerlendirmeli bir `MIN` de yazılabilir ([Lab 9.1](#1012-uygulamalı-lab-ve-kodlama-soruları)).

Birkaç yazım kuralı daha:

- Makro adları BÜYÜK HARF; böylece okuyan "burada metin değiştiriliyor" diye bilir.
- Fonksiyon benzeri makroda ad ile `(` arasında boşluk olmaz: `#define F (x) ...` "F" adlı nesne benzeri bir makrodur ve değeri `(x) ...`'dır.
- Makro sonunda `;` olmaz; çağıran koyar.

---

## 10.3 Çok Satırlı Makrolar: `do { } while (0)`

Bir makro birden fazla deyim içeriyorsa, onları sarmalamanın doğru yolu ilk bakışta tuhaf görünür. Neden basit bir `{ }` bloğu yetmez? [`dowhile.c`](../code/10_preprocessor/dowhile.c):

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

Açılımda `if (error) { ... };` oluşur: bloğun arkasındaki `;` ayrı bir boş deyimdir ve `if`'i sonlandırır. Ardından gelen `else`'in bağlanacağı bir `if` kalmaz. Çözüm, makroyu sonunda `;` bekleyen <b>tek bir deyime</b> çevirmektir:

```c
#define LED_TOGGLE(pin)                                               \
    do {                                                              \
        s_odr ^= (1u << (pin));                                       \
        printf("PD%u -> %u\n", (pin), (unsigned)((s_odr >> (pin)) & 1u)); \
    } while (0)
```

`do { ... } while (0)` gövdeyi bir kez çalıştırır ve sonunda `;` ister; derleyici döngüyü tamamen kaldırır, maliyeti sıfırdır. Satır sonlarındaki `\` makronun bir sonraki satırda devam ettiğini söyler; `\`'dan sonra boşluk bile olmamalıdır.

Linux çekirdeği, FreeRTOS ve CMSIS'teki çok satırlı makroların hepsi bu kalıpla yazılır.

---

## 10.4 `#` ve `##` Operatörleri; X-Macro

### `#`: metne çevirme

![C11 6.10.3.1 paragraf 2 (__VA_ARGS__) ve 6.10.3.2 paragraf 2: # işaretinden sonra gelen parametre, argümanın yazımını içeren bir metin sabitine dönüşür](../images/preproc/c11_stringize.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.10.3.1 paragraf 2 ve §6.10.3.2 paragraf 2, s. 168</sub>

① `...` ile tanımlanan bir makroda `__VA_ARGS__`, değişken sayıdaki argümanların yerine geçer (log makrolarında kullanacağız). ② Gövdede `#` ile başlayan bir parametre, argümanın <b>yazıldığı haliyle</b> bir metin sabitine dönüşür.

`#`, hata mesajlarında ifadenin kendisini yazdırmak için çok kullanışlıdır:

```c
#define SHOW(expr)   printf("%-28s = %ld\n", #expr, (long)(expr))

SHOW(BIT_MSK(USART_SR_TXE));      /* "BIT_MSK(USART_SR_TXE)" = 128 */
```

### `##`: birleştirme

![C11 6.10.3.3 paragraf 3: yerine koyma listesindeki her ## silinir ve önceki token sonrakiyle birleştirilir](../images/preproc/c11_paste.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.10.3.3, s. 169</sub>

① `##` iki token'ı tek bir token yapar. Register ve bit adlarını parçalardan kurmak için kullanılır:

```c
#define REG(periph, reg)    periph##_##reg
#define BIT_MSK(name)       (1u << name##_Pos)

REG(GPIOD, ODR)             /* GPIOD_ODR */
BIT_MSK(USART_SR_TXE)       /* (1u << USART_SR_TXE_Pos) */
```

### İki seviyeli metne çevirme

`#` argümanı <b>açmadan</b> metne çevirir. Bir makronun değerini metin yapmak istiyorsan bir ara makro gerekir:

```c
#define STR_(x)     #x
#define STR(x)      STR_(x)

#define FW_MAJOR    2
#define FW_MINOR    7
#define FW_VERSION  STR(FW_MAJOR) "." STR(FW_MINOR)    /* "2" "." "7" -> "2.7" */
```

`STR_(FW_MAJOR)` doğrudan `"FW_MAJOR"` olur. `STR(FW_MAJOR)` ise önce argümanı açar (2), sonra `STR_(2)`'yi çağırır: `"2"`. Yan yana yazılan metin sabitlerini derleyici birleştirir.

![stringify: BIT_MSK açılımları 128 ve 160, REG(GPIOD, ODR), STR_(FW_MAJOR) "FW_MAJOR" ve STR(FW_MAJOR) "2", FW_VERSION "2.7", __FILE__, __LINE__ ve __func__](../images/preproc/05_stringify.png)

```bash
make stringify && ./stringify
```

### X-macro: tek liste, birden fazla çıktı

Gömülü projelerde sık karşılaşılan bir sorun: bir `enum` (hata kodları, komutlar, durumlar) ve ona paralel bir tablo (adlar, açıklamalar, işleyiciler) ayrı ayrı tutulur. Biri güncellenip diğeri unutulduğunda tablo kayar: 5 numaralı hata 6 numaranın açıklamasıyla yazdırılır. <b>X-macro</b> tekniği bütün bilgiyi tek bir listede tutar ve her çıktıyı o listeden üretir:

```c
/*       ad              kod  açıklama */
#define ERROR_LIST(X)                                  \
    X(ERR_OK,             0,  "başarılı")              \
    X(ERR_TIMEOUT,        1,  "zaman aşımı")           \
    X(ERR_BUSY,           2,  "meşgul")                \
    ...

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

`ERROR_LIST` bir makro alır (`X`) ve her satır için onu çağırır. Hangi makroyu verirsen o çıktıyı üretir: `X_ENUM` enum satırları, `X_TEXT` tablo satırları. Yeni bir hata eklemek listeye bir satır eklemektir; enum ve bütün tablolar otomatik olarak güncellenir. Mini projede ([10.10](#1010-mini-proje)) bu tekniği kullanacağız; [Lab 9.4](#1012-uygulamalı-lab-ve-kodlama-soruları)'te register listeleri için.

---

## 10.5 Koşullu Derleme

| Yönerge | Ne yapar? |
|---|---|
| `#if İFADE` | İfade sıfırdan farklıysa bloğu tut. İfadede sadece tamsayı sabitleri ve makrolar olabilir; tanımsız bir ad 0 sayılır |
| `#ifdef AD` / `#ifndef AD` | Makro tanımlı mı / değil mi |
| `#if defined(A) && !defined(B)` | Birden fazla koşulu birleştirmek |
| `#elif`, `#else`, `#endif` | Dallar |
| `#error "mesaj"` | Derlemeyi mesajla durdur |
| `#warning "mesaj"` | Uyarı ver (C23'te standart, GCC'de eskiden beri) |
| `#undef AD` | Makroyu kaldır |
| `#pragma ...` | Derleyiciye özgü talimat (`#pragma once`, `#pragma GCC diagnostic`) |

`#if` derleme anında, `if` çalışma anında karar verir. `#if` ile çıkarılan kod derleyiciye hiç ulaşmaz: yazım hatası bile içerse derleme bozulmaz, ama aynı zamanda derleyici onu hiç denetlemez. Bu yüzden mümkün olan yerlerde normal bir `if` ile sabit bir koşul tercih edilir; derleyici ölü dalı yine siler, ama kodu derler ve denetler. Mini projedeki log makroları bunu kullanıyor: `if ((level) <= LOG_LEVEL)`.

### Tipik kullanımlar

<b>Debug/release:</b> `-DDEBUG_BUILD=1` veya standart `NDEBUG` (tanımlıysa `assert` devre dışı kalır).

<b>Kart veya MCU seçimi:</b> [`board.h`](../code/10_preprocessor/board.h)'deki gibi; geçersiz seçimde `#error`.

<b>Derleyici ve mimari tespiti:</b> Derleyici, hedefini anlatan yüzlerce makroyu kendiliğinden tanımlar. ARM derleyicisine soralım:

![make arm_macros: __ARMEL__ 1 (little-endian), __ARM_ARCH 7, __ARM_ARCH_7EM__ 1 (Cortex-M4), __ARM_FEATURE_DSP 1, __ARM_FP 4 (tek duyarlık FPU), __GNUC__ 14, __thumb2__ 1](../images/preproc/06_arm_macros.png)

```bash
make arm_macros
```

Bu makrolar sayesinde aynı kaynak kod farklı çekirdeklere uyum sağlar. Örneğin CMSIS, `__ARM_FEATURE_DSP` tanımlıysa DSP komutlarını (SIMD), değilse C karşılığını kullanır; `__ARM_FP` tanımlı değilse FPU başlatma kodunu atlar. `-mfloat-abi=hard -mfpu=fpv4-sp-d16` bayrakları verilmeden derlenen kodda `__ARM_FP` tanımlı değildir ve kayan nokta işlemleri yazılımla yapılır (Bölüm 12).

### Include guard ve `#pragma once`

Bir başlık aynı derleme biriminde iki kez include edilirse içindeki tanımlar iki kez görünür ve derleme hatası verir. Her başlık bir <b>include guard</b> ile korunur:

```c
#ifndef BOARD_H
#define BOARD_H
/* ... başlığın içeriği ... */
#endif /* BOARD_H */
```

İlk include'da `BOARD_H` tanımsızdır, içerik işlenir ve `BOARD_H` tanımlanır; ikinci include'da bütün blok atlanır. `#pragma once` aynı işi tek satırla yapar; GCC, Clang, IAR ve Keil destekler ama standart değildir. Bu kitapta standart olan include guard kullanılıyor. Guard adının projede benzersiz olması gerekir: iki farklı klasördeki `config.h` aynı `CONFIG_H` adını kullanırsa ikincisi sessizce atlanır.

---

## 10.6 `static inline` Fonksiyonlar ve Makrolar

`inline`, derleyiciye "bu fonksiyonu çağırmak yerine gövdesini çağrı yerine koyabilirsin" diye bir öneridir. Makrodan temel farkı, bunun bir <b>metin değiştirme olmamasıdır</b>:

![C11 6.7.4 dipnot 138: inline yerleştirme metin değiştirme değildir ve yeni bir fonksiyon oluşturmaz](../images/preproc/c11_inline.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.7.4 dipnot 138, s. 126</sub>

Inline bir fonksiyonun argümanları bir kez hesaplanır, tipleri denetlenir, kapsam kuralları geçerlidir; yani [10.2](#102-nesne-ve-fonksiyon-benzeri-makrolar)'deki üç tuzağın hiçbiri yoktur. Peki bedeli? [`inline_vs_macro.c`](../code/10_preprocessor/inline_vs_macro.c) aynı işi bir makroyla ve bir `static inline` fonksiyonla yapıyor:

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

İki fonksiyon <b>komutu komutuna aynı</b>: `-O2`'de inline fonksiyonun hiçbir çalışma anı bedeli yok. Kazanç tip denetiminde: `min_u32`'ye işaretli bir değer vermek `-Wsign-conversion` ile uyarı veriyor; aynı hatayı makro sessizce yutuyor.

Neden `static inline`? Başlıkta tanımlanan bir fonksiyon her `.c` dosyasına kopyalanır. `static`, her kopyanın o dosyaya özel kalmasını sağlar; linker'da "multiple definition" hatası olmaz ([6.5](06_keywords.md#65-static-üç-farklı-anlam)). Derleyici fonksiyonu her yerde inline ederse hiç kopya kalmaz.

| | Makro | `static inline` fonksiyon |
|---|---|---|
| Argümanlar | Metin olarak, belki birden fazla kez | Bir kez hesaplanır |
| Tip denetimi | Yok | Var |
| Hata ayıklama | Adım atılamaz, değeri görülemez | Adım atılabilir (`-O0`'da), yerel değişkenler görünür |
| Hata mesajları | Açılımın içinden gelir, uzun ve karışık | Fonksiyonun kendisinden gelir |
| Tipten bağımsız (generic) | Evet | Hayır (C11'de `_Generic` ile kısmen) |
| Derleme anı sabiti (dizi boyutu, `case`, `#if`) | Evet | Hayır |
| `#`, `##`, `__FILE__`/`__LINE__` (çağıranın) | Evet | Hayır |

Kural: <b>yapabildiğin her şey için `static inline` fonksiyon</b>; sabitler, koşullu derleme, metin işlemleri (`#`, `##`), çağıranın dosya/satır bilgisi ve tipten bağımsızlık gerektiğinde makro.

`inline` bir öneridir; derleyici `-O0`'da genellikle hiç inline etmez, `-Os`'de büyük fonksiyonları etmeyebilir. Zorlamak için `__attribute__((always_inline))`, engellemek için `__attribute__((noinline))` kullanılır ([10.8](#108-gcc-öznitelikleri)).

---

## 10.7 Derleme Anı ve Çalışma Anı Kontrolleri

### `_Static_assert`: derleme anında

[Bölüm 8](08_structs.md)'de register ofsetlerini doğrulamak için kullandığımız `_Static_assert(koşul, "mesaj")`, koşul yanlışsa derlemeyi durdurur. Kod üretmez; varsayımları belgelemenin en güçlü yoludur:

```c
_Static_assert(sizeof(struct pkt_header) == 3, "başlık 3 byte olmalı");
_Static_assert(ERR_COUNT <= 32, "hata kodları 5 bite sığmalı");
_Static_assert(__ARM_FP != 0 || !USE_FPU, "FPU kullanılıyor ama -mfpu verilmemiş");
```

C11'den önce aynı iş bir dizi boyutunu negatif yapma hilesiyle yapılırdı; [Lab 9.3](#1012-uygulamalı-lab-ve-kodlama-soruları)'teki `BUILD_BUG_ON_ZERO` bunun bir ifade içinde kullanılabilen sürümüdür.

### `assert`: çalışma anında

`<assert.h>`'nin `assert(koşul)` makrosu koşul yanlışsa dosya adını, satırı ve ifadeyi yazdırıp programı durdurur. Bunu C standardının zorunlu kıldığı iki hazır makro mümkün kılar:

![C11 6.10.8.1: zorunlu hazır makrolar; __FILE__ kaynak dosyanın adı, __LINE__ satır numarası](../images/preproc/c11_predefined.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.10.8.1, s. 175</sub>

① `__FILE__` ve `__LINE__` makronun <b>kullanıldığı</b> yerin dosya adını ve satırını verir. Bir fonksiyonda bu bilgi elde edilemez; bu yüzden `assert` ve log fonksiyonları makro olarak yazılır. (`__func__` ise C99'dan beri her fonksiyonun içinde tanımlı bir değişkendir.)

Masaüstündeki `assert` `stderr`'e yazar ve `abort()` çağırır; bare-metal'de ikisi de yoktur. Gömülü projeler kendi `ASSERT` makrolarını yazar:

```c
void assert_failed(const char *file, int line);          /* bilgiyi kaydet, LED yak, dur */

#define ASSERT(cond)                                     \
    do {                                                 \
        if (!(cond)) {                                   \
            assert_failed(LOG_FILE, __LINE__);           \
        }                                                \
    } while (0)
```

`assert_failed` dosya ve satırı RAM'de reset'ten etkilenmeyen bir alana (Bölüm 29'daki "kara kutu") yazabilir, bir hata ayıklayıcı bağlıysa `__asm__("bkpt #0")` ile durabilir veya watchdog'un sistemi yeniden başlatmasını bekleyebilir.

> [!NOTE]
> `__FILE__` derleyiciye verilen yolu içerir (`/home/mehmet/proje/src/drivers/uart.c` gibi) ve her `ASSERT`/log çağrısı bu metni Flash'a koyar. Yüzlerce kullanımda kilobaytlar eder. GCC 12+'nin `__FILE_NAME__` makrosu sadece dosya adını (`uart.c`) verir; mini projedeki `LOG_FILE` bunu kullanıyor. Daha da küçültmek için her dosyaya bir sayı (file ID) verilip metin yerine o kaydedilir.

---

## 10.8 GCC Öznitelikleri

Öznitelikler (attribute), derleyiciye C'nin ifade edemediği bilgiyi verir. Gömülü yazılımda sık kullanılanlar ([`attrs.c`](../code/10_preprocessor/attrs.c)):

```c
__attribute__((weak))            void board_init_hook(void) { }
__attribute__((section(".ramfunc"))) uint32_t fast_crc_step(uint32_t crc, uint8_t b);
__attribute__((aligned(32)))     uint8_t dma_buffer[64];
__attribute__((used)) static const char fw_version[] = "FW 2.7";
__attribute__((noreturn))        void system_halt(void);
__attribute__((naked))           uint32_t get_msp(void);
```

![make attrs: nm'de board_init_hook W (weak), dma_buffer .bss'te ve bölümü 32 byte hizalı, fast_crc_step .ramfunc bölümünde, fw_version kullanılmadığı halde mevcut, get_msp'nin gövdesi sadece mrs ve bx lr](../images/preproc/08_attrs.png)

```bash
make attrs
```

| Öznitelik | Ne yapar? | Nerede kullanılır? |
|---|---|---|
| `weak` | Zayıf sembol: başka bir dosyada aynı adla güçlü bir tanım varsa o kullanılır (`nm`'de `W`) | Startup'taki kesme işleyicileri ([Bölüm 6](06_keywords.md)), kütüphanelerdeki geri çağrı "kancaları" |
| `alias("ad")` | Bu sembol, başka bir sembolün diğer adıdır | `void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));` |
| `section(".ad")` | Nesneyi adı verilen bölüme koyar | RAM'de çalışacak kod (`.ramfunc`), Flash'ın belirli bir sayfasındaki yapılandırma, `.noinit` alanı (Bölüm 13 ve 29) |
| `aligned(N)` | En az N byte hizalama | DMA tamponları, MPU bölgeleri, vektör tablosu (Bölüm 13 ve 28) |
| `packed` | Dolguyu kaldır | Kablodaki düzen ([Bölüm 8](08_structs.md)) |
| `used` | Hiçbir yerden referans verilmese de silme | Sürüm bilgisi, vektör tablosu, sadece asm'den çağrılan fonksiyonlar |
| `unused` | "Kullanılmıyor" uyarısını sustur | Sadece bazı yapılandırmalarda kullanılan değişkenler |
| `noreturn` | Fonksiyon geri dönmez | `system_halt`, `assert_failed`, `Reset_Handler` |
| `naked` | Prolog/epilog (register kaydetme, stack çerçevesi) üretme | Bağlam değiştirme gibi tamamen assembly olan fonksiyonlar (Bölüm 31) |
| `always_inline` / `noinline` | Inline kararını zorla | Kritik yoldaki küçük fonksiyonlar / ölçüm ve hata ayıklama |
| `format(printf, n, m)` | printf biçim denetimi | Log fonksiyonları (mini proje) |
| `deprecated("mesaj")` | Kullanıldığında uyarı ver | API değişiklikleri |

Çıktıdan gözlemler: `dma_buffer`'ın bulunduğu `.bss` bölümünün hizası `2**5` = 32 oldu. `fast_crc_step` `.text`'te değil, kendi `.ramfunc` bölümünde: linker script bu bölümü RAM'e yerleştirirse (ve startup onu Flash'tan kopyalarsa) fonksiyon RAM'den çalışır; Flash silinirken veya bekleme durumlarından kaçınmak için kullanılır. `fw_version` hiçbir yerden kullanılmadığı halde `.rodata`'da duruyor: `used` olmasaydı derleyici onu silerdi. `get_msp`'de `push`/`pop` yok; sadece yazdığımız iki komut var.

> [!WARNING]
> Öznitelikler GCC'ye (ve onunla uyumlu Clang'a) özgüdür. IAR ve Keil benzer şeyleri farklı yazımla (`#pragma location`, `__weak`, `__packed`) yapar. Taşınabilir kod için bunları CMSIS'in `cmsis_compiler.h`'ındaki gibi makrolarla sarmalamak yaygındır: `__WEAK`, `__PACKED`, `__ALIGNED(x)`, `__NO_RETURN`, `__STATIC_INLINE`. C23 ise bazılarına standart bir yazım getirdi: `[[noreturn]]`, `[[deprecated]]`, `[[maybe_unused]]`, `alignas`.

---

## 10.9 Özet

- Önişlemci derlemeden önce çalışan bir metin değiştiricidir: include, makro açma, koşullu derleme. Çıktısını `gcc -E -P` ile gör.
- Fonksiyon benzeri makrolarda her parametre ve bütün gövde parantez içinde olmalı. Makro argümanları birden fazla kez değerlendirilebilir; yan etkili argüman verme.
- Çok satırlı makrolar `do { ... } while (0)` ile tek bir deyime çevrilir.
- `#` argümanı metne, `##` iki token'ı tek token'a çevirir; bir makronun değerini metin yapmak için iki seviyeli `STR` gerekir. X-macro tek bir listeden enum, tablo ve doğrulama üretir.
- `#if` derleme anında karar verir; seçilmeyen kod derlenmez ve denetlenmez. Mümkünse sabit koşullu normal `if` kullan. Her başlık include guard ile korunur.
- `static inline` fonksiyonlar makrolarla aynı kodu üretir ve tip denetimi, tek değerlendirme, hata ayıklanabilirlik sağlar. Makroyu sabitler, koşullu derleme, `#`/`##` ve `__FILE__`/`__LINE__` için kullan.
- `_Static_assert` derleme anında, `ASSERT` çalışma anında doğrular. GCC öznitelikleri (`weak`, `section`, `aligned`, `used`, `naked`, `noreturn`) linker ve donanım ile konuşmanın yoludur.

| Akılda kalsın | |
|---|---|
| Önişlemci çıktısı | `gcc -E -P dosya.c` |
| Güvenli makro | `#define SQ(x) ((x) * (x))` |
| Çok satırlı makro | `do { ... } while (0)` |
| Makro değerini metin yapmak | `#define STR_(x) #x` + `#define STR(x) STR_(x)` |
| Tek listeden çok çıktı | X-macro: `#define LIST(X) X(a, 1) X(b, 2)` |
| Hazır makroları gör | <code>echo &#124; arm-none-eabi-gcc -dM -E -</code> |
| Fonksiyon yerine makro ne zaman? | Sabit, `#if`, `#`/`##`, `__FILE__`/`__LINE__`, tipten bağımsızlık |

---

## 10.10 Mini Proje

### Gereksinim

Bir sürücü projesi için hata kodu ve log altyapısı kur:

- Hata kodları tek bir listede tanımlansın; enum, ad tablosu (`"ERR_TIMEOUT"`) ve açıklama tablosu (`"zaman aşımı"`) bu listeden üretilsin ve birbirinden kayamasın.
- Hata dönen bir çağrıyı tek satırda kontrol edip, hata durumunda ifadenin metniyle loglayıp aynı hatayla dönen bir `TRY(expr)` makrosu olsun.
- Log makroları (`LOG_ERR`, `LOG_WRN`, `LOG_INF`, `LOG_DBG`) dosya adını ve satırı otomatik eklesin, printf biçim denetimi yapılsın.
- Log seviyesi derleme anında seçilsin; kapalı seviyelerin kodu ve metinleri ikili dosyaya hiç girmesin.

Dosyalar: [`code/10_preprocessor/errlog/`](../code/10_preprocessor/errlog/).

### Hata kodları

[`errors.h`](../code/10_preprocessor/errlog/errors.h)'deki `ERROR_LIST` ve ondan üretilen enum [10.4](#104--ve--operatörleri-x-macro)'te gösterildi. [`errors.c`](../code/10_preprocessor/errlog/errors.c) aynı listeden iki tablo ve bir dizi derleme anı kontrolü üretiyor:

```c
static const char *const s_names[ERR_COUNT] = {
#define X_NAME(name, code, text) [name] = #name,       /* # : ERR_TIMEOUT -> "ERR_TIMEOUT" */
    ERROR_LIST(X_NAME)
#undef X_NAME
};

/* Kodlar 0'dan başlayıp boşluksuz artmalı: tablo indeksi = kod */
#define X_CHECK(name, code, text) _Static_assert((code) < ERR_COUNT, #name " kodu tablonun dışında");
ERROR_LIST(X_CHECK)
#undef X_CHECK
```

`[name] = ...` (adlı ilk değer) tablonun sırasını enum değerine bağlar. `X_CHECK` her hata için bir `_Static_assert` üretir: biri listeye kod olarak 50 yazarsa derleme durur.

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

Bu makro bir fonksiyon olarak yazılamaz: çağıranın fonksiyonundan `return` etmesi, ifadenin <b>metnini</b> (`#expr`) ve çağıranın satır numarasını kullanması gerekiyor. `e_` adı çağıranın değişkenleriyle çakışmasın diye alt çizgiyle bitiyor; `expr` bir kez değerlendiriliyor. Kullanımı ([`sensor.c`](../code/10_preprocessor/errlog/sensor.c)):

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

#ifdef __FILE_NAME__
#define LOG_FILE __FILE_NAME__
#else
#define LOG_FILE __FILE__
#endif

void log_write(int level, const char *file, int line, const char *fmt, ...)
    __attribute__((format(printf, 4, 5)));

#define LOG_AT(level, ...)                                            \
    do {                                                              \
        if ((level) <= LOG_LEVEL) {                                   \
            log_write((level), LOG_FILE, __LINE__, __VA_ARGS__);      \
        }                                                             \
    } while (0)

#define LOG_ERR(...)  LOG_AT(LOG_LEVEL_ERR, __VA_ARGS__)
#define LOG_DBG(...)  LOG_AT(LOG_LEVEL_DBG, __VA_ARGS__)
```

- `...` ve `__VA_ARGS__`: biçim metni ve argümanları olduğu gibi `log_write`'a geçer.
- `format(printf, 4, 5)`: GCC, 4. parametreyi biçim metni, 5. ve sonrasını argümanlar olarak denetler; `LOG_INF("%d", "metin")` derleme uyarısı verir.
- `if ((level) <= LOG_LEVEL)`: iki taraf da sabit olduğu için derleyici yanlış dalı tamamen siler. `#if` yerine `if` kullanıldığı için kapalı log satırları da derlenip denetlenir; yazım hatası sessizce saklanmaz.

`log_write` platforma özgüdür: [`log_host.c`](../code/10_preprocessor/errlog/log_host.c) `vsnprintf` ile biçimlendirip ekrana yazar; Bölüm 22'de kart sürümü UART'a yazacak.

### Çalıştırma

![errlog: hata tablosu ERROR_LIST'ten; normal açılışta [I] sensör hazır; okuma zaman aşımında [E] sensor.c:40 bus_read(0x0F, &id) -> zaman aşımı (ERR_TIMEOUT); yazma CRC hatası; debug sürümünde [D] satırları da görünüyor](../images/preproc/09_errlog.png)

```bash
cd ~/Embedded_System/code/10_preprocessor/errlog
make && ./errlog
make debug && ./errlog_debug
```

Hata mesajında hangi dosyanın hangi satırında, <b>hangi çağrının</b> (`bus_read(0x0F, &id)`), hangi hatayla başarısız olduğu yazıyor. Bu bilgilerin hepsi önişlemciden geliyor: `#expr`, `__FILE_NAME__`, `__LINE__` ve X-macro tabloları.

### Kapalı loglar gerçekten yok mu?

Aynı `sensor.c`'yi Cortex-M4 için üç log seviyesiyle derleyip boyutlarını karşılaştıralım:

![make arm_sizes: sensor_dbg.o 387 byte, sensor_inf.o 263 byte, sensor_err.o 210 byte](../images/preproc/10_errlog_sizes.png)

```bash
make arm_sizes
```

Debug logları kapatmak 124 byte, uyarı ve bilgi loglarını da kapatmak 53 byte daha kazandırdı: kod ve biçim metinleri birlikte gitti. `arm-none-eabi-strings sensor_err.o` ile bakarsan `"bus_read  reg=0x%02X -> 0x%02X"` metninin artık nesne dosyasında olmadığını görürsün. Sahadaki üründe sadece hata logları, geliştirme sırasında hepsi: tek bir `-DLOG_LEVEL=` farkıyla.

<b>Genişletme:</b>

1. Her log satırına SysTick'ten bir zaman damgası ekle ([Bölüm 6](06_keywords.md) mini projesi).
2. `LOG_LEVEL`'ı dosya başına ayarlanabilir yap: `log.h`'yi include etmeden önce `#define LOG_LEVEL LOG_LEVEL_DBG` yazan dosya kendi seviyesini seçsin. (İpucu: bu zaten çalışıyor; neden?)
3. `__FILE_NAME__` metni yerine her dosyaya derleme anında bir sayı ver (`-DFILE_ID=7`) ve `log_write`'a metin yerine sayıyı geçir. Flash'ta ne kadar kazanırsın?

---

## 10.11 Teorik Değerlendirme Soruları

1. Önişlemci derleme sürecinin hangi aşamasında çalışır? Çıktısını nasıl görürsün?
2. `#define SQUARE(x) x * x` için `SQUARE(a + 1)` ve `100 / SQUARE(2)` neye açılır?
3. Makro argümanlarının birden fazla kez değerlendirilmesi neden tehlikelidir? Bir gömülü örnek ver.
4. Çok satırlı bir makro neden `{ }` yerine `do { } while (0)` ile yazılır?
5. `#` ve `##` operatörleri ne yapar? Birer örnek ver.
6. `STR(FW_MAJOR)` için neden iki seviyeli bir makro gerekir?
7. X-macro tekniği hangi sorunu çözer?
8. `#if` ile `if` arasındaki fark nedir? Hangisi kodu derleyiciden saklar?
9. Include guard nasıl çalışır? `#pragma once`'dan farkı nedir?
10. `static inline` fonksiyonun makroya göre avantajları nelerdir? Hangi durumlarda makro gerekir?
11. Başlıkta tanımlanan bir inline fonksiyon neden `static` olur?
12. `_Static_assert` ile `assert` arasındaki fark nedir?
13. `__FILE__` ve `__LINE__` neden bir fonksiyonun içinde kullanılarak `assert` yazılamaz?
14. `weak`, `section` ve `used` özniteliklerinin birer gömülü kullanımını yaz.
15. Kapalı bir log seviyesinin kodu ve metinleri ikili dosyadan nasıl tamamen çıkar?

### Cevap Anahtarı

1. Derlemeden önce: kaynak metni include, makro açma ve koşullu derleme ile işler, derleyiciye metin verir. `gcc -E` (satır işaretleri olmadan `-E -P`).
2. `a + 1 * a + 1` (= 2a + 1) ve `100 / 2 * 2` (= 100). Doğrusu `((x) * (x))`.
3. Yan etkiler tekrarlanır ve sonuç değişir: bir donanım register'ını, FIFO'yu veya bir sensörü iki kez okumak; `i++`'yı iki kez yapmak (tanımsız davranış); pahalı bir fonksiyonu iki kez çağırmak.
4. `{ }` makrodan sonra gelen `;` ile birlikte iki deyim olur; `if (c) MACRO(); else ...` yapısında `else` bağlanamaz. `do { } while (0)` sonunda `;` bekleyen tek bir deyimdir.
5. `#x`: argümanın metni (`#define SHOW(e) printf(#e)`). `a##b`: iki token'ı birleştirir (`REG(GPIOD, ODR)` → `GPIOD_ODR`).
6. `#` argümanı açmadan metne çevirir; `STR_(FW_MAJOR)` `"FW_MAJOR"` olur. Ara makro önce argümanı açar (`2`), sonra metne çevirir (`"2"`).
7. Paralel tutulan enum ve tabloların birbirinden kaymasını: bütün bilgi tek listede, her çıktı ondan üretilir.
8. `#if` önişlemcide, derleme anında; seçilmeyen dal derleyiciye hiç gitmez (denetlenmez). `if` çalışma anında; sabit koşullu ölü dalı derleyici siler ama önce derler ve denetler.
9. `#ifndef X_H / #define X_H / ... / #endif`: ikinci include'da blok atlanır. `#pragma once` aynı işi yapar ama standart değildir; guard'da ad çakışması riski vardır, `#pragma once`'da dosya kimliğini belirleme (bağlantılar, kopyalar) riski.
10. Argümanlar bir kez hesaplanır, tip denetimi, kapsam kuralları, hata ayıklama, açık hata mesajları; aynı kod. Makro gerekir: derleme anı sabitleri (dizi boyutu, `case`, `#if`), `#`/`##`, çağıranın `__FILE__`/`__LINE__`'ı, çağıranın fonksiyonundan `return` (TRY), tipten bağımsızlık.
11. Başlık birden fazla `.c`'ye girer; `static` olmazsa her dosyada aynı adlı dış bağlantılı bir tanım oluşur ve linker "multiple definition" der (veya C99 inline kurallarıyla "undefined reference"). `static` her kopyayı dosyaya özel yapar.
12. `_Static_assert` derleme anında, sabit ifadelerle; kod üretmez. `assert` çalışma anında; `NDEBUG` tanımlıysa kaldırılır.
13. Bir fonksiyonun içindeki `__FILE__`/`__LINE__` fonksiyonun kendi tanımının yerini verir, çağıranınkini değil. Makro çağrıldığı yerde açıldığı için çağıranın yerini verir.
14. `weak`: startup'taki varsayılan kesme işleyicileri. `section`: RAM'den çalışacak fonksiyonlar, `.noinit` değişkenler. `used`: vektör tablosu, sürüm metni.
15. Log makrosunun koşulu derleme anı sabiti olduğunda (`if (level <= LOG_LEVEL)` veya `#if`) derleyici kapalı dalı siler; çağrı kalmayınca biçim metni de hiçbir yerden referans almaz ve nesne dosyasına konmaz.

---

## 10.12 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/10_preprocessor/lab/`](../code/10_preprocessor/lab/). Hepsi bilgisayarda derlenip çalışır (`-std=gnu11`: GCC eklentileri kullanılıyor).

<b>Lab 9.1 — `MIN` makrosu.</b> Mülakat klasiği: "`MIN(a, b)` makrosu yaz ve sorunlarını söyle." Sonra argümanları bir kez değerlendiren bir sürüm yaz.

<b>Çözüm</b> ([`min_safe.c`](../code/10_preprocessor/lab/min_safe.c)): `#define MIN(a, b) ((a) < (b) ? (a) : (b))`. Sorunları: argümanlar iki kez değerlendirilir (yan etkiler tekrarlanır), tip denetimi yok (işaretli/işaretsiz karşılaştırma tuzağı, [Bölüm 4](04_data_types.md)), farklı tipler sessizce dönüştürülür. GCC eklentileriyle tek değerlendirmeli sürüm:

```c
#define MIN_SAFE(a, b)                         \
    ({                                         \
        __typeof__(a) a_ = (a);                \
        __typeof__(b) b_ = (b);                \
        a_ < b_ ? a_ : b_;                     \
    })
```

`({ ... })` (ifade-deyim) bir blok çalıştırıp son ifadesinin değerini döndürür; `__typeof__` argümanın tipinde geçici değişken açar. Standart C'de doğru cevap ise bir `static inline` fonksiyondur:

![min_safe: MIN_NAIVE sonucu 20 ve next_sample 2 kez çağrıldı; MIN_SAFE ve min_int sonucu 10, 1 kez çağrıldı](../images/preproc/11_lab_min.png)

<b>Lab 9.2 — Bir yıldaki saniye.</b> Nigel Jones'un "0x10 soru" testinin ilk sorusu: bir yıldaki saniye sayısını veren bir makro yaz (artık yılı yok say). Sonra bir yıldaki milisaniyeyi yaz.

![seconds: GCC 1000 * 60 * 60 * 24 * 365 için integer overflow in expression of type int results in 1471228928 uyarısı veriyor; MS_PER_YEAR_BAD 1471228928, doğru değer 31536000000](../images/preproc/12_lab_seconds.png)

```bash
make seconds && ./seconds
```

<b>Çözüm</b> ([`seconds.c`](../code/10_preprocessor/lab/seconds.c)): `#define SECONDS_PER_YEAR (60UL * 60UL * 24UL * 365UL)`. Mülakatçının baktığı noktalar: (1) `#define` sözdizimi (sonda `;` yok), (2) çarpımı açık bırakmak (31536000 yazmak yerine; derleyici zaten hesaplar), (3) `UL`: 16 bitlik `int`'li bir işlemcide (eski 8/16 bit MCU'lar) 31 536 000 `int`'e sığmaz, taşar; `UL` çarpımı `unsigned long`'da yapar. Cortex-M'de `int` 32 bit olduğu için saniye sığar, ama milisaniye sığmaz: `1000 * 60 * 60 * 24 * 365` `int`'te taşar ve GCC sonucu 1 471 228 928 olarak uyarıyor. Doğrusu `(1000ULL * 60 * 60 * 24 * 365)`: ilk sabit `unsigned long long` olunca bütün çarpım 64 bitte yapılır.

<b>Lab 9.3 — Güvenli `ARRAY_SIZE`.</b> `sizeof(a) / sizeof((a)[0])` bir işaretçiye uygulanırsa sessizce yanlış sonuç verir ([7.2](07_pointers.md#72-adres-aritmetiği-ve-diziler)). İşaretçiyle kullanıldığında derlenmeyen bir `ARRAY_SIZE` yaz.

<b>Çözüm</b> ([`array_size.c`](../code/10_preprocessor/lab/array_size.c)): Bir dizinin tipi (`uint16_t[5]`) ilk elemanının adresinin tipinden (`uint16_t *`) farklıdır; bir işaretçide ikisi aynıdır. Aynıysa negatif genişlikli bir bit-field oluşturarak derlemeyi durdur (Linux çekirdeğinin `__must_be_array` tekniği):

```c
#define BUILD_BUG_ON_ZERO(cond)  ((int)(sizeof(struct { int must_be_array : (cond) ? -1 : 1; }) * 0))
#define MUST_BE_ARRAY(a) \
    BUILD_BUG_ON_ZERO(__builtin_types_compatible_p(__typeof__(a), __typeof__(&(a)[0])))

#define ARRAY_SIZE(a)  (sizeof(a) / sizeof((a)[0]) + MUST_BE_ARRAY(a))
```

![array_size: dizi için ARRAY_SIZE 5; işaretçiyle kullanımda negative width in bit-field must_be_array derleme hatası](../images/preproc/13_lab_array_size.png)

```bash
make array_size && ./array_size
make array_size_bad
```

`MUST_BE_ARRAY` geçerli durumda 0 değerinde bir sabit ifadedir; sonuca hiçbir şey eklemez ve kod üretmez. Hatalı kullanımda GCC ayrıca `-Wsizeof-pointer-div` uyarısı da veriyor; ama uyarılar göz ardı edilebilir, derleme hatası edilemez.

<b>Lab 9.4 — X-macro ile register dökümü.</b> GPIO register'larının adını ve ofsetini tek bir X-macro listesinde tut. Listeden (1) her ofsetin [`stm32f407xx.h`](../code/drivers/stm32f407xx.h)'deki `GPIO_TypeDef` ile aynı olduğunu doğrulayan `_Static_assert`'leri, (2) bir GPIO portunun bütün register'larını adlarıyla yazdıran bir döküm fonksiyonunu üret.

<b>Çözüm</b> ([`regdump.c`](../code/10_preprocessor/lab/regdump.c)):

```c
#define GPIO_REG_LIST(X)  \
    X(MODER,   0x00)      \
    X(OTYPER,  0x04)      \
    ...
    X(LCKR,    0x1C)

#define X_CHECK(name, ofs) \
    _Static_assert(offsetof(GPIO_TypeDef, name) == (ofs), "GPIO " #name " ofseti tutmuyor");
GPIO_REG_LIST(X_CHECK)
#undef X_CHECK

static void gpio_dump(const char *port_name, GPIO_TypeDef *port)
{
#define X_PRINT(name, ofs) \
    printf("  %-8s +0x%02X = 0x%08X\n", #name, (unsigned)(ofs), (unsigned)port->name);
    GPIO_REG_LIST(X_PRINT)
#undef X_PRINT
}
```

![regdump: sahte GPIOD'nin MODER 0x55000000 ve ODR 0x00001000 dahil sekiz register'ı adı ve ofsetiyle yazdırılıyor](../images/preproc/14_lab_regdump.png)

Tek bir isim (`name`) üç farklı yerde üç farklı rolde kullanılıyor: `offsetof`'un alan adı, `#name` ile metin, `port->name` ile erişim. Bu döküm fonksiyonu Bölüm 15'te GPIO sürücüsünü hata ayıklarken UART'tan çağrılabilir.

<b>Lab 9.5 — Makro hata avı.</b> Her makroda bir hata var; bul ve düzelt.

```c
#define BIT(n)           1 << n
#define IS_SET(r, n)     r & BIT(n) != 0
#define CLEAR(r, mask)   r &= ~mask;
#define SWAP(a, b)       { int t = a; a = b; b = t; }
#define LED_ON()         GPIOD->BSRR = (1u << 12)  GPIOD->BSRR = (1u << 13)
```

<b>Çözüm:</b>

1. `BIT(n)`: parantez yok ve `1` işaretli. `BIT(3) * 2` → `1 << 3 * 2` = 64; `BIT(31)` tanımsız davranış ([5.5](05_bitwise_operations.md#55-kaydırma-tuzakları)). → `#define BIT(n) (1u << (n))`.
2. `IS_SET`: `!=`, `&`'den önce bağlanır: `r & (BIT(n) != 0)`. → `#define IS_SET(r, n) (((r) & BIT(n)) != 0u)`.
3. `CLEAR`: sonda `;` (çağrıdaki `;` ile iki deyim; `if/else` bozulur) ve `~mask` parantezsiz (`CLEAR(r, A | B)` → `~A | B`). → `#define CLEAR(r, mask) ((r) &= ~(mask))`.
4. `SWAP`: `{ }` (if/else sorunu), `int`'e sabitlenmiş tip, `t` adlı bir değişkenle çağrılınca (`SWAP(t, x)`) gölgeleme hatası. → `do { __typeof__(a) swap_tmp_ = (a); (a) = (b); (b) = swap_tmp_; } while (0)` ya da bir fonksiyon.
5. `LED_ON`: iki ifade arasında `;` yok (derlenmez); olsa da `if` ile kullanıldığında ikincisi koşulsuz çalışır. → `#define LED_ON() (GPIOD->BSRR = (1u << 12) | (1u << 13))`: tek yazmada iki bit.

---

## 10.13 Mülakat Soruları ve Cevapları

<b>S1. İki sayının küçüğünü veren standart bir `MIN` makrosu yaz. Bu makroyu kullanırken nelere dikkat edersin?</b>

<b>İdeal cevap:</b> `#define MIN(a, b) ((a) < (b) ? (a) : (b))`: her argüman ve bütün ifade parantez içinde. Dikkat: argümanlar iki kez değerlendirilebilir; `MIN(x++, y)` veya `MIN(read_reg(), 10)` yan etkiyi tekrarlar. Tip denetimi yoktur; `MIN(-1, 1u)` işaretli/işaretsiz dönüşüm yüzünden `1u` döndürür. Çözümler: yan etkisiz argümanlar; tipli bir `static inline` fonksiyon; GCC'de `({ __typeof__(a) a_ = (a); ... })` ile tek değerlendirme. Bir de makronun adı çakışabilir: `<sys/param.h>` gibi başlıklar da `MIN` tanımlar.

<b>Mülakatçı neyi ölçüyor?</b> Makronun metin değiştirme olduğunu ve bunun sonuçlarını bilmeni. Sadece makroyu yazmak yarım cevaptır; tuzakları söylemek beklenir.

---

<b>S2. Makro mu inline fonksiyon mu? Hangisini ne zaman kullanırsın?</b>

<b>İdeal cevap:</b> Varsayılan olarak `static inline` fonksiyon: aynı makine kodunu üretir (optimizasyonla), argümanları bir kez hesaplar, tip denetimi yapar, hata ayıklanabilir, hata mesajları anlaşılırdır. Makroyu sadece fonksiyonun yapamadığı işler için kullanırım: derleme anı sabitleri (dizi boyutu, `case` etiketi, `#if`), koşullu derleme, `#`/`##` ile metin ve ad üretme, çağıranın `__FILE__`/`__LINE__`'ı (log, assert), çağıranın fonksiyonundan `return` (hata yayma), tipten bağımsız kod. `inline`'ın bir öneri olduğunu, `-O0`'da genellikle uygulanmadığını ve `always_inline` ile zorlanabileceğini de eklerim.

---

<b>S3. Bir yıldaki saniye sayısını veren bir önişlemci sabiti tanımla.</b>

<b>İdeal cevap:</b> `#define SECONDS_PER_YEAR (60UL * 60UL * 24UL * 365UL)`. Sonda `;` yok; çarpım açık (okunur, derleyici hesaplar); `UL` son eki: 16 bitlik `int`'li bir sistemde 31 536 000 `int`'e sığmaz ve çarpım taşar. `UL` ile çarpım en az 32 bitlik `unsigned long`'da yapılır. Milisaniye isteseydiniz 32 bit de yetmez; `ULL` gerekir.

<b>Mülakatçı neyi ölçüyor?</b> Sözdizimi, taşma farkındalığı ve tip bilgisi. Nigel Jones'a göre "UL'yi kendiliğinden ekleyen aday kazanır".

---

<b>S4. Çok satırlı bir makroyu neden `do { ... } while (0)` içine alırız?</b>

<b>İdeal cevap:</b> Makroyu, sonuna `;` konan tek bir deyim gibi davranır hale getirmek için. Düz `{ }` ile yazılırsa `if (c) MACRO(); else ...` yapısında `}` ve ardından gelen `;` iki deyim olur ve `else` "previous if" bulamaz. Parantezsiz yazılırsa `if (c) MACRO();` sadece ilk deyimi koşula bağlar. `do-while(0)` döngüsü derleyici tarafından tamamen kaldırılır. Alternatif: GCC'nin `({ })` ifade-deyimi (değer döndürmesi gerekiyorsa).

---

<b>S5. `#` ve `##` operatörlerini açıkla. Bir kullanım örneği ver.</b>

<b>İdeal cevap:</b> `#param`, argümanı olduğu gibi metne çevirir: `#define ASSERT(c) if (!(c)) fail(#c, __FILE__, __LINE__)` başarısız ifadeyi yazdırır. `a##b` iki token'ı birleştirir: `#define REG(p, r) p##_##r` → `REG(GPIOD, ODR)` = `GPIOD_ODR`; CMSIS'in `_Pos`/`_Msk` adlarını üretmek, X-macro'larda enum/fonksiyon adı üretmek. İnce nokta: `#` argümanı açmadan çevirir; bir makronun değerini metin yapmak için `#define STR(x) STR_(x)` / `#define STR_(x) #x` ikilisi gerekir.

---

<b>S6. X-macro nedir? Bir örnek ver.</b>

<b>İdeal cevap:</b> Bir veri listesini, parametre olarak bir makro alan tek bir makroda tutup, farklı makrolar vererek listeden farklı kodlar üretme tekniğidir. Örnek: `#define ERRORS(X) X(OK, "tamam") X(TIMEOUT, "zaman aşımı")`; `X_ENUM` ile `enum { OK, TIMEOUT }`, `X_STR` ile `{"tamam", "zaman aşımı"}` tablosu üretilir. Enum ile tablo birbirinden kayamaz, yeni öğe tek satırla eklenir. Kullanım yerleri: hata kodları, komut tabloları, durum makineleri, register listeleri, yapılandırma parametreleri. Dezavantajı: okunması ilk başta zordur, hata mesajları makro açılımından gelir.

---

<b>S7. `#include "x.h"` ile `#include <x.h>` farkı nedir? Include guard neden gerekir?</b>

<b>İdeal cevap:</b> Tırnak önce içeren dosyanın klasöründe, sonra `-I` ve sistem klasörlerinde arar; köşeli parantez sadece `-I` ve sistem klasörlerinde. Projenin başlıkları tırnakla, standart ve kütüphane başlıkları köşeli parantezle. Include guard (`#ifndef X_H / #define X_H / ... #endif`), aynı başlığın bir derleme biriminde iki kez işlenmesini önler; yoksa `typedef`, `struct` ve `enum` tanımları tekrarlanır ve derleme hatası olur. Guard bağlantı (link) sorunlarını çözmez: başlıkta değişken tanımı yapılırsa her `.c` dosyasında ayrı bir tanım oluşur ([Bölüm 6](06_keywords.md)).

---

<b>S8. `const`, `enum` ve `#define` arasında sabit tanımlarken nasıl seçim yaparsın?</b>

<b>İdeal cevap:</b> [Bölüm 6](06_keywords.md)'daki S10'a ek olarak önişlemci açısından: `#define` tipsiz bir metin değiştirmedir, hata ayıklayıcıda görünmez, kapsam tanımaz (bir başlıktaki `#define SIZE 10`, her yerdeki `SIZE` adını değiştirir); ama `#if`'te kullanılabilen tek seçenektir. `enum` tamsayı sabitleri için tipli, kapsamlı ve hata ayıklayıcıda görünürdür; `case` ve dizi boyutunda kullanılabilir. `static const` her tipte olabilir (float, yapı, tablo), Flash'ta durur, ama C'de sabit ifade değildir. Sıra: önce `enum`/`static const`, koşullu derleme veya tipten bağımsız sabit gerekiyorsa `#define`; `#define`'da sabitlere son ek (`u`, `UL`) ve parantez.

---

<b>S9. `volatile` bir register'ı okuyan bir makroyu iki kez kullanmak sorun olur mu? `#define STATUS (*(volatile uint32_t *)0x40004400)` için `if (STATUS & TXE && STATUS & TC)`?</b>

<b>İdeal cevap:</b> Evet: makro her kullanımda yeni bir `volatile` okuma demektir; iki okuma arasında register değişebilir ve koşul, aynı anda var olmamış bir duruma göre değerlendirilir. Ayrıca bazı durum register'larında okuma bir bayrağı temizler (USART'ta `SR` okunduktan sonra `DR` okunursa bazı hata bayrakları temizlenir); gereksiz okumalar yan etki yaratır. Doğrusu bir kez okuyup yerel değişkenle çalışmak: `uint32_t sr = STATUS; if ((sr & TXE) && (sr & TC))`. Bu, [Lab 5.3](06_keywords.md#613-uygulamalı-lab-ve-kodlama-soruları)'teki `square()` hatasının register sürümüdür.

---

<b>S10. `weak` sembol nedir? Startup kodunda neden kullanılır?</b>

<b>İdeal cevap:</b> Zayıf (weak) sembol, aynı adla güçlü bir tanım varsa linker'ın onu tercih ettiği bir tanımdır; güçlü tanım yoksa zayıf olan kullanılır. Startup kodunda bütün kesme işleyicileri `__attribute__((weak, alias("Default_Handler")))` ile tanımlanır: uygulama `void USART2_IRQHandler(void)` yazdığında vektör tablosu onu gösterir; yazmadığında tablo `Default_Handler`'ı (sonsuz döngü) gösterir. Kütüphanelerde de kullanıcıya isteğe bağlı "kancalar" sunmak için kullanılır (FreeRTOS'un `vApplicationIdleHook`'u gibi). Tuzak: işleyici adını yanlış yazarsan (`USART2_IRQHandle`) hiçbir hata almazsın; kesme geldiğinde program `Default_Handler`'da takılır. `nm`'de `W` harfiyle görünür.

---

<b>S11. Değişken sayıda argüman alan bir log makrosu yaz. Dosya adını ve satırı otomatik eklesin.</b>

<b>İdeal cevap:</b>

```c
void log_write(const char *file, int line, const char *fmt, ...)
    __attribute__((format(printf, 3, 4)));

#define LOG(...)  log_write(__FILE__, __LINE__, __VA_ARGS__)

LOG("sıcaklık %d.%d C", t / 10, t % 10);
```

`...` ve `__VA_ARGS__` (C99) argümanları olduğu gibi aktarır; biçim metnini `__VA_ARGS__`'ın içinde bırakmak, argümansız çağrıda (`LOG("başladı")`) sondaki virgül sorununu ortadan kaldırır. Biçim metni ayrı bir parametre olursa (`LOG(fmt, ...)`) argümansız çağrıda `fmt, ` kalır; bunun için GCC'nin `##__VA_ARGS__` eklentisi veya C23'ün `__VA_OPT__(,)` kullanılır. `format(printf, ...)` özniteliği biçim hatalarını derleme anında yakalar. Seviye filtresi sabit bir koşulla eklenirse kapalı loglar ikili dosyaya hiç girmez; Flash'ı korumak için `__FILE__` yerine `__FILE_NAME__` veya dosya ID'si kullanılır.

---

<b>S12. `#if 0` ile kod devre dışı bırakmak ile `/* */` ile yorum satırı yapmak arasındaki fark nedir?</b>

<b>İdeal cevap:</b> `/* */` iç içe geçmez: devre dışı bırakılan kodda bir `/* ... */` yorumu varsa ilk `*/` dış yorumu kapatır ve kodun geri kalanı derlenmeye çalışılır. `#if 0 ... #endif` iç içe yorumlardan etkilenmez ve içine başka `#if` blokları da alabilir. Ayrıca `#if 0` niyeti açıkça belirtir ve `#if 1` yapılarak hızlıca geri açılabilir. Yine de kalıcı olarak devre dışı bırakılmış kodu depoda tutmak yerine silmek ve sürüm kontrolüne güvenmek daha iyi bir alışkanlıktır (MISRA Dir 4.4).

---

## 10.14 Kaynakça

<b>Standartlar ve belgeler</b>

- ISO/IEC 9899:2011 (C11), taslak N1570. §5.1.1.2 (çeviri aşamaları), §6.7.4 (`inline`, dipnot 138), §6.7.10 (`_Static_assert`), §6.10 (önişlemci yönergeleri), §6.10.3 (makro yerine koyma, `#`, `##`, `__VA_ARGS__`), §6.10.8 (hazır makrolar), §7.2 (`assert`).
- GCC belgeleri: [The C Preprocessor](https://gcc.gnu.org/onlinedocs/cpp/) (özellikle "Macro Pitfalls", "Stringizing", "Concatenation", "Variadic Macros"), [Common Function Attributes](https://gcc.gnu.org/onlinedocs/gcc/Common-Function-Attributes.html), [Common Variable Attributes](https://gcc.gnu.org/onlinedocs/gcc/Common-Variable-Attributes.html), [Statement Exprs](https://gcc.gnu.org/onlinedocs/gcc/Statement-Exprs.html), [ARM Options](https://gcc.gnu.org/onlinedocs/gcc/ARM-Options.html).
- Arm, [ACLE (Arm C Language Extensions)](https://arm-software.github.io/acle/main/acle.html): `__ARM_ARCH`, `__ARM_FP`, `__ARM_FEATURE_DSP` makroları.
- Arm, CMSIS-Core `cmsis_compiler.h` / `cmsis_gcc.h`: `__WEAK`, `__PACKED`, `__ALIGNED`, `__STATIC_INLINE`, `__NO_RETURN`.
- MISRA C:2023, Dir 4.9 (fonksiyon benzeri makro yerine fonksiyon), Rule 20.x (önişlemci: 20.7 parametrelerin parantezlenmesi, 20.10 `#` ve `##` kullanımı), Dir 4.10 (include guard).

<b>Kitaplar ve makaleler</b>

- Brian W. Kernighan, Dennis M. Ritchie, <i>The C Programming Language</i>, 2. baskı, Bölüm 4.11 ("The C Preprocessor").
- Peter van der Linden, <i>Expert C Programming</i>, Bölüm 2 ("It's not a bug, it's a language feature"): makro tuzakları.
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions for Would-be Embedded Programmers"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/) (soru 1: `SECONDS_PER_YEAR`, soru 2: `MIN`).
- Randy Meyers, "The New C: X Macros", C/C++ Users Journal, Mayıs 2001.
- Linux çekirdeği: `include/linux/build_bug.h` (`BUILD_BUG_ON_ZERO`), `include/linux/compiler.h` (`__must_be_array`), `include/linux/minmax.h` (tip denetimli `min`/`max`).
- Michael Barr, <i>Embedded C Coding Standard (BARR-C:2018)</i>, Bölüm 6.3 (makrolar), 4.2 (başlık dosyaları).
- Interrupt (Memfault), ["Embedded C/C++ Unit Testing Basics"](https://interrupt.memfault.com/blog/unit-testing-basics) ve ["Firmware Logging"](https://interrupt.memfault.com/blog/) yazıları (derleme anında filtrelenen loglar, dosya ID'leri).

---

[← Bölüm 9: Bellek Yönetimi: Stack, Heap ve Statik Bellek](09_memory.md) · [İçindekiler](README.md) · [Bölüm 11: ARM Cortex-M4 Mimarisi →](11_cortex_m4.md)
