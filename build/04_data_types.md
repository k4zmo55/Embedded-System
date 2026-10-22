<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 4 — Veri Tipleri, Sayı Sistemleri ve Bellekte Gösterim

> <b>Bu bölümde:</b>
> - C programlarını önce bilgisayarında derleyip çalıştırarak denemeyi öğreneceksin.
> - İkilik, onaltılık ve onluk sayılar arasında hızlı dönüşüm yapacak, register değerlerini bit bit okuyacaksın.
> - İşaretsiz sayıların sarmasını (wrap-around), işaretli sayıların ikiye tümleyen gösterimini ve işaretli taşmanın neden <b>tanımsız davranış</b> olduğunu göreceksin.
> - C tiplerinin Cortex-M4'teki boyutlarını belgeden (AAPCS) ve derleyiciden öğrenecek, `char`'ın ARM'da işaretsiz olduğunu göreceksin.
> - `<stdint.h>` tiplerini, tamsayı terfisini ve olağan aritmetik dönüşümleri; mülakatlarda en çok sorulan tip tuzaklarını çözeceksin.
> - Endianness'ı, sensör ve ADC verisinin çözülmesini, `float` ile sabit noktalı sayıları öğreneceksin.
>
> <b>Ön koşul:</b> [Bölüm 1](01_introduction.md) — ilk program ve register yazımı, [Bölüm 3](03_reading_datasheets.md) — belgelerden alıntı okumak. C'yi hiç bilmiyorsan değişken, `if`, `for` ve fonksiyon kavramlarını bir giriş kaynağından (ör. K&R'nin ilk bölümü) bir akşamda gözden geçirmen yeterli.

---

## 4.1 C'yi Önce Bilgisayarda Denemek

Kısım II'nin konuları (tipler, bit işlemleri, işaretçiler, bellek) donanımdan bağımsızdır. Bunları her seferinde karta yüklemek yerine <b>bilgisayarında</b> derleyip çalıştırmak çok daha hızlıdır: sonucu `printf` ile anında görürsün. Kartta farklı davranan durumlar (tip boyutları, `char`'ın işareti, FPU) ise doğrudan ARM derleyicisinin çıktısından okunur.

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
    printf("sayac    = 0x%X\n", sayac);      /* %X : onaltılık (büyük harf)  */
    printf("sayac    = 0x%08X\n", sayac);    /* %08X: 8 haneye sıfırla doldur */
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra merhaba.c -o merhaba
./merhaba
```

> [!IMPORTANT]
> Her zaman <b>`-Wall -Wextra`</b> ile derle ve uyarıları hata gibi ciddiye al. Bu bölümdeki tuzakların çoğunu derleyici zaten görür; uyarıyı okumayan programcı görmez.

Bölümün bütün kodları: [`code/04_data_types/`](../code/04_data_types/). `make` hepsini derler.

---

## 4.2 Bit, Byte ve Sayı Sistemleri

Bilgisayar her şeyi <b>bit</b> (0 veya 1) olarak tutar. Gömülü yazılımda en çok kullanılan gruplar:

| Ad | Bit | Cortex-M'de |
|---|---|---|
| bit | 1 | Bir register alanının en küçük birimi |
| nibble | 4 | Tek bir onaltılık hane |
| byte | 8 | Belleğin adreslenebilen en küçük birimi |
| halfword | 16 | `uint16_t` |
| <b>word</b> | <b>32</b> | Register genişliği, `uint32_t` |
| doubleword | 64 | `uint64_t` |

> [!NOTE]
> "Word" kelimesinin boyutu mimariye bağlıdır. Arm belgelerinde (ve RM0090'da) word <b>32 bit</b> demektir; x86 belgelerinde ise tarihsel olarak 16 bittir. Bir belgede "word" gördüğünde hangi mimarinin belgesi olduğuna bak.

### Üç sayı sistemi

Aynı sayının üç yazılışı:

| Onluk | İkilik | Onaltılık | C'de yazımı |
|---|---|---|---|
| 0 | `0000` | `0` | `0`, `0x0` |
| 5 | `0101` | `5` | `5`, `0x5`, `0b0101` |
| 10 | `1010` | `A` | `10`, `0xA` |
| 15 | `1111` | `F` | `15`, `0xF` |
| 255 | `1111 1111` | `FF` | `255`, `0xFF` |
| 4096 | `0001 0000 0000 0000` | `1000` | `4096`, `0x1000` |

<b>Onaltılık (hexadecimal)</b> gömülü yazılımın ana dilidir; çünkü her onaltılık hane tam olarak 4 bite (bir nibble'a) karşılık gelir. 32 bitlik bir register 8 onaltılık haneyle yazılır ve her hane doğrudan 4 biti gösterir. Bu tabloyu ezberlemen işini çok hızlandırır:

| Hane | Bitler | Hane | Bitler | Hane | Bitler | Hane | Bitler |
|---|---|---|---|---|---|---|---|
| `0` | `0000` | `4` | `0100` | `8` | `1000` | `C` | `1100` |
| `1` | `0001` | `5` | `0101` | `9` | `1001` | `D` | `1101` |
| `2` | `0010` | `6` | `0110` | `A` | `1010` | `E` | `1110` |
| `3` | `0011` | `7` | `0111` | `B` | `1011` | `F` | `1111` |

### Bir register değerini okumak

[Bölüm 1](01_introduction.md)'in mini projesinde `GPIOD_MODER`'e `0x5500 0000` yazdık. Bunu bit bit açalım:

| Bitler | 31:30 | 29:28 | 27:26 | 25:24 | 23:0 |
|---|---|---|---|---|---|
| Alan | `MODER15` | `MODER14` | `MODER13` | `MODER12` | `MODER11` … `MODER0` |
| İkilik | `01` | `01` | `01` | `01` | hepsi `00` |
| Onaltılık hane | `5` (bit 31:28 = `0101`) | | `5` (bit 27:24 = `0101`) | | `00 0000` |

Dört pin de `01`, yani genel amaçlı çıkış.

`GPIOA_MODER`'in reset değeri `0xA800 0000` ([3.6](03_reading_datasheets.md#36-register-haritası-ve-adres-hesabı)): `A` = `1010`, `8` = `1000` → bit 31:26 = `10 10 10` → PA15, PA14, PA13 alternate function.

### Dönüşüm yöntemleri

<b>İkilikten onluğa:</b> Her 1 bitinin basamak değerini topla. `0b1011 0010` = 128 + 32 + 16 + 2 = <b>178</b>.

<b>Onluktan ikiliğe:</b> Sayıyı sırayla 2'ye böl, kalanları sondan başa yaz; ya da büyükten küçüğe 2'nin kuvvetlerini çıkar. 178 = 128 + 50 → 50 = 32 + 18 → 18 = 16 + 2 → bitler 7, 5, 4, 1 → `1011 0010`.

<b>İkilikle onaltılık arası:</b> Sağdan 4'erli grupla, her grubu tablodan oku. `1011 0010` = `B2`. Tersi de aynı: `0x3C` = `0011 1100`.

<b>Onaltılıktan onluğa:</b> `0xB2` = 11 × 16 + 2 = 178. Büyük sayılarda hesap makinesi kullan; mülakatta ise 2'nin kuvvetlerini bilmek yeter:

| 2<sup>n</sup> | Değer | Onaltılık | Akılda kalsın |
|---|---|---|---|
| 2<sup>8</sup> | 256 | `0x100` | 1 byte'ın değer sayısı |
| 2<sup>10</sup> | 1024 | `0x400` | 1 KB (Flash boyutu `0x0400` KB'tı, [3.14](03_reading_datasheets.md#314-mini-proje)) |
| 2<sup>12</sup> | 4096 | `0x1000` | 12 bitlik ADC'nin değer sayısı |
| 2<sup>16</sup> | 65 536 | `0x1 0000` | 16 bitlik zamanlayıcının sayma aralığı |
| 2<sup>20</sup> | 1 048 576 | `0x10 0000` | 1 MB |
| 2<sup>31</sup> | 2 147 483 648 | `0x8000 0000` | `INT32_MAX` + 1 |
| 2<sup>32</sup> | 4 294 967 296 | `0x1 0000 0000` | 32 bitin değer sayısı |

### C'de sayı yazımı ve sekizlik tuzağı

```c
uint32_t a = 178;            /* onluk                              */
uint32_t b = 0xB2;           /* onaltılık                          */
uint32_t c = 0b10110010;     /* ikilik: GCC uzantısı, C23'te standart */
uint32_t d = 0262;           /* SEKİZLİK! 0 ile başlayan sayı = 178    */
uint32_t e = 010;            /* 8'dir, 10 değil                    */
```

0 ile başlayan bir sayı C'de <b>sekizlik</b> (octal) tabandır. Bir tabloyu hizalamak için `010`, `020` gibi yazan programcı 8 ve 16 elde eder. MISRA C bu yüzden sekizlik sabitleri yasaklar.

---

## 4.3 İşaretsiz Tamsayılar ve Sarma

n bitlik işaretsiz (unsigned) bir tamsayı <b>0 … 2<sup>n</sup> − 1</b> aralığındadır: `uint8_t` 0…255, `uint16_t` 0…65 535, `uint32_t` 0…4 294 967 295.

Aralığın dışına çıkıldığında ne olur? C standardı işaretsiz aritmetiğin <b>hiçbir zaman taşmadığını</b>, sonucun 2<sup>n</sup>'e göre <b>modülo</b> alındığını söyler:

![C11 standardı 6.2.5p9: işaretsiz işlenenlerle yapılan bir hesap asla taşmaz, sonuç modülo alınır](../images/types/c11_unsigned_wrap.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.2.5 paragraf 9, s. 40</sub>

Yani `uint8_t` için 255 + 1 = 0, 0 − 1 = 255. Bu davranışa <b>sarma</b> (wrap-around) denir ve <b>tanımlıdır</b>: her derleyicide, her optimizasyon seviyesinde aynı sonucu verir.

```c
uint8_t  c = 255;  c++;        /* c = 0           */
uint32_t t = 0u - 1u;          /* t = 0xFFFFFFFF  */
```

Gömülü sistemde sarma sürekli karşına çıkar: 16 bitlik bir zamanlayıcı sayacı 65 535'ten 0'a döner, 32 bitlik milisaniye sayacı yaklaşık 49,7 günde bir başa döner. Bölüm 18'de sarmaya dayanıklı zaman karşılaştırmasının (`now - start >= timeout`) tam da bu modülo davranışı sayesinde çalıştığını göreceksin.

> [!WARNING]
> İşaretsiz çıkarma <b>asla negatif olmaz</b>: `now - start` (5 − 10), −5 değil 4 294 967 291'dir. `if (now - start < 0)` koşulu her zaman yanlıştır; derleyici `-Wextra` ile uyarır ([4.7](#47-tamsayı-terfisi-ve-olağan-aritmetik-dönüşümler)).

---

## 4.4 Negatif Sayılar: İkiye Tümleyen Gösterim

Negatif sayıları bitlerle göstermenin birkaç yolu düşünülmüştür:

| Gösterim | −5 (8 bit) | Sorun |
|---|---|---|
| İşaret-büyüklük (sign-magnitude) | `1000 0101` | İki sıfır var (+0, −0); toplama devresi karmaşık |
| Bire tümleyen (ones' complement) | `1111 1010` | Yine iki sıfır |
| <b>İkiye tümleyen (two's complement)</b> | <b>`1111 1011`</b> | <b>Tek sıfır; toplama ve çıkarma işaretsizle aynı devre</b> |

Bütün modern işlemciler (Cortex-M dahil) <b>ikiye tümleyen</b> kullanır. C23 standardı da artık ikiye tümleyeni zorunlu kılar.

### Nasıl hesaplanır?

Bir sayının negatifini almak için: <b>bütün bitleri ters çevir, 1 ekle</b>. Yani `-x == ~x + 1`.

```
  +5 = 0000 0101
  ~5 = 1111 1010     (bitleri ters çevir)
 + 1 = 1111 1011     = −5
```

Tersi de aynı kuraldır: `1111 1011`'in bitlerini çevirip 1 eklersen `0000 0101` = 5 bulursun; demek ki sayı −5'tir.

<b>En üst bit (MSB) işaret bitidir:</b> 0 ise sayı sıfır veya pozitif, 1 ise negatiftir. n bitlik işaretli sayının aralığı <b>−2<sup>n−1</sup> … 2<sup>n−1</sup> − 1</b>'dir ve asimetriktir:

| Tip | En küçük | En büyük |
|---|---|---|
| `int8_t` | −128 (`0x80`) | 127 (`0x7F`) |
| `int16_t` | −32 768 (`0x8000`) | 32 767 (`0x7FFF`) |
| `int32_t` | −2 147 483 648 (`0x8000 0000`) | 2 147 483 647 (`0x7FFF FFFF`) |

Aynı bit deseni hangi tiple okunduğuna göre farklı bir sayıdır: `0xFF` `uint8_t` olarak 255, `int8_t` olarak −1'dir. Register'lar bitleri tutar; o bitlere anlamı <b>senin seçtiğin tip</b> verir.

### İşaretli taşma tanımsız davranıştır

İşaretsiz sayıların aksine, işaretli bir hesabın sonucu tipin aralığına sığmazsa C standardı hiçbir şey garanti etmez:

![C11 standardı 6.5p5: bir ifadenin sonucu tipinin aralığında değilse davranış tanımsızdır](../images/types/c11_signed_ub.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.5 paragraf 5, s. 76</sub>

<b>Tanımsız davranış</b> (undefined behavior, UB) "sonuç rastgele olur" demek değildir; "derleyici bu durumun <b>hiç olmayacağını varsayabilir</b>" demektir. Optimizasyon yapan derleyici bu varsayımı kullanır. Şu fonksiyona bakalım ([`overflow.c`](../code/04_data_types/overflow.c)):

```c
int will_grow(int x)
{
    int next = x + 1;              /* x = INT_MAX iken tanımsız davranış */
    return next > x;
}
```

Matematikte `x + 1 > x` her zaman doğrudur. `int`'te ise `x = INT_MAX` iken `x + 1` taşar. Aynı kodu iki optimizasyon seviyesiyle derleyelim:

![overflow programının -O0 ve -O2 ile derlenmiş iki sürümünün farklı sonuç vermesi](../images/types/03_overflow.png)

```bash
make overflow-O0 overflow-O2
./overflow-O0
./overflow-O2
```

`-O0`'da işlemci toplamayı gerçekten yapar, sonuç sarar (INT_MIN olur) ve karşılaştırma 0 verir. `-O2`'de derleyici "işaretli taşma olamaz, o halde `x + 1 > x` her zaman doğrudur" diye düşünür ve fonksiyonu <b>tek bir `return 1;`</b> yapar. Cortex-M4 için derlenen kod bunu açıkça gösterir:

![will_grow fonksiyonunun Cortex-M4 için -O2 ile derlenmiş hali: movs r0, #1](../images/types/04_overflow_arm.png)

```bash
make overflow_arm.lst
grep -A2 '<will_grow>:' overflow_arm.lst
```

> [!CAUTION]
> Tanımsız davranış içeren kod "bugün çalışıyor" olabilir; derleyici sürümü veya optimizasyon seviyesi değiştiğinde sessizce bozulur. Gömülü sistemde bu, sahadaki cihazın bir yazılım güncellemesinden sonra arızalanması demektir. Sarma istiyorsan <b>işaretsiz</b> tip kullan.

İşaretli taşmayı çalışırken yakalamanın yolu GCC ve Clang'in <b>UBSan</b> (Undefined Behavior Sanitizer) aracıdır. [4.7](#47-tamsayı-terfisi-ve-olağan-aritmetik-dönüşümler)'de bir örneğini göreceksin.

---

## 4.5 C'nin Tamsayı Tipleri ve Boyutları

C standardı temel tiplerin boyutlarını <b>sabitlemez</b>, sadece en küçük aralıklarını belirler:

| Tip | Standardın garantisi | Cortex-M4 (AAPCS) | x86-64 Linux | x86-64 Windows |
|---|---|---|---|---|
| `char` | en az 8 bit | 8 bit, <b>işaretsiz</b> | 8 bit, işaretli | 8 bit, işaretli |
| `short` | en az 16 bit | 16 | 16 | 16 |
| `int` | en az 16 bit | 32 | 32 | 32 |
| `long` | en az 32 bit | <b>32</b> | <b>64</b> | 32 |
| `long long` | en az 64 bit | 64 | 64 | 64 |
| işaretçi | — | 32 | 64 | 64 |
| `float` / `double` | — | 32 / 64 | 32 / 64 | 32 / 64 |

Örneğin 16 bitlik MSP430 veya 8 bitlik AVR'de `int` 16 bittir. Aynı kod Cortex-M4'te 32 bitte çalışır. Bu yüzden "int 4 byte'tır" diye düşünen kod taşınabilir değildir.

### Belgeden: AAPCS

Bir mimaride C tiplerinin boyutlarını o mimarinin <b>ABI</b>'si (Application Binary Interface) belirler. Arm için bu belge <b>AAPCS</b>'tir (Procedure Call Standard for the Arm Architecture):

![AAPCS32 Bölüm 5.1: temel veri tiplerinin byte boyutları ve hizalamaları; işaretçi satırları işaretli](../images/types/aapcs_fundamental.png)

<sub>Kaynak: Arm IHI 0042 AAPCS32 (Procedure Call Standard for the Arm Architecture), 2024Q3, Bölüm 5.1 "Fundamental Data Types", s. 13</sub>

Tablo makine tiplerini verir: word 4 byte ve 4 byte hizalı, işaretçiler 4 byte. "Bit 0 of a code pointer indicates the target instruction set type (0 Arm, 1 Thumb)" notu, [1.8](01_introduction.md#18-derle-yükle-çalıştır)'de vektör tablosunda gördüğümüz <b>+1 Thumb bitinin</b> kaynağıdır. C tiplerinin bu makine tiplerine eşlenmesi ise belgenin 8. bölümündeki tablodadır:

![AAPCS32 Bölüm 8.1.1: C tiplerinin Arm makine tiplerine eşlenmesi; char satırı ve long satırları işaretli](../images/types/aapcs_c_types.png)

<sub>Kaynak: Arm IHI 0042 AAPCS32, 2024Q3, Bölüm 8.1.1 "Arithmetic Types", s. 30</sub>

İki önemli satır: <b>`char` işaretsiz bir byte'tır</b> (not sütunu: "LDRB is unsigned", yani byte'ı işaretsiz yükleyen komut kullanılır) ve <b>`long` bir word'dür</b> (4 byte).

### Derleyiciye sormak

Belgeyi doğrulamanın en kesin yolu derleyiciye sormaktır. GCC, hedef için tanımladığı bütün makroları `-dM -E` ile listeler:

![arm-none-eabi-gcc'nin tanımladığı tip boyutu makroları: long 4 byte, char işaretsiz, int32_t long int](../images/types/01_arm_types.png)

```bash
echo | arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -dM -E - | grep -E "__SIZEOF_|__CHAR_UNSIGNED__|__INT32_TYPE__"
```

Bu yöntem kartı hiç bağlamadan, sadece derleyiciyle doğruluk kontrolü yapmanı sağlar. [Bölüm 8](08_structs.md)'de aynı amaçla `_Static_assert` kullanacağız.

### `char`'ın işareti

C standardı düz `char`'ın işaretli mi işaretsiz mi olacağını derleyiciye bırakır:

![C11 standardı 6.2.5p15: char, signed char veya unsigned char ile aynı aralığa ve davranışa sahip olacak şekilde tanımlanır](../images/types/c11_char.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.2.5 paragraf 15, s. 41</sub>

x86'da `char` işaretli, ARM'da işaretsizdir. Bilgisayarda çalışıp kartta bozulan klasik bir kod:

```c
char c = 0xFF;
if (c == -1) {          /* x86'da doğru (c = -1), ARM'da yanlış (c = 255) */
    ...
}

char ch;
while ((ch = getchar()) != EOF) {   /* ARM'da sonsuz döngü: ch hiçbir zaman -1 olamaz */
    ...
}
```

<b>Kural:</b> Düz `char`'ı sadece <b>metin karakteri</b> için kullan. Sayı veya ham byte için her zaman `uint8_t` ya da `int8_t` yaz. (`getchar()` zaten `int` döndürür; dönüş değerini `int`'te tut.)

---

## 4.6 `<stdint.h>`: Boyutu Belli Tipler

Gömülü yazılımda bir değişkenin boyutu çoğu zaman donanım tarafından belirlenir: 32 bitlik register, 16 bitlik sensör verisi, 8 bitlik UART karakteri. Bu yüzden C99'dan beri `<stdint.h>` başlığındaki tipler kullanılır:

| Tip ailesi | Örnek | Anlamı | Ne zaman? |
|---|---|---|---|
| Tam genişlik (exact-width) | `uint8_t`, `int16_t`, `uint32_t`, `int64_t` | Tam olarak n bit | Register'lar, protokol alanları, bellek düzeninin önemli olduğu her yer |
| En az (least) | `uint_least16_t` | En az n bit, en küçük tip | Tam genişliğin bulunmadığı egzotik mimariler |
| Hızlı (fast) | `uint_fast8_t` | En az n bit, en hızlı tip | Döngü sayaçları, yerel hesaplar |
| İşaretçi boyutunda | `uintptr_t`, `intptr_t` | Bir adresi tutabilecek tamsayı | Adresle aritmetik ([Bölüm 7](07_pointers.md)) |
| En büyük | `uintmax_t` | En geniş tamsayı | Nadiren |

Cortex-M4'te `uint_fast8_t` ve `uint_fast16_t` aslında 32 bittir ([4.5](#45-cnin-tamsayı-tipleri-ve-boyutları)'teki derleyici çıktısı: `__INT_FAST8_TYPE__ int`). Çünkü 32 bitlik bir işlemci 8 bitlik değişkenle hesap yaparken sonucu her adımda 8 bite kırpmak için fazladan komut harcar. Sadece bir döngü sayacı için `uint8_t` yerine `uint32_t` (veya `uint_fast8_t`) kullanmak hem daha hızlı hem de [Lab 3.4](#415-uygulamalı-lab-ve-kodlama-soruları)'teki tuzaktan uzak tutar.

<b>Diğer yararlı başlıklar ve tipler:</b>

- `<stdbool.h>`: `bool`, `true`, `false`. (C23'te anahtar kelime oldu.)
- `<stddef.h>`: `size_t` (nesne boyutu, `sizeof`'un tipi, işaretsiz), `ptrdiff_t`, `NULL`, `offsetof`.
- `<limits.h>`: `INT_MAX`, `CHAR_BIT`... ve `<stdint.h>` içinde `UINT32_MAX`, `INT16_MIN`...

### `int32_t` ARM'da `long int`'tir: `<inttypes.h>`

[4.5](#45-cnin-tamsayı-tipleri-ve-boyutları)'teki derleyici çıktısında ilginç bir satır vardı: `__INT32_TYPE__ long int`. Arm GNU Toolchain'in C kütüphanesinde (newlib) `int32_t`, `int` değil `long` olarak tanımlıdır. İkisi de 32 bit olduğu için hesaplarda fark yoktur, ama `printf` biçimi farklıdır:

![arm-none-eabi-gcc'nin int32_t'yi %d ile yazdırırken verdiği -Wformat uyarısı](../images/types/02_stdint_warn.png)

```bash
make stdint_arm_warn
```

Bilgisayarda uyarısız derlenen `printf("%d", x)` kartta uyarı verir (ve 64 bitlik bir platformda `long` için yanlış sonuç da verebilir). Taşınabilir çözüm `<inttypes.h>`'deki biçim makrolarıdır ([`stdint_demo.c`](../code/04_data_types/stdint_demo.c)):

```c
#include <inttypes.h>

int32_t  temp = -40;
uint32_t tick = 4000000000u;
uint8_t  reg  = 0xA5;

printf("temp = %" PRId32 "\n", temp);    /* "%" "ld" "\n" gibi açılır     */
printf("tick = %" PRIu32 "\n", tick);
printf("reg  = 0x%02" PRIX8 "\n", reg);
```

### Sabitlerin tipi ve sonekler

`1000` gibi bir sayı sabitinin tipi `int`'tir. Büyük hesapları baştan doğru tipte başlatmak için sonek kullan:

| Yazım | Tip (Cortex-M4) |
|---|---|
| `1000` | `int` |
| `1000u` | `unsigned int` |
| `1000ul` | `unsigned long` |
| `1000ull` | `unsigned long long` (64 bit) |
| `UINT32_C(1000)` | `uint32_t`'ye uygun sabit (`<stdint.h>`) |
| `UINT64_C(1000)` | `uint64_t`'ye uygun sabit |

Register maskelerinde `1u << 3` yazmamızın sebebi buydu: `1 << 31` işaretli `int`'te taşar (tanımsız), `1u << 31` ise tanımlıdır ([Bölüm 5](05_bitwise_operations.md)).

---

## 4.7 Tamsayı Terfisi ve Olağan Aritmetik Dönüşümler

Mülakatlarda en çok sorulan tip soruları bu bölümden çıkar. İki kural her şeyi açıklar.

### Kural 1 — Tamsayı terfisi (integer promotion)

`int`'ten küçük tipler (`char`, `short`, `uint8_t`, `int16_t`, `bool`...) bir ifadede kullanılmadan önce <b>`int`'e</b> çevrilir:

![C11 standardı 6.3.1.1p2: int tüm değerleri gösterebiliyorsa değer int'e çevrilir; bunlara tamsayı terfisi denir](../images/types/c11_promotion.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.3.1.1 paragraf 2–3, s. 51</sub>

Yani iki `uint8_t`'yi topladığında toplama 8 bitte değil, 32 bitlik `int`'te yapılır. Sonuç `uint8_t`'ye ancak geri atandığında kırpılır. İşaretli kutudaki cümle de önemli: `char`'ın işaretli mi olduğu uygulamaya bağlı olduğu için terfi sonucu da platforma göre değişir ([4.5](#45-cnin-tamsayı-tipleri-ve-boyutları)).

### Kural 2 — Olağan aritmetik dönüşümler (usual arithmetic conversions)

İki işlenen farklı tipteyse (terfiden sonra) ortak bir tipe çevrilir. Tamsayılar için en tehlikeli adım işaretlidir:

![C11 standardı 6.3.1.8: işaretsiz işlenenin rütbesi büyük veya eşitse işaretli işlenen işaretsiz tipe çevrilir](../images/types/c11_usual_conv.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.3.1.8 paragraf 1, s. 53</sub>

İşaretli bir `int` ile işaretsiz bir `unsigned int` karşılaşırsa (ikisinin "rütbesi" eşittir), <b>işaretli olan işaretsize çevrilir</b>. −1 işaretsize çevrilince 4 294 967 295 olur.

### Yedi tuzak

[`promotions.c`](../code/04_data_types/promotions.c) programı bu kuralların sonuçlarını gösterir. Çalıştırmadan önce her satırın sonucunu tahmin etmeye çalış:

![promotions programının çıktısı: yedi tip dönüşümü tuzağının sonuçları](../images/types/06_promotions.png)

```bash
make promotions
./promotions
```

| # | Kod | Sonuç | Neden? |
|---|---|---|---|
| 1 | `uint8_t a = 200, b = 100; uint8_t s = a + b;` | `a + b` = 300, `s` = 44, `a + b > 255` doğru | Toplama `int`'te yapılır; 300, `uint8_t`'ye atanırken 300 mod 256 = 44 olur |
| 2 | `uint8_t x = 0xF0; ~x == 0x0F` | <b>yanlış</b> | `x` önce `int`'e terfi eder (`0x0000 00F0`), `~` sonrası `0xFFFF FF0F` |
| 3 | `int i = -1; unsigned u = 1; i < u` | <b>yanlış</b> | `i` işaretsize çevrilir: 4 294 967 295 < 1 yanlış |
| 4 | `-1 < sizeof(int)` | <b>yanlış</b> | `sizeof` işaretsiz `size_t` döndürür; −1 dev bir sayıya dönüşür |
| 5 | `unsigned now = 5, start = 10; now - start < 0` | <b>her zaman yanlış</b> | İşaretsiz fark negatif olamaz |
| 6 | `unsigned six = 6; int m = -20; six + m > 6` | <b>doğru</b> ("> 6") | `m` işaretsize çevrilir: 6 + 4 294 967 276 = 4 294 967 282 |
| 7 | `uint16_t m = 0xFFFF; uint32_t p = m * m;` | Doğru görünür ama <b>tanımsız</b> | İki `uint16_t` `int`'e terfi eder; 65535 × 65535 `INT_MAX`'ı aşar |

### Derleyici bunları görüyor

`-Wall -Wextra` bu tuzakların çoğunu yakalar:

![promotions.c'nin -Wall -Wextra ile derlenmesi: -Wsign-compare ve -Wtype-limits uyarıları](../images/types/07_warnings.png)

```bash
make warnings
```

Sadece 7. tuzağı derleyici göremez: kod geçerlidir, taşma çalışma zamanında, değerlere bağlı olarak oluşur. Bunu UBSan yakalar:

![ub_mul programı: normal derlemede doğru görünen sonuç, UBSan ile derlemede tanımsız davranışta durma](../images/types/05_ub_san.png)

```bash
make ub_mul ub_mul-san
./ub_mul
./ub_mul-san
```

`-fsanitize=undefined` işaretli taşmaları, sıfıra bölmeleri, sınır dışı kaydırmaları çalışma sırasında kontrol eden kod ekler. `-fsanitize-undefined-trap-on-error` hatada ayrıntılı mesaj yerine işlemciyi durdurur; böylece çalışma zamanı kütüphanesi gerekmez ve aynı yöntem Cortex-M'de de kullanılabilir (hata bir HardFault'a dönüşür, Bölüm 29).

Doğru yazım, çarpmayı en baştan yeterince geniş işaretsiz tipte yapmaktır:

```c
uint32_t p = (uint32_t)m * m;      /* uint32_t * int -> uint32_t * uint32_t: tanımlı */
```

> [!TIP]
> Karışık tipli ifadelerde kural basit: <b>işlenenleri hesaplamadan önce açık dönüşümle (cast) hedef tipe getir</b> ve işaretli ile işaretsizi aynı ifadede karıştırma. MISRA C'nin "essential type" kuralları (Bölüm 34) tam olarak bu yaklaşımı zorunlu kılar.

---

## 4.8 Endianness: Byte Sırası

32 bitlik bir sayı belleğe 4 byte olarak yazılır. Peki hangi byte hangi adrese? İki yol var:

| | `0x12345678` belleğe | Kim kullanır? |
|---|---|---|
| <b>Little-endian</b> | adres+0: `78`, +1: `56`, +2: `34`, +3: `12` (en düşük anlamlı byte önce) | x86, Cortex-M (varsayılan), RISC-V |
| <b>Big-endian</b> | adres+0: `12`, +1: `34`, +2: `56`, +3: `78` (en yüksek anlamlı byte önce) | Ağ protokolleri (TCP/IP "network byte order"), bazı eski işlemciler, CAN'deki bazı protokoller |

### Belgeden: Cortex-M4 little-endian'dır

![PM0214 Bölüm 2.1.5: işlemci bütün bellek erişimlerini little-endian olarak yönetir](../images/types/pm_data_types.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.1.5 "Data types", s. 26</sub>

![PM0214 Bölüm 2.2.6 Figure 10: little-endian örneği; A adresinde en düşük anlamlı byte B0](../images/types/pm_little_endian.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.2.6 "Memory endianness", Figure 10, s. 34</sub>

Şekil, register'daki B0 (bit 7:0) byte'ının A adresine, B3'ün (bit 31:24) A+3'e yazıldığını gösterir. [1.8](01_introduction.md#18-derle-yükle-çalıştır)'de `blink.bin`'in ilk byte'larını `00 00 02 20` görüp `0x2002 0000` diye okumamızın sebebi buydu.

### Bilgisayarda görmek

![endian programının çıktısı: 0x12345678'in byte'ları ve byte sırası çevirme fonksiyonları](../images/types/08_endian.png)

```bash
make endian
./endian
```

Program bir `uint32_t`'nin adresini `uint8_t` işaretçisine çevirip byte'ları tek tek okuyor ([`endian.c`](../code/04_data_types/endian.c)). x86 bilgisayar da little-endian olduğu için sonuç kartla aynıdır. Endianness'ı bulan fonksiyon:

```c
int is_little_endian(void)
{
    uint32_t one = 1;
    return *(const uint8_t *)&one == 1;    /* en düşük adresteki byte 1 mi? */
}
```

### Byte sırasını çevirmek

Big-endian bir kaynaktan (ağ paketi, bazı sensörler, bazı dosya formatları) gelen veriyi çevirmenin iki yolu var:

```c
/* 1) Bir değerin byte'larını ters çevirmek */
uint32_t swap32(uint32_t v)
{
    return ((v & 0x000000FFu) << 24) |
           ((v & 0x0000FF00u) << 8)  |
           ((v & 0x00FF0000u) >> 8)  |
           ((v & 0xFF000000u) >> 24);
}

/* 2) Byte dizisinden, işlemcinin endianness'ından bağımsız okumak (tercih edilen) */
uint32_t load_be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  |  (uint32_t)p[3];
}
```

İkinci yol daha iyidir: kod hem little hem big-endian işlemcide doğru çalışır ve "bu sayı şu an hangi sırada?" sorusunu ortadan kaldırır.

Cortex-M4'ün byte çevirmek için özel komutları var:

![PM0214 Bölüm 3.5.8: REV, REV16, REVSH ve RBIT komutları; REV ve endianness dönüşümü vurgulu](../images/types/pm_rev.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 3.5.8 "REV, REV16, REVSH, and RBIT", s. 92</sub>

GCC kalıbı tanır ve 4 satırlık C fonksiyonunu tek komuta çevirir:

![endian.c'nin Cortex-M4 için -O2 ile derlenmesi: swap32 tek REV, swap16 REV16, load_be32 LDR + REV](../images/types/09_endian_arm.png)

```bash
make endian_arm.lst
```

Yani taşınabilir C yazmak performanstan feda etmek anlamına gelmiyor. (Doğrudan komutu istersen GCC'nin `__builtin_bswap32()` fonksiyonu da aynı `REV`'e derlenir.)

> [!WARNING]
> Bir byte tamponunu doğrudan `uint32_t *`'a çevirip okumak (`*(uint32_t *)&buf[1]`) cazip gelir ama iki sorunu vardır: adres 4'ün katı değilse <b>hizasız erişim</b> olur (Cortex-M4'te bazı komutlarda fault, [Bölüm 8](08_structs.md)) ve C'nin <b>strict aliasing</b> kuralını çiğner ([Bölüm 7](07_pointers.md)). `load_be32` gibi byte byte okuyan fonksiyonlar veya `memcpy` kullan.

---

## 4.9 Sensör ve ADC Verisini Çözmek

Datasheet'ler veri formatını hep aynı birkaç kalıpla anlatır: kaç bit, işaretli mi, hangi byte önce, nasıl hizalı, birim başına kaç LSB. Kartın ivmeölçeri LIS3DSH'yi örnek alalım (Bölüm 24'te SPI ile okuyacağız).

![LIS3DSH: OUT_T sıcaklık register'ı (ikiye tümleyen) ve OUT_X_L/OUT_X_H register'ları](../images/types/lis3dsh_out_x.png)

<sub>Kaynak: LIS3DSH Datasheet DocID022405 Rev 3, Bölüm 7.1 s. 32 ve Bölüm 7.27 s. 43</sub>

- X ekseni 16 bittir; düşük byte `OUT_X_L`'de (adres `0x28`), yüksek byte `OUT_X_H`'de (`0x29`). Yani <b>little-endian</b> sırayla iki register.
- Değer ikiye tümleyendir (sıcaklık register'ı için açıkça yazılmış; ivme register'ları da aynı formattadır).

![LIS3DSH Table 3: ölçüm aralığı ve hassasiyet; ±2 g için 0,06 mg/digit işaretli](../images/types/lis3dsh_sensitivity.png)

<sub>Kaynak: LIS3DSH Datasheet DocID022405 Rev 3, Bölüm 2.1, Table 3 "Mechanical characteristics", s. 12</sub>

±2 g aralığında her LSB <b>0,06 mg</b>'dır. Ham değeri birleştirip birime çevirmek ([`sensor.c`](../code/04_data_types/sensor.c)):

```c
int16_t combine_le16(uint8_t lo, uint8_t hi)
{
    return (int16_t)(((uint16_t)hi << 8) | lo);
}

/* OUT_X_L = 0x30, OUT_X_H = 0xFF  ->  0xFF30 = -208  ->  -208 x 0,06 = -12,48 mg */
```

`(uint16_t)hi << 8` işaretsiz yapılır, sonra bütün 16 bit `int16_t`'ye çevrilerek ikiye tümleyen olarak yorumlanır. `hi`'yi işaretli bir tipte kaydırmak veya `int16_t`'ye çevirmeyi unutmak, negatif ivmeleri 65 000 civarında pozitif sayılar olarak okumana yol açar.

### Tam olmayan genişlikler: işaret genişletme

Birçok sensör 10, 12, 14 veya 20 bitlik ikiye tümleyen veri üretir. 12 bitlik `0xFFF` değeri −1'dir, ama bir `uint32_t`'ye konunca 4095 olur. İşaret bitini (bit 11) üst bitlere kopyalamaya <b>işaret genişletme</b> (sign extension) denir:

```c
int32_t sign_extend12(uint32_t raw)
{
    raw &= 0xFFFu;
    return (raw & 0x800u) ? (int32_t)raw - 4096 : (int32_t)raw;
}
```

Genel N bitlik sürümü [Lab 3.3](#415-uygulamalı-lab-ve-kodlama-soruları)'te.

### ADC verisi

STM32F407'nin ADC'si 12 bitlik sonucu 16 bitlik register'a sağa veya sola hizalı yazar:

![RM0090 Figure 48: 12 bitlik verinin sağa hizalanması; injected grupta işaret uzatılmış, regular grupta üst 4 bit 0](../images/types/rm_adc_align.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 13.4 "Data alignment", Figure 48, s. 398</sub>

Regular grupta üst 4 bit sıfırdır ve değer 0…4095 arasındadır. Injected grupta ise bir ofset çıkarıldığı için sonuç negatif olabilir ve üst bitler işaret uzatılmıştır (SEXT). Gerilime çevirmek:

```c
uint32_t adc_to_mv(uint16_t raw)
{
    return ((uint32_t)raw * 3000u) / 4095u;    /* önce çarp, sonra böl */
}
```

Önce bölüp sonra çarparsan (`raw / 4095 * 3000`) tamsayı bölmesi her şeyi 0'a yuvarlar. Önce çarparken de ara sonucun taşmamasına dikkat et: 4095 × 3000 = 12 285 000, 32 bite rahatça sığar.

![sensor programının çıktısı: ham ivme değeri, işaret genişletme ve ADC dönüşümü](../images/types/11_sensor.png)

```bash
make sensor
./sensor
```

---

## 4.10 Kayan Nokta ve Sabit Nokta Sayılar

### `float` bellekte nasıl durur?

`float` 32 bitlik IEEE 754 tek hassasiyetli sayıdır: 1 işaret biti, 8 üs (exponent) biti, 23 kesir (mantissa) biti. Değer = (−1)<sup>işaret</sup> × 1.kesir × 2<sup>üs − 127</sup>.

```
 1.0f = 0x3F80 0000 = 0 | 0111 1111 | 000 0000 0000 0000 0000 0000
                      +   üs = 127    kesir = 0         → 1.0 × 2^0 = 1

 0.1f = 0x3DCC CCCD = 0 | 0111 1011 | 100 1100 1100 1100 1100 1101
                      +   üs = 123    kesir ≈ 0.6       → 1.6 × 2^-4 ≈ 0.1
```

0,1 ikilik sistemde tam olarak gösterilemez (onluk sistemde 1/3'ün gösterilemediği gibi); `0.1f` aslında 0,100000001490116...'dır. Bu yüzden:

- Kayan nokta sayıları `==` ile karşılaştırma; bir tolerans kullan: `fabsf(a - b) < 1e-6f`.
- Para, sayaç, zaman gibi kesin olması gereken değerleri `float`'ta tutma.

### Cortex-M4F'nin FPU'su sadece `float` bilir

Kartımızdaki çekirdeğin FPU'su <b>tek hassasiyetlidir</b> (FPv4-SP). `double` işlemleri donanımda değil, C kütüphanesindeki yazılım fonksiyonlarıyla yapılır; yüzlerce kat yavaştır. Tuzak şu ki C'de `0.1` gibi bir sabit <b>`double`</b>'dır:

```c
float scale_slow(float x) { return x * 0.1;  }   /* 0.1 double: x double'a çevrilir */
float scale_fast(float x) { return x * 0.1f; }   /* 0.1f float: tek VMUL.F32        */
```

![fpu.c'nin Cortex-M4F için derlenmesi: scale_slow üç kütüphane çağrısı, scale_fast tek vmul.f32 komutu](../images/types/10_fpu_arm.png)

```bash
make fpu_arm.lst
```

`scale_slow`: `float`'ı `double`'a çevir (`__aeabi_f2d`), yazılımla çarp (`__aeabi_dmul`), tekrar `float`'a çevir (`__aeabi_d2f`). `scale_fast`: tek bir `vmul.f32`. Bir `f` harfi, bir ISR içinde mikrosaniyeler kazandırır.

> [!TIP]
> GCC'nin `-Wdouble-promotion` bayrağı, `float`'ın sessizce `double`'a terfi ettiği yerlerde uyarı verir. Cortex-M4F projelerinde açık tut (Bölüm 12). `printf("%f", x)` de `float`'ı `double`'a terfi ettirir; bu kaçınılmazdır.

### Sabit nokta (fixed-point)

FPU'su olmayan çekirdeklerde (Cortex-M0/M3) veya kesin, öngörülebilir zamanlama gereken DSP kodunda kesirli sayılar <b>sabit noktalı</b> tutulur: bir tamsayının belirli sayıda biti kesir kabul edilir.

| Format | Tip | Aralık | Çözünürlük |
|---|---|---|---|
| Q15 | `int16_t` | −1 … 0,99997 | 1/32768 ≈ 0,00003 |
| Q31 | `int32_t` | −1 … 0,9999999995 | 2<sup>−31</sup> |
| Q16.16 | `int32_t` | −32768 … 32767,99998 | 1/65536 ≈ 0,000015 |

Q16.16'da 1,5 = 1,5 × 65536 = 98304 olarak saklanır. Toplama sıradan tamsayı toplamasıdır; çarpmada ise ara sonuç 64 bit gerektirir:

```c
typedef int32_t q16_16_t;

q16_16_t q16_mul(q16_16_t a, q16_16_t b)
{
    return (q16_16_t)(((int64_t)a * b) >> 16);    /* Q32.32 -> Q16.16 */
}
```

`(int64_t)` dönüşümü olmasaydı çarpım 32 bitte taşardı. Cortex-M4 bu çarpımı tek bir `SMULL` (32 × 32 → 64 bit işaretli çarpma) komutuyla yapar: aynı listede `q16_mul` fonksiyonuna bak. Q15 aritmetiği ve doyma (saturation) [Lab 3.5](#415-uygulamalı-lab-ve-kodlama-soruları)'te.

---

## 4.11 Özet

- Onaltılık her hane 4 bittir; register değerlerini nibble nibble oku. 0 ile başlayan sayı sekizliktir.
- İşaretsiz aritmetik 2<sup>n</sup>'e göre modülo sarar ve <b>tanımlıdır</b>; işaretli taşma <b>tanımsızdır</b> ve optimizasyon onu "olamaz" diye varsayar.
- İkiye tümleyen: `-x == ~x + 1`, MSB işaret biti, aralık asimetrik.
- Tip boyutları ABI'ye bağlıdır. Cortex-M4: `int` ve `long` 32 bit, işaretçi 32 bit, <b>`char` işaretsiz</b>. Doğrulama: AAPCS ve `arm-none-eabi-gcc -dM -E`.
- Boyutu önemli her yerde `<stdint.h>` tiplerini, `printf`'te `<inttypes.h>` makrolarını kullan; ARM'da `int32_t` = `long int`.
- `int`'ten küçük tipler ifadelerde `int`'e terfi eder; işaretli ile işaretsiz karşılaşınca işaretli olan işaretsize çevrilir. `-Wall -Wextra` ve UBSan bu hataları yakalar.
- Cortex-M4 little-endian'dır. Dış veriyi byte byte (`load_be32`) oku; derleyici bunu `REV`'e çevirir.
- Sensör verisi: byte'ları işaretsiz birleştir, sonra işaretli tipe çevir; tam olmayan genişlikleri işaret genişlet; önce çarp sonra böl.
- Cortex-M4F FPU'su sadece `float` içindir; sabitlere `f` ekle. Kesin ve hızlı kesirli hesap için sabit nokta.

| Akılda kalsın | |
|---|---|
| `uint8_t` 255 + 1 | 0 (tanımlı) |
| `INT_MAX + 1` | Tanımsız davranış |
| `~(uint8_t)0xF0` | `0xFFFF FF0F` (int) |
| `-1 < 1u` | Yanlış |
| ARM `sizeof(long)` | 4 |
| ARM `char` | İşaretsiz |
| `0x12345678` bellekte (Cortex-M) | `78 56 34 12` |
| `x * 0.1` (x float, M4F) | Yazılımla double çarpma |

---

## 4.12 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Bilgisayarda doğru çalışan karakter/byte kodu kartta yanlış sonuç veriyor | Düz `char` x86'da işaretli, ARM'da işaretsiz | Sayılar için `int8_t`/`uint8_t`; `getchar()` dönüşünü `int`'te tut |
| Döngü hiç bitmiyor | `uint8_t` sayaç 255'ten 0'a sarıyor, koşul hep doğru | Sayaç tipini sınırı tutacak genişlikte seç (`uint32_t`) |
| Zaman aşımı kontrolü hiç tetiklenmiyor | `if (now - start < 0)` işaretsiz farkta hep yanlış | `if (now - start >= timeout)` (Bölüm 18) |
| `-O0`'da çalışan kod `-O2`'de farklı sonuç veriyor | İşaretli taşma veya başka bir tanımsız davranış | `-Wall -Wextra`, UBSan; sarma gerekiyorsa işaretsiz tip |
| Negatif ivme 65 000 civarında pozitif sayı olarak okunuyor | İki byte birleştirildi ama `int16_t`'ye çevrilmedi | <code>(int16_t)((hi &lt;&lt; 8) &#124; lo)</code> biçiminde birleştir |
| ADC gerilimi hep 0 çıkıyor | `raw / 4095 * 3000`: önce bölme 0'a yuvarlıyor | Önce çarp, sonra böl; ara sonucu `uint32_t`'de tut |
| Basit bir `float` hesabı beklenenden çok yavaş | `double` sabit veya `double` fonksiyon (`sin` yerine `sinf`) | Sabitlere `f`, `-Wdouble-promotion`, `sinf/sqrtf` |
| `printf` ile `int32_t` yazdırırken ARM'da uyarı | newlib'de `int32_t` = `long int` | `PRId32` makrosu |
| Bir tablodaki `010` gibi sabit 8 olarak davranıyor | 0 ile başlayan sayı sekizlik | Baştaki sıfırları kaldır |

---

## 4.13 Mini Proje

### Gereksinim

Belleğin herhangi bir bölgesini `xxd` biçiminde döken bir `hexdump()` fonksiyonu yaz ve onunla bir `uint32_t`'nin, negatif bir `int16_t`'nin, iki `float`'ın ve bir dizginin (string) bellekteki gösterimini incele. Program sistemin endianness'ını da yazsın. Bu fonksiyonu Bölüm 22'de UART üzerinden kartın belleğini dökmek için yeniden kullanacağız.

### Tasarım

```text
 0000: 78 56 34 12 00 00 80 3f  xV4....?
 ^^^^  ^^^^^^^^^^^^^^^^^^^^^^^  ^^^^^^^^
 ofset 8 byte, onaltılık        ASCII (yazdırılamayanlar '.')
```

- Girdi `const void *data, size_t len`: herhangi bir tipin adresi verilebilsin (`void *` [Bölüm 7](07_pointers.md)'de).
- İçeride `const uint8_t *`'a çevir ve byte byte oku. Byte byte okumak her zaman güvenlidir: `uint8_t` (char tipleri) her nesneyi okumaya izinlidir.
- Son satır 8 byte'tan kısaysa onaltılık sütunu boşlukla doldur ki ASCII sütunu hizalı kalsın.

### Kod

Bölümün kodu: [`code/04_data_types/hexdump/hexdump.c`](../code/04_data_types/hexdump/hexdump.c).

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

Bir `float`'ın bit desenini `uint32_t` olarak okumak için işaretçi dönüşümü (`*(uint32_t *)&f`) yerine `memcpy` kullanılıyor; bu, strict aliasing kuralını çiğnemeyen tanımlı yoldur ve derleyici onu tek bir yazmaç kopyasına çevirir:

```c
uint32_t bits;
memcpy(&bits, &tenth, sizeof bits);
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
- `1.0f` → `00 00 80 3f` (`0x3F80 0000`), `0.1f` → `cd cc cc 3d` (`0x3DCC CCCD`): [4.10](#410-kayan-nokta-ve-sabit-nokta-sayılar)'daki desenler.
- `"STM32F4"` 8 byte'tır: sondaki `00` dizginin bitiş işaretidir ([Bölüm 7](07_pointers.md)).

<b>Genişletme:</b> `hexdump()`'a bir başlangıç adresi parametresi ekle ve ofset yerine gerçek adresi yazdır (`0x2000 0000:` gibi). Bölüm 22'de kartın RAM'ini bu biçimde dökeceğiz.

---

## 4.14 Teorik Değerlendirme Soruları

1. `0x5A` sayısını ikilik ve onluk tabanda yaz. `0b1110 0011` onaltılık tabanda nedir?
2. `GPIOB_MODER`'in reset değeri `0x0000 0280`. Hangi pinler hangi modda?
3. 8 bitlik ikiye tümleyende −37'yi yaz. `0xC8` `int8_t` olarak hangi sayıdır?
4. İşaretsiz taşma ile işaretli taşma arasındaki fark nedir? Standart her biri için ne der?
5. Derleyici `if (x + 1 > x)` koşulunu (x `int`) neden her zaman doğru kabul edebilir?
6. Cortex-M4'te `sizeof(long)`, `sizeof(void *)` ve `sizeof(long long)` kaçtır? Bunu kartı bağlamadan nasıl doğrularsın?
7. Bir programda `char c = 200; if (c > 100)` koşulu x86'da ve ARM'da nasıl sonuçlanır?
8. `uint_fast8_t` Cortex-M4'te neden 32 bittir?
9. `uint8_t a = 0x0F; uint8_t b = ~a;` ve `if (~a == 0xF0)` ifadelerinin sonuçları nedir? Neden farklı?
10. `int a = -1; unsigned b = 0; if (a < b)` doğru mu, yanlış mı? Hangi kural?
11. Cortex-M4 little-endian'dır. `uint32_t x = 0xAABBCCDD;` belleğe hangi sırayla yazılır?
12. Bir sensör 14 bitlik ikiye tümleyen veri veriyor. Ham değer `0x3FFE` ise gerçek değer nedir?
13. Cortex-M4F'de `float y = x * 2.5;` satırı neden `x * 2.5f`'ten yavaş olabilir?
14. Q16.16 formatında 2,25 nasıl saklanır? İki Q16.16 sayıyı çarparken neden 64 bitlik ara sonuç gerekir?

### Cevap Anahtarı

1. `0x5A` = `0101 1010` = 90. `1110 0011` = `0xE3`.
2. `0x280` = `0010 1000 0000`: bit 9:8 = `10` (PB4 AF), bit 7:6 = `10` (PB3 AF); diğerleri giriş. PB3/PB4 JTAG pinleridir (JTDO/SWO, NJTRST).
3. 37 = `0010 0101` → ters `1101 1010` → +1 = `1101 1011` = `0xDB`. `0xC8` = `1100 1000` → ters `0011 0111` + 1 = `0011 1000` = 56 → −56.
4. İşaretsiz aritmetik 2<sup>n</sup>'e göre modülo sarar; standart bunu "asla taşmaz" diye tanımlar. İşaretli taşma tanımsız davranıştır (§6.5p5): standart hiçbir sonuç garanti etmez.
5. İşaretli taşma tanımsız olduğu için derleyici taşmanın hiç olmayacağını varsayabilir; bu varsayımla `x + 1 > x` matematiksel olarak hep doğrudur.
6. 4, 4, 8. `arm-none-eabi-gcc -dM -E` ile `__SIZEOF_LONG__` gibi makrolara bakarak veya kodda `_Static_assert(sizeof(long) == 4, "...")` ile.
7. 200 bir `char`'a atanıyor. x86'da `char` işaretli: c = −56, koşul yanlış. ARM'da işaretsiz: c = 200, koşul doğru.
8. 32 bitlik bir işlemcide 32 bitlik hesap en hızlısıdır; 8 bitlik değişkenle çalışmak her adımda sonucu kırpmak için ek komut gerektirir.
9. `b = ~a` → `~a` int'te `0xFFFF FFF0`, `uint8_t`'ye atanınca `0xF0`. `~a == 0xF0` ise int'te `0xFFFF FFF0 == 0xF0` karşılaştırılır: yanlış. Fark, ikinci ifadede sonucun 8 bite kırpılmamasıdır (tamsayı terfisi).
10. Yanlış. Olağan aritmetik dönüşümler: `int` ile `unsigned int` karşılaşınca `a` işaretsize çevrilir, −1 → 4 294 967 295 < 0 yanlış.
11. Adres+0: `DD`, +1: `CC`, +2: `BB`, +3: `AA`.
12. 14 bit, işaret biti bit 13: `0x3FFE` → işaret 1 → 0x3FFE − 2<sup>14</sup> = 16382 − 16384 = −2.
13. `2.5` `double` bir sabittir; x `double`'a çevrilir, çarpma yazılımla yapılır (M4F FPU'su sadece tek hassasiyetli). (2,5 gibi tam gösterilebilen sabitlerde GCC bazen bunu `float` çarpmasına indirgeyebilir; 0,1 gibi sabitlerde indirgeyemez.)
14. 2,25 × 65536 = 147456 = `0x0002 4000`. Q16.16 × Q16.16 = Q32.32 sonuç 64 bittir; 32 bitte çarpılırsa üst bitler kaybolur (ve işaretli taşma tanımsız olur).

---

## 4.15 Uygulamalı Lab ve Kodlama Soruları

Çözümler: [`code/04_data_types/lab/`](../code/04_data_types/lab/). `make` hepsini derler, `make test` testli çözümleri çalıştırır.

<b>Lab 3.1 — Dönüşüm tablosu.</b> Hesap makinesi kullanmadan tabloyu doldur.

| Onluk | İkilik (8/16 bit) | Onaltılık | `int8_t`/`int16_t` olarak |
|---|---|---|---|
| 100 | ? | ? | ? |
| ? | `1000 0000` | ? | ? |
| ? | ? | `0xF6` | ? |
| 1000 | ? | ? | ? |
| ? | ? | `0x8001` | ? |

<b>Çözüm:</b>

| Onluk | İkilik | Onaltılık | İşaretli olarak |
|---|---|---|---|
| 100 | `0110 0100` | `0x64` | 100 |
| 128 | `1000 0000` | `0x80` | −128 |
| 246 | `1111 0110` | `0xF6` | −10 |
| 1000 | `0000 0011 1110 1000` | `0x03E8` | 1000 |
| 32769 | `1000 0000 0000 0001` | `0x8001` | −32767 |

<b>Lab 3.2 — Çıktıyı tahmin et.</b> [`predict.c`](../code/04_data_types/lab/predict.c) dosyasındaki 8 satırın çıktısını önce kâğıda yaz, sonra `make predict && ./predict` ile kontrol et.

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
| 1 | −128 | `0x80` işaretli 8 bitte −128 (aralık dışı değeri işaretli tipe çevirmek "implementation-defined"dır; GCC ve Arm derleyicileri ikiye tümleyen sonucu verir) |
| 2 | −25536 | 40000 − 65536 |
| 3 | −10 | İkisi de `int`'e terfi eder; çıkarma `int`'te |
| 4 | evet | `h` işaretsize çevrilir: 3 + 4 294 967 291 = 4 294 967 294 > 0 |
| 5 | 3, −3, −1 | C99'dan beri bölme sıfıra doğru keser; kalan bölünenin işaretini alır |
| 6 | −128 | 128 (`int`) → `int8_t` |
| 7 | 4 | C'de karakter sabiti `int`'tir (C++'ta 1) |
| 8 | 44 | 300 mod 256 |

<b>Lab 3.3 — İşaret genişletme.</b> N bitlik (1 ≤ N ≤ 32) ikiye tümleyen bir değeri `int32_t`'ye genişleten `int32_t sign_extend(uint32_t value, unsigned bits)` fonksiyonunu ve iki byte'tan `int16_t` oluşturan `combine_le16()`'yı yaz. Değerin N bitin üstündeki bitleri çöp olabilir.

<b>Çözüm</b> ([`sign_extend.c`](../code/04_data_types/lab/sign_extend.c)):

```c
int32_t sign_extend(uint32_t value, unsigned bits)
{
    uint32_t mask = (bits == 32u) ? 0xFFFFFFFFu : ((1u << bits) - 1u);
    uint32_t sign = 1u << (bits - 1u);

    value &= mask;
    return (int32_t)((value ^ sign) - sign);
}
```

`(value ^ sign) - sign` hilesi: işaret biti 0 ise XOR onu 1 yapar, çıkarma geri alır (değer aynı). İşaret biti 1 ise XOR onu 0 yapar, çıkarma 2<sup>N−1</sup> çıkarır; sonuç işaretsizde sarar ve `int32_t`'ye çevrilince doğru negatif sayı olur. `bits == 32` özel durumu, `1u << 32`'nin tanımsız olmasındandır ([Bölüm 5](05_bitwise_operations.md)).

<b>Lab 3.4 — Hata bul.</b> [`bugs.c`](../code/04_data_types/lab/bugs.c)'deki üç fonksiyonun her biri yanlış sonuç veriyor. Derleyici uyarılarını ve çıktıyı oku, hataları bul.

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

- (A) Sağ taraf `int` aritmetiğiyle hesaplanır ve `INT_MAX`'ı aşar; sonucun `uint64_t`'ye atanması çarpmanın tipini <b>değiştirmez</b>. Taşan −1 702 967 296 değeri 64 bite işaret genişletilerek atanır: 18 446 744 072 006 584 320. Düzeltme: `UINT64_C(1000) * 60u * 60u * 24u * 30u`.
- (B) `uint8_t i` en fazla 255 olur, `i < 300` hep doğrudur; `i` 255'ten 0'a sarar ve tamponun başını tekrar tekrar yazar (`count < 1000` olmasa sonsuz döngü). Düzeltme: `uint16_t i` veya `uint32_t i`.
- (C) `sum` işaretsiz: −10 eklemek 2<sup>32</sup> − 10 eklemektir ve bölme de işaretsiz yapılır. Düzeltme: `int32_t sum` ve `return (int16_t)(sum / n);`.

<b>Lab 3.5 — Q15 aritmetiği.</b> Q15 formatında `float`'tan dönüşüm (yuvarlamalı ve doymalı), çarpma ve doymalı toplama fonksiyonlarını yaz. −1 × −1 sonucunun neden özel bir durum olduğunu açıkla.

<b>Çözüm</b> ([`q15.c`](../code/04_data_types/lab/q15.c)):

```c
q15_t q15_mul(q15_t a, q15_t b)
{
    int32_t p = ((int32_t)a * b) >> 15;    /* Q15 x Q15 = Q30 -> Q15 */
    if (p > INT16_MAX) {
        p = INT16_MAX;                     /* yalnızca -1 x -1 = +1 için */
    }
    return (q15_t)p;
}

q15_t q15_add(q15_t a, q15_t b)
{
    int32_t s = (int32_t)a + b;
    if (s > INT16_MAX)      s = INT16_MAX;
    else if (s < INT16_MIN) s = INT16_MIN;
    return (q15_t)s;
}
```

Q15'in aralığı −1 … +0,99997'dir; +1 gösterilemez. −1 × −1 = +1 olduğu için sonuç en büyük değere doyurulmalıdır. Doyma (saturation), taşmada sarmak yerine sınırda kalmaktır; sinyal işlemede sarma, tepeden dibe atlayan korkunç bir "tıklama" sesi veya kontrol çıkışı demektir. (Cortex-M4'ün `QADD`, `SSAT` gibi doymalı komutları vardır.)

---

## 4.16 Mülakat Soruları ve Cevapları

<b>S1. (Canlı kodlama) Çalıştığı sistemin little-endian mı big-endian mı olduğunu bulan bir fonksiyon yaz.</b>

<b>İdeal cevap:</b>

```c
#include <stdint.h>

int is_little_endian(void)
{
    uint32_t value = 1;
    return *(const uint8_t *)&value == 1;
}
```

Konuşarak: "1'i 32 bitlik bir değişkene koyuyorum. Little-endian'da en düşük anlamlı byte en düşük adrestedir, yani ilk byte 1 olur. Adresi `uint8_t` işaretçisine çevirip ilk byte'ı okuyorum; char tipleriyle herhangi bir nesneyi okumak tanımlı davranıştır." Alternatif: bir `union { uint32_t u; uint8_t b[4]; }` ile `b[0]`'a bakmak (C'de tanımlı, C++'ta değil).

<b>Ek puan:</b> Bunun çoğu zaman derleme zamanında bilindiğini söylemek: GCC'nin `__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__` makrosu. Gerçek kodda çalışma zamanı kontrolü yerine endianness'tan bağımsız `load_be32` gibi fonksiyonlar tercih edilir.

---

<b>S2. Aşağıdaki kod ne yazdırır? (Nigel Jones'un "0x10 soru" listesinden)</b>

```c
void foo(void)
{
    unsigned int a = 6;
    int b = -20;
    (a + b > 6) ? puts("> 6") : puts("<= 6");
}
```

<b>İdeal cevap:</b> `"> 6"` yazdırır. `a + b`'de olağan aritmetik dönüşümler gereği `b` işaretsize çevrilir: −20 → 4 294 967 276. Toplam 4 294 967 282'dir ve 6'dan büyüktür. İşaretli ile işaretsizi aynı ifadede karıştırmak bu yüzden tehlikelidir; `-Wsign-compare` uyarır.

<b>Mülakatçı neyi ölçüyor?</b> C'nin dönüşüm kurallarını bilip bilmediğini. Bu soruyu yanlış cevaplayanların çoğu "−14 küçüktür 6" diye düşünür.

---

<b>S3. Cortex-M4'te `sizeof(int)` kaçtır? Her platformda aynı mıdır?</b>

<b>İdeal cevap:</b> Cortex-M4'te 4 byte'tır, ama standart sadece `int`'in en az 16 bit olmasını garanti eder; 8/16 bitlik mikrodenetleyicilerde (AVR, MSP430) 2 byte'tır. `long` da Cortex-M'de 4, 64 bitlik Linux'ta 8 byte'tır. Boyutun önemli olduğu her yerde `<stdint.h>` tiplerini kullanırım ve varsayımlarımı `_Static_assert` ile derleme zamanında doğrularım.

<b>Sık yapılan hata:</b> "int her zaman 4 byte'tır" demek.

---

<b>S4. Düz `char` işaretli midir?</b>

<b>İdeal cevap:</b> Standart bunu derleyiciye bırakır. x86 derleyicilerinde genellikle işaretli, ARM'da (AAPCS) işaretsizdir. Bu yüzden bilgisayarda test edilen kod kartta farklı davranabilir: `char c = 0xFF; c == -1` x86'da doğru, ARM'da yanlış. Sayı ve byte için `int8_t`/`uint8_t` kullanırım; `char`'ı sadece metin için. GCC'de `-fsigned-char`/`-funsigned-char` bayrakları bu davranışı değiştirir.

---

<b>S5. İkiye tümleyen nedir? Neden kullanılır? `int8_t`'nin aralığı neden −128…127'dir?</b>

<b>İdeal cevap:</b> Negatif sayıyı, pozitifin bütün bitlerini ters çevirip 1 ekleyerek gösterme yöntemidir (`-x = ~x + 1`). Tek bir sıfır gösterimi vardır ve toplama/çıkarma işaretsiz sayılarla aynı donanım devresiyle yapılır; bu yüzden bütün modern işlemciler kullanır (C23 de zorunlu kılar). 8 bitte 256 desen vardır; sıfır pozitif tarafta yer aldığı için 128 negatif (−128…−1) ve 128 sıfır-veya-pozitif (0…127) değer olur. `-INT8_MIN` gösterilemez; `abs(INT_MIN)` de bu yüzden tanımsızdır.

---

<b>S6. İşaretsiz ve işaretli taşma arasındaki fark nedir? Pratikte neden önemlidir?</b>

<b>İdeal cevap:</b> İşaretsiz aritmetik standart gereği 2<sup>n</sup>'e göre modülo sarar; tanımlıdır ve zamanlayıcı sayaçlarında, sarmaya dayanıklı zaman karşılaştırmasında güvenle kullanılır. İşaretli taşma tanımsız davranıştır: derleyici taşmanın olmayacağını varsayarak kodu optimize eder. Örneğin `x + 1 > x` `-O2`'de sabit `1`'e dönüşür; döngü koşulları, sınır kontrolleri sessizce silinebilir. Sarma istiyorsam işaretsiz tip kullanırım; işaretli hesaplarda taşmayı önceden kontrol ederim (`if (a > INT_MAX - b)`) veya GCC'nin `__builtin_add_overflow` fonksiyonunu kullanırım; testlerde UBSan çalıştırırım.

---

<b>S7. `uint32_t` yerine neden `unsigned int` kullanmayalım? `uint_fast8_t` ne işe yarar?</b>

<b>İdeal cevap:</b> `unsigned int`'in boyutu platforma bağlıdır; register'lar, protokol alanları ve bellek düzeni için tam genişlikli tipler (`uint32_t`) gerekir, kod da taşınabilir olur. `uint_fast8_t` "en az 8 bit, bu platformda en hızlı olan" tiptir; Cortex-M'de 32 bittir. Yerel sayaçlarda ve hesaplarda performans için kullanılır; bellekte saklanan veya dışarıya gönderilen veride ise tam genişlikli tipler kullanılır.

---

<b>S8. (Canlı kodlama) 32 bitlik bir sayının byte sırasını ters çeviren fonksiyonu yaz. 16 bitlik sürümü de yaz.</b>

<b>İdeal cevap:</b>

```c
uint32_t swap32(uint32_t v)
{
    return ((v & 0x000000FFu) << 24) |
           ((v & 0x0000FF00u) << 8)  |
           ((v & 0x00FF0000u) >> 8)  |
           ((v & 0xFF000000u) >> 24);
}

uint16_t swap16(uint16_t v)
{
    return (uint16_t)((v << 8) | (v >> 8));
}
```

Konuşarak: "Her byte'ı maskeyle ayırıp yeni yerine kaydırıyorum. İşaretsiz tip kullanıyorum ki sağa kaydırmada işaret biti kopyalanmasın. Cortex-M'de GCC bunu tek bir `REV` komutuna çevirir; `__builtin_bswap32` de aynı sonucu verir."

<b>Sık yapılan hatalar:</b> İşaretli tip kullanmak (sağa kaydırmada işaret genişler), `swap16`'da `v << 8`'in `int`'e terfi ettiğini ve sonucun 16 bite kırpılması gerektiğini unutmak.

---

<b>S9. Aşağıdaki kodda ne yanlış?</b>

```c
uint8_t flags = 0x0F;
if (~flags == 0xF0) {
    disable_all();
}
```

<b>İdeal cevap:</b> `~flags` hesaplanmadan önce `flags` `int`'e terfi eder; sonuç `0xFFFF FFF0`'dır ve `0xF0`'a eşit değildir, koşul hiçbir zaman doğru olmaz. Düzeltme: `(uint8_t)~flags == 0xF0` ya da maskeleme: `(~flags & 0xFFu) == 0xF0`. Derleyici `-Wsign-compare` ile uyarır.

---

<b>S10. Cortex-M4F kullanan bir projede `double` kullanır mısın? Kesme içinde kayan nokta?</b>

<b>İdeal cevap:</b> Cortex-M4F'nin FPU'su sadece tek hassasiyetlidir; `double` işlemleri yazılım kütüphanesiyle, çok daha yavaş yapılır. Zaman kritik kodda `float` kullanır, sabitlere `f` sonekini ekler, `sinf`/`sqrtf` gibi `float` fonksiyonlarını seçer, `-Wdouble-promotion` ile istemeden olan terfileri yakalarım. Kesme içinde FPU kullanmak mümkündür ama istisna girişinde FPU register'larının da stack'e yazılması gerekir (lazy stacking ile gecikme ve stack kullanımı artar; [Bölüm 11](11_cortex_m4.md)). Kesin ve deterministik hesap gerekiyorsa veya FPU yoksa sabit noktalı aritmetik kullanırım.

---

<b>S11. `#define SECONDS_PER_YEAR (60 * 60 * 24 * 365)` ifadesinde bir sorun var mı? (Michael Barr / Nigel Jones klasiği)</b>

<b>İdeal cevap:</b> Değer 31 536 000'dir ve 32 bitlik `int`'e sığar, ama 16 bitlik `int`'li bir platformda taşar (tanımsız davranış). Taşınabilir yazım: `#define SECONDS_PER_YEAR (60UL * 60UL * 24UL * 365UL)`; `UL` ile hesap en az 32 bitlik `unsigned long`'da yapılır. Aynı tuzağın 32 bitte gerçekleşen hali: 30 günün milisaniyesi (`1000 * 60 * 60 * 24 * 30`) `INT_MAX`'ı aşar ([Lab 3.4](#415-uygulamalı-lab-ve-kodlama-soruları)).

<b>Mülakatçı neyi ölçüyor?</b> Sabitlerin tipini ve önişlemcinin sadece metin değiştirdiğini bilmeni (makrolar [Bölüm 10](10_preprocessor.md)'da).

---

<b>S12. Bir sensörden 12 bitlik ikiye tümleyen değer geliyor. `int32_t`'ye nasıl çevirirsin?</b>

<b>İdeal cevap:</b> Önce 12 biti maskelerim, sonra işaret biti (bit 11) 1 ise 4096 çıkarırım: `v = raw & 0xFFF; if (v & 0x800) v -= 4096;`. Genel çözüm `(v ^ sign) - sign`. Alternatif olarak değeri 32 bitlik alanın en üstüne kaydırıp işaretli sağa kaydırmak (`((int32_t)(raw << 20)) >> 20`) da kullanılır, ama negatif sayıyı sağa kaydırmak C'de "implementation-defined"dır (GCC'de aritmetik kaydırma); bu yüzden ilk yöntemi tercih ederim.

---

## 4.17 Kaynakça

<b>Standartlar ve belgeler</b>

- ISO/IEC 9899:2011 (C11); ücretsiz son taslak <i>N1570</i> ([open-std.org](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf)). §6.2.5 (tipler), §6.3.1.1 (tamsayı terfisi), §6.3.1.3 (işaretli/işaretsiz dönüşüm), §6.3.1.8 (olağan aritmetik dönüşümler), §6.5 (ifadeler), §7.20 (`<stdint.h>`).
- ISO/IEC 9899:2024 (C23): ikiye tümleyen zorunluluğu, `0b` ikilik sabitler, `bool` anahtar kelimesi.
- Arm, <i>IHI 0042: Procedure Call Standard for the Arm Architecture (AAPCS32)</i>, 2024Q3. Bölüm 5.1 ve 8.1.
- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.1.5, 2.2.6, 3.5.8.
- STMicroelectronics, <i>LIS3DSH Datasheet</i>, DocID022405 Rev 3. Bölüm 2.1, 7.
- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 13.4 (ADC veri hizalaması).
- IEEE 754-2019, <i>Standard for Floating-Point Arithmetic</i>.
- MISRA C:2023, "essential type model" kuralları (Rule 10.x).

<b>Kitaplar ve makaleler</b>

- Brian W. Kernighan, Dennis M. Ritchie, <i>The C Programming Language</i>, 2. baskı, Prentice Hall, 1988. Bölüm 2: tipler, işleçler, ifadeler.
- Peter van der Linden, <i>Expert C Programming: Deep C Secrets</i>, Prentice Hall, 1994. Bölüm 1–2: dönüşüm tuzakları.
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions for Would-be Embedded Programmers"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/).
- Nigel Jones, ["Efficient C Code for 8-bit Microcontrollers"](https://barrgroup.com/) ve Barr Group'un tip seçimi yazıları.
- John Regehr, ["A Guide to Undefined Behavior in C and C++"](https://blog.regehr.org/archives/213) (3 bölüm).
- Embedded Artistry, ["Fixed-Point Math"](https://embeddedartistry.com/) ve ["Endianness"](https://embeddedartistry.com/) yazıları.
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı. Bölüm 13: kayan nokta işlemleri.

<b>Araçlar</b>

- GCC kılavuzu: [`-Wall`, `-Wextra`, `-Wsign-compare`, `-Wdouble-promotion`](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html), [`-fsanitize=undefined`](https://gcc.gnu.org/onlinedocs/gcc/Instrumentation-Options.html).

---

[← Bölüm 3: Datasheet ve Reference Manual Okumak](03_reading_datasheets.md) · [İçindekiler](README.md) · [Bölüm 5: Bit Düzeyinde İşlemler →](05_bitwise_operations.md)
