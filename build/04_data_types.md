<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 4 — Veri Tipleri, Sayı Sistemleri ve Bellekte Gösterim

> <b>Bu bölümde:</b>
> - C programlarını önce bilgisayarında derleyip çalıştırarak denemeyi öğreneceksin.
> - Onaltılık sayılarla rahat çalışacak, bir register değerini bit bit okuyacaksın.
> - İşaretsiz sayıların sarmasını ve negatif sayıların ikiye tümleyen gösterimini öğreneceksin.
> - Cortex-M4'te tiplerin kaç byte olduğunu ve neden `<stdint.h>` tiplerini kullandığımızı göreceksin.
> - Mülakatlarda en çok sorulan tip tuzaklarını, endianness'ı ve `float` kullanırken dikkat edilecekleri öğreneceksin.
>
> <b>Ön koşul:</b> [Bölüm 1](01_introduction.md) — ilk program ve register yazımı. C'yi hiç bilmiyorsan değişken, `if`, `for` ve fonksiyon kavramlarını bir giriş kaynağından (ör. K&R'nin ilk bölümü) bir akşamda gözden geçirmen yeterli.

---

## 4.1 C'yi Önce Bilgisayarda Denemek

Kısım II'nin konuları (tipler, bit işlemleri, işaretçiler, bellek) donanımdan bağımsızdır. Bunları her seferinde karta yüklemek yerine <b>bilgisayarında</b> derleyip çalıştırmak çok daha hızlıdır: sonucu `printf` ile anında görürsün. Kartta farklı olan şeyleri (tip boyutları gibi) ARM derleyicisinin çıktısından okuruz.

Bilgisayarındaki derleyiciyi kur:

```bash
sudo apt install build-essential      # gcc, make, libc başlıkları
gcc --version
```

İlk program ve en sık kullanacağın `printf` biçimleri:

```c
#include <stdio.h>

int main(void)
{
    int sicaklik = -12;
    unsigned int sayac = 42;

    printf("sicaklik = %d\n", sicaklik);     /* %d : işaretli onluk          */
    printf("sayac    = %u\n", sayac);        /* %u : işaretsiz onluk         */
    printf("sayac    = 0x%08X\n", sayac);    /* %08X: onaltılık, 8 haneye sıfırla doldur */
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra merhaba.c -o merhaba
./merhaba
```

> [!IMPORTANT]
> Her zaman <b>`-Wall -Wextra`</b> ile derle ve uyarıları hata gibi ciddiye al. Bu bölümdeki tuzakların çoğunu derleyici zaten görür.

Bölümün bütün kodları: [`code/04_data_types/`](../code/04_data_types/). `make` hepsini derler.

---

## 4.2 Bit, Byte ve Onaltılık Sayılar

Bilgisayar her şeyi <b>bit</b> (0 veya 1) olarak tutar. Gömülü yazılımda kullanılan gruplar:

| Ad | Bit | Cortex-M'de |
|---|---|---|
| byte | 8 | Belleğin adreslenebilen en küçük birimi, `uint8_t` |
| halfword | 16 | `uint16_t` |
| <b>word</b> | <b>32</b> | Register genişliği, `uint32_t` |

Aynı sayı üç tabanda yazılabilir:

| Onluk | İkilik | Onaltılık |
|---|---|---|
| 5 | `0101` | `0x5` |
| 10 | `1010` | `0xA` |
| 15 | `1111` | `0xF` |
| 255 | `1111 1111` | `0xFF` |
| 4096 | `0001 0000 0000 0000` | `0x1000` |

<b>Onaltılık</b> (hexadecimal) gömülü yazılımın ana dilidir, çünkü <b>her onaltılık hane tam olarak 4 bittir</b>. 32 bitlik bir register 8 haneyle yazılır ve her hane doğrudan 4 biti gösterir. Bu tabloyu ezberlemek işini çok hızlandırır:

| Hane | Bitler | Hane | Bitler | Hane | Bitler | Hane | Bitler |
|---|---|---|---|---|---|---|---|
| `0` | `0000` | `4` | `0100` | `8` | `1000` | `C` | `1100` |
| `1` | `0001` | `5` | `0101` | `9` | `1001` | `D` | `1101` |
| `2` | `0010` | `6` | `0110` | `A` | `1010` | `E` | `1110` |
| `3` | `0011` | `7` | `0111` | `B` | `1011` | `F` | `1111` |

### Bir register değerini okumak

[Bölüm 1](01_introduction.md)'in mini projesinde `GPIOD_MODER`'e `0x5500 0000` yazdık. Her haneyi 4 bite açalım:

```text
  hane :    5    5    0    0    0    0    0    0
  bit  : 0101 0101 0000 0000 0000 0000 0000 0000
         31          23                          0
```

En üstteki 8 bit `01 01 01 01`: MODER15, MODER14, MODER13 ve MODER12 alanlarının her biri `01`, yani dört LED pini de çıkış. Gerisi `00`.

### Dönüşümler

- <b>İkilikten onaltılığa:</b> Sağdan 4'erli grupla, her grubu tablodan oku. `1011 0010` = `0xB2`.
- <b>Onaltılıktan onluğa:</b> Her haneyi basamak değeriyle çarp. `0xB2` = 11 × 16 + 2 = 178.
- <b>İkilikten onluğa:</b> 1 olan bitlerin değerlerini topla. `1011 0010` = 128 + 32 + 16 + 2 = 178.

Mülakatta birkaç 2'nin kuvvetini bilmek yeter: 2<sup>8</sup> = 256 (`0x100`), 2<sup>10</sup> = 1024 (1 KB), 2<sup>12</sup> = 4096 (12 bitlik ADC), 2<sup>16</sup> = 65 536 (16 bitlik zamanlayıcı), 2<sup>32</sup> ≈ 4,29 milyar.

> [!WARNING]
> C'de <b>0 ile başlayan sayı sekizliktir</b> (octal): `010` 8'dir, 10 değil. Bir tabloyu hizalamak için sayının başına sıfır koyma.

---

## 4.3 Sarma (Wrap-around)

n bitlik <b>işaretsiz</b> (unsigned) bir sayı 0 … 2<sup>n</sup> − 1 aralığındadır: `uint8_t` 0…255, `uint16_t` 0…65 535, `uint32_t` 0…4 294 967 295.

Aralığın dışına çıkılırsa sayı başa döner: `uint8_t` için 255 + 1 = 0, 0 − 1 = 255. Buna <b>sarma</b> denir. C standardı bunu açıkça tanımlar: Her derleyicide, her optimizasyon seviyesinde aynı sonuç çıkar.

```c
uint8_t  c = 255;  c++;        /* c = 0           */
uint32_t t = 0u - 1u;          /* t = 0xFFFFFFFF  */
```

Gömülü sistemde sarma her yerdedir: 16 bitlik bir zamanlayıcı sayacı 65 535'ten 0'a döner; 32 bitlik milisaniye sayacı yaklaşık 49,7 günde bir başa döner. [Bölüm 18](18_systick.md)'de `now - start >= timeout` karşılaştırmasının, sayaç sarsa bile tam bu sayede doğru çalıştığını göreceksin.

> [!WARNING]
> İşaretsiz çıkarma <b>asla negatif olmaz</b>: 5 − 10 sonucu −5 değil 4 294 967 291'dir. `if (now - start < 0)` koşulu her zaman yanlıştır.

---

## 4.4 Negatif Sayılar: İkiye Tümleyen

Bütün modern işlemciler negatif sayıları <b>ikiye tümleyen</b> (two's complement) ile tutar. Kural: <b>Bütün bitleri ters çevir, 1 ekle.</b> Yani `-x == ~x + 1`.

```text
  +5 = 0000 0101
  ~5 = 1111 1010     (bitleri ters çevir)
 + 1 = 1111 1011     = -5
```

En üst bit işaret bitidir: 0 ise sayı pozitif (veya sıfır), 1 ise negatif.

| Tip | En küçük | En büyük |
|---|---|---|
| `int8_t` | −128 (`0x80`) | 127 (`0x7F`) |
| `int16_t` | −32 768 (`0x8000`) | 32 767 (`0x7FFF`) |
| `int32_t` | −2 147 483 648 (`0x8000 0000`) | 2 147 483 647 (`0x7FFF FFFF`) |

Aynı bitler hangi tiple okunduğuna göre farklı sayıdır: `0xFF` `uint8_t` olarak 255, `int8_t` olarak −1. Register'lar sadece bit tutar; o bitlere anlamı <b>senin seçtiğin tip</b> verir.

### İşaretli taşma tanımsızdır

İşaretsiz sayılar sarar. <b>İşaretli</b> bir hesap sığmazsa ise C standardı hiçbir şey garanti etmez: Buna <b>tanımsız davranış</b> (undefined behavior) denir. Bu "sonuç rastgele olur" demek değildir; "derleyici bu durumun hiç olmayacağını varsayabilir" demektir. [`overflow.c`](../code/04_data_types/overflow.c):

```c
int will_grow(int x)
{
    int next = x + 1;              /* x = INT_MAX iken taşar */
    return next > x;
}
```

`x = INT_MAX` ile iki optimizasyon seviyesinde çalıştıralım:

![overflow programının -O0 ve -O2 ile derlenmiş iki sürümünün farklı sonuç vermesi](../images/types/03_overflow.png)

```bash
make overflow-O0 overflow-O2
./overflow-O0
./overflow-O2
```

`-O0`'da toplama gerçekten yapılır, sonuç sarar ve fonksiyon 0 döner. `-O2`'de derleyici "işaretli taşma olamaz, o halde `x + 1 > x` hep doğrudur" der ve fonksiyonu `return 1;` yapar. Aynı kod, iki farklı sonuç.

> [!CAUTION]
> Tanımsız davranış içeren kod bugün çalışıyor olabilir; derleyici sürümü veya optimizasyon seviyesi değişince sessizce bozulur. Sarma istiyorsan <b>işaretsiz</b> tip kullan.

---

## 4.5 Tip Boyutları ve `stdint.h`

C standardı `int`, `long` gibi tiplerin boyutunu sabitlemez. Boyutu platform belirler:

| Tip | Cortex-M4 | Bilgisayar (x86-64 Linux) |
|---|---|---|
| `char` | 8 bit, <b>işaretsiz</b> | 8 bit, işaretli |
| `short` | 16 | 16 |
| `int` | 32 | 32 |
| `long` | <b>32</b> | <b>64</b> |
| `long long` | 64 | 64 |
| işaretçi | 32 | 64 |

8 bitlik AVR'de `int` 16 bittir. Yani "`int` 4 byte'tır" diye yazılan kod taşınabilir değildir.

Kartı bağlamadan bunu derleyiciye sorabilirsin. GCC, hedef için tanımladığı makroları `-dM -E` ile listeler:

![arm-none-eabi-gcc'nin tanımladığı tip boyutu makroları: long 4 byte, char işaretsiz, int32_t long int](../images/types/01_arm_types.png)

```bash
echo | arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -dM -E - | grep -E "__SIZEOF_|__CHAR_UNSIGNED__|__INT32_TYPE__"
```

Bu değerlerin resmî kaynağı Arm'ın çağrı standardı AAPCS'tir:

![AAPCS32 Bölüm 8.1.1: C tiplerinin Arm makine tiplerine eşlenmesi; char satırı ve long satırları işaretli](../images/types/aapcs_c_types.png)

<sub>Kaynak: Arm IHI 0042 AAPCS32, 2024Q3, Bölüm 8.1.1 "Arithmetic Types", s. 30</sub>

İki önemli satır: <b>`char` işaretsiz bir byte'tır</b> ve <b>`long` bir word'dür</b> (4 byte).

`char`'ın işaretsiz olması bilgisayarda çalışan kodu kartta bozabilir:

```c
char c = 0xFF;
if (c == -1) {          /* bilgisayarda doğru (c = -1), ARM'da yanlış (c = 255) */
    ...
}
```

<b>Kural:</b> Düz `char`'ı sadece metin için kullan. Sayı ve byte için `uint8_t` veya `int8_t` yaz.

### `<stdint.h>`: boyutu belli tipler

Gömülü yazılımda bir değişkenin boyutunu çoğu zaman donanım belirler: 32 bitlik register, 16 bitlik sensör verisi, 8 bitlik UART karakteri. Bu yüzden `<stdint.h>`'deki tam genişlikli tipleri kullanırız:

| İşaretsiz | İşaretli | Boyut |
|---|---|---|
| `uint8_t` | `int8_t` | 8 bit |
| `uint16_t` | `int16_t` | 16 bit |
| `uint32_t` | `int32_t` | 32 bit |
| `uint64_t` | `int64_t` | 64 bit |

Adı her yerde aynı boyutu söyler. Kitabın bütün kodu bu tipleri kullanır. Yanında iki başlık daha sık geçer: `<stdbool.h>` (`bool`, `true`, `false`) ve `<stddef.h>` (`size_t`: `sizeof`'un döndürdüğü işaretsiz tip).

> [!TIP]
> Sadece bir döngü sayacı için `uint8_t` seçmek yer kazandırmaz: 32 bitlik işlemci 8 bitlik değişkenle hesap yaparken sonucu her adımda kırpmak için fazladan komut harcar. Yerel sayaçlarda `uint32_t` kullan.

### Sabitlerin tipi: `u` soneki

`1000` gibi bir sabitin tipi `int`'tir (işaretli). Sonuna `u` eklersen `unsigned int` olur. Register maskelerinde hep `1u << 3` yazmamızın sebebi bu: `1 << 31` işaretli `int`'te taşar (tanımsız), `1u << 31` ise tanımlıdır ([Bölüm 5](05_bitwise_operations.md)). 64 bitlik bir hesabı baştan 64 bitte yapmak için `1000ull` veya `UINT64_C(1000)` yazılır.

---

## 4.6 Tamsayı Terfisi: Gizli Dönüşümler

Mülakatlarda en çok sorulan tip soruları iki kuraldan çıkar:

1. <b>Terfi:</b> `int`'ten küçük tipler (`uint8_t`, `int16_t`, `char`...) bir ifadede kullanılmadan önce <b>`int`'e</b> çevrilir. İki `uint8_t`'yi topladığında toplama 32 bitte yapılır; sonuç ancak geri atandığında 8 bite kırpılır.
2. <b>İşaretli ile işaretsiz:</b> Bir `int` ile bir `unsigned int` aynı işlemde karşılaşırsa <b>işaretli olan işaretsize çevrilir</b>. −1 işaretsize çevrilince 4 294 967 295 olur.

[`promotions.c`](../code/04_data_types/promotions.c) bu kuralların sonuçlarını yazdırır. Çalıştırmadan önce her satırı tahmin etmeye çalış:

![promotions programının çıktısı: yedi tip dönüşümü tuzağının sonuçları](../images/types/06_promotions.png)

```bash
make promotions
./promotions
```

| # | Kod | Sonuç | Neden? |
|---|---|---|---|
| 1 | `uint8_t a = 200, b = 100; uint8_t s = a + b;` | `a + b` = 300, `s` = 44 | Toplama `int`'te; 300 `uint8_t`'ye atanırken 300 − 256 = 44 |
| 2 | `uint8_t x = 0xF0; ~x == 0x0F` | <b>yanlış</b> | `x` önce `int` olur (`0x0000 00F0`); `~x` = `0xFFFF FF0F` |
| 3 | `int i = -1; unsigned u = 1; i < u` | <b>yanlış</b> | `i` işaretsize çevrilir: 4 294 967 295 < 1 yanlış |
| 4 | `-1 < sizeof(int)` | <b>yanlış</b> | `sizeof` işaretsizdir; −1 dev bir sayıya dönüşür |
| 5 | `unsigned now = 5, start = 10; now - start < 0` | <b>hep yanlış</b> | İşaretsiz fark negatif olamaz |
| 6 | `unsigned six = 6; int m = -20; six + m > 6` | <b>doğru</b> | `m` işaretsize çevrilir: 6 + 4 294 967 276 |
| 7 | `uint16_t m = 0xFFFF; uint32_t p = m * m;` | Doğru görünür ama <b>tanımsız</b> | İki `uint16_t` `int` olur; 65535 × 65535 `int`'e sığmaz |

`-Wall -Wextra` bunların çoğunda uyarı verir. 7. satırın doğrusu çarpmayı baştan işaretsiz 32 bitte yapmaktır:

```c
uint32_t p = (uint32_t)m * m;      /* tanımlı */
```

> [!TIP]
> Basit kural: <b>İşaretli ile işaretsizi aynı ifadede karıştırma</b>; gerekiyorsa hesaplamadan önce açık dönüşümle (cast) hedef tipe getir.

---

## 4.7 Endianness: Byte Sırası

32 bitlik bir sayı belleğe 4 byte olarak yazılır. Hangi byte hangi adrese?

| | `0x12345678` belleğe | Kim kullanır? |
|---|---|---|
| <b>Little-endian</b> | `78 56 34 12` (en düşük byte önce) | Cortex-M, x86, RISC-V |
| <b>Big-endian</b> | `12 34 56 78` (en yüksek byte önce) | Ağ protokolleri (TCP/IP), bazı sensörler ve protokoller |

Cortex-M4 little-endian'dır:

![PM0214 Bölüm 2.2.6 Figure 10: little-endian örneği; A adresinde en düşük anlamlı byte B0](../images/types/pm_little_endian.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.2.6 "Memory endianness", Figure 10, s. 34</sub>

Register'daki en düşük byte (B0, bit 7:0) en düşük adrese (A), en yüksek byte (B3) A+3'e yazılır. [1.8](01_introduction.md#18-derle-yükle-çalıştır)'de `blink.bin`'in ilk byte'larını `00 00 02 20` görüp `0x2002 0000` diye okumamızın sebebi buydu.

![endian programının çıktısı: 0x12345678'in byte'ları ve byte sırası çevirme fonksiyonları](../images/types/08_endian.png)

```bash
make endian
./endian
```

[`endian.c`](../code/04_data_types/endian.c) sistemin byte sırasını şöyle bulur:

```c
int is_little_endian(void)
{
    uint32_t one = 1;
    return *(const uint8_t *)&one == 1;    /* en düşük adresteki byte 1 mi? */
}
```

`&one` değişkenin adresi; `(const uint8_t *)` onu "byte adresi" olarak gösterir; baştaki `*` o adresteki ilk byte'ı okur. İşaretçiler [Bölüm 7](07_pointers.md)'nin konusu.

Big-endian bir kaynaktan (ağ paketi, sensör) gelen 4 byte'ı okumanın en güvenli yolu, byte'ları kendin birleştirmektir:

```c
uint32_t load_be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  |  (uint32_t)p[3];
}
```

Bu fonksiyon işlemci little da olsa big da olsa doğru çalışır. Cortex-M4'te GCC onu tek bir `REV` (byte sırasını ters çevir) komutuna derler; taşınabilir yazmak yavaş olmak demek değil.

---

## 4.8 Sensör Verisini Birleştirmek

Sensörler 16 bitlik bir değeri genellikle iki 8 bitlik register'da verir: düşük byte (`_L`) ve yüksek byte (`_H`). Değer çoğu zaman ikiye tümleyendir. Birleştirmek ([`sensor.c`](../code/04_data_types/sensor.c)):

```c
int16_t combine_le16(uint8_t lo, uint8_t hi)
{
    return (int16_t)(((uint16_t)hi << 8) | lo);
}

/* lo = 0x30, hi = 0xFF  ->  0xFF30 = -208 */
```

Byte'lar önce işaretsiz birleştirilir, sonra bütün 16 bit `int16_t`'ye çevrilerek ikiye tümleyen okunur. `int16_t`'ye çevirmeyi unutursan negatif değerler 65 000 civarında pozitif sayılar olarak görünür. Datasheet "1 LSB = 0,06 mg" diyorsa gerçek değer −208 × 0,06 = −12,48 mg'dır.

Bazı sensörler 12 veya 14 bitlik ikiye tümleyen veri verir. 12 bitlik `0xFFF` aslında −1'dir; işaret biti (bit 11) 1 ise 2<sup>12</sup> çıkarırız:

```c
int32_t sign_extend12(uint32_t raw)
{
    raw &= 0xFFFu;
    return (raw & 0x800u) ? (int32_t)raw - 4096 : (int32_t)raw;
}
```

Bir ölçüm değerini birime çevirirken <b>önce çarp, sonra böl</b>. 12 bitlik ADC değerini milivolta çevirmek:

```c
uint32_t adc_to_mv(uint16_t raw)
{
    return ((uint32_t)raw * 3000u) / 4095u;
}
```

`raw / 4095 * 3000` yazsaydın tamsayı bölmesi sonucu hep 0'a yuvarlardı.

![sensor programının çıktısı: ham ivme değeri, işaret genişletme ve ADC dönüşümü](../images/types/11_sensor.png)

```bash
make sensor
./sensor
```

Kartın ivmeölçerinin veri formatını SPI bölümünde (Bölüm 24), ADC'nin veri hizalamasını ADC bölümünde (Bölüm 21) belgelerinden okuyacağız.

---

## 4.9 Kayan Nokta: `float`

`float` 32 bitlik bir kayan nokta sayıdır. İki şeyi bilmek yeter:

<b>1. Çoğu ondalık sayı tam gösterilemez.</b> 0,1 ikilik sistemde tam yazılamaz (onlukta 1/3'ün yazılamadığı gibi); `0.1f` aslında 0,100000001...'dır. Bu yüzden kayan nokta sayıları `==` ile karşılaştırma, bir tolerans kullan: `fabsf(a - b) < 1e-6f`.

<b>2. Kartın FPU'su sadece `float` bilir.</b> Cortex-M4F'nin kayan nokta birimi tek hassasiyetlidir. `double` işlemleri yazılımla, çok daha yavaş yapılır. Tuzak: C'de `0.1` gibi bir sabit `double`'dır.

```c
float scale_slow(float x) { return x * 0.1;  }   /* 0.1 double: hesap double'da */
float scale_fast(float x) { return x * 0.1f; }   /* 0.1f float: tek FPU komutu  */
```

![fpu.c'nin Cortex-M4F için derlenmesi: scale_slow üç kütüphane çağrısı, scale_fast tek vmul.f32 komutu](../images/types/10_fpu_arm.png)

```bash
make fpu_arm.lst
```

`scale_slow` üç kütüphane fonksiyonu çağırıyor (çevir, yazılımla çarp, geri çevir); `scale_fast` tek bir `vmul.f32` komutu. Sabitlerin sonuna `f` eklemek ve `sin` yerine `sinf` kullanmak, kesme gibi zamana duyarlı kodda büyük fark yaratır.

FPU'su olmayan çekirdeklerde kesirli sayılar tamsayıyla (sabit nokta, Q formatı) tutulur; bu yöntemi ADC ve filtrelerle birlikte Bölüm 21'de göreceğiz.

---

## 4.10 Özet

- Her onaltılık hane 4 bittir; register değerlerini hane hane oku. 0 ile başlayan sayı sekizliktir.
- İşaretsiz sayılar sarar ve bu tanımlıdır. İşaretli taşma <b>tanımsızdır</b>; derleyici onun olmayacağını varsayar.
- İkiye tümleyen: `-x == ~x + 1`, en üst bit işaret biti.
- Cortex-M4'te `int` ve `long` 32 bit, işaretçi 32 bit, <b>`char` işaretsiz</b>. Boyutu önemli her yerde `uint8_t`, `uint32_t` gibi `<stdint.h>` tiplerini kullan.
- Küçük tipler ifadede `int`'e terfi eder; işaretli ile işaretsiz karşılaşınca işaretli olan işaretsize çevrilir.
- Cortex-M4 little-endian'dır. Dışarıdan gelen veriyi byte byte birleştir; sensör verisini birleştirip işaretli tipe çevir; önce çarp, sonra böl.
- Kartın FPU'su sadece `float` içindir; sabitlere `f` ekle.

| Akılda kalsın | |
|---|---|
| `uint8_t` 255 + 1 | 0 (tanımlı) |
| `INT_MAX + 1` | Tanımsız davranış |
| `-1 < 1u` | Yanlış |
| ARM `sizeof(long)` / `char` | 4 / işaretsiz |
| `0x12345678` bellekte (Cortex-M) | `78 56 34 12` |
| `x * 0.1` (x `float`) | Yazılımla `double` çarpma |

---

## 4.11 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Bilgisayarda doğru çalışan byte kodu kartta yanlış sonuç veriyor | Düz `char` bilgisayarda işaretli, ARM'da işaretsiz | Sayılar için `int8_t`/`uint8_t` |
| Döngü hiç bitmiyor | `uint8_t` sayaç 255'ten 0'a sarıyor, koşul hep doğru | Sayacı `uint32_t` yap |
| Zaman aşımı kontrolü hiç tetiklenmiyor | `if (now - start < 0)` işaretsiz farkta hep yanlış | `if (now - start >= timeout)` |
| `-O0`'da çalışan kod `-O2`'de farklı sonuç veriyor | İşaretli taşma veya başka bir tanımsız davranış | `-Wall -Wextra`; sarma gerekiyorsa işaretsiz tip |
| Negatif ivme 65 000 civarında pozitif okunuyor | İki byte birleştirildi ama `int16_t`'ye çevrilmedi | <code>(int16_t)((hi &lt;&lt; 8) &#124; lo)</code> |
| ADC gerilimi hep 0 çıkıyor | `raw / 4095 * 3000`: önce bölme 0'a yuvarlıyor | Önce çarp, sonra böl |
| `float` hesabı beklenenden çok yavaş | `double` sabit veya fonksiyon | Sabitlere `f`, `sinf`/`sqrtf` |

---

## 4.12 Mini Proje

### Gereksinim

Belleğin herhangi bir bölgesini `xxd` biçiminde döken bir `hexdump()` fonksiyonu yaz. Onunla bir `uint32_t`'nin, negatif bir `int16_t`'nin, iki `float`'ın ve bir metnin (string) bellekteki byte'larına bak. Bu fonksiyonu Bölüm 22'de UART üzerinden kartın belleğini dökmek için tekrar kullanacağız.

### Tasarım

```text
 0000: 78 56 34 12 00 00 80 3f  xV4....?
 ^^^^  ^^^^^^^^^^^^^^^^^^^^^^^  ^^^^^^^^
 ofset 8 byte, onaltılık        ASCII (yazdırılamayanlar '.')
```

- Girdi `const void *data, size_t len`: Her tipin adresi verilebilsin.
- İçeride `const uint8_t *`'a çevirip byte byte oku. Her nesneyi byte byte okumak C'de her zaman güvenlidir.

### Kod

[`code/04_data_types/hexdump/hexdump.c`](../code/04_data_types/hexdump/hexdump.c):

```c
void hexdump(const void *data, size_t len)
{
    const uint8_t *p = (const uint8_t *)data;

    for (size_t off = 0; off < len; off += 8) {
        printf("%04zx: ", off);
        for (size_t i = 0; i < 8; i++) {
            if (off + i < len) {
                printf("%02x ", p[off + i]);
            } else {
                printf("   ");                 /* son satırı hizala */
            }
        }
        printf(" ");
        for (size_t i = 0; i < 8 && off + i < len; i++) {
            uint8_t c = p[off + i];
            putchar((c >= 0x20 && c < 0x7F) ? c : '.');   /* yazdırılabilir ASCII */
        }
        putchar('\n');
    }
}
```

### Test

![hexdump programının çıktısı: uint32_t, int16_t, float ve string'in bellekteki byte'ları](../images/types/12_hexdump.png)

```bash
cd ~/Embedded_System/code/04_data_types/hexdump
make run
```

Çıktıda kontrol et:

- `0x12345678` → `78 56 34 12`: little-endian.
- `int16_t -2` → `fe ff`: `0xFFFE`, ikiye tümleyen.
- `1.0f` → `00 00 80 3f`: bir `float`'ın bitleri bir tamsayınınkinden tamamen farklıdır.
- `"STM32F4"` 8 byte'tır: sondaki `00` metnin bitiş işaretidir ([Bölüm 7](07_pointers.md)).

---

## 4.13 Teorik Değerlendirme Soruları

1. `0x5A` sayısını ikilik ve onluk tabanda yaz. `0b1110 0011` onaltılık tabanda nedir?
2. 8 bitlik ikiye tümleyende −37'yi yaz. `0xC8` `int8_t` olarak hangi sayıdır?
3. İşaretsiz taşma ile işaretli taşma arasındaki fark nedir?
4. Cortex-M4'te `sizeof(long)` ve `sizeof(void *)` kaçtır? `char c = 200; if (c > 100)` koşulu bilgisayarda ve ARM'da nasıl sonuçlanır?
5. `uint8_t a = 0x0F;` iken `if (~a == 0xF0)` neden hiç doğru olmaz?
6. `uint32_t x = 0xAABBCCDD;` Cortex-M4'te belleğe hangi sırayla yazılır?

### Cevap Anahtarı

1. `0x5A` = `0101 1010` = 90. `1110 0011` = `0xE3`.
2. 37 = `0010 0101` → ters `1101 1010` → +1 = `1101 1011` = `0xDB`. `0xC8` = `1100 1000` → ters `0011 0111` + 1 = `0011 1000` = 56 → −56.
3. İşaretsiz aritmetik sarar (2<sup>n</sup>'e göre modülo) ve bu tanımlıdır. İşaretli taşma tanımsız davranıştır; derleyici olmayacağını varsayarak kodu değiştirebilir.
4. 4 ve 4. 200 bir `char`'a atanıyor: bilgisayarda `char` işaretli, c = −56, koşul yanlış; ARM'da işaretsiz, c = 200, koşul doğru.
5. `a` önce `int`'e terfi eder; `~a` = `0xFFFF FFF0`, bu `0xF0`'a eşit değildir.
6. Adres+0: `DD`, +1: `CC`, +2: `BB`, +3: `AA`.

---

## 4.14 Uygulamalı Lab ve Kodlama Soruları

Çözümler: [`code/04_data_types/lab/`](../code/04_data_types/lab/).

<b>Lab 4.1 — Dönüşüm tablosu.</b> Hesap makinesi kullanmadan tabloyu doldur.

| Onluk | İkilik | Onaltılık | `int8_t`/`int16_t` olarak |
|---|---|---|---|
| 100 | ? | ? | ? |
| ? | `1000 0000` | ? | ? |
| ? | ? | `0xF6` | ? |
| ? | ? | `0x8001` | ? |

<b>Çözüm:</b>

| Onluk | İkilik | Onaltılık | İşaretli olarak |
|---|---|---|---|
| 100 | `0110 0100` | `0x64` | 100 |
| 128 | `1000 0000` | `0x80` | −128 |
| 246 | `1111 0110` | `0xF6` | −10 |
| 32769 | `1000 0000 0000 0001` | `0x8001` | −32767 |

<b>Lab 4.2 — Çıktıyı tahmin et.</b> [`predict.c`](../code/04_data_types/lab/predict.c)'deki satırların çıktısını önce kâğıda yaz, sonra `make predict && ./predict` ile kontrol et.

```c
uint8_t  a = 0x80;   int8_t  b = (int8_t)a;       /* (1) b      */
uint16_t c = 40000;  int16_t d = (int16_t)c;      /* (2) d      */
uint8_t  e = 10, f = 20;                          /* (3) e - f  */
unsigned int g = 3;  int h = -5;                  /* (4) g + h > 0 ? */
/* (5) 7 / 2, -7 / 2, -7 % 2        (6) (int8_t)(0x7F + 1)
   (7) sizeof('A')                  (8) (uint8_t)300            */
```

<b>Çözüm:</b>

| # | Çıktı | Açıklama |
|---|---|---|
| 1 | −128 | `0x80` işaretli 8 bitte −128 |
| 2 | −25536 | 40000 − 65536 |
| 3 | −10 | İkisi de `int`'e terfi eder; çıkarma `int`'te |
| 4 | evet | `h` işaretsize çevrilir: 3 + 4 294 967 291 > 0 |
| 5 | 3, −3, −1 | Bölme sıfıra doğru keser; kalan bölünenin işaretini alır |
| 6 | −128 | 128 → `int8_t` |
| 7 | 4 | C'de karakter sabiti `int`'tir |
| 8 | 44 | 300 − 256 |

<b>Lab 4.3 — Hata bul.</b> [`bugs.c`](../code/04_data_types/lab/bugs.c)'deki üç fonksiyon yanlış sonuç veriyor. Derleyici uyarılarını ve çıktıyı oku, hataları bul.

```c
uint64_t month_in_ms(void)            /* (A) Beklenen: 2592000000 */
{
    uint64_t ms = 1000 * 60 * 60 * 24 * 30;
    return ms;
}

unsigned clear_buffer(uint8_t *buf)   /* (B) Beklenen: 300 */
{
    unsigned count = 0;
    for (uint8_t i = 0; i < 300 && count < 1000; i++) {
        buf[i] = 0;
        count++;
    }
    return count;
}

int16_t average(const int16_t *t, uint16_t n)   /* (C) {-10, -5, 3} için beklenen: -4 */
{
    uint32_t sum = 0;
    for (uint16_t i = 0; i < n; i++) {
        sum += t[i];
    }
    return sum / n;
}
```

![bugs.c'nin derlenmesi: -Woverflow ve -Wtype-limits uyarıları ve üç yanlış sonuç](../images/types/13_lab_bugs.png)

<b>Çözüm</b> ([`bugs_fixed.c`](../code/04_data_types/lab/bugs_fixed.c)):

- (A) Sağ taraf `int`'te hesaplanır ve taşar; sonucun `uint64_t`'ye atanması çarpmanın tipini değiştirmez. Düzeltme: `UINT64_C(1000) * 60u * 60u * 24u * 30u`.
- (B) `uint8_t i` en fazla 255 olur, `i < 300` hep doğrudur; `i` 255'ten 0'a sarar. Düzeltme: `uint32_t i`.
- (C) `sum` işaretsiz: −10 eklemek 2<sup>32</sup> − 10 eklemektir ve bölme de işaretsiz yapılır. Düzeltme: `int32_t sum` ve `return (int16_t)(sum / n);`.

---

## 4.15 Mülakat Soruları ve Cevapları

<b>S1. (Canlı kodlama) Çalıştığı sistemin little-endian mı big-endian mı olduğunu bulan bir fonksiyon yaz.</b>

<b>İdeal cevap:</b>

```c
int is_little_endian(void)
{
    uint32_t value = 1;
    return *(const uint8_t *)&value == 1;
}
```

Konuşarak: "1'i 32 bitlik bir değişkene koyuyorum. Little-endian'da en düşük byte en düşük adrestedir, yani ilk byte 1 olur. Adresi `uint8_t` işaretçisine çevirip ilk byte'ı okuyorum."

<b>Ek puan:</b> Gerçek kodda çalışma anında kontrol etmek yerine `load_be32` gibi byte sırasından bağımsız okuma fonksiyonları kullanıldığını söylemek.

---

<b>S2. Aşağıdaki kod ne yazdırır?</b>

```c
unsigned int a = 6;
int b = -20;
(a + b > 6) ? puts("> 6") : puts("<= 6");
```

<b>İdeal cevap:</b> `"> 6"`. `a + b`'de `b` işaretsize çevrilir: −20 → 4 294 967 276. Toplam 6'dan büyüktür. İşaretli ile işaretsizi aynı ifadede karıştırmak bu yüzden tehlikelidir; `-Wsign-compare` uyarır.

<b>Mülakatçı neyi ölçüyor?</b> C'nin dönüşüm kurallarını bilip bilmediğini. Yanlış cevaplayanların çoğu "−14, 6'dan küçük" diye düşünür.

---

<b>S3. Cortex-M4'te `sizeof(int)` kaçtır? Düz `char` işaretli midir?</b>

<b>İdeal cevap:</b> Cortex-M4'te `int` 4 byte'tır, ama standart sadece en az 16 bit garanti eder; 8 bitlik AVR'de 2 byte'tır. `char`'ın işaretini de standart platforma bırakır: x86'da işaretli, ARM'da işaretsizdir. Bu yüzden boyutun önemli olduğu her yerde `<stdint.h>` tiplerini kullanırım, `char`'ı sadece metin için.

<b>Sık yapılan hata:</b> "int her zaman 4 byte'tır" demek.

---

<b>S4. İşaretsiz ve işaretli taşma arasındaki fark nedir? Neden önemlidir?</b>

<b>İdeal cevap:</b> İşaretsiz aritmetik sarar ve bu tanımlıdır; zamanlayıcı sayaçlarında ve `now - start >= timeout` gibi karşılaştırmalarda güvenle kullanılır. İşaretli taşma tanımsız davranıştır: Derleyici taşmanın olmayacağını varsayarak kodu optimize eder; örneğin `x + 1 > x` `-O2`'de sabit `1`'e dönüşür. Sarma istiyorsam işaretsiz tip kullanırım; işaretli hesaplarda taşmayı önceden kontrol ederim (`if (a > INT_MAX - b)`).

---

<b>S5. (Canlı kodlama) 32 bitlik bir sayının byte sırasını ters çeviren fonksiyonu yaz.</b>

<b>İdeal cevap:</b>

```c
uint32_t swap32(uint32_t v)
{
    return ((v & 0x000000FFu) << 24) |
           ((v & 0x0000FF00u) << 8)  |
           ((v & 0x00FF0000u) >> 8)  |
           ((v & 0xFF000000u) >> 24);
}
```

Konuşarak: "Her byte'ı maskeyle ayırıp yeni yerine kaydırıyorum. İşaretsiz tip kullanıyorum ki sağa kaydırmada işaret biti kopyalanmasın. Cortex-M'de GCC bunu tek bir `REV` komutuna çevirir."

<b>Sık yapılan hata:</b> İşaretli tip kullanmak.

---

<b>S6. `#define SECONDS_PER_YEAR (60 * 60 * 24 * 365)` ifadesinde bir sorun var mı?</b>

<b>İdeal cevap:</b> Değer 31 536 000'dir; 32 bitlik `int`'e sığar ama 16 bitlik `int`'li bir platformda taşar. Taşınabilir yazım: `(60UL * 60UL * 24UL * 365UL)`; `UL` ile hesap en az 32 bitlik `unsigned long`'da yapılır. Aynı tuzağın 32 bitte görülen hali: 30 günün milisaniyesi `INT_MAX`'ı aşar ([Lab 4.3](#414-uygulamalı-lab-ve-kodlama-soruları)).

<b>Mülakatçı neyi ölçüyor?</b> Sabitlerin de bir tipi olduğunu bilmeni.

---

## 4.16 Kaynakça

- ISO/IEC 9899:2011 (C11), ücretsiz son taslak <i>N1570</i> ([open-std.org](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf)). §6.2.5 (tipler), §6.3.1 (dönüşümler), §7.20 (`<stdint.h>`).
- Arm, <i>IHI 0042: Procedure Call Standard for the Arm Architecture (AAPCS32)</i>, 2024Q3. Bölüm 8.1.
- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.2.6 (endianness).
- Brian W. Kernighan, Dennis M. Ritchie, <i>The C Programming Language</i>, 2. baskı, Prentice Hall, 1988. Bölüm 2.
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions for Would-be Embedded Programmers"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/).
- John Regehr, ["A Guide to Undefined Behavior in C and C++"](https://blog.regehr.org/archives/213).

---

[← Bölüm 3: Datasheet ve Reference Manual Okumak](03_reading_datasheets.md) · [İçindekiler](README.md) · [Bölüm 5: Bit Düzeyinde İşlemler →](05_bitwise_operations.md)
