<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 5 — Bit Düzeyinde İşlemler

> <b>Bu bölümde:</b>
> - C'nin altı bit işlecini (`&`, `|`, `^`, `~`, `<<`, `>>`) ve mantıksal işleçlerden farkını öğreneceksin.
> - Register'larda bir biti kurmak, temizlemek, terslemek ve okumak için dört temel kalıbı (SET, CLEAR, TOGGLE, CHECK) yazacaksın.
> - Çok bitli alanları (MODER, AFR, PLLCFGR) diğer bitlere dokunmadan değiştirecek, ayrılmış bitleri koruyacaksın.
> - CMSIS tarzı `_Pos`/`_Msk` adlandırmasıyla kendi bit yardımcı başlığını yazacak, bu kodun Cortex-M4'te hangi tek komutlara dönüştüğünü göreceksin.
> - Kaydırma işlemlerinin tanımsız davranışlarını ve oku-değiştir-yaz'ın atomik olmamasından doğan hatayı, çözümleriyle (BSRR, bit-banding) öğreneceksin.
> - Mülakatların klasik bit bulmacalarını çözeceksin.
>
> <b>Ön koşul:</b> [Bölüm 4](04_data_types.md) — ikilik/onaltılık sayılar, işaretsiz tipler ve tamsayı terfisi.

---

## 5.1 Bit İşleçleri

C'de bit düzeyinde çalışan altı işleç vardır. Hepsi işlenenlerini önce terfi ettirir ([4.7](04_data_types.md#47-tamsayı-terfisi-ve-olağan-aritmetik-dönüşümler)); bu yüzden register işlerinde <b>her zaman işaretsiz tiplerle</b> çalışılır.

| İşleç | Adı | Kural | `a = 0b1100`, `b = 0b1010` |
|---|---|---|---|
| `a & b` | VE (AND) | İkisi de 1 ise 1 | `0b1000` |
| <code>a &#124; b</code> | VEYA (OR) | En az biri 1 ise 1 | `0b1110` |
| `a ^ b` | ÖZEL VEYA (XOR) | Farklıysa 1 | `0b0110` |
| `~a` | DEĞİL (NOT) | Her biti tersle | `0b...11110011` (32 bit) |
| `a << n` | Sola kaydırma | Bitleri n sola it, sağdan 0 gir | `a << 1` = `0b11000` |
| `a >> n` | Sağa kaydırma | Bitleri n sağa it | `a >> 2` = `0b0011` |

Her işlecin "bit bit" tablosu:

| a | b | `a & b` | <code>a &#124; b</code> | `a ^ b` |
|---|---|---|---|---|
| 0 | 0 | 0 | 0 | 0 |
| 0 | 1 | 0 | 1 | 1 |
| 1 | 0 | 0 | 1 | 1 |
| 1 | 1 | 1 | 1 | 0 |

Üç işlecin akılda kalan "kişilikleri" register işlerinin temelidir:

- `x & 0 = 0`, `x & 1 = x` → <b>AND, 0'larla temizler</b>, 1'lerle korur.
- <code>x &#124; 1 = 1</code>, <code>x &#124; 0 = x</code> → <b>OR, 1'lerle kurar</b>, 0'larla korur.
- `x ^ 1 = ~x`, `x ^ 0 = x` → <b>XOR, 1'lerle tersler</b>, 0'larla korur.

Sola 1 kaydırmak 2 ile çarpmak, sağa 1 kaydırmak (işaretsiz sayıda) 2'ye bölmektir: `x << 3` = x × 8, `x >> 4` = x / 16.

### Bit işleçleri ile mantıksal işleçler

| | Bit işleci | Mantıksal işleç |
|---|---|---|
| İşleçler | `&`, <code>&#124;</code>, `~` | `&&`, <code>&#124;&#124;</code>, `!` |
| Ne yapar? | Her bit çiftine ayrı ayrı uygular | Değerin tamamını doğru (≠ 0) / yanlış (= 0) olarak yorumlar |
| Sonuç | Bit deseni | 0 veya 1 |
| Kısa devre | Hayır, iki taraf da hesaplanır | Evet: `a && f()`'de a yanlışsa `f()` çağrılmaz |
| `0x2` ile `0x1` | `0x2 & 0x1` = 0 | `0x2 && 0x1` = 1 |
| `0x2`'nin tersi | `~0x2` = `0xFFFF FFFD` | `!0x2` = 0 |

`&` yerine `&&` yazmak derleyicinin genellikle fark etmediği, ama programın mantığını tamamen değiştiren bir hatadır.

### İşleç önceliği tuzağı

Karşılaştırma işleçleri (`==`, `!=`, `<`...) bit işleçlerinden (`&`, `^`, <code>&#124;</code>) <b>daha önceliklidir</b>:

```c
if (reg & MASK == MASK)       /* aslında: reg & (MASK == MASK)  ->  reg & 1  */
if ((reg & MASK) == MASK)     /* doğru                                       */

x = a << 2 + 1;               /* aslında: a << (2 + 1)  ->  a << 3           */
x = (a << 2) + 1;             /* doğru                                       */
```

<b>Kural:</b> Bit işlemlerini her zaman parantezle. `-Wall` bu tür ifadelerde `-Wparentheses` uyarısı verir ([Lab 4.2](#512-uygulamalı-lab-ve-kodlama-soruları)).

---

## 5.2 Maske ve Dört Temel İşlem

<b>Maske</b> (mask), üzerinde işlem yapılacak bitlerin 1, diğerlerinin 0 olduğu bir sayıdır. Tek bir bit için maske `1u << n`'dir:

| Bit | Maske | Onaltılık |
|---|---|---|
| 0 | `1u << 0` | `0x0000 0001` |
| 3 | `1u << 3` | `0x0000 0008` |
| 12 | `1u << 12` | `0x0000 1000` |
| 31 | `1u << 31` | `0x8000 0000` |
| 4 ve 5 | <code>(1u &lt;&lt; 4) &#124; (1u &lt;&lt; 5)</code> | `0x0000 0030` |

Dört temel işlem bu maskeyle yapılır ve gömülü yazılımın neredeyse her satırında karşına çıkar:

| İşlem | Kalıp | Ne yapar? | [Bölüm 1](01_introduction.md)'deki örnek |
|---|---|---|---|
| <b>SET</b> | <code>reg &#124;= mask;</code> | Maskedeki bitleri 1 yapar, diğerlerine dokunmaz | <code>RCC_AHB1ENR &#124;= (1u &lt;&lt; 3);</code> |
| <b>CLEAR</b> | `reg &= ~mask;` | Maskedeki bitleri 0 yapar, diğerlerine dokunmaz | `GPIOD_MODER &= ~(3u << 24);` |
| <b>TOGGLE</b> | `reg ^= mask;` | Maskedeki bitleri tersler | `GPIOD_ODR ^= (1u << 12);` |
| <b>CHECK</b> | `if (reg & mask)` | Maskedeki bitlerden biri 1 mi? | `if (GPIOA_IDR & (1u << 0))` |

CLEAR'deki `~mask`, maskenin tersidir: hedef bitlerde 0, diğer bütün bitlerde 1. AND ile birleşince 0'lar hedefi temizler, 1'ler geri kalanı korur:

```
 reg          = 1010 1000 0000 0000 0000 0000 0000 0000   (0xA800 0000)
 mask         = 1000 0000 0000 0000 0000 0000 0000 0000   (1u << 31)
 ~mask        = 0111 1111 1111 1111 1111 1111 1111 1111
 reg & ~mask  = 0010 1000 0000 0000 0000 0000 0000 0000   (0x2800 0000)
```

[`bitops_demo.c`](../code/05_bitwise/bitops_demo.c) programı dört işlemi `GPIOA_MODER`'in reset değeriyle başlayan bir değişken üzerinde adım adım uygulayıp her sonucu ikilik olarak yazdırır:

![bitops_demo çıktısı: SET, CLEAR, TOGGLE, CHECK ve MODER5 alanı işlemlerinin ikilik gösterimi](../images/bitwise/01_bitops_demo.png)

```bash
cd ~/Embedded_System/code/05_bitwise
make bitops_demo
./bitops_demo
```

<b>CHECK'in sonucu 0 ya da maskedir, 1 değil.</b> `reg & (1u << 4)` bit kuruluysa 16 döndürür. Bu yüzden şöyle yazmak hatalıdır:

```c
if ((reg & (1u << 4)) == 1)   /* YANLIŞ: hiçbir zaman doğru değil */
if ((reg & (1u << 4)) != 0)   /* doğru */
if ((reg >> 4) & 1u)          /* doğru: sonuç 0 veya 1 */
```

---

## 5.3 Çok Bitli Alanlar: Oku–Değiştir–Yaz

Register'ların çoğu tek bitlerden değil, birkaç bitlik <b>alanlardan</b> (field) oluşur: `GPIOx_MODER`'de her pin için 2 bit, `GPIOx_AFRL`'de 4 bit, `RCC_PLLCFGR`'de 9 bitlik `PLLN`. Bir alana yeni bir değer yazmak iki adımdır:

1. <b>Temizle:</b> Alanın bütün bitlerini 0 yap.
2. <b>Yaz:</b> Yeni değeri alanın yerine kaydırıp OR'la.

```c
/* alan: [hi:lo], genişlik w = hi - lo + 1, maske = ((1u << w) - 1) << lo */
reg = (reg & ~mask) | ((value << lo) & mask);
```

Neden önce temizliyoruz? Çünkü OR sadece 1 yapabilir, 0 yapamaz. `MODER5` (bit 11:10) şu an `11` (analog) iken `10` (AF) yazmak istediğini düşün:

```
 Yanlış: reg |= (2u << 10)
   alan önce 11, OR 10  ->  11   (değişmedi!)

 Doğru:  reg = (reg & ~(3u << 10)) | (2u << 10)
   alan önce 11, temizle -> 00, OR 10 -> 10
```

Değeri yazarken `& mask` ile kırpmak, alana sığmayan bir değerin <b>komşu alanı bozmasını</b> önler: 4 bitlik alana yanlışlıkla 0x1F yazılırsa fazladan bit bir sonraki alana taşar.

### Alan formülleri

| Register | Alan | Genişlik | Pin/numara y için konum | Maske |
|---|---|---|---|---|
| `GPIOx_MODER` | `MODERy` | 2 | `2y` | `3u << (2 * y)` |
| `GPIOx_OSPEEDR`, `PUPDR` | aynı | 2 | `2y` | `3u << (2 * y)` |
| `GPIOx_AFRL` (y = 0–7) | `AFRLy` | 4 | `4y` | `0xFu << (4 * y)` |
| `GPIOx_AFRH` (y = 8–15) | `AFRHy` | 4 | `4(y − 8)` | `0xFu << (4 * (y - 8))` |
| `RCC_PLLCFGR` | `PLLN` | 9 | 6 | `0x1FFu << 6` |

### Ayrılmış bitlerin reset değeri 0 olmayabilir

Okuma-değiştirme-yazmanın bir faydası da ayrılmış bitleri korumasıdır. `RCC_PLLCFGR` bunun öğretici bir örneğidir:

![RM0090 RCC_PLLCFGR: reset değeri 0x2400 3010, bit 31:28 ayrılmış alanı ve "reset değerinde tutulmalı" cümlesi işaretli](../images/bitwise/rm_pllcfgr.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.2 "RCC PLL configuration register (RCC_PLLCFGR)", s. 227</sub>

- ① Reset değeri `0x2400 3010`.
- ② Bit 31:28 ayrılmış (Reserved).
- ③ "Reserved, must be kept at reset value."

Ama `0x2400 3010`'un en üst hanesi `2` = `0010`: ayrılmış <b>bit 29 reset'te 1'dir</b>. Bu register'a doğrudan `0x0740 2A04` gibi bir değer yazan kod bit 29'u sıfırlar ve belgenin kuralını çiğner. Doğru yol mevcut değeri okuyup sadece kendi alanlarını değiştirmektir; sonuç `0x2740 2A04` olur ([Lab 4.3](#512-uygulamalı-lab-ve-kodlama-soruları)). Bu hata çoğu zaman hiçbir belirti vermez; ama ileride aynı yonganın yeni bir revizyonunda o bit bir anlam kazanırsa sahadaki cihaz değişen davranışla karşılaşır.

---

## 5.4 Yardımcı Makrolar ve Adlandırma

Aynı kalıpları her seferinde elle yazmak hem yorucu hem hataya açıktır. Bu yüzden her projede küçük bir bit yardımcıları başlığı bulunur. Kitabın başlığı: [`bitops.h`](../code/05_bitwise/bitops.h).

```c
#define BIT(n)                  (1u << (n))
#define BITS_MASK(hi, lo)       ((~0u >> (31u - (hi))) & (~0u << (lo)))

#define SET_BITS(reg, mask)     ((reg) |= (mask))
#define CLEAR_BITS(reg, mask)   ((reg) &= ~(mask))
#define TOGGLE_BITS(reg, mask)  ((reg) ^= (mask))
#define READ_BITS(reg, mask)    ((reg) & (mask))

#define FIELD_GET(reg, msk, pos)        (((reg) & (msk)) >> (pos))
#define FIELD_PREP(value, msk, pos)     (((uint32_t)(value) << (pos)) & (msk))
#define FIELD_SET(reg, msk, pos, value) \
    ((reg) = ((reg) & ~(msk)) | FIELD_PREP((value), (msk), (pos)))
```

Makrolardaki her argümanın parantez içinde olduğuna dikkat et: `BIT(n + 1)` yazıldığında `1u << (n + 1)` açılır, `1u << n + 1` değil. Makro yazmanın kuralları ve tuzakları [Bölüm 10](10_preprocessor.md)'da. Aynı işlemleri tip denetimli `static inline` fonksiyonlarla da yazabilirsin; ikisinin karşılaştırması da orada.

### CMSIS adlandırması: `_Pos` ve `_Msk`

Arm'ın CMSIS standardı ve ST'nin aygıt başlıkları her alan için iki sabit tanımlar. Kitap boyunca aynı adlandırmayı kullanacağız (kendi `stm32f407xx.h` başlığımız [Bölüm 8](08_structs.md)'de):

```c
#define RCC_PLLCFGR_PLLN_Pos    6u                               /* en düşük bit  */
#define RCC_PLLCFGR_PLLN_Msk    (0x1FFu << RCC_PLLCFGR_PLLN_Pos)  /* 0x0000 7FC0   */
#define RCC_PLLCFGR_PLLSRC      (1u << 22)                       /* tek bitlik alan */

/* Kullanım */
reg = (reg & ~RCC_PLLCFGR_PLLN_Msk) | (168u << RCC_PLLCFGR_PLLN_Pos);
n   = (reg & RCC_PLLCFGR_PLLN_Msk) >> RCC_PLLCFGR_PLLN_Pos;
```

Adlar doğrudan reference manual'daki register ve alan adlarıdır; kodu okuyan kişi belgeyi açıp aynı adı arayabilir. `0x7FC0` gibi "sihirli sayılar" yerine adlı sabitler kullanmak hem okunurluğu hem de hata yakalamayı kolaylaştırır.

### Derleyici bu kalıpları tanır

Bu C kalıpları Cortex-M4'te çoğu zaman <b>tek bir komuta</b> dönüşür ([`bitops_arm.c`](../code/05_bitwise/bitops_arm.c)):

![bitops_arm.c'nin Cortex-M4 için -O2 derlemesi: SET için ORR, CLEAR için BIC, TOGGLE için EOR, CHECK ve alan okuma için UBFX, alan yazma için BFI](../images/bitwise/02_bitops_arm.png)

```bash
make bitops_arm.lst
grep -A2 -E '_bit>|field_' bitops_arm.lst
```

| C kalıbı | Komut | Anlamı |
|---|---|---|
| <code>r &#124; (1u &lt;&lt; 3)</code> | `ORR` | OR |
| `r & ~(1u << 5)` | `BIC` | Bit clear: AND NOT (tersleme ayrıca yapılmaz) |
| `r ^ (1u << 12)` | `EOR` | XOR |
| `(r >> 7) & 1u` | `UBFX` | Unsigned bit field extract |
| <code>(r & ~(0xF &lt;&lt; 8)) &#124; ((v & 0xF) &lt;&lt; 8)</code> | `BFI` | Bit field insert |

`BFI` ve `UBFX`, Armv7-M mimarisiyle (Cortex-M3/M4/M7) gelen alan komutlarıdır:

![PM0214 Bölüm 3.9.1: BFC ve BFI komutlarının sözdizimi ve işleyişi; BFI açıklaması vurgulu](../images/bitwise/pm_bfi.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 3.9.1 "BFC and BFI", s. 139</sub>

"Temizle, kaydır, OR'la" şeklindeki üç adımlı C ifadesi tek bir `BFI R0, R1, #8, #4` komutuna dönüşüyor: R1'in en düşük 4 bitini R0'ın bit 8'inden başlayan alana kopyala. Bu yüzden okunur makrolar yazmak performanstan bir şey kaybettirmez. (Cortex-M0'da bu komutlar yoktur; orada aynı kod birkaç komuta dönüşür.)

---

## 5.5 Kaydırma Tuzakları

Kaydırma işleçleri C'nin tanımsız davranış barındıran köşelerinden biridir. Standardın kuralları:

![C11 standardı 6.5.7: sağ işlenen negatif veya genişliğe eşit/büyükse tanımsız; işaretli sola kaydırmada taşma tanımsız; negatif sayıyı sağa kaydırmak uygulamaya bağlı](../images/bitwise/c11_shift.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.5.7 paragraf 3–5, s. 94–95</sub>

| # | Kural | Örnek | Sonuç |
|---|---|---|---|
| ① | Kaydırma miktarı negatif ya da (terfi etmiş) sol işlenenin genişliğine eşit/büyükse <b>tanımsız</b> | `x << 32` (x 32 bit) | Tanımsız. Cortex-M'de genellikle 0, x86'da genellikle x (işlemci miktarın sadece alt 5 bitini kullanır) |
| ② | İşaretli bir değerin sola kaydırılmış sonucu tipe sığmazsa <b>tanımsız</b> | `1 << 31` | Tanımsız; doğrusu `1u << 31` |
| ③ | Negatif işaretli değeri sağa kaydırmak <b>uygulamaya bağlı</b> | `-16 >> 2` | GCC/Arm: aritmetik kaydırma, −4 |

İki tuzak daha bu kurallardan doğar:

<b>Küçük tipler önce `int`'e terfi eder.</b> `uint8_t b = 0x80;` iken `b << 24` ifadesinde b önce işaretli `int`'e çevrilir; `0x80 << 24` = `0x8000 0000` `int`'e sığmaz ve ② gereği tanımsızdır. Bir byte dizisinden 32 bitlik değer oluştururken bu yüzden önce işaretsiz geniş tipe çeviririz ([4.8](04_data_types.md#48-endianness-byte-sırası)'teki `load_be32`):

```c
uint32_t v = (uint32_t)p[0] << 24;   /* doğru */
uint32_t w = p[0] << 24;             /* p[0] >= 0x80 ise tanımsız */
```

<b>Döndürmede (rotate) 0 kaydırma.</b> `(x << n) | (x >> (32 - n))` kalıbında n = 0 iken `x >> 32` olur ve ① gereği tanımsızdır. Doğru yazım için [5.7](#57-klasik-bit-bulmacaları)'deki `rotate_left`'e bak.

![shifts programı: tanımlı kaydırmaların sonuçları ve UBSan ile derlenmiş sürümün 1 << 31'de durması](../images/bitwise/04_shifts.png)

```bash
make shifts shifts-san
./shifts
./shifts-san
```

> [!TIP]
> Bit işlemlerinde kural basit: <b>işaretsiz tipler kullan</b>, sabitlere `u` ekle, küçük tipleri kaydırmadan önce `uint32_t`'ye çevir. BARR-C:2018 ve MISRA C bit işleçlerinin işaretli tiplerle kullanılmasını yasaklar.

---

## 5.6 Oku–Değiştir–Yaz Atomik Değildir

[1.8](01_introduction.md#18-derle-yükle-çalıştır)'de `RCC_AHB1ENR |= (1u << 3);` satırının üç komuta (oku, değiştir, yaz) dönüştüğünü gördük. Bu üç komutun arasına bir <b>kesme</b> girerse ne olur?

### Hata senaryosu

Ana döngü yeşil LED'i (PD12) yakıyor, bir zamanlayıcı kesmesi de kırmızı LED'i (PD14) yakıyor. İkisi de `GPIOD_ODR |= ...` kullanıyor:

```
 Ana döngü:  GPIOD_ODR |= (1u << 12)           Kesme:  GPIOD_ODR |= (1u << 14)

 ldr  r3, [ODR]     ; r3 = 0x0000
                ---- kesme gelir ---->
                                               ldr  r3, [ODR]   ; 0x0000
                                               orr  r3, #0x4000
                                               str  r3, [ODR]   ; ODR = 0x4000, kırmızı yandı
                <--- kesmeden dönüş ---
 orr  r3, #0x1000   ; r3 = 0x1000  (eski değerden!)
 str  r3, [ODR]     ; ODR = 0x1000  ->  KIRMIZI SÖNDÜ
```

Ana döngü ODR'yi kesmeden <b>önce</b> okudu ve kesmeden <b>sonra</b> eski değerin üzerine yazdı; kesmenin yaptığı değişiklik kayboldu. Bu hata nadiren, rastgele zamanlarda ortaya çıkar ve laboratuvarda yeniden üretmek çok zordur. Bu tür hatalara <b>yarış durumu</b> (race condition) denir.

### Çözüm 1 — Donanımın atomik register'ları: BSRR

ST bu sorunu GPIO için donanımda çözmüştür:

![RM0090 Bölüm 8.3: GPIOx_BSRR'nin amacı, GPIO register'larına atomik oku/değiştir erişimi sağlamak ve okuma ile değiştirme arasında IRQ riskini ortadan kaldırmaktır](../images/bitwise/rm_gpio_atomic.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.3 "GPIO functional description", s. 270</sub>

`BSRR`'ye yazmak için önce okumak gerekmez ([3.5](03_reading_datasheets.md#35-register-açıklamasını-okumak)): 0 yazılan bitler etkisizdir. Tek bir `STR` komutu sadece istenen pini değiştirir; arada kesme girecek "boşluk" yoktur.

### Çözüm 2 — Bit-banding

Cortex-M3/M4'ün bit-banding özelliği SRAM'in ve çevre birimi bölgesinin ilk 1 MB'ındaki <b>her bit için</b> ayrı bir 32 bitlik "takma ad" (alias) adresi tanımlar. Bu adrese 1 yazmak ilgili biti kurar, 0 yazmak temizler; işlem donanım tarafından atomik olarak yapılır:

![PM0214 Bölüm 2.2.5: çevre birimi bit-band bölgesi ve alias bölgesi tablosu, alias adresinin hesap formülü](../images/bitwise/pm_bitband.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.2.5 "Bit-banding", Table 15, s. 32</sub>

![RM0090 Bölüm 2.3.3: SRAM'deki 0x2000 0300 adresinin bit 2'si için alias adresi hesabı örneği](../images/bitwise/rm_bitband_example.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 2.3.3 "Bit banding", s. 69</sub>

`GPIOD_ODR`'nin bit 12'si (PD12) için hesap: çevre birimi bit-band bölgesi `0x4000 0000`'da, alias bölgesi `0x4200 0000`'da başlar. `GPIOD_ODR` = `0x4002 0C14`, yani bölgenin başından ofset `0x0002 0C14`. Her byte 8 bit, her bit alias'ta 4 byte (1 word) yer kapladığı için byte başına 32 byte:

```
alias = 0x4200 0000 + (0x0002 0C14 × 32) + (12 × 4)
      = 0x4200 0000 + 0x0041 8280 + 0x30
      = 0x4241 82B0
```

(Formül "byte ofseti ve byte içindeki bit" ile yazılmıştır; bit 12, `0x0002 0C15` byte'ının 4. bitidir: `0x20C15 × 32 + 4 × 4` aynı sonucu verir.)

### Üç yolu karşılaştırmak

![Üç yolun Cortex-M4 komutları: ODR ile oku-değiştir-yaz üç komut, BSRR ve bit-band tek yazma](../images/bitwise/03_gpio_arm.png)

```bash
grep -A5 '<led_on_' bitops_arm.lst
```

| Yöntem | Kod | Komut | Atomik mi? |
|---|---|---|---|
| ODR oku-değiştir-yaz | <code>GPIOD_ODR &#124;= (1u &lt;&lt; 12);</code> | `LDR` + `ORR` + `STR` | Hayır |
| BSRR | `GPIOD_BSRR = (1u << 12);` | `STR` | Evet |
| Bit-band | `*(volatile uint32_t *)0x424182B0 = 1;` | `STR` | Evet |

Her register'ın BSRR gibi bir karşılığı yoktur. O durumlarda kullanılacak genel çözümler:

- <b>Kesmeleri kısa süre kapatmak</b> (kritik bölge): `__disable_irq(); reg |= m; __enable_irq();` (Bölüm 16).
- <b>Bit-banding</b>: sadece Cortex-M3/M4'te ve sadece ilk 1 MB'lık bölgelerde vardır; Cortex-M0, M7 ve M33'te yoktur.
- <b>LDREX/STREX</b> (özel yükle/sakla) komutlarıyla kilitsiz güncelleme (Bölüm 31).
- Register'a sadece tek bir yerden (ya sadece ana döngüden ya sadece kesmeden) yazacak şekilde tasarım yapmak.

> [!IMPORTANT]
> `volatile` bu sorunu <b>çözmez</b>. `volatile` derleyicinin okuma ve yazmaları silmesini veya birleştirmesini engeller ([Bölüm 6](06_keywords.md)); ama oku-değiştir-yaz yine üç ayrı komuttur. Mülakatlarda "volatile atomikliği garanti eder mi?" sorusunun cevabı <b>hayır</b>dır.

---

## 5.7 Klasik Bit Bulmacaları

Gömülü yazılım mülakatlarının canlı kodlama bölümünde en sık sorulan problemler bit bulmacalarıdır: kısa sürede yazılır, kenar durumları vardır ve adayın bit düşüncesini doğrudan gösterir. Hepsi testleriyle birlikte [`puzzles.c`](../code/05_bitwise/puzzles.c) dosyasında.

### Kurulu bitleri saymak (popcount)

Saf yöntem 32 bitin her birine bakar. <b>Kernighan yöntemi</b> ise `x & (x - 1)` ifadesinin en düşük 1 bitini sildiği gözlemine dayanır; döngü sadece 1 sayısı kadar döner:

```c
unsigned popcount_kernighan(uint32_t x)
{
    unsigned count = 0;
    while (x) {
        x &= x - 1u;           /* en düşük 1'i sil */
        count++;
    }
    return count;
}
```

Neden çalışır? `x - 1`, en düşük 1 bitini 0 yapar ve onun sağındaki bütün 0'ları 1 yapar. AND bu ikisini birleştirince en düşük 1 silinir, geri kalan değişmez:

```
 x       = 0101 1000
 x - 1   = 0101 0111
 x & ... = 0101 0000      (en düşük 1 silindi)
```

Cortex-M4'te bir "popcount" komutu yoktur; GCC'nin `__builtin_popcount()` fonksiyonu bir kütüphane çağrısına (`__popcountsi2`) dönüşür. Çok sık kullanılıyorsa tablo yöntemi ([Lab 4.5](#512-uygulamalı-lab-ve-kodlama-soruları)) daha hızlıdır.

### 2'nin kuvveti mi?

2'nin kuvvetlerinin tek bir 1 biti vardır; o biti silince sıfır kalır. Sıfırı ayrıca dışarıda bırakmak gerekir:

```c
int is_power_of_two(uint32_t x)
{
    return x != 0u && (x & (x - 1u)) == 0u;
}
```

### En düşük kurulu bit

İkiye tümleyende `-x = ~x + 1` olduğu için `x & -x` sadece en düşük 1 bitini bırakır: `0x58 & -0x58` = `0x08`. İşaretsiz tipte `-x` yazmak tanımlıdır ve aynı sonucu verir (2<sup>32</sup> − x).

### Bitleri ters çevirmek

Bit 0 ile bit 31'i, bit 1 ile bit 30'u... yer değiştirmek:

```c
uint32_t reverse_bits(uint32_t x)
{
    uint32_t r = 0;
    for (int i = 0; i < 32; i++) {
        r = (r << 1) | (x & 1u);   /* x'in en düşük bitini r'nin sağına it */
        x >>= 1;
    }
    return r;
}
```

GCC bu döngüyü tanımaz; ama Cortex-M3/M4/M7'de bu işi yapan tek bir komut vardır: <b>`RBIT`</b> ([4.8](04_data_types.md#48-endianness-byte-sırası)'teki PM0214 alıntısının son satırı). Kitabın kodu ARM için derlendiğinde inline assembly ile bu komutu kullanır (CMSIS'te `__RBIT()`; inline assembly Bölüm 10'da):

```c
#if defined(__arm__)
    uint32_t r;
    __asm__("rbit %0, %1" : "=r"(r) : "r"(x));
    return r;
#endif
```

### Döndürme, eşlik, en yüksek bit

```c
uint32_t rotate_left(uint32_t x, unsigned n)
{
    n &= 31u;                                    /* n = 0 iken x >> 32 olmasın */
    return (x << n) | (x >> ((32u - n) & 31u));
}

unsigned parity(uint32_t x)                      /* 1 sayısı tek mi? */
{
    x ^= x >> 16;  x ^= x >> 8;  x ^= x >> 4;  x ^= x >> 2;  x ^= x >> 1;
    return x & 1u;
}

int highest_set_bit(uint32_t x)                  /* log2 tabanı, x = 0 için -1 */
{
    return (x == 0u) ? -1 : 31 - __builtin_clz(x);
}
```

`parity`, her adımda 32 biti ikiye katlayıp XOR'lar; sonunda bütün bitlerin XOR'u (yani 1 sayısının tek/çift olduğu) bit 0'da kalır. UART'ın parite biti (Bölüm 22) tam olarak budur. `__builtin_clz` baştaki sıfırları sayar (count leading zeros); `x = 0` için tanımsız olduğu için bu durum ayrıca kontrol edilir.

![puzzles programının çıktısı: bütün bulmacaların sonuçları ve testlerin geçmesi](../images/bitwise/05_puzzles.png)

```bash
make puzzles
./puzzles
```

![Bulmacaların Cortex-M4 komutları: RBIT, CLZ, ROR, NEG + AND](../images/bitwise/06_puzzles_arm.png)

```bash
make puzzles_arm.lst
```

| Bulmaca | Fikir | Karmaşıklık | Cortex-M4 |
|---|---|---|---|
| popcount | `x &= x - 1` | 1 sayısı kadar tur | Kütüphane çağrısı |
| 2'nin kuvveti | `x && !(x & (x - 1))` | O(1) | `SUBS` + `ANDS` |
| En düşük bit | `x & -x` | O(1) | `NEGS` + `ANDS` |
| Bit ters çevirme | Döngü veya tablo | 32 tur | `RBIT` |
| En yüksek bit | `31 - clz(x)` | O(1) | `CLZ` |
| Döndürme | İki kaydırma + OR | O(1) | `ROR` |
| Eşlik | XOR katlama | 5 adım | `EOR` + kaydırmalı işlenen |

---

## 5.8 Özet

- AND 0'larla temizler, OR 1'lerle kurar, XOR 1'lerle tersler. Bit işlemlerini her zaman işaretsiz tiplerle ve parantezle yaz.
- Dört kalıp: SET <code>&#124;=</code>, CLEAR `&= ~`, TOGGLE `^=`, CHECK `&`. CHECK'in sonucu 0 veya maskedir.
- Çok bitli alan: önce temizle, sonra kaydırılmış ve maskelenmiş değeri OR'la. Ayrılmış bitleri korumak için okuma-değiştirme-yazma kullan; reset değerleri 0 olmayabilir (`RCC_PLLCFGR` bit 29).
- `_Pos`/`_Msk` adlandırması belgeyle birebir eşleşir; derleyici kalıpları `BIC`, `BFI`, `UBFX` gibi tek komutlara çevirir.
- `x << 32`, `1 << 31`, küçük tipin taşacak kadar sola kaydırılması tanımsızdır; negatif sayıyı sağa kaydırmak uygulamaya bağlıdır.
- Oku-değiştir-yaz atomik değildir; kesmelerle yarış durumu oluşturur. Çözümler: BSRR gibi set/reset register'ları, bit-banding, kritik bölge, LDREX/STREX. `volatile` atomiklik sağlamaz.
- Bulmacaların anahtarı: `x & (x - 1)` en düşük 1'i siler, `x & -x` en düşük 1'i bırakır.

| Akılda kalsın | |
|---|---|
| n. biti kur | <code>r &#124;= 1u &lt;&lt; n</code> |
| n. biti temizle | `r &= ~(1u << n)` |
| n. biti tersle | `r ^= 1u << n` |
| n. bit kurulu mu | `(r >> n) & 1u` |
| [hi:lo] maskesi | `((1u << (hi - lo + 1)) - 1) << lo` (genişlik < 32) |
| Alana yaz | <code>r = (r & ~msk) &#124; ((v &lt;&lt; pos) & msk)</code> |
| Bit-band alias (çevre birimi) | `0x4200 0000 + ofset × 32 + bit × 4` |

---

## 5.9 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Bir alana yazılan değer "tutmuyor" | Alan temizlenmeden OR'landı; eski 1'ler kaldı | Önce `&= ~mask`, sonra OR |
| Bir alana yazınca komşu pin/alan bozuluyor | Değer alana sığmadı ve maskelenmedi; ya da `=` ile bütün register yazıldı | `(v << pos) & msk`; oku-değiştir-yaz |
| `if (reg & MASK == MASK)` hiç doğru olmuyor | `==` önceliği `&`'den yüksek | <code>if ((reg & MASK) == MASK)</code>; `-Wparentheses` uyarısını oku |
| Bit kontrolü `== 1` ile hep yanlış | `reg & (1u << n)` sonucu 0 veya 2<sup>n</sup> | `!= 0` veya `(reg >> n) & 1u` |
| 31. bitle çalışan kod derleyiciye göre farklı davranıyor | `1 << 31` işaretli taşma | `1u << 31` |
| Byte dizisinden 32 bit oluşturunca negatif/çöp değer | `p[0] << 24` int'e terfi edip taşıyor | `(uint32_t)p[0] << 24` |
| Döndürme fonksiyonu n = 0'da yanlış sonuç | `x >> 32` tanımsız | Kaydırma miktarını `& 31` ile sınırla |
| Bir LED ara sıra, rastgele sönüyor | Ana döngü ve kesme aynı register'a oku-değiştir-yaz yapıyor | BSRR, bit-band veya kritik bölge |

---

## 5.10 Mini Proje

### Gereksinim

Bir register değerini reference manual'daki alanlarına ayırıp her alanın değerini ve anlamını yazan <b>`regdecode`</b> komut satırı aracını yaz:

```bash
./regdecode RCC_PLLCFGR 0x24003010
```

Hata ayıklarken GDB'den okuduğun bir register değerini (`x/wx` ile, [3.14](03_reading_datasheets.md#314-mini-proje)) bu araçla anında çözebileceksin. Yeni bir register eklemek <b>kodu değiştirmeden</b>, sadece bir tabloya satır ekleyerek yapılabilmeli.

### Tasarım

Bilgiyi koddan ayırmak: her register bir alan listesidir, her alan bir ad, bit aralığı ve (varsa) değer adlarından oluşur. Bu yaklaşıma <b>tablo güdümlü</b> (table-driven) tasarım denir ve gömülü yazılımda çok kullanılır (komut yorumlayıcılar, durum makineleri, register tanımları):

```c
struct field {
    const char *name;
    unsigned hi, lo;                 /* bit aralığı [hi:lo] */
    const char *const *values;       /* değer adları; NULL ise sayı olarak yaz */
    unsigned nvalues;
};

static const char *const pllsrc_values[] = { "HSI", "HSE" };
static const char *const pllp_values[]   = { "/2", "/4", "/6", "/8" };
static const struct field pllcfgr_fields[] = {
    { "PLLQ",   27, 24, NULL, 0 },
    { "PLLSRC", 22, 22, pllsrc_values, 2 },
    { "PLLP",   17, 16, pllp_values, 4 },
    { "PLLN",   14,  6, NULL, 0 },
    { "PLLM",    5,  0, NULL, 0 },
};
```

`GPIOx_MODER` gibi her pin için aynı alanın tekrarlandığı register'lar için `repeat` alanı kullanılır: 16 pin × 2 bit. (`struct` ve diziler [Bölüm 7](07_pointers.md) ve 8'de ayrıntılı anlatılıyor; burada sadece veri tutmak için kullanılıyorlar.)

### Kod

Bölümün kodu: [`code/05_bitwise/regdecode/regdecode.c`](../code/05_bitwise/regdecode/regdecode.c). İşin kalbi tek bir fonksiyon:

```c
static uint32_t extract(uint32_t value, unsigned hi, unsigned lo)
{
    unsigned width = hi - lo + 1u;
    uint32_t mask = (width == 32u) ? 0xFFFFFFFFu : ((1u << width) - 1u);
    return (value >> lo) & mask;
}
```

32 bitlik alan özel durumu yine `1u << 32`'nin tanımsız olmasından ([5.5](#55-kaydırma-tuzakları)).

### Test

![regdecode çıktısı: RCC_PLLCFGR'nin reset değeri ve 168 MHz değeri, USART_SR'nin reset değeri](../images/bitwise/07_regdecode.png)

```bash
cd ~/Embedded_System/code/05_bitwise/regdecode
make
./regdecode RCC_PLLCFGR 0x24003010
./regdecode RCC_PLLCFGR 0x27402A04
./regdecode USART_SR 0xC0
```

Sonuçları belgeyle karşılaştır:

- Reset değeri: PLL girişi HSI (16 MHz), M = 16 → 1 MHz, N = 192 → 192 MHz VCO, P = 2 → 96 MHz.
- `0x2740 2A04`: HSE (8 MHz), M = 4, N = 168, P = 2, Q = 7 → Bölüm 14'te kuracağımız 168 MHz ayarı ([Lab 4.3](#512-uygulamalı-lab-ve-kodlama-soruları)).
- `USART_SR` reset değeri `0xC0`: TXE ve TC 1, yani gönderme tamponu boş ve iletim tamamlanmış durumda.

![regdecode ile GPIOA_MODER reset değerinin pin pin çözülmesi](../images/bitwise/08_regdecode_moder.png)

<b>Genişletme:</b> `GPIOx_AFRL` ve `RCC_CFGR` register'larını tabloya ekle. Bölüm 3'te öğrendiğin erişim tiplerini (`rw`, `rc_w1`...) de alan tanımına ekleyip çıktıda göster.

---

## 5.11 Teorik Değerlendirme Soruları

1. `0x5A & 0x0F`, <code>0x5A &#124; 0x0F</code>, `0x5A ^ 0x0F` ve `~0x5A` (32 bit) sonuçları nedir?
2. `x & 0`, <code>x &#124; 0</code>, `x ^ x`, `x ^ 0` ifadeleri neye eşittir?
3. `flags & 0x04` ile `flags && 0x04` arasındaki fark nedir? `flags = 0x03` için her birinin sonucu nedir?
4. `reg &= ~(1u << 7);` satırı adım adım ne yapar? `~` olmasaydı ne olurdu?
5. Çok bitli bir alana yazmadan önce neden alanı temizlemek gerekir? Bir örnekle göster.
6. `GPIOB_AFRH` register'ında PB9'un alanı hangi bitlerdir? AF4 yazmak için maske ve değer nedir?
7. `RCC_PLLCFGR`'nin reset değeri `0x2400 3010` iken bu register'a `0x0740 2A04` yazmanın sakıncası nedir?
8. `if ((reg & (1u << 5)) == 1)` neden hatalıdır?
9. `1 << 31`, `1u << 32` ve `(uint8_t)0x80 << 24` ifadelerinden hangileri tanımsızdır? Neden?
10. Oku-değiştir-yaz neden atomik değildir? Bir kesmeyle nasıl bir hata oluşur?
11. STM32F4'te bir GPIO pinini atomik olarak 1 yapmanın iki yolu nedir?
12. `GPIOA_ODR`'nin (`0x4002 0014`) bit 5'i için bit-band alias adresini hesapla.
13. `x & (x - 1)` ve `x & -x` ne yapar? `x = 0x68` için sonuçları nedir?

### Cevap Anahtarı

1. `0x5A` = `0101 1010`, `0x0F` = `0000 1111`. AND = `0x0A`, OR = `0x5F`, XOR = `0x55`, `~0x5A` = `0xFFFF FFA5`.
2. 0, x, 0, x.
3. `&` bit bit AND'dir: `0x03 & 0x04` = 0. `&&` mantıksal VE'dir: iki taraf da sıfırdan farklı olduğu için 1.
4. `1u << 7` = `0x80` maskesini oluşturur, `~` ile `0xFFFF FF7F` yapar (bit 7 hariç hepsi 1), AND ile bit 7'yi temizleyip diğerlerini korur. `~` olmasaydı `reg &= 0x80` bit 7 dışındaki bütün bitleri silerdi.
5. OR sadece 1 yapabilir. Alan `11` iken `10` yazmak için OR'larsan sonuç `11` kalır; önce temizleyince `00 | 10` = `10` olur.
6. PB9 `AFRH`'nin `AFRH1` alanıdır (9 − 8 = 1): bit 7:4. Maske `0xF << 4` = `0xF0`, değer `4 << 4` = `0x40`. `AFRH = (AFRH & ~0xF0u) | 0x40u;`
7. Reset değerinde ayrılmış bit 29 = 1'dir; `0x0740 2A04` bu biti 0 yapar ve "reset değerinde tutulmalı" kuralını çiğner. Doğrusu oku-değiştir-yaz: `0x2740 2A04`.
8. `reg & (1u << 5)` bit kuruluysa 32 döndürür, 1 değil; koşul hiç doğru olmaz.
9. Üçü de tanımsızdır: `1 << 31` işaretli `int`'te taşar; `1u << 32` genişliğe eşit kaydırmadır; `(uint8_t)0x80 << 24` önce `int`'e terfi eder ve `0x8000 0000` `int`'e sığmaz.
10. Derleyici onu okuma, değiştirme ve yazma için üç ayrı komuta çevirir. Okuma ile yazma arasında gelen bir kesme aynı register'ı değiştirirse, ana kod eski okunan değerin üzerine yazar ve kesmenin değişikliği kaybolur.
11. `GPIOx_BSRR`'nin BSy bitine 1 yazmak ve ODR bitinin bit-band alias adresine 1 yazmak.
12. Ofset `0x0002 0014`. `0x4200 0000 + 0x2 0014 × 32 + 5 × 4` = `0x4200 0000 + 0x40 0280 + 0x14` = `0x4240 0294`.
13. `x & (x - 1)` en düşük 1 bitini siler; `x & -x` sadece en düşük 1 bitini bırakır. `0x68` = `0110 1000`: `0x68 & 0x67` = `0x60`; `0x68 & -0x68` = `0x08`.

---

## 5.12 Uygulamalı Lab ve Kodlama Soruları

Çözümler: [`code/05_bitwise/lab/`](../code/05_bitwise/lab/). `make` hepsini derler, `make test` testli çözümleri çalıştırır.

<b>Lab 4.1 — Kâğıt üzerinde.</b> `reg = 0x0000 F0F0` iken her satırın sonucunu (birbirinden bağımsız olarak) onaltılık yaz.

```c
reg |= (1u << 0) | (1u << 31);           /* (a) */
reg &= ~0x00F0u;                         /* (b) */
reg ^= 0xFFFFu;                          /* (c) */
reg = (reg & ~(0xFu << 8)) | (0x5u << 8);/* (d) */
(reg >> 12) & 0xFu;                      /* (e) okunan değer */
```

<b>Çözüm:</b> (a) `0x8000 F0F1`, (b) `0x0000 F000`, (c) `0x0000 0F0F`, (d) `0x0000 F5F0`, (e) `0xF`.

<b>Lab 4.2 — Maskeleme hatalarını düzelt.</b> [`mask_bugs.c`](../code/05_bitwise/lab/mask_bugs.c)'deki beş yardımcı fonksiyonun hepsi testten geçemiyor. Derleyici uyarısını ve test çıktısını kullanarak hataları bul.

```c
uint32_t clear_bit(uint32_t reg, unsigned n)      /* (A) n. biti temizle */
{
    return reg | ~(1u << n);
}

uint32_t write_field(uint32_t reg, uint32_t v)    /* (B) bit 11:8'e v yaz */
{
    return reg | (v << 8);
}

int bit4_is_set(uint32_t reg)                     /* (C) bit 4 kurulu mu? */
{
    return (reg & 1u << 4 == 1u << 4);
}

int bit_is_set(uint32_t reg, unsigned n)          /* (D) 0 veya 1 döndürmeli */
{
    return (reg & (1u << n)) == 1u;
}

uint32_t toggle_bit(uint32_t reg, unsigned n)     /* (E) n. biti tersle */
{
    return reg & ~(1u << n);
}
```

![mask_bugs: -Wparentheses uyarısı ve beş testin de başarısız olması](../images/bitwise/09_lab_mask.png)

<b>Çözüm</b> ([`mask_fixed.c`](../code/05_bitwise/lab/mask_fixed.c)):

- (A) Temizlemek AND ister: `reg & ~(1u << n)`.
- (B) Alan önce temizlenmeli ve değer maskelenmeli: <code>(reg & ~(0xFu &lt;&lt; 8)) &#124; ((v & 0xFu) &lt;&lt; 8)</code>.
- (C) `==` önce hesaplanır: `1u << 4 == 1u << 4` = 1, ifade `reg & 1` olur. Doğrusu `(reg & (1u << 4)) != 0`.
- (D) Sonuç 0 veya 2<sup>n</sup>'dir: `(reg >> n) & 1u`.
- (E) Terslemek XOR'dur: `reg ^ (1u << n)`.

<b>Lab 4.3 — `RCC_PLLCFGR` makroları.</b> [5.3](#53-çok-bitli-alanlar-okudeğiştiryaz)'teki register açıklamasını kullanarak `PLLM`, `PLLN`, `PLLP`, `PLLSRC`, `PLLQ` için `_Pos`/`_Msk` makrolarını yaz. Ardından:

1. Mevcut register değerini, M, N, P, Q ve kaynak bilgisini alıp yeni değeri döndüren `pllcfgr_make()` fonksiyonunu yaz. `PLLP` alanının kodlamasına dikkat et (00 = /2, 01 = /4...). Ayrılmış bitler korunmalı.
2. Register değerinden VCO giriş, VCO, sistem ve USB frekanslarını hesaplayan `pllcfgr_decode()` fonksiyonunu yaz.
3. HSE = 8 MHz ile 168 MHz sistem saati ve 48 MHz USB saati veren değerleri bul. VCO girişi 1–2 MHz, VCO 100–432 MHz aralığında olmalı.

<b>Çözüm</b> ([`pllcfgr.c`](../code/05_bitwise/lab/pllcfgr.c)): M = 4 (8 / 4 = 2 MHz, ST'nin önerdiği değer), N = 168 (VCO 336 MHz), P = 2 (168 MHz), Q = 7 (48 MHz).

```c
reg |= ((uint32_t)(p / 2u - 1u) << RCC_PLLCFGR_PLLP_Pos) & RCC_PLLCFGR_PLLP_Msk;  /* 2,4,6,8 -> 0..3 */
```

![pllcfgr programının çıktısı: reset değerinden ve 168 MHz değerinden hesaplanan frekanslar](../images/bitwise/10_lab_pllcfgr.png)

Hesapta önce bölüp (`in / m`, 2 MHz) sonra çarpmak (`× n`) 32 bitlik taşmayı önler: 8 000 000 × 168 = 1,3 milyar, sığar ama sınırda; 16 MHz × 432 sığmaz.

<b>Lab 4.4 — Genel alan fonksiyonları.</b> Herhangi bir `[hi:lo]` aralığı için `bits_mask()`, `field_extract()` ve `field_insert()` fonksiyonlarını yaz. Tek bitlik (`[5:5]`), tam genişlikli (`[31:0]`) alanlarda ve alana sığmayan değerlerde doğru çalışmalı.

<b>Çözüm</b> ([`fields.c`](../code/05_bitwise/lab/fields.c)):

```c
uint32_t bits_mask(unsigned hi, unsigned lo)
{
    unsigned width = hi - lo + 1u;
    uint32_t ones = (width >= 32u) ? 0xFFFFFFFFu : ((1u << width) - 1u);
    return ones << lo;
}
```

<b>Lab 4.5 — Tablo ile hızlandırma.</b> 16 elemanlı (nibble) tablolarla `popcount` ve `reverse_byte` fonksiyonlarını yaz; `reverse_byte` ile 32 bitlik ters çevirme yap. Tablo yöntemiyle döngü yöntemini bellek ve hız açısından karşılaştır.

<b>Çözüm</b> ([`lookup.c`](../code/05_bitwise/lab/lookup.c)): 16 byte'lık tablo her nibble'ı tek erişimle işler; 32 bit için popcount en çok 8, ters çevirme 8 tablo erişimi gerektirir. 256 elemanlı tablo erişim sayısını yarıya indirir ama 256 byte Flash harcar. Cortex-M4'te ters çevirme için `RBIT` her ikisinden de iyidir; tablo yöntemi Cortex-M0 gibi bu komutun olmadığı çekirdeklerde anlamlıdır.

---

## 5.13 Mülakat Soruları ve Cevapları

<b>S1. (Canlı kodlama) Bir değişkenin n. bitini kuran, temizleyen, tersleyen ve kontrol eden makroları yaz.</b>

<b>İdeal cevap:</b>

```c
#define BIT_SET(x, n)     ((x) |=  (1u << (n)))
#define BIT_CLEAR(x, n)   ((x) &= ~(1u << (n)))
#define BIT_TOGGLE(x, n)  ((x) ^=  (1u << (n)))
#define BIT_CHECK(x, n)   (((x) >> (n)) & 1u)
```

Konuşarak: "`1u` kullanıyorum ki n = 31'de işaretli taşma olmasın. Argümanları parantez içine alıyorum ki `BIT_SET(a, i + 1)` doğru açılsın. CHECK'i sağa kaydırıp 1 ile maskeliyorum, böylece sonuç her zaman 0 veya 1 oluyor."

<b>Sık yapılan hatalar:</b> `1 << n` (işaretli), parantezsiz argümanlar, CHECK'te `& (1 << n)` sonucunu 1 ile karşılaştırmak.

---

<b>S2. (Canlı kodlama) 32 bitlik bir sayıdaki 1 bitlerini sayan fonksiyonu yaz. Karmaşıklığı nedir? Daha hızlısı?</b>

<b>İdeal cevap:</b> Önce saf yöntem (32 tur), sonra Kernighan yöntemi:

```c
unsigned count_set_bits(uint32_t x)
{
    unsigned count = 0;
    while (x) {
        x &= x - 1u;    /* her turda en düşük 1 silinir */
        count++;
    }
    return count;
}
```

Tur sayısı 1 bitlerinin sayısı kadardır (en kötü 32). Daha hızlı seçenekler: 16 veya 256 elemanlı tablo, paralel toplama ("SWAR": `x - ((x >> 1) & 0x55555555)`...), donanım komutu olan işlemcilerde `__builtin_popcount` (Cortex-M4'te yok, kütüphane çağrısı). Seçim bellek/hız ödünleşimine bağlıdır.

<b>Mülakatçı neyi ölçüyor?</b> `x & (x - 1)`'i bilip bilmediğini ve alternatifleri ödünleşimleriyle tartışabilmeni.

---

<b>S3. Bir sayının 2'nin kuvveti olup olmadığını tek satırda kontrol et.</b>

<b>İdeal cevap:</b> `return x && !(x & (x - 1));` 2'nin kuvvetlerinin tek bir 1 biti vardır; `x - 1` o biti siler ve sağındakileri 1 yapar, AND sıfır verir. `x = 0` ayrıca dışarıda bırakılır; aksi halde 0 yanlışlıkla 2'nin kuvveti sayılır.

<b>Sık yapılan hata:</b> 0 durumunu unutmak. Mülakatçı bunu özellikle sorar.

---

<b>S4. (Canlı kodlama) 32 bitlik bir sayının bitlerini ters çevir.</b>

<b>İdeal cevap:</b> Döngü yöntemi ([5.7](#57-klasik-bit-bulmacaları)). Ardından iyileştirmeleri söylemek: "Böl ve yönet" yöntemi 5 adımda yapar (`x = ((x >> 1) & 0x55555555) | ((x & 0x55555555) << 1)`, sonra 2'şer, 4'er, 8'er, 16'şar bit takası); tablo yöntemi byte başına bir erişim; Cortex-M3/M4/M7'de tek `RBIT` komutu (CMSIS `__RBIT()`).

---

<b>S5. (Canlı kodlama) Bir register'ın bit 11:8 alanına 5 değerini yaz; diğer bitlere dokunma.</b>

<b>İdeal cevap:</b>

```c
reg = (reg & ~(0xFu << 8)) | ((5u & 0xFu) << 8);
```

"Önce maskeyi oluşturuyorum (`0xF << 8` = `0xF00`), tersiyle AND'leyip alanı temizliyorum, sonra değeri yerine kaydırıp OR'luyorum. Değeri de maskeliyorum ki yanlış bir değer komşu alana taşmasın. Bu register bir donanım register'ıysa `volatile` ile erişiyorum ve kesmelerle paylaşılıyorsa bu satırı kritik bölgeye alıyorum."

<b>Ek puan:</b> Cortex-M4'te derleyicinin bunu tek `BFI` komutuna çevirdiğini bilmek.

---

<b>S6. `GPIOD->ODR |= (1 << 12);` satırında ne sorun olabilir? Nasıl düzeltirsin?</b>

<b>İdeal cevap:</b> İki sorun var. Birincisi `1 << 12` işaretlidir; 12 için zararsız ama 31 için tanımsız olurdu, `1u` kullanırım. İkincisi, satır oku-değiştir-yaz'dır, atomik değildir: aynı porta bir kesme de yazıyorsa okumayla yazma arasındaki değişiklik kaybolur. STM32'de `GPIOD->BSRR = (1u << 12);` tek yazmayla atomik olarak kurar, `BSRR = (1u << (12 + 16))` temizler. Genel register'larda kritik bölge, Cortex-M3/M4'te bit-banding veya LDREX/STREX kullanılır. `volatile` bu sorunu çözmez.

<b>Mülakatçı neyi ölçüyor?</b> Eşzamanlılık bilincini. Bu soru "volatile atomik midir?" sorusuna köprüdür.

---

<b>S7. `x & (x - 1)` ve `x & -x` ne işe yarar?</b>

<b>İdeal cevap:</b> `x & (x - 1)` en düşük 1 bitini siler (popcount, 2'nin kuvveti kontrolü). `x & -x` sadece en düşük 1 bitini bırakır (bir bayrak kümesinden en düşük öncelikli/en düşük numaralı bayrağı seçmek, Fenwick ağaçları). İkisi de ikiye tümleyen gösterimin sonucudur.

---

<b>S8. Geçici değişken kullanmadan iki değişkenin değerini değiştir. Gerçek kodda bunu kullanır mısın?</b>

<b>İdeal cevap:</b>

```c
a ^= b;
b ^= a;
a ^= b;
```

Ama kullanmam: `a` ve `b` aynı bellek konumunu gösteriyorsa (ör. `swap(&x, &x)`) değer sıfırlanır; ayrıca üç bağımlı işlem modern işlemcilerde geçici değişkenli takastan (derleyicinin register'larla yaptığı) daha yavaştır ve okunurluğu düşürür. Bu bir bilgi sorusudur, iyi bir pratik değil.

<b>Mülakatçı neyi ölçüyor?</b> Hileyi bilmenin yanında, hilenin neden kullanılmaması gerektiğini söyleyebilmeni.

---

<b>S9. Register erişimi için bit-field struct mı kullanırsın, maske makroları mı?</b>

<b>İdeal cevap:</b> Maske makroları. Bit-field'ların bellekteki sırası, hizalaması ve erişim genişliği C standardında derleyiciye bırakılmıştır; derleyiciden derleyiciye değişebilir. Ayrıca her bit-field ataması derleyicinin ürettiği bir oku-değiştir-yaz'dır ve birden fazla alanı tek yazmada değiştirmek (bazı register'lar bunu gerektirir) mümkün olmaz. CMSIS ve ST başlıkları da bu yüzden struct + `_Pos`/`_Msk` makrosu kullanır. Bit-field'ları sadece taşınabilirliğin önemli olmadığı, yazılım içi veri yapılarında kullanırım (ayrıntısı [Bölüm 8](08_structs.md)).

---

<b>S10. Bir sayının tek mi çift mi olduğunu, 8'e bölümünü ve 8'e göre kalanını bit işlemleriyle bul.</b>

<b>İdeal cevap:</b> Tek/çift: `x & 1u`. 8'e bölüm: `x >> 3`. Kalan: `x & 7u`. Bunlar sadece <b>işaretsiz</b> sayılar ve 2'nin kuvvetleri için geçerlidir; negatif işaretli sayılarda `-7 >> 3` = −1 iken `-7 / 8` = 0 ve `-7 & 7` = 1 iken `-7 % 8` = −7'dir. Modern derleyiciler `x / 8`'i zaten kaydırmaya çevirir; okunur olan `/` ve `%`'yi yazmak, işaretli sayılarda doğru sonucu da garanti eder. Ring buffer'larda (Bölüm 23) boyutu 2'nin kuvveti seçip `index & (SIZE - 1)` kullanmak bu yüzden yaygındır.

---

<b>S11. `1 << 32` ne verir?</b>

<b>İdeal cevap:</b> Tanımsız davranıştır: kaydırma miktarı tipin genişliğine eşit veya büyük olamaz (C11 §6.5.7p3). Pratikte x86 kaydırma miktarının sadece alt 5 bitini kullandığı için 1 verebilir, ARM'da 0; derleyici ise sabit ifadelerde başka bir şey yapabilir. Ayrıca `1` işaretli olduğu için `1 << 31` de tanımsızdır. Tam genişlikli maske gerekiyorsa `~0u` veya `0xFFFFFFFFu` yazarım.

---

<b>S12. (Canlı kodlama) Bir byte'ın iki nibble'ını yer değiştir. Bir sayının en yüksek kurulu bitini bul.</b>

<b>İdeal cevap:</b>

```c
uint8_t swap_nibbles(uint8_t b) { return (uint8_t)((b << 4) | (b >> 4)); }

int highest_set_bit(uint32_t x)
{
    if (x == 0u) return -1;
    int n = 0;
    while (x >>= 1) n++;       /* ya da: 31 - __builtin_clz(x) -> tek CLZ komutu */
    return n;
}
```

`swap_nibbles`'ta `b << 4` int'e terfi eder ve `0xAB0` olur; `uint8_t`'ye dönüşte üst bitler atılır. `__builtin_clz(0)` tanımsız olduğu için sıfır ayrıca ele alınır.

---

## 5.14 Kaynakça

<b>Standartlar ve belgeler</b>

- ISO/IEC 9899:2011 (C11), taslak N1570. §6.5.7 (kaydırma işleçleri), §6.5.10–6.5.12 (bit işleçleri), §6.5.3.3 (`~`), §6.5.13–14 (mantıksal işleçler).
- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.2.5 (bit-banding), 3.5.4 (CLZ), 3.5.8 (RBIT), 3.9 (BFC, BFI, SBFX, UBFX).
- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 2.3.3 (bit banding), 7.3.2 (`RCC_PLLCFGR`), 8.3 ve 8.4.7 (`GPIOx_BSRR`).
- Arm, [CMSIS-Core (Cortex-M)](https://arm-software.github.io/CMSIS_6/latest/Core/index.html): `_Pos`/`_Msk` adlandırması, `__RBIT()`, `__CLZ()` gibi komut fonksiyonları.
- MISRA C:2023, Rule 10.1 (bit işleçleri işaretli işlenenlerle kullanılmamalı), Rule 12.2 (kaydırma miktarı sınırları).
- Michael Barr, <i>Embedded C Coding Standard (BARR-C:2018)</i>, Bölüm 5.3 (işaretli/işaretsiz) ve 6.x (bit işlemleri).

<b>Kitaplar ve makaleler</b>

- Henry S. Warren Jr., <i>Hacker's Delight</i>, 2. baskı, Addison-Wesley, 2012. Bölüm 2 (temel bit işlemleri), Bölüm 5 (bit sayma), Bölüm 7 (bit ters çevirme). Bit bulmacalarının ana kaynağı.
- Sean Eron Anderson, ["Bit Twiddling Hacks"](https://graphics.stanford.edu/~seander/bithacks.html), Stanford Üniversitesi.
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı. Bölüm 6.7 (bit-band işlemleri), Bölüm 5 (komut seti).
- Nigel Jones, ["Efficient C Code for 8-bit Microcontrollers"](https://barrgroup.com/) ve ["A 'C' Test: The 0x10 Best Questions"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/) (soru 7: bit kurma/temizleme).
- Embedded Artistry, ["Bitwise Operations in C"](https://embeddedartistry.com/) yazıları.

---

[← Bölüm 4: Veri Tipleri, Sayı Sistemleri ve Bellekte Gösterim](04_data_types.md) · [İçindekiler](README.md) · [Bölüm 6: `volatile`, `const`, `static`, `extern`: Anahtar Kelimeler ve Bellek →](06_keywords.md)
