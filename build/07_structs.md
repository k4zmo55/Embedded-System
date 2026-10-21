<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 7 — Struct, Union, Bit-field ve Register Haritalama

> <b>Bu bölümde:</b>
> - Yapıları (struct) tanımlamayı, ilk değer vermeyi, kopyalamayı ve fonksiyonlara geçirmeyi öğreneceksin.
> - `sizeof`'un neden alanların toplamından büyük çıktığını C standardı ve Arm'ın çağrı standardı (AAPCS) üzerinden okuyacak, yerleşimi GDB'ye alan alan sorduracaksın.
> - `packed` yapıların bedelini Cortex-M4 ve Cortex-M0 kodunu karşılaştırarak göreceksin.
> - Birliklerle (union) aynı belleğe farklı tiplerle bakmayı ve etiketli birlikleri öğreneceksin.
> - Bit-field'ların register haritalamada neden tehlikeli olduğunu assembly'de göreceksin.
> - RM0090'deki register haritalarından kendi `stm32f407xx.h` başlığını yazacak, ofsetleri `_Static_assert` ile derleme anında doğrulayacaksın.
> - Bir sensör paketini union ve struct ile ayrıştıracak, LED'leri kendi başlığınla süreceksin.
>
> <b>Ön koşul:</b> [Bölüm 3](03_data_types.md) — endianness, [Bölüm 4](04_bitwise_operations.md) — maskeler, [Bölüm 6](06_pointers.md) — işaretçiler ve register erişimi.

---

## 7.1 Yapılar ve `typedef`

Yapı (struct), farklı tiplerdeki değişkenleri tek bir isim altında toplar. Bir sensör ölçümünü düşün: kanal, zaman damgası ve değer. Üç ayrı değişken yerine:

```c
typedef struct {
    uint8_t  channel;
    uint32_t timestamp;
    int16_t  value;
} sample_t;
```

`typedef` yapıya kısa bir ad verir; böylece her yerde `struct sample` yerine `sample_t` yazılır. İki yazım tarzı da yaygındır; Linux çekirdeği `struct` anahtar kelimesini görünür tutmayı tercih eder, CMSIS ve ST kütüphaneleri `typedef` kullanır. Bu kitapta register yapıları için CMSIS'e benzer şekilde `typedef` kullanacağız.

[`structs.c`](../code/07_structs/structs.c) temel işlemleri gösteriyor:

```c
sample_t a = { .channel = 2, .timestamp = 1000, .value = -5 };   /* adlı ilk değer (C99) */
sample_t b = a;                                                  /* bütün yapı kopyalanır */
b.value = 7;
sample_t *p = &b;
p->channel = 3;                                                  /* (*p).channel ile aynı */
```

- <b>Adlı ilk değer</b> (designated initializer) alanları sırasından bağımsız ve okunur kılar; belirtilmeyen alanlar 0 olur.
- Yapılar `=` ile kopyalanabilir, fonksiyondan değer olarak döndürülebilir. Kopyalama bütün byte'ları taşır; büyük yapılarda bu pahalıdır.
- `p->alan`, `(*p).alan`'ın kısaltmasıdır.

Bir yapıyı fonksiyona <b>değerle</b> vermek bütün yapıyı stack'e kopyalar. Gömülü kodda yapılar neredeyse her zaman `const` işaretçiyle geçirilir: sadece 4 byte'lık adres taşınır ve fonksiyonun yapıyı değiştirmeyeceği söz verilir.

```c
static void print_sample(const sample_t *s);
```

---

## 7.2 Hizalama ve Dolgu: `sizeof` Neden Büyük Çıkar?

`sample_t`'nin alanları 1 + 4 + 2 = 7 byte. `sizeof` ise 12 diyor:

![structs programının çıktısı: sizeof(sample_t) 12, alanların ofsetleri 0, 4 ve 8; memset ile farklı doldurulmuş iki yapının memcmp ile farklı, alan alan karşılaştırmayla eşit çıkması](../images/structs/01_structs.png)

```bash
cd ~/Embedded_System/code/07_structs
make structs
./structs
```

Sebep <b>hizalama</b>dır (alignment). İşlemci 4 byte'lık bir değeri 4'ün katı olan bir adreste en hızlı okur ([6.9](06_pointers.md#69-tehlikeli-adresler-null-sarkan-hizasız)). Derleyici bu yüzden her alanı kendi hizasına oturtur ve arada boşluk kalırsa <b>dolgu</b> (padding) byte'ları ekler. C standardı bunun kurallarını genel olarak koyar:

![C11 6.7.2.1 paragraf 14-17: üyeler bildirim sırasıyla artan adreslerde, yapının içinde dolgu olabilir ama başında olamaz, sonunda da dolgu olabilir](../images/structs/c11_struct_layout.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.7.2.1 paragraf 14–17, s. 115</sub>

① Üyeler bildirildikleri sırayla, artan adreslere yerleşir; derleyici sırayı değiştiremez. ② Yapının içinde adsız dolgu olabilir, ama <b>başında</b> olamaz: yapının adresi ilk üyesinin adresidir. ③ Yapının <b>sonunda</b> da dolgu olabilir.

Her tipin hizasının ne olduğunu ve yapının hizasının nasıl hesaplanacağını ise platformun çağrı standardı söyler. Cortex-M için bu Arm'ın AAPCS32 belgesidir; temel tiplerin hizaları [3.5](03_data_types.md#35-cnin-tamsayı-tipleri-ve-boyutları)'teki tablodaydı (`uint16_t` 2, `uint32_t` 4, `double` ve `uint64_t` 8). Bileşik tipler için:

![AAPCS32 5.3.1-5.3.2: bir yapının hizası en çok hizalanan üyesinin hizasıdır; boyutu bu hizanın üyeleri tutmaya yeten en küçük katıdır; birliğin boyutu da en büyük üyeyi tutan en küçük kattır](../images/structs/aapcs_aggregates.png)

<sub>Kaynak: Arm IHI 0042 AAPCS32, 2024Q3, Bölüm 5.3.1 "Aggregates" ve 5.3.2 "Unions", s. 15</sub>

① Yapının hizası, en çok hizalanan üyesinin hizasıdır. ② Yapının boyutu, bu hizanın üyeleri tutmaya yeten <b>en küçük katıdır</b>; sondaki dolgu buradan gelir. ③ Birliğin boyutu da en büyük üyeyi tutan en küçük kattır.

`sample_t` için hesap:

```text
ofset 0      channel     (uint8_t, hiza 1)
ofset 1..3   dolgu       timestamp 4'ün katında başlamalı
ofset 4..7   timestamp   (uint32_t, hiza 4)
ofset 8..9   value       (int16_t, hiza 2)
ofset 10..11 dolgu       yapının hizası 4 -> boyut 4'ün katı olmalı: 12
```

Neden sonda da dolgu var? Bir `sample_t` dizisi düşün: ikinci eleman 12. byte'ta başlar. Boyut 10 olsaydı ikinci elemanın `timestamp`'i 14. byte'a, yani hizasız bir adrese düşerdi.

### Yerleşimi derleyiciye sormak

Hesabı elle yapmak yerine derleyicinin gerçekte ne yaptığına bakabilirsin. [`layout.c`](../code/07_structs/layout.c) birkaç yapıyı Cortex-M4 için `-g` (hata ayıklama bilgisi) ile derliyor; GDB'nin `ptype /o` komutu her alanın ofsetini, boyutunu ve aradaki boşlukları gösteriyor. Kart gerekmez, GDB sadece nesne dosyasındaki bilgiyi okur:

![make layout: GDB ptype /o ile sample_bad (3 byte boşluk, 3 byte sondaki dolgu, 12 byte), sample_good (8 byte), with_double (7 byte boşluk, 16 byte) ve sample_packed (6 byte) yapılarının yerleşimi](../images/structs/02_layout.png)

```bash
make layout
```

- `sample_bad` (1 + 4 + 1 byte): 3 byte boşluk + 3 byte sondaki dolgu = 12 byte. Alanların yarısı boşa.
- `sample_good`: <b>aynı alanlar, büyükten küçüğe sıralı</b>: 8 byte. Sadece sırayı değiştirmek 4 byte kazandırdı. 1000 elemanlık bir tampon için 4 KB, STM32F407'nin RAM'inin %2'si.
- `with_double`: `double`'ın hizası 8 olduğu için `id`'den sonra 7 byte boşluk, toplam 16.
- `sample_packed`: dolgu yok, 6 byte ([7.3](#73-paketleme-ve-hizasız-erişimin-bedeli)).

Kural: <b>alanları hizası büyükten küçüğe sırala</b> (8, 4, 2, 1). GCC'ye dolgu eklediği her yeri sordurmak için `-Wpadded` vardır:

![make padded: GCC -Wpadded her dolgu için uyarı veriyor: padding struct to align timestamp, padding struct size to alignment boundary](../images/structs/03_padded.png)

```bash
make padded
```

`-Wpadded`'ı her zaman açık tutmak gürültülüdür (her dolgu bir hata değildir); yeni bir yapı tasarlarken veya bellek dar olduğunda kullan.

### `offsetof`

Bir alanın yapının başından kaç byte uzakta olduğunu `<stddef.h>`'deki `offsetof(tip, alan)` makrosu verir. `structs` çıktısındaki `offsetof: channel=0 timestamp=4 value=8` satırı onunla üretildi. Register haritalamada ofsetleri doğrulamak için vazgeçilmezdir ([7.7](#77-kendi-stm32f407xxh-başlığımız)).

### Dolgu byte'larının değeri belirsizdir

`structs` çıktısının üçüncü kısmı mülakatlarda sık sorulan bir tuzağı gösteriyor. `x` ve `y`'nin bütün alanları aynı; ama biri önce `0x00`, diğeri `0xEE` ile doldurulmuş. `memcmp` "FARKLI" diyor, çünkü dolgu byte'ları farklı. Yerel bir yapıda dolgu byte'larının değeri belirsizdir (stack'te önceden ne varsa). Bu üç sonuç doğurur:

- Yapıları `memcmp` ile karşılaştırma; alan alan karşılaştıran bir fonksiyon yaz.
- Bir yapıyı byte byte CRC'ye, şifrelemeye veya Flash'a yazıyorsan önce `memset(&s, 0, sizeof s)` ile sıfırla.
- Bir yapıyı olduğu gibi UART'tan veya ağdan gönderirsen dolgu byte'ları da (belki önceki bir verinin parçaları) gider ([7.11](#711-mini-proje)).

---

## 7.3 Paketleme ve Hizasız Erişimin Bedeli

GCC'nin `__attribute__((packed))` özniteliği dolguyu tamamen kaldırır: alanlar art arda dizilir, yapının hizası 1 olur. Bir haberleşme protokolünün baytlarını birebir tarif etmek için caziptir. Bedeli ise derleyicinin alanlara hizasız erişmek zorunda kalmasıdır. [`packed.c`](../code/07_structs/packed.c) aynı fonksiyonu Cortex-M4 ve Cortex-M0 için derliyor:

![packed.lst ve packed_m0.lst: Cortex-M4 paketli yapıdaki ofset 1'deki alanı tek bir hizasız ldr.w ile okuyor, Cortex-M0 dört ldrb ve kaydırmalarla birleştiriyor; paketli alanın adresini almak Waddress-of-packed-member uyarısı veriyor](../images/structs/04_packed.png)

```bash
make packed.lst packed_m0.lst packed_warn
```

- Cortex-M4'te fark küçük: ofset 1'deki `timestamp` tek bir hizasız `ldr.w` ile okunuyor. Donanım bu erişimi ikiye böler; birkaç çevrim daha yavaştır ([6.9](06_pointers.md#69-tehlikeli-adresler-null-sarkan-hizasız)).
- Cortex-M0 hizasız erişimi hiç desteklemez: derleyici 4 ayrı byte okuyup kaydırarak birleştiriyor, 11 komut.
- Asıl tehlike işaretçide: paketli bir alanın adresini alırsan elinde `uint32_t *` tipinde ama hizasız bir işaretçi olur. Bu işaretçiyi alan kod (`memcpy`'ye değil de bir fonksiyona verilmiş olsun) alanın hizalı olduğunu varsayar; derleyici `LDRD`/`LDM` üretirse veya kod Cortex-M0'a taşınırsa HardFault. GCC bunu `-Waddress-of-packed-member` ile uyarıyor.

Paketli yapıları sadece <b>sınırda</b> kullan: dışarıdan gelen byte'ları tarif ederken. Programın içinde veriyi normal (hizalı) yapılarda tut. Mini projedeki ayrıştırıcı tam olarak böyle çalışıyor.

> [!WARNING]
> `packed` dolguyu kaldırır, <b>byte sırasını</b> değiştirmez. Paketli bir yapıyı big-endian bir protokolün (CAN'deki birçok sinyal, ağ başlıkları, birçok sensör) üzerine oturtursan çok byte'lı alanlar yanlış okunur. Endianness'ı her zaman ayrıca çöz ([Bölüm 3](03_data_types.md)).

---

## 7.4 Birlikler: Aynı Belleğe Farklı Bakış

Birlik (union), yapıya benzer ama bütün üyeleri <b>aynı adreste</b> başlar; boyutu en büyük üyesinin boyutudur (AAPCS'teki ③). Aynı anda sadece bir üyenin değeri anlamlıdır. [`unions.c`](../code/07_structs/unions.c) üç kullanımı gösteriyor:

![unions programı: 1.0f'nin bitleri 0x3F800000, -2.5f'nin işaret, üs ve kesir alanları; 0x11223344'ün byte'ları 44 33 22 11; etiketli birlikle sıcaklık, ivme ve metin mesajları](../images/structs/05_unions.png)

```bash
make unions
./unions
```

<b>1. Tip dönüştürme (type punning).</b> Bir `float`'ın bit desenini görmek veya bir byte dizisini sayı olarak okumak:

```c
typedef union {
    float    f;
    uint32_t u;
} float_bits_t;

float_bits_t fb = { .f = 1.0f };     /* fb.u = 0x3F800000 */
```

Bir üyeye yazıp başka bir üyeden okumak C'de tanımlı bir işlemdir:

![C11 6.5.2.3 dipnot 95: birliğin son yazılan üyesinden farklı bir üyesi okunursa, değerin ilgili kısmı yeni tipin nesne gösterimi olarak yeniden yorumlanır (type punning)](../images/structs/c11_union_punning.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.5.2.3 dipnot 95, s. 83</sub>

Yani [6.9](06_pointers.md#69-tehlikeli-adresler-null-sarkan-hizasız)'daki strict aliasing kuralının aksine, union ile tip dönüştürme C'de geçerlidir. (C++'ta tanımsızdır; C++ kodunda `memcpy` veya C++20 `std::bit_cast` kullanılır.) `memcpy` ile aynı iş her iki dilde de doğrudur ve derleyici onu da tek bir komuta çevirir; çıktıda iki yöntem aynı sonucu veriyor.

<b>2. Kelime ve byte'ları.</b> `union { uint32_t word; uint8_t bytes[4]; }` 32 bitlik bir değerin byte'larını gösterir: `0x11223344` için `44 33 22 11`. Bu, endianness'ı tespit etmenin klasik yoludur ([Bölüm 3](03_data_types.md)). Sonuç işlemcinin byte sırasına bağlı olduğundan, bu yöntemle bir protokol paketi kurmak taşınabilir değildir.

<b>3. Etiketli birlik (tagged union).</b> Birlik, hangi üyenin geçerli olduğunu kendisi bilmez. Bu bilgiyi yanında bir `enum` taşır:

```c
typedef enum { MSG_TEMP, MSG_ACCEL, MSG_TEXT } msg_kind_t;

typedef struct {
    msg_kind_t kind;                           /* hangi üye geçerli? */
    union {                                    /* anonim birlik (C11) */
        int16_t temp_centi;
        struct { int16_t x, y, z; } accel;
        char    text[12];
    };
} msg_t;
```

Bir RTOS kuyruğunda farklı türde mesajları tek bir tiple taşımak veya bir komut yorumlayıcısında farklı argüman tiplerini saklamak için kullanılır. Boyut, en büyük üyeye göre belirlenir: `kind` 4 + birlik 12 = 16 byte. Çok farklı boyutlarda üyeler varsa en küçük mesaj bile en büyüğü kadar yer kaplar.

---

## 7.5 Bit-field'lar ve Register'lar

Bit-field, bir yapı alanının kaç bit kaplayacağını belirtir:

```c
typedef struct {
    uint32_t MODER0 : 2;     /* bit 1:0 ? */
    uint32_t MODER1 : 2;     /* bit 3:2 ? */
    uint32_t MODER2 : 2;
    uint32_t MODER3 : 2;
    uint32_t        : 24;    /* adsız alan: kalan bitler */
} moder_bits_t;
```

`GPIOA_MODER_BITS.MODER1 = 1;` yazmak maskelerden ve kaydırmalardan çok daha okunur görünür. Peki register haritalamada neden neredeyse hiç kullanılmaz? Çünkü bit-field'ların yerleşimini C standardı belirlemez:

![C11 6.7.2.1 paragraf 11: sığmayan bit-field'ın sonraki birime mi geçeceği, birim içindeki sıranın yüksekten düşüğe mi düşükten yükseğe mi olduğu gerçeklemeye bağlıdır; dipnot 125: int bit-field'ın işaretli olup olmadığı da gerçeklemeye bağlıdır](../images/structs/c11_bitfields.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.7.2.1 paragraf 11 ve dipnot 125, s. 114</sub>

① Bitlerin birim içinde <b>hangi uçtan</b> başlayarak yerleşeceği (bit 0'dan mı, bit 31'den mi), sığmayan bir alanın sonraki birime geçip geçmeyeceği ve birimin hizası gerçeklemeye bağlıdır. ② Tipi düz `int` olan bir bit-field'ın işaretli mi işaretsiz mi olduğu bile derleyiciye bağlıdır.

ARM'da GCC, AAPCS'in kurallarını izler: little-endian'da ilk alan en düşük bitlerden başlar, yani yukarıdaki yapı beklendiği gibi çalışır. Ama aynı başlık big-endian bir çekirdekte, başka bir derleyicide veya farklı bir ABI'de farklı bitlere yazar. Bu taşınabilirlik sorunu tek başına bir sebeptir; ikincisi daha sinsidir. Aynı işi bit-field ile ve maskeyle yapan iki fonksiyonun koduna bak ([`bitfield.c`](../code/07_structs/bitfield.c)):

![bitfield.lst: bit-field ile iki alan yazmak iki ayrı oku-BFI-yaz dizisine derleniyor; maskeyle aynı iş tek okuma, BIC, ORR ve tek yazma](../images/structs/06_bitfield.png)

```bash
make bitfield.lst
```

- `set_outputs_bitfield`: her alan ayrı bir <b>oku-değiştir-yaz</b>: iki okuma, iki yazma. Register'a ara bir değer yazılıyor (MODER0 değişmiş, MODER1 henüz eski). Bir GPIO için zararsız görünebilir; ama bir saat bölücüsünü, bir UART'ın bit uzunluğunu veya bir zamanlayıcının modunu iki adımda değiştirmek, donanımın bir an için geçersiz bir yapılandırma görmesi demektir.
- Yazmayla temizlenen (`rc_w1`) bitleri olan bir durum register'ında bit-field'a yazmak felakettir: oku-değiştir-yaz, okunan 1 bitlerini geri yazarak <b>başka</b> bayrakları da temizler ([2.5](02_reading_datasheets.md#25-register-açıklamasını-okumak)).
- `set_outputs_mask`: tek okuma, iki alanı birden temizle (`bic`), yeni değeri koy (`orr`), tek yazma.
- Erişim genişliği: bit-field'ın birim tipi `uint8_t` olsaydı derleyici register'a byte erişimi yapabilirdi. Bazı çevre birimleri sadece 32 bitlik erişimi kabul eder (STM32F4'te DCMI ve bazı çekirdek register'ları gibi). GCC'nin `-fstrict-volatile-bitfields` seçeneği (ARM'da varsayılan) `volatile` bit-field'lara bildirilen tipin genişliğinde erişmeyi garanti eder; ama bu bir derleyici davranışıdır, standart değil.

Sonuç: register'lar için <b>struct (32 bitlik alanlar) + maske makroları</b>; bit-field'ları ise sadece programın içindeki, donanıma ve kabloya dokunmayan veriler (bayrak kümeleri, sıkıştırılmış durum bilgisi) için kullan. CMSIS ve ST başlıkları da bu yüzden bit-field kullanmaz.

---

## 7.6 Struct Overlay ile Register Haritalama

Bir çevre biriminin register'ları bellekte art arda dizilir. GPIO register haritası:

![RM0090 Tablo 40 (devamı): GPIO register haritası; ofset sütunu 0x0C'den 0x24'e ve 0x14'teki GPIOx_ODR satırı işaretli](../images/structs/rm_gpio_map.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.4.11, Tablo 40 "GPIO register map and reset values", s. 290</sub>

① Ofsetler 4'er artıyor: `0x00 MODER`, `0x04 OTYPER`, `0x08 OSPEEDR`, `0x0C PUPDR`, `0x10 IDR`, `0x14 ODR`, `0x18 BSRR`, `0x1C LCKR`, `0x20 AFRL`, `0x24 AFRH`. ② `ODR` ofset `0x14`'te ([6.7](06_pointers.md#67-tamsayıdan-adrese-registera-doğrudan-erişim)'de elle hesapladığımız değer).

Bu düzen, alanları 32 bitlik ve aralarında boşluk olmayan bir C yapısının düzeniyle birebir aynıdır. O halde bir yapı tanımlayıp onu çevre biriminin taban adresine "oturtabiliriz" (struct overlay):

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

GPIOD->ODR |= (1u << 12);     /* derleyici: 0x40020C00 + offsetof(ODR) = 0x40020C14 */
```

`__IO`, `__I` ve `__O` CMSIS'ten gelen adlardır: `__IO` = `volatile`, `__I` = `volatile const` (salt okunur), `__O` = `volatile` (salt yazılır; C'de "sadece yazılabilir" niteleyicisi olmadığı için bir belgeleme işaretidir). Her alanın `volatile` olması, [Bölüm 5](05_keywords.md)'teki bütün kuralların her register için otomatik geçerli olması demektir.

Ofsetlerin hiçbir yerde açıkça yazılmadığına dikkat et: `ODR`'nin 0x14'te olduğunu derleyici, öncesindeki beş alanın boyutundan çıkarıyor. Bu yüzden struct'ın alanlarının sırası ve boyutu <b>tam olarak</b> belgeyle aynı olmalı; aradaki boşluklar ayrılmış (reserved) alanlarla doldurulmalı ([7.7](#77-kendi-stm32f407xxh-başlığımız)).

### Kod aynı, kazanç başka yerde

[`overlay.c`](../code/07_structs/overlay.c) Bölüm 6'nın makrolu erişimini struct'lı erişimle karşılaştırıyor:

![overlay.lst: led_on_macro 0x40020000 + 0xC14 ile 32 bitlik ldr.w/str.w kullanıyor, led_on_struct GPIOD tabanı + 20 ile 16 bitlik ldr/str kullanıyor; pin_set port + 0x18'e yazıyor; overlay_errors: salt okunur IDR'ye yazma ve olmayan ODRR alanı derleme hatası veriyor](../images/structs/07_overlay.png)

```bash
make overlay.lst overlay_errors
```

- `led_on_struct` aynı oku-değiştir-yaz dizisini üretiyor; hatta GCC tabanı `0x40020C00` olarak alıp küçük ofsetle (20) eriştiği için 16 bitlik komutlar kullanabildi. Struct'ın çalışma anında hiçbir bedeli yok.
- `pin_set(GPIO_TypeDef *port, uint32_t pin)`: aynı fonksiyon her port için çalışıyor. Bir port bir <b>işaretçi parametresi</b>; makrolarla bunu yapmak için her port için ayrı makro gerekirdi. Sürücü fonksiyonları (Bölüm 16) bu sayede tek bir yerde yazılır.
- Tip denetimi: salt okunur `IDR`'ye yazmak derleme hatası (`__I` = `const`), yanlış yazılmış bir register adı (`ODRR`) derleme hatası ve GCC doğrusunu öneriyor. Makrolarla yanlış adres sessizce derlenirdi.

---

## 7.7 Kendi `stm32f407xx.h` Başlığımız

Bu bölümden itibaren register'lara kendi aygıt başlığımızla erişeceğiz: [`code/drivers/stm32f407xx.h`](../code/drivers/stm32f407xx.h). Başlık şimdilik GPIO ve RCC'yi içeriyor; her çevre birimi bölümü kendi yapısını ekleyecek.

### Boşluklu bir harita: RCC

GPIO'nun register'ları arasında boşluk yoktu. RCC'ninkinde var:

![RM0090 Tablo 35: RCC register haritası; 0x1C ayrılmış satırı, 0x28-0x2C ayrılmış satırları ve 0x30 RCC_AHB1ENR satırı ile GPIODEN biti işaretli](../images/structs/rm_rcc_map_full.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.24, Tablo 35 "RCC register map and reset values", s. 266</sub>

① `0x1C` ayrılmış: `AHB3RSTR` (0x18) ile `APB1RSTR` (0x20) arasında 4 byte boşluk. ② `0x28` ve `0x2C` ayrılmış: 8 byte boşluk. ③ `0x30` `RCC_AHB1ENR`; bit 3 `GPIODEN`, Bölüm 1'den beri kullandığımız bit.

Boşluklar yapıda adsız değil, <b>adı olan</b> doldurma alanlarıyla temsil edilir:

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
    __IO uint32_t PLLI2SCFGR;  /* 0x84 */
} RCC_TypeDef;
```

Bir `RESERVED` alanını unutmak, ondan sonraki <b>bütün</b> register'ların 4 byte kaymasına yol açar: `RCC->AHB1ENR`'ye yazdığını sanırken `0x2C`'ye (ayrılmış alan) yazarsın, GPIO saati hiç açılmaz ve hata hiçbir uyarı vermez.

### Ofsetleri derleme anında doğrulamak

Bu hatayı yakalamanın yolu, her register'ın ofsetini belgeyle karşılaştıran bir derleme anı kontrolüdür. C11'in `_Static_assert` bildirimi koşul yanlışsa derlemeyi durdurur:

```c
_Static_assert(offsetof(RCC_TypeDef, AHB1ENR)    == 0x30u, "RCC AHB1ENR");
_Static_assert(offsetof(RCC_TypeDef, APB1ENR)    == 0x40u, "RCC APB1ENR");
_Static_assert(offsetof(RCC_TypeDef, PLLI2SCFGR) == 0x84u, "RCC PLLI2SCFGR");
_Static_assert(sizeof(GPIO_TypeDef)              == 0x28u, "GPIO boyut");
```

Çalışma anında hiçbir maliyeti yoktur: kontrol derleyicinin içinde yapılır, koda hiçbir şey eklenmez. Başlıktaki her register için böyle bir satır var; bir `RESERVED` alanı silinirse veya bir register yanlış sıraya konursa başlık derlenmez. Ofsetleri RM0090'deki tablodan kopyaladığın için kontrol, "kodum belgeyle aynı mı?" sorusunun cevabıdır. (C23'te adı `static_assert`.)

### Başlığın düzeni

```c
/* 1) Taban adresleri (RM0090 Tablo 1) */
#define PERIPH_BASE       0x40000000u
#define AHB1PERIPH_BASE   (PERIPH_BASE + 0x00020000u)
#define GPIOD_BASE        (AHB1PERIPH_BASE + 0x0C00u)
#define RCC_BASE          (AHB1PERIPH_BASE + 0x3800u)

/* 2) Register yapıları + _Static_assert'ler (yukarıda) */

/* 3) Çevre birimi işaretçileri */
#define GPIOD   ((GPIO_TypeDef *)GPIOD_BASE)
#define RCC     ((RCC_TypeDef *)RCC_BASE)

/* 4) Bit alanları: <ÇEVRE>_<REGISTER>_<ALAN>_Pos / _Msk */
#define RCC_AHB1ENR_GPIODEN_Pos   3u
#define RCC_AHB1ENR_GPIODEN_Msk   (1u << RCC_AHB1ENR_GPIODEN_Pos)
#define GPIO_MODER_Msk(pin)       (3u << (2u * (pin)))
```

`_Pos`/`_Msk` adlandırması [4.4](04_bitwise_operations.md#44-yardımcı-makrolar-ve-adlandırma)'teki düzenin ve CMSIS'in aynısıdır. Artık GPIOD'nin saatini açmak:

```c
RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN_Msk;
```

Bölüm 1'deki `*(volatile uint32_t *)0x40023830 |= (1u << 3);` satırıyla aynı makine kodudur; ama ne yaptığını kendisi söyler.

---

## 7.8 CMSIS Aygıt Başlığıyla Karşılaştırma

ST, her mikrodenetleyici için bir CMSIS aygıt başlığı yayımlar (`stm32f407xx.h`, STM32CubeF4 paketinin ve `cmsis_device_f4` deposunun parçası, Apache-2.0 lisanslı). Oradaki GPIO tanımı:

```c
typedef struct
{
  __IO uint32_t MODER;    /*!< GPIO port mode register, Address offset: 0x00 */
  __IO uint32_t OTYPER;   /*!< GPIO port output type register, Address offset: 0x04 */
  __IO uint32_t OSPEEDR;  /*!< GPIO port output speed register, Address offset: 0x08 */
  __IO uint32_t PUPDR;    /*!< GPIO port pull-up/pull-down register, Address offset: 0x0C */
  __IO uint32_t IDR;      /*!< GPIO port input data register, Address offset: 0x10 */
  __IO uint32_t ODR;      /*!< GPIO port output data register, Address offset: 0x14 */
  __IO uint32_t BSRR;     /*!< GPIO port bit set/reset register, Address offset: 0x18 */
  __IO uint32_t LCKR;     /*!< GPIO port configuration lock register, Address offset: 0x1C */
  __IO uint32_t AFR[2];   /*!< GPIO alternate function registers, Address offset: 0x20-0x24 */
} GPIO_TypeDef;

#define GPIOD               ((GPIO_TypeDef *) GPIOD_BASE)
#define RCC_AHB1ENR_GPIODEN_Pos            (3U)
#define RCC_AHB1ENR_GPIODEN_Msk            (0x1UL << RCC_AHB1ENR_GPIODEN_Pos)
#define RCC_AHB1ENR_GPIODEN                RCC_AHB1ENR_GPIODEN_Msk
```

<sub>Kaynak: STMicroelectronics, STM32CubeF4 / cmsis_device_f4, <code>Include/stm32f407xx.h</code> (Apache License 2.0); kısaltılmış alıntı</sub>

Kendi başlığımız bilerek aynı adları ve düzeni kullanıyor; Bölüm 16'dan sonra yazdığın sürücüler küçük değişikliklerle CMSIS başlığıyla da derlenir. Farklar:

| | Kendi başlığımız | CMSIS aygıt başlığı |
|---|---|---|
| Kapsam | Kitapta kullanılan çevre birimleri, büyüyerek | Bütün çevre birimleri ve bütün bitler (~10 000 satır) |
| Salt okunur register (`IDR`) | `__I`: yazmak derleme hatası | `__IO` |
| Ofset doğrulama | Her register için `_Static_assert` | Yorumda yazılı, derleyici kontrol etmez |
| Kesme numaraları (`IRQn_Type`), çekirdek çevre birimleri (NVIC, SysTick, SCB) | Sonraki bölümlerde | `core_cm4.h` ile birlikte hazır |

Gerçek projelerde CMSIS başlığını kullanmak doğru tercihtir: hatası ayıklanmış, bütün bitleri içeren, herkesin tanıdığı bir dosyadır. Bu kitapta kendi başlığımızı yazmamızın sebebi, o dosyanın her satırının nereden geldiğini (hangi tablodan, hangi ofsetten) bilmendir. Mülakatlarda "HAL olmadan bir GPIO sürücüsü yaz" denildiğinde ihtiyacın olan şey tam olarak budur.

---

## 7.9 Özet

- Yapı alanları bildirim sırasıyla yerleşir; derleyici her alanı hizasına oturtur ve araya, sona dolgu ekler. Yapının hizası en büyük üye hizası, boyutu bu hizanın katıdır (AAPCS32).
- Alanları hizası büyükten küçüğe sırala. Yerleşimi `ptype /o` (GDB), `-Wpadded` ve `offsetof` ile doğrula.
- Dolgu byte'larının değeri belirsizdir: yapıları `memcmp` ile karşılaştırma, kabloya veya CRC'ye vermeden önce sıfırla.
- `packed` dolguyu kaldırır ama hizasız erişim getirir (M4'te yavaş, M0'da çok yavaş, işaretçiyle tehlikeli) ve byte sırasını çözmez. Sadece sınırda kullan.
- Union'da üyeler aynı adreste; C'de union ile tip dönüştürme tanımlıdır. Etiketli birlik, hangi üyenin geçerli olduğunu bir `enum` ile taşır.
- Bit-field'ların yerleşimi gerçeklemeye bağlıdır ve her alan ayrı bir oku-değiştir-yaz üretir: register'lar için kullanma.
- Register haritalama: 32 bitlik `volatile` alanlardan oluşan struct, ayrılmış alanlar `RESERVEDn`, taban adresine çevrilmiş işaretçi, her ofset için `_Static_assert`.

| Akılda kalsın | |
|---|---|
| Sıralama | Büyükten küçüğe: 8, 4, 2, 1 |
| Yerleşimi gör | `arm-none-eabi-gdb -batch -ex "ptype /o struct x" dosya.o` |
| Register yapısı | `typedef struct { __IO uint32_t A; uint32_t RESERVED0; ... } X_TypeDef;` |
| Çevre birimi işaretçisi | `#define GPIOD ((GPIO_TypeDef *)GPIOD_BASE)` |
| Ofset kontrolü | `_Static_assert(offsetof(T, REG) == 0x30u, "...");` |
| Yapı karşılaştırma | Alan alan; `memcmp` değil |
| Kablodaki veri | Byte byte veya `memcpy` + endianness çevirme |

---

## 7.10 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| `sizeof` beklenenden büyük, RAM yetmiyor | Dolgu | Alanları büyükten küçüğe sırala; `-Wpadded`, `ptype /o` |
| İçeriği aynı iki yapı `memcmp`'de farklı | Dolgu byte'ları farklı | Alan alan karşılaştır |
| Aynı yapının CRC'si her seferinde farklı | Dolgu byte'larında stack'ten kalan çöp | Önce `memset(&s, 0, sizeof s)` |
| Karşı tarafa gönderilen yapı yanlış okunuyor | Dolgu, farklı hizalama veya byte sırası | Paketi byte byte kur; çok byte'lı alanları açıkça sırala |
| Paketli yapı alanına işaretçiyle erişimde HardFault | Hizasız işaretçi (`LDRD`/`LDM` veya Cortex-M0) | Alanı `memcpy` ile kopyala; `-Waddress-of-packed-member` uyarılarını dinle |
| Register yapısında bir alandan sonraki her şey yanlış adreste | `RESERVED` alanı eksik veya fazla | Her register için `_Static_assert(offsetof(...))` |
| Bit-field ile register'a yazınca başka bir ayar da değişiyor | Her bit-field ayrı oku-değiştir-yaz; `rc_w1` bayrakları temizleniyor | Maske ile tek yazma |
| Başka derleyicide/ABI'de bit-field'lar ters bitlerde | Bit-field yerleşimi gerçeklemeye bağlı | Kabloya ve donanıma dokunan veride bit-field kullanma |
| Union'dan okunan değer platforma göre farklı | Byte sırası (endianness) farkı | Byte'lardan kaydırarak birleştir |

---

## 7.11 Mini Proje

İki parçalı: (1) UART'tan gelen ikili bir sensör paketini ayrıştıran, bilgisayarda test edilen bir kütüphane; (2) kendi `stm32f407xx.h` başlığımızla yazılmış, struct overlay kullanan bir LED sürücüsü.

### Bölüm 1 — Sensör paketi ayrıştırıcı

Bir sensör modülü (veya başka bir MCU) UART üzerinden şu biçimde paketler gönderiyor ([`packet.h`](../code/07_structs/packet/packet.h)):

```text
  0      1      2      3 ... 3+len-1     3+len
  +------+------+------+---------------+----------+
  | 0xA5 | type | len  |   payload     | checksum |
  +------+------+------+---------------+----------+

  checksum = type, len ve payload byte'larının XOR'u
  type 0x01 sıcaklık : int16 temp_centi (0.01 °C), uint32 time_ms          (len = 6)
  type 0x02 ivme     : int16 x, y, z (mg), uint32 time_ms                   (len = 10)
  Çok byte'lı alanlar little-endian.
```

<b>Gereksinimler:</b> Paketi doğrula (sync, uzunluk, tip, checksum); bozuk paketi hatayla reddet; sonucu program içinde rahat kullanılacak, hizalı bir yapıya (`sensor_event_t`) koy. Ayrıştırmayı iki yöntemle yaz ve karşılaştır.

<b>Kablodaki düzen: paketli yapılar.</b> Payload'ların byte düzeni dolgusuz yapılarla tarif ediliyor ve boyutları derleme anında kontrol ediliyor:

```c
struct __attribute__((packed)) payload_accel {
    int16_t  x, y, z;
    uint32_t time_ms;          /* ofset 6: hizasız */
};
_Static_assert(sizeof(struct payload_accel) == 10, "ivme yükü 10 byte olmalı");
```

<b>Yöntem 1: union + struct.</b> Ham byte'lar ve yapılandırılmış görünüm aynı bellekte:

```c
typedef union {
    uint8_t raw[sizeof(struct pkt_header) + PKT_MAX_PAYLOAD + 1];
    struct __attribute__((packed)) {
        struct pkt_header hdr;
        union {
            struct payload_temp  temp;
            struct payload_accel accel;
            uint8_t              bytes[PKT_MAX_PAYLOAD + 1];
        } payload;
    } f;
} packet_t;

/* packet_parse_union(): */
memcpy(pkt.raw, buf, n);                        /* byte'ları union'a kopyala */
out->accel.x = pkt.f.payload.accel.x;           /* aynı byte'lara yapı gözüyle bak */
```

Kısa ve okunur. Ama çok byte'lı alanları işlemcinin byte sırasıyla okur: little-endian bir işlemcide little-endian protokol için doğru, big-endian bir protokolde veya işlemcide yanlış.

<b>Yöntem 2: byte byte, taşınabilir.</b> Her çok byte'lı alan, byte'larından açıkça kurulur:

```c
static uint16_t get_le16(const uint8_t *p)
{
    return (uint16_t)(p[0] | (p[1] << 8));
}

static uint32_t get_le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

/* packet_parse_portable(): */
const uint8_t *p = &buf[3];                     /* payload'ın başı */
out->accel.x = (int16_t)get_le16(&p[0]);
out->accel.y = (int16_t)get_le16(&p[2]);
out->accel.z = (int16_t)get_le16(&p[4]);
out->time_ms = get_le32(&p[6]);
```

Bu kod her işlemcide, her derleyicide ve hizadan bağımsız olarak doğrudur. Protokol big-endian olsaydı sadece `get_be16`/`get_be32` yazmak yeterdi. (`(int16_t)` dönüşümü 32767'den büyük değerler için gerçeklemeye bağlıdır; GCC ve bütün yaygın derleyiciler ikiye tümleyen olarak çevirir, C23 bunu standart yaptı.)

<b>Test.</b> [`test_packet.c`](../code/07_structs/packet/test_packet.c) iki geçerli paketi iki yöntemle ayrıştırıp karşılaştırıyor ve üç bozuk paketi deniyor:

![test_packet: sıcaklık ve ivme paketlerinin hex dökümü, iki yöntemin aynı sonucu vermesi, bozuk bit, kısa paket ve sync hatalarının yakalanması ve OK](../images/structs/08_packet.png)

```bash
cd ~/Embedded_System/code/07_structs/packet
make && ./test_packet
```

<b>Taşınabilir yöntem yavaş mı?</b> Byte byte okuyup kaydırmak çok komut gibi görünür. Cortex-M4 için derlenmiş koda bakalım:

![packet_arm.lst: packet_parse_portable'da get_le16 tek bir ldrsh.w, get_le32 tek bir ldr.w komutuna dönüşmüş](../images/structs/09_packet_arm.png)

```bash
make packet_arm.lst
```

GCC, `p[0] | (p[1] << 8)` desenini tanıyor ve Cortex-M4'ün hizasız erişim desteğini kullanarak <b>tek bir</b> `ldrsh.w` (işaretli 16 bit yükle) ve `ldr.w` komutuna çeviriyor. Taşınabilir kod, bu işlemcide paketli yapı kadar hızlı. Cortex-M0'da derleyici byte okumalarını korur ama kod yine doğrudur. Bu yüzden profesyonel protokol kodunda tercih byte byte (veya `memcpy` + açık byte sırası çevirme) yöntemidir; struct overlay sadece doğrulanmış, aynı mimarili iki uç arasında kullanılır.

<b>Genişletme:</b> Paketleri UART'tan byte byte gelecek şekilde, bir durum makinesiyle (`WAIT_SYNC → TYPE → LEN → PAYLOAD → CHECKSUM`) ayrıştır. Bölüm 24'te bu ayrıştırıcıyı UART kesmesi ve ring buffer ile birleştireceğiz.

### Bölüm 2 — Struct overlay'li LED sürücüsü

[`led_overlay/main.c`](../code/07_structs/led_overlay/main.c) dört LED'i sırayla yakıyor. Her LED bir port ve pin çifti; tablo Flash'ta:

```c
typedef struct {
    GPIO_TypeDef *port;
    uint8_t       pin;
} led_t;

static const led_t leds[] = {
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
    (void)RCC->AHB1ENR;                           /* ES0182 2.2.13: bir okuma bekle */
    ...
}
```

![make: led_overlay.elf 304 byte](../images/structs/10_led_overlay.png)

```bash
cd ~/Embedded_System/code/07_structs/led_overlay
make
make flash
```

Kodda tek bir sayısal adres yok; her şey başlıktan geliyor. Kartta yeşil, turuncu, kırmızı ve mavi LED yaklaşık 0,15 saniye arayla sırayla yanar. Bir LED'i başka bir porta taşımak (ör. harici bir LED'i PA5'e bağlamak) tablodaki tek bir satırı değiştirmek demektir; tek ek iş o portun saatini açmaktır.

---

## 7.12 Teorik Değerlendirme Soruları

1. C standardı yapı üyelerinin sırası ve dolgu hakkında neyi garanti eder, neyi gerçeklemeye bırakır?
2. `struct { uint8_t a; uint32_t b; uint16_t c; }` Cortex-M4'te kaç byte'tır? Her alanın ofsetini ve dolguları yaz. En küçük sıralama hangisidir?
3. Bir yapının sonunda neden dolgu olur? Dizi örneğiyle açıkla.
4. `offsetof` ne döndürür? Hangi başlıktadır?
5. İki yapıyı `memcmp` ile karşılaştırmak neden hatalı olabilir?
6. `__attribute__((packed))`'in iki yararı ve iki zararı nedir?
7. Paketli bir yapının `uint32_t` alanını okumak Cortex-M4 ve Cortex-M0'da nasıl derlenir?
8. Union ile struct arasındaki fark nedir? Bir union'ın boyutu nasıl belirlenir?
9. C'de union ile tip dönüştürme (type punning) tanımlı mıdır? C++'ta?
10. Bit-field'ların register haritalamada kullanılmamasının üç sebebini yaz.
11. Struct overlay ile register erişiminde yapının alanları neden `volatile` olmalıdır?
12. RCC yapısında `RESERVED0` alanı unutulursa ne olur? Bu hatayı derleme anında nasıl yakalarsın?
13. `__I`, `__O` ve `__IO` neyi ifade eder?
14. Kablodan (UART/CAN/ağ) gelen bir paketi ayrıştırırken struct overlay yerine byte byte okumanın avantajları nelerdir?

### Cevap Anahtarı

1. Garanti: üyeler bildirim sırasıyla artan adreslerde; ilk üyenin önünde dolgu yok (yapının adresi = ilk üyenin adresi); boyut her üyeyi tutar. Gerçeklemeye bağlı: her tipin hizası, dolgu miktarı, bit-field yerleşimi.
2. `a` 0, dolgu 1–3, `b` 4–7, `c` 8–9, sondaki dolgu 10–11: 12 byte. En küçüğü `b, c, a`: 4 + 2 + 1 = 7, sondaki dolguyla 8 byte.
3. Yapı dizisinde her elemanın alanları da hizalı olmalıdır. Boyut, yapının hizasının katı olmazsa ikinci elemanın alanları hizasız adreslere düşer.
4. Bir alanın yapının başından byte cinsinden uzaklığını (`size_t`). `<stddef.h>`.
5. Dolgu byte'larının değeri belirsizdir; alanlar aynı olsa da dolgular farklı olabilir. (Ayrıca `float` alanlarda +0/−0 ve NaN karşılaştırması `memcmp` ile yanlış olur.)
6. Yararları: kablodaki/dosyadaki byte düzenini birebir tarif eder; bellekten kazandırır. Zararları: hizasız erişim (yavaş; M0'da çok yavaş), hizasız işaretçiler (HardFault riski); taşınabilir değildir ve endianness'ı çözmez.
7. M4: tek bir hizasız `LDR` (donanım böler). M0: dört `LDRB` ve kaydırma/birleştirme komutları.
8. Struct'ta her üyenin kendi yeri var, union'da hepsi aynı adreste başlar; aynı anda bir üye anlamlıdır. Boyut: en büyük üyeyi tutan, birliğin hizasının en küçük katı.
9. C'de tanımlıdır (C11 dipnot 95: byte'lar yeni tip olarak yorumlanır). C++'ta tanımsızdır; `memcpy` veya `std::bit_cast` kullanılır.
10. (1) Bit sırası ve yerleşimi gerçeklemeye bağlı (taşınabilir değil). (2) Her alan yazımı ayrı oku-değiştir-yaz; ara değerler donanıma görünür, `rc_w1` bayrakları istemeden temizlenir. (3) Erişim genişliği derleyiciye bağlı (byte erişimi kabul etmeyen register'lar).
11. Register değerleri donanım tarafından değişir ve her okuma/yazmanın bir yan etkisi olabilir; derleyici erişimleri birleştirmemeli, silmemeli ([Bölüm 5](05_keywords.md)).
12. `APB1RSTR` ve sonraki bütün alanlar 4 byte kayar; `RCC->AHB1ENR` aslında `0x2C`'ye yazar. Her register için `_Static_assert(offsetof(RCC_TypeDef, AHB1ENR) == 0x30u, ...)`.
13. CMSIS erişim niteleyicileri: `__I` = `volatile const` (salt okunur), `__O` = `volatile` (salt yazılır, belgeleme amaçlı), `__IO` = `volatile` (okunur/yazılır).
14. Hizadan, dolgudan, işlemcinin byte sırasından ve derleyiciden bağımsızdır; çok byte'lı alanların byte sırası kodda açıkça görünür; Cortex-M4'te derleyici çoğu zaman aynı hızda kod üretir.

---

## 7.13 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/07_structs/lab/`](../code/07_structs/lab/).

<b>Lab 7.1 — sizeof bilmecesi.</b> Cortex-M4 için her yapının boyutunu tahmin et. [`sizes.c`](../code/07_structs/lab/sizes.c)'deki `ANSWER_x` değerlerini kendi cevaplarınla değiştir ve `make sizes` ile derleyiciye kontrol ettir.

```c
struct a { char a; int b; char c; };
struct b { char a; char c; int b; };
struct c { char a; double d; };
struct d { short s; char c; };
struct e { int i; char c[5]; };
struct f { char c; struct { char x; int y; } in; };
union  g { char c[5]; int i; };
struct __attribute__((packed)) h { char a; int b; };
struct i { uint8_t a : 3; uint8_t b : 6; };
struct j { uint32_t a : 3; uint32_t b : 6; };
struct k { char c; uint64_t x; };
```

![make sizes doğru cevaplarla sessizce geçiyor; make sizes_wrong (a) için 6 cevabıyla static assertion failed hatası veriyor](../images/structs/11_lab_sizes.png)

```bash
cd ~/Embedded_System/code/07_structs/lab
make sizes
make sizes_wrong
```

<b>Çözüm:</b> (a) 12: 1 + 3 dolgu + 4 + 1 + 3 dolgu. (b) 8: iki `char` yan yana, 2 dolgu, `int`. (c) 16: `double` hizası 8. (d) 4: 2 + 1 + 1 dolgu (hiza 2). (e) 12: 4 + 5 = 9, 4'ün katına 12. (f) 12: iç yapı 8 byte ve hizası 4; dış: 1 + 3 + 8. (g) 8: en büyük üye 5 byte, hiza 4 → 8. (h) 5: dolgu yok. (i) 2: `a` 3 bit; `b` 6 bit kalan 5 bite sığmaz, bir sonraki `uint8_t` birimine geçer. (j) 4: iki alan aynı 32 bitlik birime sığar (9 bit). (k) 16: AAPCS'te `uint64_t`'nin hizası 8; 32 bitlik x86 Linux'ta (i386 System V ABI) aynı yapı 12 byte'tır: hizalama bir ABI kararıdır.

<b>Lab 7.2 — Yeniden sırala.</b> [`reorder.c`](../code/07_structs/lab/reorder.c)'deki 9 alanlı `config_bad` 28 byte. Alan eklemeden, silmeden ve `packed` kullanmadan en küçük hale getir.

<b>Çözüm:</b> Büyükten küçüğe sırala: iki `uint32_t`, iki `uint16_t`, beş 1 byte'lık alan: 4 + 4 + 2 + 2 + 5 = 17, 4'ün katına 20 byte. Dosyadaki `_Static_assert`'ler iki boyutu da doğruluyor; `make reorder` ile `-Wpadded` uyarılarını karşılaştır.

<b>Lab 7.3 — USART register yapısı.</b> RM0090 Bölüm 30.6'daki USART register'larından (`SR`, `DR`, `BRR`, `CR1`, `CR2`, `CR3`, `GTPR`) bir `USART_TypeDef` yaz, her ofseti `_Static_assert` ile doğrula ve USART2'nin taban adresini Tablo 1'den bularak `USART2` işaretçisini tanımla.

<b>Çözüm</b> ([`usart_regs.c`](../code/07_structs/lab/usart_regs.c)): Ofsetler 0x00'dan 0x18'e 4'er artar, arada boşluk yok. USART2 APB1'de, `0x4000 4400`'de:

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

#define USART2_BASE   (APB1PERIPH_BASE + 0x4400u)
#define USART2        ((USART_TypeDef *)USART2_BASE)
```

Bölüm 23'te bu yapı `stm32f407xx.h`'ye taşınacak.

<b>Lab 7.4 — `container_of`.</b> Bir yapının içindeki bir üyenin adresinden, o üyeyi içeren yapının adresini bulan `container_of(ptr, type, member)` makrosunu yaz. Bir zamanlayıcı listesinde test et: liste kodu sadece `struct list_node`'u bilsin.

<b>Çözüm</b> ([`container_of.c`](../code/07_structs/lab/container_of.c)): Üyenin adresinden üyenin ofsetini çıkar. Byte aritmetiği için önce `char *`'a çevir ([6.2](06_pointers.md#62-adres-aritmetiği-ve-diziler)):

```c
#define container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

struct timer {
    uint32_t         period_ms;
    const char      *name;
    struct list_node node;           /* listeye bu alanla bağlanır */
};

struct timer *t = container_of(n, struct timer, node);
```

![container_of programı: offsetof(struct timer, node) 16 (64 bit bilgisayar, Cortex-M4'te 8); led, adc ve log zamanlayıcıları listeden geri bulunuyor; OK](../images/structs/12_lab_container_of.png)

Linux çekirdeğinin listeleri, FreeRTOS'un `ListItem_t`'si ve Zephyr'in `sys_slist`'i bu tekniği kullanır: bir nesne birden fazla listeye, ayrı bellek ayırmadan bağlanabilir.

<b>Lab 7.5 — Bit-field'dan maskeye.</b> Bir sensörün yapılandırma register'ı bir kütüphanede şöyle tanımlanmış (little-endian GCC, ilk alan bit 0):

```c
typedef struct {
    uint8_t odr      : 4;    /* çıkış veri hızı */
    uint8_t bdu      : 1;    /* blok güncelleme */
    uint8_t zen      : 1;
    uint8_t yen      : 1;
    uint8_t xen      : 1;
} ctrl_reg4_t;
```

Bunu `_Pos`/`_Msk` makrolarına çevir ve `odr = 6`, üç eksen açık, `bdu = 1` değerini tek bir byte olarak hesapla.

<b>Çözüm:</b>

```c
#define CTRL4_ODR_Pos  0u
#define CTRL4_ODR_Msk  (0xFu << CTRL4_ODR_Pos)
#define CTRL4_BDU_Pos  4u
#define CTRL4_BDU_Msk  (1u << CTRL4_BDU_Pos)
#define CTRL4_ZEN_Msk  (1u << 5)
#define CTRL4_YEN_Msk  (1u << 6)
#define CTRL4_XEN_Msk  (1u << 7)

uint8_t v = (uint8_t)((6u << CTRL4_ODR_Pos) | CTRL4_BDU_Msk
                      | CTRL4_ZEN_Msk | CTRL4_YEN_Msk | CTRL4_XEN_Msk);   /* 0xF6 */
```

Dikkat: Gerçek sensör datasheet'leri (LIS3DSH `CTRL_REG4` gibi) alanları genellikle <b>bit 7'den</b> başlayarak yazar; bit-field tanımı ile datasheet tablosunun sırası ters görünür. Maske makroları bu karışıklığı ortadan kaldırır: her alanın biti açıkça yazılıdır.

---

## 7.14 Mülakat Soruları ve Cevapları

<b>S1. Şu yapının `sizeof`'u kaçtır? Nasıl küçültürsün? `struct { char c; int i; short s; };`</b>

<b>İdeal cevap:</b> 32 bitlik bir ARM'da (ve çoğu platformda) 12: `c` 0'da, 3 byte dolgu, `i` 4–7, `s` 8–9, yapının hizası 4 olduğu için 2 byte sondaki dolgu. Alanları büyükten küçüğe sıralarsam (`i`, `s`, `c`) 4 + 2 + 1 = 7, sondaki dolguyla 8 byte. `packed` ile 7 olur ama hizasız erişim getirir; sadece kablodaki düzen için kullanırım. Doğrulamak için `sizeof`, `offsetof`, `-Wpadded` veya GDB'de `ptype /o`.

<b>Mülakatçı neyi ölçüyor?</b> Kuralı ezbere değil, sebebiyle (hizalı erişim, dizi elemanları) bilmeni. Cevabın sonunda "hangi ABI?" sorusunu sorman (32 bit ARM, x86-64...) artı puandır.

---

<b>S2. Dolgu (padding) neden var? Derleyici neden alanları kendisi yeniden sıralamıyor?</b>

<b>İdeal cevap:</b> İşlemciler hizalı adreslere tek erişimle ulaşır; hizasız erişim ya daha yavaştır ya da (Cortex-M0, birçok RISC işlemci) hiç desteklenmez. Derleyici her alanı tipinin hizasına oturtmak için boşluk bırakır; sondaki dolgu, yapı dizisinde her elemanın hizalı kalması içindir. C standardı üyelerin bildirim sırasıyla yerleşmesini zorunlu kılar; böylece aynı yapı farklı derleme birimlerinde ve farklı derleyicilerde aynı düzende olur, ilk üyenin adresi yapının adresidir ve "ortak başlangıç dizisi" kuralı çalışır. Sıralamayı programcı yapar.

---

<b>S3. Register haritalamada bit-field kullanır mısın?</b>

<b>İdeal cevap:</b> Hayır. (1) Bitlerin yerleşim sırası, birim genişliği ve taşma davranışı C standardında gerçeklemeye bağlıdır; başlık derleyiciye ve byte sırasına bağımlı olur. (2) Her alan ataması ayrı bir oku-değiştir-yaz üretir: iki alanı değiştirmek iki yazma demektir, donanım ara değeri görür; yazınca temizlenen (`rc_w1`) bayraklı register'larda okunan 1'ler geri yazılıp başka bayraklar temizlenir. (3) Erişim genişliği garanti değildir. Bunun yerine 32 bitlik `volatile` alanlı struct ve `_Pos`/`_Msk` makroları kullanırım; CMSIS de böyle yapar. Bit-field'ları sadece donanıma ve kabloya dokunmayan iç veri için (bayrak kümeleri) kullanırım.

<b>Sık yapılan hata:</b> "Bit-field daha okunur, kullanırım" deyip yerleşim ve erişim sorunlarından habersiz olmak.

---

<b>S4. Bir struct'ı olduğu gibi UART'tan veya ağdan göndermenin sakıncaları nelerdir?</b>

<b>İdeal cevap:</b> (1) Dolgu: karşı taraf farklı derleyici/ABI ile farklı düzen bekleyebilir; dolgu byte'ları da belirsiz veri taşır (bilgi sızıntısı). (2) Byte sırası: little-endian bir MCU ile big-endian bir protokol veya cihaz arasında çok byte'lı alanlar ters okunur. (3) Hizalama: alıcı tarafta tampona struct işaretçisi oturtmak hizasız erişim ve strict aliasing sorunları doğurur. (4) Tip boyutları (`int`, `long`, `bool`, `enum`) platforma göre değişir. (5) Sürümleme: yapı değişince eski cihazlarla uyum bozulur. Çözüm: açıkça tanımlanmış bir kablo formatı (alan sırası, boyut, byte sırası), byte byte serileştirme/ayrıştırma (`put_le32`/`get_le32`), sabit genişlikli tipler, bir sürüm alanı ve CRC. Ya da Protocol Buffers/nanopb, CBOR gibi bir serileştirme formatı.

<b>Mülakatçı neyi ölçüyor?</b> Bellek düzeninin sadece bir derleyici ve bir mimari için geçerli olduğunu, iki sistem arasındaki sözleşmenin ayrıca tanımlanması gerektiğini bilmeni.

---

<b>S5. Union nedir? Gömülü sistemde nerede kullanırsın?</b>

<b>İdeal cevap:</b> Bütün üyeleri aynı adreste başlayan, boyutu en büyük üyesi kadar olan bir tiptir; aynı anda bir üye anlamlıdır. Kullanımlar: (1) Etiketli birlik: bir `enum` ile birlikte farklı tipte mesajları tek bir tiple taşımak (RTOS kuyrukları, komut/olay yapıları). (2) Tip dönüştürme: `float`'ın bitlerine bakmak, 32 bitlik bir değerin byte'larına erişmek; C'de tanımlıdır, C++'ta değil. (3) Bellek tasarrufu: aynı anda kullanılmayan büyük tamponları paylaşmak. Dikkat: union'dan çok byte'lı değer okumak işlemcinin byte sırasına bağlıdır.

---

<b>S6. `__attribute__((packed))` ne yapar? Ne zaman kullanırsın?</b>

<b>İdeal cevap:</b> Dolguyu kaldırır, yapının hizasını 1 yapar. Bir protokol veya dosya formatının byte düzenini birebir tarif etmek için kullanılır. Bedeli: alanlara erişim hizasız olur; Cortex-M4'te `LDR`/`STR` donanımda bölünür (yavaş), Cortex-M0'da derleyici byte byte erişir; paketli bir alanın adresini almak hizasız bir işaretçi üretir ve bu işaretçi `LDRD`/`LDM` ile kullanılırsa HardFault olur (GCC `-Waddress-of-packed-member` ile uyarır). Byte sırası sorununu çözmez. Paketli yapıları sadece sınırda (alma/gönderme) kullanır, veriyi hemen normal hizalı yapılara aktarırım.

---

<b>S7. `offsetof` makrosunu sen yazsaydın nasıl yazardın? `container_of` nedir?</b>

<b>İdeal cevap:</b> Klasik gerçekleme: `#define offsetof(T, m) ((size_t)&(((T *)0)->m))`: 0 adresinde bir `T` varmış gibi yapıp üyenin adresini almak. Bu, standarda göre tanımsız davranışa yakındır (null işaretçi üzerinden üye erişimi), bu yüzden gerçek derleyiciler `__builtin_offsetof` kullanır; standart `<stddef.h>`'deki makroyu kullanmak gerekir. `container_of(ptr, type, member)`, bir üyenin adresinden onu içeren yapının adresini bulur: `(type *)((char *)ptr - offsetof(type, member))`. Linux çekirdeğindeki "intrusive" listelerin temelidir: liste düğümü nesnenin içine gömülür, ayrı bellek ayırmak gerekmez.

---

<b>S8. İki yapıyı `memcmp` ile karşılaştırmak doğru mudur?</b>

<b>İdeal cevap:</b> Genellikle hayır. Dolgu byte'larının değeri belirsizdir: alanları aynı iki yapı, dolgularındaki çöp yüzünden farklı çıkabilir. Ayrıca `float` alanlarda +0.0 ile −0.0 eşit sayılır ama byte'ları farklıdır, NaN kendine eşit değildir ama byte'ları aynı olabilir; işaretçi alanlarında gösterilen içerik karşılaştırılmaz. Doğrusu alan alan karşılaştıran bir fonksiyon yazmaktır. Yapıların hep `memset` ile sıfırlanarak oluşturulduğu ve dolgusuz olduğu garanti ediliyorsa `memcmp` çalışır, ama kırılgandır.

---

<b>S9. HAL kullanmadan bir çevre biriminin register'larına C'de nasıl erişirsin?</b>

<b>İdeal cevap:</b> Reference manual'daki register haritasından bir struct tanımlarım: her register `volatile uint32_t` bir alan, belgedeki sırayla; ayrılmış adres aralıkları `RESERVEDn` alanlarıyla doldurulur. Taban adresi bir işaretçiye çevrilir: `#define GPIOD ((GPIO_TypeDef *)0x40020C00u)`, erişim `GPIOD->ODR`. Her ofseti `_Static_assert(offsetof(GPIO_TypeDef, ODR) == 0x14, ...)` ile doğrularım. Bitler için `_Pos`/`_Msk` makroları. Salt okunur register'lar `volatile const`. Avantajları: tip denetimi, aynı sürücü fonksiyonunun bir port işaretçisi parametresiyle bütün portlarda çalışması, makrolu adreslerle aynı makine kodu. Gerçek projede ST'nin CMSIS aygıt başlığını kullanırım; içinde de tam olarak bu vardır.

---

<b>S10. Esnek dizi üyesi (flexible array member) nedir? Değişken uzunluklu bir paket için nasıl kullanırsın?</b>

<b>İdeal cevap:</b> Yapının son üyesi olarak boyutsuz bir dizi: `struct msg { uint8_t type; uint8_t len; uint8_t data[]; };`. `sizeof(struct msg)` dizi olmadan hesaplanır; yapı, arkasına `len` byte yer ayrılmış bir tamponun üzerine kurulur: `struct msg *m = (struct msg *)buf; m->data[i]`. Değişken uzunluklu protokol mesajlarında başlık ve veriyi tek blokta tutar. Dikkat: tampon yeterince büyük ve hizalı olmalı; yapı `=` ile kopyalanırsa dizi kopyalanmaz. C99'dan önceki `data[1]` hilesi tanımsız davranıştır.

---

<b>S11. Bir yapıyı fonksiyona değerle mi, işaretçiyle mi verirsin? Fonksiyondan yapı döndürmek doğru mudur?</b>

<b>İdeal cevap:</b> Küçük olmayan her yapıyı `const T *` ile veririm: sadece adres (4 byte) taşınır, kopyalama ve stack kullanımı olmaz, `const` de değiştirilmeyeceğini belgeler. Değerle vermek bütün yapıyı stack'e kopyalar; AAPCS'te 4 kelimeye (16 byte) kadar olan kısmı register'larda, fazlası stack'te geçer. Yapı döndürmek geçerlidir; derleyici çağıranın ayırdığı bir alana yazar (gizli bir işaretçi parametresiyle). Küçük yapılar (ör. `{ int16_t x, y; }`) için değerle döndürmek temiz ve verimlidir; büyükler için çağıranın verdiği bir işaretçiye doldurmayı tercih ederim.

---

<b>S12. (Canlı kodlama) Union kullanarak sistemin endianness'ını bulan bir fonksiyon yaz.</b>

<b>İdeal cevap:</b>

```c
bool is_little_endian(void)
{
    union { uint32_t word; uint8_t bytes[4]; } u = { .word = 1u };
    return u.bytes[0] == 1u;          /* en düşük byte ilk adreste mi? */
}
```

C'de union ile tip dönüştürme tanımlıdır. Alternatif: `uint32_t x = 1; return *(uint8_t *)&x == 1;` (karakter tipiyle erişim her zaman geçerlidir). Derleme anında bilmek için GCC'nin `__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__` makrosu daha iyidir: hiç kod üretmez. Cortex-M çekirdekleri neredeyse her zaman little-endian'dır (STM32'lerin hepsi); mimari big-endian'ı isteğe bağlı olarak destekler.

---

## 7.15 Kaynakça

<b>Standartlar ve belgeler</b>

- ISO/IEC 9899:2011 (C11), taslak N1570. §6.5.2.3 (üye erişimi, dipnot 95: union ile tip dönüştürme), §6.7.2.1 (yapı ve birlik belirteçleri, bit-field'lar, esnek dizi üyesi), §6.7.10 (`_Static_assert`), §7.19 (`offsetof`).
- Arm, <i>Procedure Call Standard for the Arm Architecture (AAPCS32)</i>, IHI 0042, 2024Q3. Bölüm 5.3 (bileşik tipler), 8.1.7 (bit-field'ların C eşlemesi), 8.1.7.4 (volatile bit-field'lar).
- STMicroelectronics, <i>RM0090</i>, Rev 22. Tablo 1 (taban adresleri), 7.3.24 Tablo 35 (RCC register haritası), 8.4.11 Tablo 40 (GPIO register haritası), 30.6 (USART register'ları).
- STMicroelectronics, [cmsis_device_f4](https://github.com/STMicroelectronics/cmsis_device_f4), `Include/stm32f407xx.h` (Apache-2.0).
- Arm, CMSIS-Core: `__I`, `__O`, `__IO`, `__IM`, `__OM`, `__IOM` niteleyicileri ve aygıt başlığı kuralları.
- GCC belgeleri: `packed` ve `aligned` öznitelikleri, [`-Wpadded`, `-Waddress-of-packed-member`](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html), [`-fstrict-volatile-bitfields`](https://gcc.gnu.org/onlinedocs/gcc/Code-Gen-Options.html).
- GDB belgeleri: [`ptype /o`](https://sourceware.org/gdb/current/onlinedocs/gdb.html/Symbols.html) (yapı yerleşimi ve boşluklar).
- MISRA C:2023, Rule 6.1 (bit-field tipleri), Rule 19.2 (`union` kullanımı), Dir 4.6 (boyutu belli tipler).

<b>Kitaplar ve makaleler</b>

- Eric S. Raymond, ["The Lost Art of Structure Packing"](http://www.catb.org/esr/structure-packing/).
- Peter van der Linden, <i>Expert C Programming</i>, Bölüm 5 ("Thinking of Linking") ve yapı düzeni notları.
- Michael Barr, <i>Embedded C Coding Standard (BARR-C:2018)</i>, Kural 5.2 (sabit genişlikli tipler), 6.x (bit-field ve union kullanımı).
- Jacob Beningo, <i>Reusable Firmware Development</i>, Apress, 2017. Bölüm 4–5 (register haritalama, struct overlay, HAL tasarımı).
- Interrupt (Memfault), ["Embedded C/C++ Unit Testing Basics"](https://interrupt.memfault.com/blog/unit-testing-basics) ve ["Unaligned accesses on Cortex-M"](https://interrupt.memfault.com/blog/) yazıları.
- Linux çekirdeği, `include/linux/container_of.h` ve `include/linux/list.h`.

---

[← Bölüm 6: İşaretçiler ve Fonksiyon İşaretçileri](06_pointers.md) · [İçindekiler](README.md) · [Bölüm 8: Bellek Yönetimi: Stack, Heap ve Statik Bellek →](08_memory.md)
