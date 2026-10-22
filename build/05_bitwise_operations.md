<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 5 — Bit Düzeyinde İşlemler

> <b>Bu bölümde:</b>
> - C'nin altı bit işlecini (`&`, `|`, `^`, `~`, `<<`, `>>`) öğreneceksin.
> - Register'larda bir biti kurmak, temizlemek, terslemek ve okumak için dört temel kalıbı (SET, CLEAR, TOGGLE, CHECK) yazacaksın.
> - Çok bitli alanları (MODER, AFR) diğer bitlere dokunmadan değiştireceksin.
> - Kaydırmanın tuzaklarını ve oku-değiştir-yaz'ın neden atomik olmadığını öğreneceksin.
> - Mülakatların klasik bit bulmacalarını çözeceksin.
>
> <b>Ön koşul:</b> [Bölüm 4](04_data_types.md) — onaltılık sayılar, işaretsiz tipler ve tamsayı terfisi.

---

## 5.1 Bit İşleçleri

C'de bit düzeyinde çalışan altı işleç vardır. Küçük tipler önce `int`'e terfi ettiği için ([4.6](04_data_types.md#46-tamsayı-terfisi-gizli-dönüşümler)) register işlerinde <b>her zaman işaretsiz tiplerle</b> çalışılır.

| İşleç | Adı | Kural | `a = 0b1100`, `b = 0b1010` |
|---|---|---|---|
| `a & b` | VE (AND) | İkisi de 1 ise 1 | `0b1000` |
| <code>a &#124; b</code> | VEYA (OR) | En az biri 1 ise 1 | `0b1110` |
| `a ^ b` | ÖZEL VEYA (XOR) | Farklıysa 1 | `0b0110` |
| `~a` | DEĞİL (NOT) | Her biti tersle | `0b...11110011` (32 bit) |
| `a << n` | Sola kaydırma | Bitleri n sola it, sağdan 0 gir | `a << 1` = `0b11000` |
| `a >> n` | Sağa kaydırma | Bitleri n sağa it | `a >> 2` = `0b0011` |

Üç işlecin "kişiliği" register işlerinin temelidir:

- <b>AND, 0'larla temizler</b>, 1'lerle korur: `x & 0 = 0`, `x & 1 = x`.
- <b>OR, 1'lerle kurar</b>, 0'larla korur: <code>x &#124; 1 = 1</code>, <code>x &#124; 0 = x</code>.
- <b>XOR, 1'lerle tersler</b>, 0'larla korur: `x ^ 1 = ~x`, `x ^ 0 = x`.

Sola 1 kaydırmak 2 ile çarpmak, sağa 1 kaydırmak (işaretsiz sayıda) 2'ye bölmektir: `x << 3` = x × 8.

> [!WARNING]
> `&` ile `&&` farklıdır. `&` her bit çiftine ayrı uygulanır; `&&` değerlerin tamamını doğru/yanlış olarak yorumlar ve 0 ya da 1 döndürür. `0x2 & 0x1` = 0 ama `0x2 && 0x1` = 1.

### İşleç önceliği tuzağı

Karşılaştırma işleçleri (`==`, `!=`, `<`) bit işleçlerinden <b>önce</b> hesaplanır:

```c
if (reg & MASK == MASK)       /* aslında: reg & (MASK == MASK)  ->  reg & 1  */
if ((reg & MASK) == MASK)     /* doğru                                       */
```

<b>Kural:</b> Bit işlemlerini her zaman parantezle. `-Wall` bu tür ifadelerde uyarı verir.

---

## 5.2 Maske ve Dört Temel İşlem

<b>Maske</b> (mask), üzerinde işlem yapılacak bitlerin 1, diğerlerinin 0 olduğu bir sayıdır. Tek bir bit için maske `1u << n`'dir: bit 3 için `1u << 3` = `0x8`, bit 12 için `0x1000`, bit 31 için `0x8000 0000`.

Gömülü yazılımın neredeyse her satırında bu dört kalıbı görürsün:

| İşlem | Kalıp | Ne yapar? | [Bölüm 1](01_introduction.md)'deki örnek |
|---|---|---|---|
| <b>SET</b> | <code>reg &#124;= mask;</code> | Maskedeki bitleri 1 yapar, diğerlerine dokunmaz | <code>RCC_AHB1ENR &#124;= (1u &lt;&lt; 3);</code> |
| <b>CLEAR</b> | `reg &= ~mask;` | Maskedeki bitleri 0 yapar, diğerlerine dokunmaz | `GPIOD_MODER &= ~(3u << 24);` |
| <b>TOGGLE</b> | `reg ^= mask;` | Maskedeki bitleri tersler | `GPIOD_ODR ^= (1u << 12);` |
| <b>CHECK</b> | `if (reg & mask)` | Maskedeki bitlerden biri 1 mi? | `if (GPIOA_IDR & (1u << 0))` |

CLEAR'deki `~mask` hedef bitte 0, diğer bütün bitlerde 1'dir. AND ile birleşince 0 hedefi temizler, 1'ler geri kalanı korur:

```text
 reg          = 1010 1000 0000 0000 0000 0000 0000 0000   (0xA800 0000)
 mask         = 1000 0000 0000 0000 0000 0000 0000 0000   (1u << 31)
 ~mask        = 0111 1111 1111 1111 1111 1111 1111 1111
 reg & ~mask  = 0010 1000 0000 0000 0000 0000 0000 0000   (0x2800 0000)
```

[`bitops_demo.c`](../code/05_bitwise/bitops_demo.c) dört işlemi `GPIOA_MODER`'in reset değeriyle başlayan bir değişkene uygulayıp her sonucu ikilik olarak yazdırır:

![bitops_demo çıktısı: SET, CLEAR, TOGGLE, CHECK ve MODER5 alanı işlemlerinin ikilik gösterimi](../images/bitwise/01_bitops_demo.png)

```bash
cd ~/Embedded_System/code/05_bitwise
make bitops_demo
./bitops_demo
```

<b>CHECK'in sonucu 0 ya da maskedir, 1 değil.</b> Bit 4 kuruluysa `reg & (1u << 4)` 16 döndürür:

```c
if ((reg & (1u << 4)) == 1)   /* YANLIŞ: hiçbir zaman doğru değil */
if ((reg & (1u << 4)) != 0)   /* doğru */
if ((reg >> 4) & 1u)          /* doğru: sonuç 0 veya 1 */
```

---

## 5.3 Çok Bitli Alanlar: Oku–Değiştir–Yaz

Register'ların çoğu birkaç bitlik <b>alanlardan</b> (field) oluşur: `GPIOx_MODER`'de her pin için 2 bit, `GPIOx_AFRL`'de 4 bit. Bir alana değer yazmak iki adımdır:

1. <b>Temizle:</b> Alanın bütün bitlerini 0 yap.
2. <b>Yaz:</b> Yeni değeri alanın yerine kaydırıp OR'la.

```c
reg = (reg & ~mask) | ((value << pos) & mask);
```

Neden önce temizliyoruz? Çünkü OR sadece 1 yapabilir, 0 yapamaz. `MODER5` (bit 11:10) şu an `11` iken `10` yazmak istediğini düşün:

```text
 Yanlış: reg |= (2u << 10)
   alan önce 11, OR 10  ->  11   (değişmedi!)

 Doğru:  reg = (reg & ~(3u << 10)) | (2u << 10)
   alan önce 11, temizle -> 00, OR 10 -> 10
```

Değeri `& mask` ile kırpmak, alana sığmayan bir değerin komşu alanı bozmasını önler.

Sık kullanacağın alanların konumu:

| Register | Pin y için alan | Maske |
|---|---|---|
| `GPIOx_MODER`, `OSPEEDR`, `PUPDR` | 2 bit, `2y`'den başlar | `3u << (2 * y)` |
| `GPIOx_AFRL` (y = 0–7) | 4 bit, `4y`'den başlar | `0xFu << (4 * y)` |
| `GPIOx_AFRH` (y = 8–15) | 4 bit, `4(y − 8)`'den başlar | `0xFu << (4 * (y - 8))` |

### Ayrılmış bitleri korumak

Oku-değiştir-yaz'ın bir faydası da dokunmadığın bitleri korumasıdır. Bazı register'larda "ayrılmış" (reserved) bitlerin reset değeri 0 değildir:

![RM0090 RCC_PLLCFGR: reset değeri 0x2400 3010, bit 31:28 ayrılmış alanı ve "reset değerinde tutulmalı" cümlesi işaretli](../images/bitwise/rm_pllcfgr.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.2 "RCC PLL configuration register (RCC_PLLCFGR)", s. 227</sub>

- ① Reset değeri `0x2400 3010`.
- ② Bit 31:28 ayrılmış.
- ③ "Reserved, must be kept at reset value": reset değerinde tutulmalı.

`0x2400 3010`'un en üst hanesi `2` = `0010`: ayrılmış bit 29 reset'te <b>1</b>'dir. Bu register'a `reg = 0x0740 2A04;` gibi doğrudan bir değer yazan kod bit 29'u sıfırlar ve kuralı çiğner. Doğrusu mevcut değeri okuyup sadece kendi alanlarını değiştirmektir.

---

## 5.4 Yardımcı Makrolar ve Adlandırma

`0x7FC0` gibi "sihirli sayılar" yerine adlı sabitler kullanmak hem okunurluğu artırır hem hatayı azaltır. Arm'ın CMSIS standardı ve ST'nin başlıkları her alan için iki sabit tanımlar: <b>`_Pos`</b> (alanın en düşük biti) ve <b>`_Msk`</b> (alanın maskesi). Kitap boyunca aynı adlandırmayı kullanacağız:

```c
#define GPIO_MODER_MODER5_Pos   10u                               /* bit 11:10 */
#define GPIO_MODER_MODER5_Msk   (3u << GPIO_MODER_MODER5_Pos)     /* 0x0000 0C00 */
#define RCC_AHB1ENR_GPIODEN     (1u << 3)                         /* tek bitlik alan */

/* Kullanım */
reg = (reg & ~GPIO_MODER_MODER5_Msk) | (2u << GPIO_MODER_MODER5_Pos);   /* yaz */
v   = (reg & GPIO_MODER_MODER5_Msk) >> GPIO_MODER_MODER5_Pos;           /* oku */
```

Adlar doğrudan reference manual'daki register ve alan adlarıdır: Kodu okuyan kişi belgeyi açıp aynı adı arayabilir. Kendi `stm32f407xx.h` başlığımızı [Bölüm 8](08_structs.md)'de yazacağız.

Tekrar eden kalıplar için küçük makrolar da yazılır ([`bitops.h`](../code/05_bitwise/bitops.h)):

```c
#define BIT(n)                  (1u << (n))
#define SET_BITS(reg, mask)     ((reg) |= (mask))
#define CLEAR_BITS(reg, mask)   ((reg) &= ~(mask))
```

Argümanların parantez içinde olduğuna dikkat et: `BIT(n + 1)`, `1u << (n + 1)` diye açılır. Makroların kuralları [Bölüm 10](10_preprocessor.md)'da.

Bu kalıpları okunur yazmak performanstan bir şey kaybettirmez: Cortex-M4'te derleyici "temizle, kaydır, OR'la" ifadesini çoğu zaman tek bir komuta (`BFI`, bit alanı ekle) çevirir.

---

## 5.5 Kaydırma Tuzakları

Kaydırmanın üç kuralı vardır:

| # | Kural | Örnek | Sonuç |
|---|---|---|---|
| ① | Tipin genişliği kadar veya daha fazla kaydırmak <b>tanımsız</b> | `x << 32` (x 32 bit) | Tanımsız |
| ② | İşaretli bir değeri, sonuç sığmayacak şekilde sola kaydırmak <b>tanımsız</b> | `1 << 31` | Tanımsız; doğrusu `1u << 31` |
| ③ | Negatif bir sayıyı sağa kaydırmanın sonucu derleyiciye bağlı | `-16 >> 2` | GCC'de −4 |

② yüzünden ortaya çıkan gizli bir tuzak: Küçük tipler önce işaretli `int`'e terfi eder. `uint8_t b = 0x80;` iken `b << 24` = `0x8000 0000` işaretli `int`'e sığmaz. Bir byte dizisinden 32 bitlik değer oluştururken bu yüzden önce işaretsiz geniş tipe çeviririz ([4.7](04_data_types.md#47-endianness-byte-sırası)'teki `load_be32`):

```c
uint32_t v = (uint32_t)p[0] << 24;   /* doğru */
uint32_t w = p[0] << 24;             /* p[0] >= 0x80 ise tanımsız */
```

> [!TIP]
> Bit işlemlerinde kural basit: <b>işaretsiz tipler kullan</b>, sabitlere `u` ekle, küçük tipleri kaydırmadan önce `uint32_t`'ye çevir.

---

## 5.6 Oku–Değiştir–Yaz Atomik Değildir

[1.8](01_introduction.md#18-derle-yükle-çalıştır)'de `RCC_AHB1ENR |= (1u << 3);` satırının üç komuta (oku, değiştir, yaz) dönüştüğünü gördük. Bu üç komutun arasına bir <b>kesme</b> girerse ne olur?

Ana döngü yeşil LED'i (PD12) yakıyor, bir kesme de kırmızı LED'i (PD14) yakıyor. İkisi de `GPIOD_ODR |= ...` kullanıyor:

```text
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

Ana döngü ODR'yi kesmeden <b>önce</b> okudu, kesmeden <b>sonra</b> eski değerin üzerine yazdı; kesmenin yaptığı değişiklik kayboldu. Bu hata nadiren, rastgele zamanlarda ortaya çıkar. Bu tür hatalara <b>yarış durumu</b> (race condition) denir.

ST bu sorunu GPIO için donanımda çözmüştür:

![RM0090 Bölüm 8.3: GPIOx_BSRR'nin amacı, GPIO register'larına atomik oku/değiştir erişimi sağlamak ve okuma ile değiştirme arasında IRQ riskini ortadan kaldırmaktır](../images/bitwise/rm_gpio_atomic.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.3 "GPIO functional description", s. 270</sub>

`GPIOx_BSRR`'ye yazmak için önce okumak gerekmez: 1 yazılan bit pini değiştirir, 0 yazılan bitlerin etkisi yoktur. Tek bir yazma komutu, araya kesme girecek boşluk yok:

| Yöntem | Kod | Komutlar | Atomik mi? |
|---|---|---|---|
| ODR oku-değiştir-yaz | <code>GPIOD_ODR &#124;= (1u &lt;&lt; 12);</code> | `LDR` + `ORR` + `STR` | Hayır |
| BSRR | `GPIOD_BSRR = (1u << 12);` | `STR` | Evet |

Her register'ın BSRR gibi bir karşılığı yoktur. O durumlarda kesmeler kısa süre kapatılır (kritik bölge, [Bölüm 16](16_nvic.md)) veya register'a sadece tek bir yerden yazılacak şekilde tasarım yapılır.

> [!IMPORTANT]
> `volatile` bu sorunu <b>çözmez</b> ([Bölüm 6](06_keywords.md)): Oku-değiştir-yaz yine üç ayrı komuttur. Mülakatlarda "volatile atomikliği garanti eder mi?" sorusunun cevabı <b>hayır</b>dır.

---

## 5.7 Klasik Bit Bulmacaları

Gömülü mülakatların canlı kodlama kısmında en sık sorulan problemler bit bulmacalarıdır. Hepsi testleriyle birlikte [`puzzles.c`](../code/05_bitwise/puzzles.c) dosyasında.

### Kurulu bitleri saymak

Saf yöntem 32 bitin her birine bakar. Daha iyisi şu gözleme dayanır: <b>`x & (x - 1)` en düşük 1 bitini siler.</b> Döngü sadece 1 sayısı kadar döner:

```c
unsigned popcount(uint32_t x)
{
    unsigned count = 0;
    while (x) {
        x &= x - 1u;           /* en düşük 1'i sil */
        count++;
    }
    return count;
}
```

Neden çalışır? `x - 1`, en düşük 1 bitini 0 yapar, sağındaki 0'ları 1 yapar. AND ikisini birleştirince sadece o bit silinir:

```text
 x       = 0101 1000
 x - 1   = 0101 0111
 x & ... = 0101 0000      (en düşük 1 silindi)
```

### 2'nin kuvveti mi?

2'nin kuvvetlerinde tek bir 1 biti vardır; onu silince sıfır kalır. 0 ayrıca dışarıda bırakılır:

```c
int is_power_of_two(uint32_t x)
{
    return x != 0u && (x & (x - 1u)) == 0u;
}
```

Benzer bir kalıp: `x & -x` sadece en düşük 1 bitini bırakır (`0x58 & -0x58` = `0x08`).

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

![puzzles programının çıktısı: bütün bulmacaların sonuçları ve testlerin geçmesi](../images/bitwise/05_puzzles.png)

```bash
make puzzles
./puzzles
```

`puzzles.c`'de döndürme (rotate), eşlik (parity) ve en yüksek bit fonksiyonları da var; aynı fikirlerle yazılmıştır.

---

## 5.8 Özet

- AND 0'larla temizler, OR 1'lerle kurar, XOR 1'lerle tersler. Bit işlemlerini işaretsiz tiplerle ve parantezle yaz.
- Dört kalıp: SET <code>&#124;=</code>, CLEAR `&= ~`, TOGGLE `^=`, CHECK `&`. CHECK'in sonucu 0 veya maskedir.
- Çok bitli alan: önce temizle, sonra kaydırılmış ve maskelenmiş değeri OR'la. Oku-değiştir-yaz ayrılmış bitleri de korur.
- `_Pos`/`_Msk` adları belgedeki adlarla birebir eşleşir.
- `x << 32` ve `1 << 31` tanımsızdır; sabitlere `u` ekle.
- Oku-değiştir-yaz atomik değildir; kesmelerle yarış durumu oluşturur. GPIO'da çözüm BSRR. `volatile` atomiklik sağlamaz.
- `x & (x - 1)` en düşük 1'i siler.

| Akılda kalsın | |
|---|---|
| n. biti kur | <code>r &#124;= 1u &lt;&lt; n</code> |
| n. biti temizle | `r &= ~(1u << n)` |
| n. biti tersle | `r ^= 1u << n` |
| n. bit kurulu mu | `(r >> n) & 1u` |
| Alana yaz | <code>r = (r & ~msk) &#124; ((v &lt;&lt; pos) & msk)</code> |

---

## 5.9 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Bir alana yazılan değer "tutmuyor" | Alan temizlenmeden OR'landı | Önce `&= ~mask`, sonra OR |
| Bir alana yazınca komşu pin bozuluyor | Değer maskelenmedi ya da `=` ile bütün register yazıldı | `(v << pos) & msk`; oku-değiştir-yaz |
| `if (reg & MASK == MASK)` hiç doğru olmuyor | `==` önce hesaplanıyor | <code>if ((reg & MASK) == MASK)</code> |
| Bit kontrolü `== 1` ile hep yanlış | `reg & (1u << n)` sonucu 0 veya 2<sup>n</sup> | `!= 0` veya `(reg >> n) & 1u` |
| 31. bitle çalışan kod tuhaf davranıyor | `1 << 31` işaretli taşma | `1u << 31` |
| Bir LED ara sıra, rastgele sönüyor | Ana döngü ve kesme aynı register'a oku-değiştir-yaz yapıyor | BSRR veya kritik bölge |

---

## 5.10 Mini Proje

### Gereksinim

Bir register değerini alanlarına ayırıp her alanın değerini ve anlamını yazan <b>`regdecode`</b> komut satırı aracını yaz:

```bash
./regdecode GPIOx_MODER 0xA8000000
```

Hata ayıklarken GDB'den okuduğun bir register değerini bu araçla anında çözebileceksin. Yeni bir register eklemek <b>kodu değiştirmeden</b>, sadece bir tabloya satır ekleyerek yapılabilmeli.

### Tasarım

Bilgiyi koddan ayırırız: Her register bir alan listesidir; her alanın adı, bit aralığı ve (varsa) değer adları vardır. Buna <b>tablo güdümlü</b> (table-driven) tasarım denir:

```c
struct field {
    const char *name;
    unsigned hi, lo;                 /* bit aralığı [hi:lo] */
    const char *const *values;       /* değer adları; NULL ise sayı olarak yaz */
    unsigned nvalues;
};

static const char *const pllsrc_values[] = { "HSI", "HSE" };
static const struct field pllcfgr_fields[] = {
    { "PLLQ",   27, 24, NULL, 0 },
    { "PLLSRC", 22, 22, pllsrc_values, 2 },
    { "PLLN",   14,  6, NULL, 0 },
    { "PLLM",    5,  0, NULL, 0 },
};
```

`struct` burada sadece birkaç bilgiyi bir arada tutmak için kullanılıyor; ayrıntısı [Bölüm 8](08_structs.md)'de.

### Kod

[`code/05_bitwise/regdecode/regdecode.c`](../code/05_bitwise/regdecode/regdecode.c). İşin kalbi bir alanı çıkaran fonksiyon:

```c
static uint32_t extract(uint32_t value, unsigned hi, unsigned lo)
{
    unsigned width = hi - lo + 1u;
    uint32_t mask = (width == 32u) ? 0xFFFFFFFFu : ((1u << width) - 1u);
    return (value >> lo) & mask;
}
```

32 bitlik alan ayrıca ele alınır, çünkü `1u << 32` tanımsızdır ([5.5](#55-kaydırma-tuzakları)).

### Test

![regdecode çıktısı: RCC_PLLCFGR'nin reset değeri ve 168 MHz değeri, USART_SR'nin reset değeri](../images/bitwise/07_regdecode.png)

![regdecode ile GPIOA_MODER reset değerinin pin pin çözülmesi](../images/bitwise/08_regdecode_moder.png)

```bash
cd ~/Embedded_System/code/05_bitwise/regdecode
make
./regdecode GPIOx_MODER 0xA8000000
./regdecode RCC_PLLCFGR 0x24003010
./regdecode USART_SR 0xC0
```

- `0xA800 0000` (`GPIOA_MODER`'in reset değeri): PA13, PA14, PA15 alternate function (hata ayıklama pinleri), diğerleri giriş.
- `USART_SR` reset değeri `0xC0`: TXE ve TC 1, yani gönderme tamponu boş.
- `RCC_PLLCFGR` alanlarının anlamını saat bölümünde ([Bölüm 14](14_rcc.md)) göreceksin.

<b>Genişletme:</b> `GPIOx_AFRL` register'ını tabloya ekle.

---

## 5.11 Teorik Değerlendirme Soruları

1. `0x5A & 0x0F`, <code>0x5A &#124; 0x0F</code>, `0x5A ^ 0x0F` sonuçları nedir?
2. `flags & 0x04` ile `flags && 0x04` arasındaki fark nedir? `flags = 0x03` için sonuçları nedir?
3. `reg &= ~(1u << 7);` satırı ne yapar? `~` olmasaydı ne olurdu?
4. Çok bitli bir alana yazmadan önce neden alanı temizlemek gerekir?
5. `if ((reg & (1u << 5)) == 1)` neden hatalıdır?
6. Oku-değiştir-yaz neden atomik değildir? STM32F4'te bir GPIO pinini atomik olarak nasıl 1 yaparsın?

### Cevap Anahtarı

1. `0x5A` = `0101 1010`, `0x0F` = `0000 1111`. AND = `0x0A`, OR = `0x5F`, XOR = `0x55`.
2. `&` bit bit AND'dir: `0x03 & 0x04` = 0. `&&` mantıksal VE'dir: iki taraf da sıfırdan farklı, sonuç 1.
3. `1u << 7` = `0x80`; `~` ile `0xFFFF FF7F` olur; AND bit 7'yi temizler, diğerlerini korur. `~` olmasaydı `reg &= 0x80` bit 7 dışındaki her şeyi silerdi.
4. OR sadece 1 yapabilir. Alan `11` iken `10` yazmak için OR'larsan sonuç `11` kalır.
5. Bit kuruluysa sonuç 32'dir, 1 değil; koşul hiç doğru olmaz.
6. Okuma, değiştirme, yazma üç ayrı komuttur; arada gelen bir kesme aynı register'ı değiştirirse ana kod eski değerin üzerine yazar. Atomik yol: `GPIOx_BSRR`'nin ilgili bitine 1 yazmak.

---

## 5.12 Uygulamalı Lab ve Kodlama Soruları

Çözümler: [`code/05_bitwise/lab/`](../code/05_bitwise/lab/). `make test` testli çözümleri çalıştırır.

<b>Lab 5.1 — Kâğıt üzerinde.</b> `reg = 0x0000 F0F0` iken her satırın sonucunu (birbirinden bağımsız) onaltılık yaz.

```c
reg |= (1u << 0) | (1u << 31);           /* (a) */
reg &= ~0x00F0u;                         /* (b) */
reg ^= 0xFFFFu;                          /* (c) */
reg = (reg & ~(0xFu << 8)) | (0x5u << 8);/* (d) */
(reg >> 12) & 0xFu;                      /* (e) okunan değer */
```

<b>Çözüm:</b> (a) `0x8000 F0F1`, (b) `0x0000 F000`, (c) `0x0000 0F0F`, (d) `0x0000 F5F0`, (e) `0xF`.

<b>Lab 5.2 — Maskeleme hatalarını düzelt.</b> [`mask_bugs.c`](../code/05_bitwise/lab/mask_bugs.c)'deki beş fonksiyonun hepsi testten geçemiyor. Derleyici uyarısını ve test çıktısını kullanarak hataları bul.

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
- (C) `==` önce hesaplanır, ifade `reg & 1` olur. Doğrusu `(reg & (1u << 4)) != 0`.
- (D) Sonuç 0 veya 2<sup>n</sup>'dir: `(reg >> n) & 1u`.
- (E) Terslemek XOR'dur: `reg ^ (1u << n)`.

<b>Lab 5.3 — Genel alan fonksiyonları.</b> Herhangi bir `[hi:lo]` aralığı için `bits_mask()`, `field_extract()` ve `field_insert()` fonksiyonlarını yaz. Tek bitlik (`[5:5]`) ve tam genişlikli (`[31:0]`) alanlarda da doğru çalışmalı.

<b>Çözüm</b> ([`fields.c`](../code/05_bitwise/lab/fields.c)):

```c
uint32_t bits_mask(unsigned hi, unsigned lo)
{
    unsigned width = hi - lo + 1u;
    uint32_t ones = (width >= 32u) ? 0xFFFFFFFFu : ((1u << width) - 1u);
    return ones << lo;
}

uint32_t field_insert(uint32_t reg, unsigned hi, unsigned lo, uint32_t v)
{
    uint32_t m = bits_mask(hi, lo);
    return (reg & ~m) | ((v << lo) & m);
}
```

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

Konuşarak: "`1u` kullanıyorum ki n = 31'de işaretli taşma olmasın. Argümanları parantez içine alıyorum ki `BIT_SET(a, i + 1)` doğru açılsın. CHECK'in sonucu her zaman 0 veya 1."

<b>Sık yapılan hatalar:</b> `1 << n` (işaretli), parantezsiz argümanlar.

---

<b>S2. (Canlı kodlama) 32 bitlik bir sayıdaki 1 bitlerini say.</b>

<b>İdeal cevap:</b> [5.7](#57-klasik-bit-bulmacaları)'deki `x &= x - 1` döngüsü: tur sayısı 1 bitlerinin sayısı kadardır (en kötü 32). Daha hızlısı için 16 veya 256 elemanlı tablo kullanılabilir; seçim bellek ile hız arasındaki dengeye bağlıdır.

<b>Mülakatçı neyi ölçüyor?</b> `x & (x - 1)`'i bilip bilmediğini.

---

<b>S3. Bir sayının 2'nin kuvveti olup olmadığını tek satırda kontrol et.</b>

<b>İdeal cevap:</b> `return x && !(x & (x - 1));` 2'nin kuvvetinde tek bir 1 biti vardır; `x & (x - 1)` onu siler ve sıfır kalır. `x = 0` ayrıca dışarıda bırakılır.

<b>Sık yapılan hata:</b> 0 durumunu unutmak.

---

<b>S4. (Canlı kodlama) Bir register'ın bit 11:8 alanına 5 değerini yaz; diğer bitlere dokunma.</b>

<b>İdeal cevap:</b>

```c
reg = (reg & ~(0xFu << 8)) | ((5u & 0xFu) << 8);
```

"Maske `0xF << 8` = `0xF00`. Tersiyle AND'leyip alanı temizliyorum, sonra değeri yerine kaydırıp OR'luyorum. Değeri de maskeliyorum ki komşu alana taşmasın."

---

<b>S5. `GPIOD->ODR |= (1 << 12);` satırında ne sorun olabilir?</b>

<b>İdeal cevap:</b> İki sorun var. `1 << 12` işaretlidir; 12 için zararsız ama 31 için tanımsız olurdu, `1u` kullanırım. Daha önemlisi satır oku-değiştir-yaz'dır, atomik değildir: Aynı porta bir kesme de yazıyorsa değişiklik kaybolabilir. STM32'de `GPIOD->BSRR = (1u << 12);` tek yazmayla atomik olarak kurar, `(1u << (12 + 16))` temizler. `volatile` bu sorunu çözmez.

<b>Mülakatçı neyi ölçüyor?</b> Kesmelerle ortaya çıkan eşzamanlılık hatalarının farkında olup olmadığını.

---

<b>S6. Geçici değişken kullanmadan iki değişkenin değerini değiştir. Gerçek kodda kullanır mısın?</b>

<b>İdeal cevap:</b> `a ^= b; b ^= a; a ^= b;` Ama kullanmam: İki işaretçi aynı değişkeni gösteriyorsa (`swap(&x, &x)`) değer sıfırlanır, okunurluk düşer ve derleyicinin geçici değişkenli takası zaten daha hızlıdır.

<b>Mülakatçı neyi ölçüyor?</b> Hileyi bilmenin yanında neden kullanılmaması gerektiğini söyleyebilmeni.

---

## 5.14 Kaynakça

- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 7.3.2 (`RCC_PLLCFGR`), 8.3 ve 8.4.7 (`GPIOx_BSRR`).
- Arm, [CMSIS-Core (Cortex-M)](https://arm-software.github.io/CMSIS_6/latest/Core/index.html): `_Pos`/`_Msk` adlandırması.
- ISO/IEC 9899:2011 (C11), taslak N1570. §6.5.7 (kaydırma işleçleri).
- Henry S. Warren Jr., <i>Hacker's Delight</i>, 2. baskı, Addison-Wesley, 2012. Bölüm 2 ve 5: bit bulmacalarının ana kaynağı.
- Sean Eron Anderson, ["Bit Twiddling Hacks"](https://graphics.stanford.edu/~seander/bithacks.html), Stanford Üniversitesi.
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/) (soru 7: bit kurma/temizleme).

---

[← Bölüm 4: Veri Tipleri, Sayı Sistemleri ve Bellekte Gösterim](04_data_types.md) · [İçindekiler](README.md) · [Bölüm 6: `volatile`, `const`, `static`, `extern`: Anahtar Kelimeler ve Bellek →](06_keywords.md)
