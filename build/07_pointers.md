<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 7 — İşaretçiler ve Fonksiyon İşaretçileri

> <b>Bu bölümde:</b>
> - Adres, işaretçi, `*` ve `&` kavramlarını bellek şemasıyla öğrenecek, işaretçi aritmetiğinin neden tip boyutuna göre ilerlediğini C standardından okuyacaksın.
> - Dizi ile işaretçinin ilişkisini, bir dizinin fonksiyona geçerken neden işaretçiye dönüştüğünü ve bunun `sizeof` tuzağını göreceksin.
> - Mülakatların bir numaralı canlı kodlama sorularını (`strlen`, `strcpy`, `memcpy`, `memset`, `memmove`) yazacak, derleyicinin kendi `memset`'ini nasıl sonsuz özyinelemeye çevirdiğini gerçek Cortex-M4 koduyla göreceksin.
> - `const` işaretçi kombinasyonlarını, işaretçinin işaretçisini ve `void *` ile genel fonksiyonları öğreneceksin.
> - Reference manual'dan bir register adresini okuyup işaretçiyle eriştiğin kodu yazacak, adrese ofset eklerken yapılan klasik hatayı assembly'de yakalayacaksın.
> - Fonksiyon işaretçileriyle callback, atlama tablosu ve durum makinesi kuracak; vektör tablosunun aslında bir fonksiyon işaretçisi dizisi olduğunu göreceksin.
> - NULL, sarkan, başıboş ve hizasız işaretçileri; strict aliasing kuralını ve STM32F4'te NULL'a erişmenin neden hata vermediğini öğreneceksin.
> - Fonksiyon işaretçisi tablosuyla çalışan, bilgisayarda ve kartta aynı kodla derlenen bir komut yorumlayıcı yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 4](04_data_types.md) — tip boyutları ve endianness, [Bölüm 6](06_keywords.md) — `volatile`, `const` ve bellek bölümleri.

---

## 7.1 Adres, İşaretçi, `*` ve `&`

Bellek, her byte'ının bir numarası (<b>adresi</b>) olan uzun bir dizidir. STM32F407'de SRAM `0x2000 0000`'dan, Flash `0x0800 0000`'dan başlar; çevre birimlerinin register'ları da `0x4000 0000` civarında birer adrestir ([3.6](03_reading_datasheets.md#36-register-haritası-ve-adres-hesabı)). <b>İşaretçi</b> (pointer), değeri bir adres olan değişkendir.

```c
int  x = 10;
int *p = &x;        /* p: "int'e işaretçi", değeri x'in adresi */
```

Bu iki satırdan sonra RAM'in görünüşü (adresler örnek):

```text
Adres          İçerik          Anlamı
0x2000 0100    0x0000 000A     x        (10)
0x2000 0104    0x2000 0100     p        (x'in adresi)
```

İki operatör var ve birbirinin tersidir:

| İfade | Okunuşu | Değeri (yukarıdaki örnekte) |
|---|---|---|
| `&x` | x'in adresi | `0x2000 0100` |
| `p` | p'nin değeri | `0x2000 0100` |
| `*p` | p'nin gösterdiği nesne | `10`; `*p = 20` yazınca `x` 20 olur |
| `&p` | p'nin kendi adresi | `0x2000 0104` |

`*` iki farklı yerde görünür: bildirimde (`int *p`) "p bir işaretçidir" demektir, ifadede (`*p = 20`) "p'nin gösterdiği yere eriş" demektir. Bildirimi şöyle okumak kolaylaştırır: "`*p` bir `int`'tir".

C'de fonksiyon argümanları <b>her zaman değerle</b> (by value) geçer. Bir fonksiyonun çağıranın değişkenini değiştirebilmesinin tek yolu, o değişkenin adresini almasıdır:

```c
static void set_to_42(int *p)
{
    *p = 42;                 /* p'nin gösterdiği yere yaz */
}

set_to_42(&x);               /* x artık 42 */
```

[`basics.c`](../code/07_pointers/basics.c) bunları ve sonraki başlıkların konularını sırayla deniyor. Adresler her çalıştırmada ve her platformda farklı olduğundan program adreslerin kendisini değil, <b>farklarını</b> yazdırıyor:

![basics programının çıktısı: işaretçiyle değer değiştirme, p + 1'in tipe göre kaç byte ilerlediği, dizi ve işaretçi eşdeğerliği ve *p++ ile (*p)++ farkı](../images/pointers/01_basics.png)

```bash
cd ~/Embedded_System/code/07_pointers
make basics
./basics
```

### İşaretçinin boyutu

Bir işaretçi, gösterdiği tip ne olursa olsun bir adres tutar; boyutu da adres genişliğidir. Cortex-M4 32 bitlik bir işlemcidir: `char *`, `uint32_t *`, `double *`, bir yapıya veya fonksiyona işaretçi, hepsi <b>4 byte</b>'tır (`__SIZEOF_POINTER__ = 4`, [4.5](04_data_types.md#45-cnin-tamsayı-tipleri-ve-boyutları)). Bilgisayardaki 64 bitlik programda 8 byte'tır; yukarıdaki çıktıda `sizeof(q) = 8` bu yüzden. Bir işaretçiyi tamsayı olarak saklamak gerekiyorsa `uint32_t` değil `uintptr_t` kullan: her platformda işaretçiye yetecek genişliktedir.

> [!NOTE]
> Terminal görüntülerindeki host programları gerçekten derlenip çalıştırıldı. Görüntüdeki `sizeof(q) = 8` 64 bitlik bilgisayara aittir; aynı kod kartta 4 verir. Kitap boyunca platforma bağlı bir değer görürsen yanında ARM'daki karşılığı da yazılıdır.

---

## 7.2 Adres Aritmetiği ve Diziler

Bir işaretçiye 1 eklemek adresi 1 byte değil, <b>gösterilen tipin boyutu kadar</b> ilerletir. `basics` çıktısının ikinci kısmı bunu gösteriyor: `char *` 1, `uint16_t *` 2, `uint32_t *` 4, `double *` 8, 8 byte'lık bir yapıya işaretçi 8 byte ilerliyor. Yani `p + n` adresi şudur:

```text
(char *)p + n * sizeof(*p)
```

Kural C standardında şöyle yazılı:

![C11 6.5.6 paragraf 8-9: işaretçiye tamsayı eklemek, dizinin bir ötesi ve ptrdiff_t](../images/pointers/c11_pointer_arith.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.5.6 paragraf 8–9, s. 93</sub>

① `P` dizinin i. elemanını gösteriyorsa `P + N` i+n. elemanı, `P - N` i−n. elemanı gösterir. Birim byte değil, <b>eleman</b>dır.

② Dizinin son elemanından <b>bir sonrası</b>nı gösteren işaretçi geçerlidir (döngü sınırı olarak karşılaştırmak için), ama `*` ile okunamaz. Dizinin dışına daha fazla çıkmak tanımsız davranıştır; adres sadece hesaplansa bile.

③ İki işaretçinin farkı, aradaki <b>eleman sayısıdır</b> ve tipi `ptrdiff_t`'dir (işaretli). `basics`'teki `end - q = 5 eleman = 20 byte` satırı bunu gösteriyor. İki işaretçi aynı dizinin içini göstermiyorsa farkları tanımsızdır.

### Dizinin adı bir işaretçiye dönüşür

Bir dizinin adı, neredeyse her ifadede dizinin <b>ilk elemanının adresine</b> dönüşür. Köşeli parantez de aslında işaretçi aritmetiğinin kısaltmasıdır:

![C11 6.3.2.1 paragraf 3 (dizi ifadesinin işaretçiye dönüşmesi) ve 6.5.2.1 paragraf 2 (E1[E2], *((E1)+(E2)) ile özdeştir)](../images/pointers/c11_arrays.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.3.2.1 paragraf 3, s. 54 ve §6.5.2.1 paragraf 2, s. 80</sub>

① `sizeof`, `&` ve dizi ilklendiren metin sabiti dışında, "T dizisi" tipindeki her ifade "T'ye işaretçi"ye çevrilir ve ilk elemanı gösterir. Buna dizinin <b>bozunması</b> (array decay) denir.

② `E1[E2]`, `*((E1) + (E2))` ile <b>özdeştir</b>. Bu yüzden `a[2]`, `*(a + 2)`, `q[2]` ve `*(q + 2)` aynı şeydir. Toplama değişmeli olduğu için `2[a]` da geçerlidir (çıktıda görüyorsun); bunu kodda değil, sadece mülakatta kullan.

Dizi ile işaretçi aynı şey <b>değildir</b>. Farkları:

| | `int a[5];` | `int *q = a;` |
|---|---|---|
| Bellekte ne var? | 5 tane `int` (20 byte) | Bir adres (ARM'da 4 byte) |
| `sizeof` | 20 | 4 (bilgisayarda 8) |
| Atanabilir mi? | Hayır: `a = q;` derlenmez | Evet: `q = &a[2];` |
| `&` sonucu | `&a`: "5 int'lik diziye işaretçi" (`int (*)[5]`) | `&q`: "int işaretçisine işaretçi" (`int **`) |

Eleman sayısını bulmanın klasik yolu `sizeof(a) / sizeof(a[0])`'dır. Bu sadece dizinin <b>kendisi</b> görünürken çalışır.

### Fonksiyon parametresindeki dizi

Bir fonksiyon parametresini dizi gibi yazsan da derleyici onu işaretçi olarak okur. `void print_size(int arr[10])` aslında `void print_size(int *arr)`'dır; `10` hiçbir şey ifade etmez:

![decay programı: GCC sizeof on array function parameter uyarısı veriyor; main içinde sizeof 40, fonksiyon içinde 8](../images/pointers/02_decay.png)

```bash
make decay
./decay
```

GCC bunu `-Wall` ile yakalıyor. Fonksiyon içindeki `sizeof(arr)` işaretçinin boyutudur: kartta 4, bilgisayarda 8. Bu yüzden C'de dizi alan her fonksiyon <b>uzunluğu ayrı bir parametre</b> olarak alır: `memcpy(dst, src, n)`, `sum(const int *arr, size_t n)`. Gömülü kodda en sık görülen taşma hatalarından biri, uzunluk yerine `sizeof(parametre)` kullanmaktır ([Lab 6.5](#714-uygulamalı-lab-ve-kodlama-soruları)).

### `*p++`, `(*p)++` ve `*++p`

Bu ifadeler sürücü kodunda (tampon doldururken, metin işlerken) sürekli geçer. Son ek `++`, `*`'dan önce bağlanır ama değeri <b>artırmadan önceki</b> değerdir:

| İfade | Ne yapar? | `basics` çıktısında |
|---|---|---|
| `v = *p++` | `*p`'yi oku, sonra `p`'yi ilerlet | `v = 10`, `q` artık `a[1]`'de |
| `(*p)++` | Gösterilen değeri artır, `p` yerinde | `a[1]` 20'den 21'e |
| `v = *++p` | Önce `p`'yi ilerlet, sonra oku | `v = 30`, `q` artık `a[2]`'de |
| `++*p` | Gösterilen değeri artır, yeni değeri ver | ([Lab 6.1](#714-uygulamalı-lab-ve-kodlama-soruları)) |

---

## 7.3 Dizgiler ve Kendi String Fonksiyonlarımız

C'de metin (string), sonu `'\0'` (değeri 0 olan byte) ile işaretlenmiş bir `char` dizisidir. `"LED"` metni bellekte 4 byte kaplar: `'L' 'E' 'D' '\0'`. Uzunluk bilgisi hiçbir yerde saklanmaz; onu bulmanın tek yolu `'\0'`'a kadar saymaktır.

İki bildirim çok benzer görünür ama bellekte bambaşkadır ([6.4](06_keywords.md#64-const-salt-okunur)):

```c
char        buf[] = "LED";   /* 4 byte'lık dizi: RAM'de, değiştirilebilir */
const char *msg   = "LED";   /* işaretçi: metin .rodata'da (Flash), DEĞİŞTİRİLEMEZ */
```

`msg[0] = 'l';` C'de tanımsız davranıştır. Kartta metin Flash'ta olduğu için yazma hiçbir şey yapmaz (veya Flash denetleyicisi bir hata bayrağı kurar). Bilgisayarda metin salt okunur sayfadadır ve program çöker. C, tarihi sebeplerle metin sabitlerini `const char` değil `char` dizisi sayar; bu yüzden `char *msg = "LED";` uyarısız derlenir. `-Wwrite-strings` bayrağı bu boşluğu kapatır ([Lab 6.5](#714-uygulamalı-lab-ve-kodlama-soruları)).

### Beş fonksiyon

Mülakatlarda en sık istenen canlı kodlama soruları bunlardır. [`mystring.c`](../code/07_pointers/mystring.c)'deki çözümler (kütüphanedekilerle karışmasın diye `my_` önekli):

```c
size_t my_strlen(const char *s)
{
    const char *p = s;
    while (*p != '\0') {
        p++;
    }
    return (size_t)(p - s);           /* işaretçi farkı = karakter sayısı */
}

char *my_strcpy(char *dst, const char *src)
{
    char *ret = dst;
    while ((*dst++ = *src++) != '\0') {
        /* atama, karşılaştırma ve ilerleme tek satırda */
    }
    return ret;
}

void *my_memcpy(void *dst, const void *src, size_t n)
{
    uint8_t *d = dst;                 /* void * byte'lara erişmek için çevrilir */
    const uint8_t *s = src;
    while (n--) {
        *d++ = *s++;
    }
    return dst;
}

void *my_memset(void *dst, int c, size_t n)
{
    uint8_t *d = dst;
    while (n--) {
        *d++ = (uint8_t)c;
    }
    return dst;
}
```

Dikkat edilecekler (mülakatçı bunları sorar):

- Okunan taraf `const`: fonksiyonun kaynağı değiştirmeyeceğinin sözü. `strcpy` ve `memcpy` hedef işaretçiyi döndürür; bu, `strcpy(a, b)`'yi başka bir ifadenin içinde kullanmaya izin verir.
- `strcpy` hedefin yeterince büyük olduğunu <b>kontrol etmez</b>. Gömülü kodda tampon taşmasının bir numaralı sebebidir. Standart `strncpy` ise kaynak uzunsa hedefi `'\0'` ile <b>bitirmez</b>; o da güvenli değildir. `mystring.c`'deki `my_strlcpy` (BSD `strlcpy`'nin karşılığı) en fazla `size - 1` karakter kopyalar ve sonucu her zaman `'\0'` ile bitirir.
- `memcpy` ve `memset`, `void *` alır: her tipe çalışırlar. İçeride byte'lara erişmek için `uint8_t *`'a çevrilir ([7.6](#76-void--ve-genel-fonksiyonlar)).
- `memset`'in değer parametresi `int`'tir ama her byte'a `(uint8_t)c` yazılır. `memset(arr, 1, sizeof arr)` bir `int` dizisinin elemanlarını 1 değil, `0x01010101` yapar.

### Çakışan bölgeler: `memcpy` ve `memmove`

![C11 7.24.2.1 memcpy (bölgeler çakışırsa tanımsız) ve 7.24.2.2 memmove (geçici diziye kopyalanmış gibi)](../images/pointers/c11_memcpy_memmove.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §7.24.2.1–7.24.2.2, s. 362–363</sub>

① `memcpy`'de kaynak ve hedef çakışırsa davranış tanımsızdır. ② `memmove` ise "n karakter önce geçici bir diziye, oradan hedefe kopyalanmış gibi" çalışır: çakışma olsa da sonuç doğrudur.

Geçici dizi gerekmez; kopyalama yönünü seçmek yeter. Hedef kaynaktan <b>önde</b> ise baştan sona, <b>arkada</b> ise sondan başa kopyalanır:

```c
void *my_memmove(void *dst, const void *src, size_t n)
{
    uint8_t *d = dst;
    const uint8_t *s = src;
    if (d == s || n == 0) {
        return dst;
    }
    if (d < s) {                      /* hedef önde: baştan sona güvenli */
        while (n--) {
            *d++ = *s++;
        }
    } else {                          /* hedef arkada: sondan başa */
        d += n;
        s += n;
        while (n--) {
            *--d = *--s;
        }
    }
    return dst;
}
```

Fark çıktıda açıkça görünüyor. `"123456789"` metnini 2 byte sağa kaydırıyoruz:

![mystring programı: my_memmove doğru sonuç verirken aynı kaydırmayı my_memcpy ile yapmak metni bozuyor; bütün testler OK](../images/pointers/03_mystring.png)

```bash
make mystring
./mystring
```

`my_memcpy` baştan sona kopyaladığı için `'1'`'i 3. byte'a yazdığında, 3. byte'taki `'3'`'ü okumadan ezmiş olur; sonra o `'1'`'i tekrar kopyalar ve desen `"1212..."` diye tekrarlanır. Ring buffer'da veriyi kaydırmak, bir protokol paketinin başlığını atmak gibi işler tam bu durumdur: bölgeler çakışıyorsa `memmove` kullan.

> [!TIP]
> Gerçek `memcpy` uygulamaları byte byte değil, mümkün olduğunda 4'er byte (Cortex-M4'te `LDR`/`STR`, hatta `LDM`/`STM` ile 16–32 byte) kopyalar. Bunun için önce adresleri hizalar, sonra büyük parçaları kopyalar, kalan byte'ları tek tek bitirir. Mülakatta byte'lık çözümü yazdıktan sonra bunu söylemek artı puandır; hizasız erişimin bedeli [7.9](#79-tehlikeli-adresler-null-sarkan-hizasız)'da.

### Derleyici tuzağı: kendi `memset`'in kendini çağırıyor

Kütüphanesiz (`-nostdlib`) bir projede `memset` ve `memcpy`'yi kendin yazman gerekir; çünkü derleyici büyük bir yapıyı sıfırlarken veya kopyalarken bu fonksiyonları <b>kendisi çağırır</b>. Ama `-O2`'de GCC bir şey daha yapar: "byte byte doldur" döngüsünü tanır ve yerine `memset` çağrısı koyar. Fonksiyonun adı `memset` ise sonuç şudur ([`memset_arm.c`](../code/07_pointers/memset_arm.c)):

![memset_arm.lst: memset fonksiyonu döngü yerine kendini bl ile çağırıyor, clear_buffer de memset'e dallanıyor; -fno-tree-loop-distribute-patterns ile döngü geri geliyor](../images/pointers/04_memset_trap.png)

```bash
make memset_arm.lst memset_arm_fixed.lst
```

`memset`'in gövdesinde döngü yok: `bl 0 <memset>` ile <b>kendini</b> çağırıyor. Kartta bu, her çağrıda stack'e 8 byte daha koyan sonsuz bir özyinelemedir; stack RAM'in altına taşar ve program HardFault'a düşer (stack taşması [Bölüm 9](09_memory.md)'da, HardFault Bölüm 29'da). Sıradan `clear_buffer` fonksiyonu da döngü yerine `memset`'e dallanıyor; bu normaldir ve genellikle daha hızlıdır.

Çözüm, kendi `memset`/`memcpy`'ni derlerken bu dönüşümü kapatmaktır: `-fno-tree-loop-distribute-patterns` (ikinci liste) ya da bütün projeyi `-ffreestanding` ile derlemek. `mystring` programı da bu yüzden bu bayrakla derleniyor; yoksa `my_memcpy`'nin çakışma örneği kütüphanenin `memcpy`'sine dönüşüp farklı bir sonuç verebilirdi.

---

## 7.4 `const` ile İşaretçiler: Dört Kombinasyon

Bir işaretçili bildirimde iki şey sabit olabilir: <b>gösterilen değer</b> ve <b>işaretçinin kendisi</b>. Bildirimi değişken adından başlayıp sağdan sola oku ([6.4](06_keywords.md#64-const-salt-okunur)):

| Bildirim | Okunuşu | `*p = 5` | `p = &b` | Tipik kullanım |
|---|---|---|---|---|
| `int *p` | int'e işaretçi | ✓ | ✓ | Değiştirilecek çıktı parametresi |
| `const int *p` (= `int const *p`) | const int'e işaretçi | ✗ | ✓ | Salt okunan girdi: `strlen(const char *s)` |
| `int *const p` | int'e const işaretçi | ✓ | ✗ | Sabit adresli register |
| `const int *const p` | const int'e const işaretçi | ✗ | ✗ | Flash'taki sabit tablo, salt okunur register |

`const`, `*`'ın solundaysa gösterilen değere, sağındaysa işaretçiye aittir. `const int` ile `int const` aynıdır.

İki dönüşüm kuralı fonksiyon arayüzlerinde önemlidir:

- `int *` → `const int *` dönüşümü <b>otomatiktir</b> (ve güvenlidir): `strlen(buf)` çağrısında `char *buf` sorunsuzca `const char *` parametreye geçer.
- Ters yön (`const int *` → `int *`) uyarı verir. Bir `const`'u cast ile atıp gösterilen değeri değiştirmek, nesne gerçekten `const` tanımlanmışsa tanımsız davranıştır (ve Flash'taki bir tabloya yazmaya çalışmaktır).

Bir fonksiyonun parametresindeki `const` bir <b>sözleşmedir</b>: `void uart_write(const uint8_t *data, size_t len)` imzasını gören herkes `data`'nın değiştirilmeyeceğini bilir ve Flash'taki bir diziyi bile güvenle verebilir.

---

## 7.5 Adresin Adresi, Adres Dizileri ve Çok Boyutlu Diziler

### İşaretçinin işaretçisi

`int **pp` "int'e işaretçiye işaretçi"dir. En sık iki kullanımı:

<b>1. Fonksiyonun, çağıranın işaretçisini değiştirmesi.</b> Bir ayrıştırıcının (parser) okuduğu kadar ilerlemesi gibi:

```c
/* *pp'nin gösterdiği metinden bir sayı okur ve *pp'yi sayının sonrasına ilerletir */
uint32_t parse_number(const char **pp)
{
    uint32_t v = 0;
    while (**pp >= '0' && **pp <= '9') {
        v = v * 10u + (uint32_t)(**pp - '0');
        (*pp)++;                    /* çağıranın işaretçisi ilerler */
    }
    return v;
}

const char *cursor = "115200,8N1";
uint32_t baud = parse_number(&cursor);   /* baud = 115200, cursor artık ",8N1"'i gösteriyor */
```

İşaretçiyi değerle (`const char *p`) alsaydık, fonksiyon kendi kopyasını ilerletirdi; `cursor` yerinde kalırdı. Kural genel: <b>bir şeyi değiştirmek için onun adresini ver</b>. O şey bir işaretçiyse, işaretçinin adresini.

<b>2. Bağlı listede özel durumsuz silme.</b> Listeden düğüm silerken "silinen baş düğüm mü?" sorusu genellikle ayrı bir `if` gerektirir. "Değiştirilecek bağın adresini" tutan bir `struct node **` bu özel durumu ortadan kaldırır ([`list.c`](../code/07_pointers/lab/list.c), [Lab 6.4](#714-uygulamalı-lab-ve-kodlama-soruları)):

```c
static void remove_all(struct node **pp, int value)
{
    while (*pp != NULL) {
        if ((*pp)->value == value) {
            *pp = (*pp)->next;        /* bağı atla: düğüm listeden çıktı */
        } else {
            pp = &(*pp)->next;        /* sonraki bağa geç */
        }
    }
}
```

`pp` başta `&head`'i, sonra sırayla her düğümün `next` alanının adresini gösterir. `*pp = ...` ister `head`'i ister bir `next`'i değiştirsin, kod aynıdır.

### İşaretçi dizisi ve iki boyutlu dizi

İki tablo aynı işi görüyor ama bellekte çok farklı:

```c
const char *const names_ptr[] = { "green", "orange", "red", "blue" };   /* (1) */
const char        names_2d[][7] = { "green", "orange", "red", "blue" };  /* (2) */
```

```text
(1) İşaretçi dizisi: 4 × 4 = 16 byte işaretçi + metinler ayrı ayrı (6+7+4+5 = 22 byte)
    names_ptr[0] ──> "green\0"
    names_ptr[1] ──> "orange\0"
    names_ptr[2] ──> "red\0"
    names_ptr[3] ──> "blue\0"

(2) İki boyutlu dizi: 4 satır × 7 byte = 28 byte, tek blok, kısa metinlerin sonu boş
    | g r e e n \0 \0 | o r a n g e \0 | r e d \0 \0 \0 \0 | b l u e \0 \0 \0 |
```

Metinlerin uzunlukları çok farklıysa (1) daha az yer kaplar; hepsi aynı uzunluktaysa (2) işaretçilerin 16 byte'ından kurtulur. İkisi de `const` olduğu için Flash'tadır. Komut yorumlayıcının renk tablosu (1) biçimindedir ([7.12](#712-mini-proje)).

İki boyutlu dizi bellekte <b>satır satır</b> (row-major) saklanır: `m[i][j]`, `m`'nin başından `i * SÜTUN + j` eleman ötededir. Fonksiyona geçerken ilk boyut düşer, diğerleri tipin parçası olarak kalmak zorundadır:

```c
void print_matrix(const int m[][4], size_t rows);   /* m'nin tipi: const int (*)[4] */
void print_matrix(const int (*m)[4], size_t rows);  /* aynısı */
```

`int **` bir iki boyutlu diziyi <b>gösteremez</b>: `int **` işaretçilere işaretçidir, `int m[3][4]` ise 12 tane `int`'ten oluşan tek bir bloktur. `print(int **m)`'ye `m`'yi vermek derleyici uyarısı verir ve çalışma anında yanlış adreslere erişir.

---

## 7.6 `void *` ve Genel Fonksiyonlar

`void *` "tipi belirtilmemiş bir şeye işaretçi"dir. C standardı herhangi bir nesne işaretçisinin `void *`'a ve geri çevrilebileceğini garanti eder:

![C11 6.3.2.3: void * dönüşümü, null işaretçi sabiti ve tamsayıdan işaretçiye dönüşüm](../images/pointers/c11_pointers.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.3.2.3 paragraf 1–5, s. 55</sub>

① Her nesne işaretçisi `void *`'a çevrilip geri çevrilebilir; sonuç asıl işaretçiye eşittir. C'de bu dönüşüm <b>otomatiktir</b>: `uint8_t *d = dst;` cast gerektirmez (C++'ta gerektirir). ② ve ③'e [7.7](#77-tamsayıdan-adrese-registera-doğrudan-erişim) ve [7.9](#79-tehlikeli-adresler-null-sarkan-hizasız)'da döneceğiz.

`void *` ile iki şey yapılamaz:

- <b>`*` ile erişilemez</b>: derleyici kaç byte okuyacağını bilmez. Önce gerçek tipe çevrilir.
- <b>Aritmetik yapılamaz</b>: `p + 1` standart C'de geçersizdir (GCC bir eklenti olarak 1 byte ilerletir, `-Wpointer-arith` uyarır). Byte byte ilerlemek için `uint8_t *` kullan.

`void *`'ın asıl değeri, <b>her tiple çalışan</b> fonksiyonlar yazmaktır. `memcpy`, `memset` ve standart kütüphanenin sıralama fonksiyonu `qsort` böyledir. `qsort`, sıraladığı elemanların tipini bilmez; iki elemanı karşılaştırmayı senin vereceğin bir fonksiyona bırakır ([`fnptr.c`](../code/07_pointers/fnptr.c)):

```c
static int cmp_u16(const void *a, const void *b)
{
    uint16_t x = *(const uint16_t *)a;     /* void * önce gerçek tipe çevrilir */
    uint16_t y = *(const uint16_t *)b;
    return (x > y) - (x < y);              /* -1, 0, 1 */
}

qsort(adc, n, sizeof(adc[0]), cmp_u16);
```

Burada `cmp_u16` bir <b>fonksiyon işaretçisi</b> olarak geçiyor ([7.8](#78-fonksiyon-adresleri-ve-callbackler)). `return x - y;` yazmak kısa görünür ama `int` için taşabilir (`INT_MIN - 1`); karşılaştırma ifadesi her tipte güvenlidir.

Sürücülerde sık görülen bir desen de callback'e bir `void *ctx` (bağlam) eklemektir: callback'i kaydeden kod kendi verisinin adresini verir, olay olduğunda aynı adres callback'e geri gelir. Böylece aynı callback birden fazla nesne (iki UART, üç buton) için kullanılabilir:

```c
typedef void (*uart_rx_cb_t)(void *ctx, uint8_t byte);
void uart_set_rx_callback(uart_rx_cb_t cb, void *ctx);
```

---

## 7.7 Tamsayıdan Adrese: Register'a Doğrudan Erişim

Gömülü C'nin masaüstü C'den en belirgin farkı burada: bir sayıyı adrese çevirip o adrese yazmak. Akış her zaman aynı: <b>belgeden oku → hesapla → kodla → doğrula</b>.

### Belgeden oku

Yeşil LED PD12'ye bağlı. GPIOD'nin çıkış register'ı `GPIOD_ODR`'nin adresi iki yerden gelir:

![RM0090 Tablo 1'de GPIOD satırı (0x4002 0C00 - 0x4002 0FFF) ve 8.4.6'da GPIOx_ODR'nin adres ofseti 0x14](../images/pointers/rm_gpiod_odr.png)

<sub>Kaynak: RM0090 Rev 22, Tablo 1 "STM32F4xx register boundary addresses", s. 65 ve Bölüm 8.4.6 "GPIO port output data register (GPIOx_ODR)", s. 285</sub>

① GPIOD bloğunun taban adresi `0x4002 0C00`. ② `ODR`'nin bu bloğun içindeki ofseti `0x14`. Bitler `rw`; bit 12 = `ODR12` = PD12.

### Hesapla

```text
GPIOD_ODR = 0x4002 0C00 + 0x14 = 0x4002 0C14
PD12 için maske = 1 << 12 = 0x0000 1000
```

### Kodla

Adres bir tamsayıdır; önce "32 bitlik volatile bir nesneye işaretçi" tipine çevrilir, sonra `*` ile o nesneye erişilir ([6.3](06_keywords.md#63-volatile-ne-zaman-kullanılır-neyi-çözmez)):

```c
#define GPIOD_BASE      0x40020C00u
#define GPIOD_ODR_OFS   0x14u
#define GPIOD_ODR       (*(volatile uint32_t *)(GPIOD_BASE + GPIOD_ODR_OFS))

GPIOD_ODR |= (1u << 12);                 /* PD12 = 1: yeşil LED yanar */
```

Aynı şey, adı olan sabit bir işaretçiyle de yazılabilir; hata ayıklayıcıda değişken olarak görünmesi gibi küçük bir avantajı vardır:

```c
static volatile uint32_t *const gpiod_odr = (volatile uint32_t *)(GPIOD_BASE + GPIOD_ODR_OFS);

*gpiod_odr |= (1u << 12);
```

C standardı tamsayıdan işaretçiye dönüşümün sonucunu "gerçeklemeye bağlı" bırakır (yukarıdaki C11 alıntısında ③). GCC'nin ARM için davranışı belgelidir ve beklenendir: sayının bitleri olduğu gibi adres olur. Bu yüzden bu satırlar taşınabilir C değildir ama her ARM derleyicisinde çalışır; CMSIS ve bütün üretici başlıkları da böyle yazılır.

### Doğrula

Derleyicinin ne ürettiğine bak ([`regaccess.c`](../code/07_pointers/regaccess.c)):

![regaccess.lst: led_on_macro 0x40020000 tabanına 0xC14 ofsetiyle erişiyor, led_on_wrong 0xC50'ye erişiyor, write_aa55 STRH ile 16 bit yazıyor](../images/pointers/05_regaccess.png)

```bash
make regaccess.lst
```

`led_on_macro`: GCC adresi `0x40020000` tabanı ve `#3092` (`0xC14`) ofseti olarak ikiye bölmüş; toplamı `0x40020C14`, yani doğru register. Ardından oku (`ldr.w`), bit 12'yi kur (`orr.w #4096`), yaz (`str.w`). Bu, [Bölüm 5](05_bitwise_operations.md)'te gördüğün oku-değiştir-yaz dizisidir.

### Klasik hata: ofseti işaretçiye eklemek

`led_on_wrong`'daki tek fark parantezin yeri:

```c
volatile uint32_t *odr = (volatile uint32_t *)GPIOD_BASE + GPIOD_ODR_OFS;   /* HATA */
```

Önce işaretçiye çevirip <b>sonra</b> `0x14` eklemek, [7.2](#72-adres-aritmetiği-ve-diziler)'deki kural yüzünden 0x14 <b>eleman</b> ilerler: 0x14 × 4 = 0x50 byte. Listede ofset `0xc50`: kod `0x4002 0C50`'ye yazıyor. Orası GPIOD bloğunun içinde ayrılmış (reserved) bir alan; LED yanmaz ve derleyici hiçbir uyarı vermez. Doğru iki yol:

```c
(volatile uint32_t *)(GPIOD_BASE + GPIOD_ODR_OFS)   /* önce byte adresini topla, sonra çevir */
((volatile uint32_t *)GPIOD_BASE)[GPIOD_ODR_OFS / 4u] /* uint32_t dizisi gibi: indeks = ofset / 4 */
```

[Bölüm 8](08_structs.md)'de bu hesapları tamamen ortadan kaldıran yöntemi, register'ları bir `struct` ile haritalamayı göreceksin.

### Mülakat klasiği: "0x20000000 adresine 0xAA55 yaz"

```c
*(volatile uint16_t *)0x20000000u = 0xAA55u;
```

Listede (`write_aa55`) adres `mov.w`, değer `movw` ile yükleniyor ve `strh` (store halfword) ile 16 bit yazılıyor. Cevaptaki üç ayrıntı mülakatçının aradığı şeydir: (1) değer 16 bit olduğu için `uint16_t *`, (2) donanım adresine yazıldığı için `volatile`, (3) adres 2'ye bölünebildiği için hizalı erişim.

---

## 7.8 Fonksiyon Adresleri ve Callback'ler

Bir fonksiyon da bellekte (Flash'ta) bir adreste durur; fonksiyonun adı, tıpkı dizinin adı gibi, o adrese dönüşür. Bu adresi tutan değişkene <b>fonksiyon işaretçisi</b> denir.

### Söz dizimi

```c
int add(int a, int b);

int (*fp)(int, int) = add;    /* fp: iki int alıp int döndüren fonksiyona işaretçi */
int r1 = fp(7, 2);            /* çağrı */
int r2 = (*fp)(7, 2);         /* aynısı, eski yazım */
```

`(*fp)`'deki parantez şarttır: `int *fp(int, int);` "int işaretçisi döndüren fonksiyon" bildirimidir. Fonksiyon işaretçisi tiplerini her seferinde yazmak zor olduğu için `typedef` kullanılır:

```c
typedef int (*binop_t)(int, int);    /* tip adı: binop_t */
binop_t op = sub;
```

Karmaşık bildirimleri okumak için <b>sağ-sol kuralı</b>: değişken adından başla, önce sağa (`[]` dizi, `()` fonksiyon), sonra sola (`*` işaretçi) bak, parantez bitince dışarı çık:

| Bildirim | Okunuşu |
|---|---|
| `int *a[4]` | a, 4 elemanlı bir dizi; elemanları int işaretçisi |
| `int (*b)[4]` | b, bir işaretçi; 4 elemanlı int dizisini gösterir |
| `int (*c[4])(int)` | c, 4 elemanlı bir dizi; elemanları işaretçi; int alıp int döndüren fonksiyonları gösterir |
| `int (*(*d)(int))(int)` | d, bir işaretçi; int alan bir fonksiyonu gösterir; o fonksiyon bir işaretçi döndürür; o da int alıp int döndüren bir fonksiyonu gösterir |
| `void (*const vt[16])(void)` | vt, 16 elemanlı bir dizi; elemanları sabit işaretçi; parametresiz ve değer döndürmeyen fonksiyonları gösterir (vektör tablosu) |

[Lab 6.2](#714-uygulamalı-lab-ve-kodlama-soruları)'de bu bildirimleri kendin yazıp derleyiciye kontrol ettireceksin.

### Dört kullanım

[`fnptr.c`](../code/07_pointers/fnptr.c) dört tipik kullanımı gösteriyor:

<b>1. Callback.</b> Alt katman (sürücü) olay olduğunda ne yapılacağını bilmez; üst katman bir fonksiyon kaydeder, sürücü olay anında onu çağırır. Buton sürücüsü uygulamayı tanımak zorunda kalmaz:

```c
typedef void (*button_cb_t)(uint32_t press_count);
static button_cb_t s_on_press;               /* NULL: kayıtlı fonksiyon yok */

void button_register(button_cb_t cb) { s_on_press = cb; }

/* Kesme fonksiyonunun içinde (Bölüm 17): */
if (s_on_press != NULL) {                    /* çağırmadan önce NULL kontrolü */
    s_on_press(count);
}
```

<b>2. `qsort` gibi genel algoritmalar</b>: değişen kısım (karşılaştırma) fonksiyon olarak verilir ([7.6](#76-void--ve-genel-fonksiyonlar)).

<b>3. Atlama tablosu (jump table).</b> Bir sayıya göre farklı fonksiyon çağırmak için uzun bir `switch` yerine fonksiyon işaretçisi dizisi. Komut kodu, mesaj tipi veya sistem çağrısı numarasıyla seçim yapan kodlarda yaygındır:

```c
enum op { OP_ADD, OP_SUB, OP_COUNT };
static const binop_t op_table[OP_COUNT] = { [OP_ADD] = add, [OP_SUB] = sub };

int run_op(unsigned op, int a, int b)
{
    if (op >= OP_COUNT) {                    /* sınır kontrolü: yoksa rastgele adrese atlar */
        return 0;
    }
    return op_table[op](a, b);
}
```

Tablo `static const`: Flash'ta durur, RAM harcamaz ve çalışma anında bozulamaz. Sınır kontrolü hayatidir: dışarıdan (UART'tan, CAN'den) gelen bir sayı tablonun dışına taşarsa işlemci, tablonun arkasında ne varsa onu adres sanıp oraya atlar.

<b>4. Tablo tabanlı durum makinesi.</b> Her durumun özellikleri (süre, sonraki durum, girişte çalışacak fonksiyon) bir tabloda; döngü sadece tabloyu okur:

```c
struct state_desc {
    const char *name;
    uint32_t    duration_s;
    enum state  next;
    void      (*on_enter)(void);             /* NULL olabilir */
};

static const struct state_desc fsm[STATE_COUNT] = {
    [RED]        = { "KIRMIZI",      5, RED_YELLOW, beep },
    [RED_YELLOW] = { "KIRMIZI+SARI", 1, GREEN,      NULL },
    [GREEN]      = { "YEŞİL",        4, YELLOW,     NULL },
    [YELLOW]     = { "SARI",         1, RED,        NULL },
};
```

Yeni bir durum eklemek tabloya bir satır eklemektir; mantık değişmez. `[RED] = ...` yazımı (C99 "designated initializer") tablonun sırasını `enum` ile bağlar: `enum`'a araya bir durum eklenirse tablo yanlış eşleşmez.

![fnptr programının çıktısı: fonksiyon işaretçisiyle çağrı, callback, qsort ile sıralanmış ADC değerleri, atlama tablosu ve trafik lambası durum makinesi](../images/pointers/06_fnptr.png)

```bash
make fnptr
./fnptr
```

### Vektör tablosu bir fonksiyon işaretçisi dizisidir

[Bölüm 6](06_keywords.md)'daki açılış kodunda (`common/startup.c`) şu tanım vardı:

```c
typedef void (*vector_t)(void);

__attribute__((section(".isr_vector"), used))
const vector_t vector_table[16] = {
    (vector_t)&_estack,     /*  0: başlangıç SP       */
    Reset_Handler,          /*  1: Reset              */
    NMI_Handler,            /*  2: NMI                */
    ...
};
```

Bu, `const` bir fonksiyon işaretçisi dizisidir ve linker onu Flash'ın en başına koyar. İşlemci reset'te bu tablonun ilk kelimesini SP'ye, ikincisini PC'ye yükler; bir kesme geldiğinde ilgili girişi okuyup oraya atlar. Yani her kesme, donanımın yaptığı bir "fonksiyon işaretçisi üzerinden çağrı"dır. PM0214 tabloyu şöyle tanımlıyor:

![PM0214 2.3.4: her vektörün en düşük biti 1 olmalı (Thumb); tablonun ilk iki girişi başlangıç SP değeri ve Reset](../images/pointers/pm_vector_table.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.3.4 "Vector table", Figure 11, s. 40</sub>

① Her vektörün en düşük biti 1 olmalıdır: bu, işleyicinin Thumb kodu olduğunu gösterir. ② Ofset 0: başlangıç SP değeri, ofset 4: Reset işleyicisinin adresi.

Bölüm 6'nın programında tabloya bakalım:

![make vectors: .isr_vector bölümünün hex dökümü ve nm çıktısı; Reset_Handler 0x080000d8 iken tabloda 0x080000d9, SysTick_Handler 0x08000054 iken tabloda 0x08000055](../images/pointers/07_vectors.png)

```bash
make vectors
```

Little-endian olduğu için kelimeler byte'ları ters sırada görünür ([Bölüm 4](04_data_types.md)): `00000220` = `0x2002 0000` (`_estack`), `d9000008` = `0x0800 00D9`. `nm`'e göre `Reset_Handler` `0x0800 00D8`'de; tablodaki değer bir fazlası. `SysTick_Handler` da `0x0800 0054`'te, tabloda `0x0800 0055`. Bu, ① numaralı kuralın uygulamasıdır ve derleyici/linker bunu senin yerine yapar: bir Thumb fonksiyonunun adresini aldığında en düşük biti 1 olan değer üretir.

Bu ayrıntı neden önemli? Cortex-M sadece Thumb komut setini çalıştırır. Bir fonksiyon işaretçisine elle bir sayı atayıp (bir bootloader'dan uygulamaya atlarken olduğu gibi) en düşük biti 0 bırakırsan, işlemci "ARM durumuna" geçmeye çalışır ve UsageFault (INVSTATE) oluşur. Bootloader kodlarında `((void (*)(void))(*(uint32_t *)(APP_ADDR + 4)))()` gibi satırlar görürsün: adres elle yazılmaz, uygulamanın kendi vektör tablosundan (en düşük biti zaten 1 olan değer) okunur.

> [!NOTE]
> `(vector_t)&_estack` bir nesne adresini fonksiyon işaretçisine çeviriyor. Standart C bu dönüşümü tanımlamaz (`-Wpedantic` uyarır); GCC'de beklendiği gibi çalışır. Tablonun ilk girişi kod değil, bir veri adresi olduğu için bu cast'e ihtiyaç var. Bölüm 13'te tabloyu bir `union` ile yazmak gibi alternatifleri göreceksin.

---

## 7.9 Tehlikeli Adresler: NULL, Sarkan, Hizasız

İşaretçi hataları gömülü sistemde iki sebepten daha tehlikelidir: çoğu zaman hata mesajı yoktur (MCU'da işletim sistemi "segmentation fault" demez) ve hata, bozulan bellekten çok uzakta bir yerde ortaya çıkar.

### NULL işaretçi

`0` değerli tamsayı sabiti (veya `(void *)0`) <b>null işaretçi sabitidir</b>; `NULL` makrosu bunu verir. Null işaretçi hiçbir nesneyi göstermediği garanti edilen değerdir ([7.6](#76-void--ve-genel-fonksiyonlar)'daki C11 alıntısında ②). Bir fonksiyon "bulamadım" veya "kayıtlı değil" demek için NULL döndürür; çağıran kontrol etmelidir.

Masaüstünde NULL'a erişmek programı anında öldürür, hatayı bulmak kolaydır. STM32F4'te durum farklıdır:

![RM0090 2.4: BOOT0 = 0 iken ana Flash açılış alanı olarak seçilir ve 0x0000 0000'a eşlenir; işlemci 0x0000 0000'dan SP'yi, 0x0000 0004'ten Reset vektörünü alır](../images/pointers/rm_boot_alias.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 2.4 "Boot configuration", Tablo 2, s. 69–70</sub>

① Kart normal açıldığında (BOOT0 = 0) Flash, `0x0000 0000` adresinden de görünür (aliasing). ② İşlemci açılışta SP'yi `0x0000 0000`'dan alır. Yani `0` adresi geçerli, okunabilir bir adrestir ve orada vektör tablosunun ilk kelimesi durur. Sonuç:

- `*(uint32_t *)NULL` okuması <b>hata vermez</b>; `0x2002 0000` (başlangıç SP değeri) döner.
- NULL'a yazmak Flash'a yazmak demektir; Flash kilitli olduğu için yazma iptal edilir ve sadece `FLASH_SR`'de `PGSERR` bayrağı kurulur (RM0090 3.6.4). Program devam eder.
- NULL bir fonksiyon işaretçisini çağırmak, en düşük biti 0 olan bir adrese dallanmaktır. Cortex-M Thumb dışında bir duruma geçemeyeceği için anında UsageFault (INVSTATE) oluşur; fault işleyicileri ayrı açılmadıysa bu HardFault olarak görünür ([7.8](#78-fonksiyon-adresleri-ve-callbackler)).

Bu yüzden NULL kontrolü MCU'da daha da önemlidir: hata seni durdurmaz, sessizce yanlış veriyle çalışmaya devam edersin. Profesyonel projelerde MPU ile `0x0000 0000` civarı erişime kapatılır ve NULL erişimi anında MemManage fault'a dönüşür (Bölüm 29).

### Sarkan (dangling) işaretçi

Ömrü bitmiş bir nesneyi gösteren işaretçidir. En klasik hali, yerel bir dizinin adresini döndürmektir:

```c
static char *make_label(int n)
{
    char label[16];
    snprintf(label, sizeof(label), "LED%d", n);
    return label;                     /* HATA: label'ın ömrü burada biter */
}
```

Fonksiyon dönünce `label`'ın stack'teki yeri bir sonraki fonksiyon çağrısında başka verilerle ezilir. İkinci tipik hali `free` sonrası kullanmaktır (use-after-free). Başıboş (wild) işaretçi ise hiç ilk değer verilmemiş işaretçidir: rastgele bir adresi gösterir.

![dangers.c: GCC -Wall sarkan işaretçiyi ve free sonrası kullanımı yakalıyor, programda make_label NULL döndürüyor; -fanalyzer ilk değersiz işaretçiyi de buluyor](../images/pointers/08_dangers.png)

```bash
make dangers
./dangers
make analyze
```

İki ilginç gözlem:

- GCC `-O2`'de, yerel bir değişkenin adresini döndüren fonksiyonun <b>NULL döndürmesini</b> sağlıyor: madem bu adres kullanılamaz, en azından hemen fark edilsin. `-O0`'da ise geçerli görünen bir stack adresi döner ve hata ancak metin bozulduğunda fark edilir. Davranışın optimizasyona göre değişmesi, tanımsız davranışın tipik belirtisidir.
- `-Wall -Wextra`, `wild()` fonksiyonundaki ilk değersiz işaretçiyi <b>yakalayamadı</b>; GCC'nin statik analizörü (`-fanalyzer`) yakaladı. Statik analiz araçlarını Bölüm 34'te derleme sürecine ekleyeceğiz.

Korunma kuralları: işaretçiyi tanımlarken ilk değer ver (bilmiyorsan `NULL`); `free`'den sonra işaretçiyi `NULL` yap; yerel değişkenin adresini ömründen uzun yaşayacak bir yere (global değişken, kuyruk, DMA tanımlayıcısı) koyma.

### Hizasız erişim

Bir `uint32_t`'nin adresi 4'e, `uint16_t`'nin adresi 2'ye bölünebiliyorsa erişim <b>hizalıdır</b> (aligned). Bir byte tamponunun ortasındaki 4 byte'ı `uint32_t` olarak okumak (sensör paketlerinde sık yapılır) hizasız erişim olabilir:

```c
uint8_t  rx[8];                                  /* UART'tan gelen paket */
uint32_t ts = *(uint32_t *)&rx[1];               /* adres 4'e bölünmüyor */
```

![PM0214 3.3.5: Cortex-M4 sadece LDR, LDRH, LDRSH, STR, STRH (ve T sürümleri) için hizasız erişimi destekler; diğerleri UsageFault üretir; UNALIGN_TRP ile hepsi yakalanabilir](../images/pointers/pm_unaligned.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 3.3.5 "Address alignment", s. 65</sub>

① Cortex-M4 tek kelimelik ve yarım kelimelik yükleme/saklama komutlarında hizasız erişimi destekler; donanım erişimi ikiye böler, daha yavaştır. ② Diğer komutlar (`LDRD`, `STRD`, `LDM`, `STM`) hizasız adreste <b>UsageFault</b> üretir. ③ `CCR` register'ındaki `UNALIGN_TRP` biti kurulursa bütün hizasız erişimler fault üretir.

Tuzak şurada: Kodun `LDR` mi `LDRD` mi üreteceğine derleyici karar verir. `uint64_t` okuyan veya iki komşu `uint32_t`'yi birlikte okuyan bir kod, optimizasyonla tek bir `LDRD`'ye dönüşebilir ve hizasız adreste çöker ([Bölüm 6](06_keywords.md)'nın 64 bitlik sayaç lab'ında GCC tam olarak bunu üretmişti). Cortex-M0 ise hiçbir hizasız erişimi desteklemez. Taşınabilir ve her zaman doğru yol `memcpy`'dir; GCC küçük sabit boyutlu `memcpy`'leri tek bir `LDR`'ye çevirir, yani bedeli yoktur:

```c
uint32_t ts;
memcpy(&ts, &rx[1], sizeof(ts));                 /* hizadan bağımsız, doğru */
```

### Strict aliasing: Aynı belleğe farklı tipte bakmak

[Lab 6.1](#714-uygulamalı-lab-ve-kodlama-soruları)'deki program bir `uint32_t` dizisine `uint16_t *` ile bakıyor ve GCC şaşırtıcı bir uyarı veriyor: "'w' is used uninitialized". Dizi ilk değerli olduğu halde! Sebep C'nin <b>strict aliasing</b> kuralıdır:

![C11 6.5 paragraf 7: bir nesneye sadece uyumlu tipte, işaretli/işaretsiz karşılığıyla, onu içeren bir yapı/birlikle veya karakter tipiyle erişilebilir; dipnot 88](../images/pointers/c11_aliasing.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.5 paragraf 7 ve dipnot 88, s. 77</sub>

① Bir nesneye sadece listedeki tiplerden biriyle erişilebilir. `uint32_t` bir nesneye `uint16_t` ile erişmek listede yok: tanımsız davranış. Derleyici bu kurala güvenerek "`uint16_t *` ile yapılan okuma `uint32_t` dizisini okuyamaz" varsayar ve okumayı dizinin ilklendirilmesinden önceye alabilir veya tamamen silebilir. ② <b>Karakter tipleri</b> (`char`, `unsigned char`, dolayısıyla `uint8_t`) her nesneye erişebilir. Bu yüzden `memcpy` ve hex dump ([Bölüm 4](04_data_types.md)) güvenlidir.

Bir byte tamponunu farklı tipte yorumlamanın güvenli yolları: `memcpy` (yukarıdaki gibi), `union` ([Bölüm 8](08_structs.md)'de), ya da bütün projeyi `-fno-strict-aliasing` ile derlemek (Linux çekirdeği böyle derlenir). Register erişimleri bu kuraldan etkilenmez: `volatile` erişimler zaten optimize edilmez ve o adreste "tanımlı" bir C nesnesi yoktur.

---

## 7.10 Özet

- İşaretçi bir adres tutar; `&x` adres alır, `*p` gösterilen nesneye erişir. Cortex-M4'te her işaretçi 4 byte'tır; tamsayı olarak saklamak için `uintptr_t`.
- `p + n`, `n * sizeof(*p)` byte ilerler. `a[i]` ≡ `*(a + i)`. Dizinin bir ötesi karşılaştırılabilir, okunamaz.
- Dizinin adı ilk elemanının adresine dönüşür; fonksiyon parametresindeki dizi bir işaretçidir: `sizeof` işe yaramaz, uzunluğu ayrıca ver.
- Metin sabiti `.rodata`'dadır, değiştirilemez; `char s[]` RAM'de bir kopyadır. `strcpy` sınır kontrolü yapmaz, `strncpy` sonlandırmayı garanti etmez.
- Bölgeler çakışıyorsa `memmove`. Kendi `memset`/`memcpy`'ni `-fno-tree-loop-distribute-patterns` veya `-ffreestanding` ile derle.
- `const` `*`'ın solundaysa veri, sağındaysa işaretçi sabittir. Bildirimleri sağdan sola oku.
- Bir şeyi değiştirmek için adresini ver; o şey işaretçiyse işaretçinin adresini (`**`).
- `void *` her nesne işaretçisini tutar; erişmeden ve aritmetikten önce gerçek tipe çevrilir.
- Register erişimi: `(*(volatile uint32_t *)(TABAN + OFSET))`. Ofseti işaretçiye eklemek ofseti 4 ile çarpar.
- Fonksiyon işaretçileri: callback, atlama tablosu, durum makinesi, vektör tablosu. Tablolar `static const`, dışarıdan gelen indeks sınır kontrollü, callback çağırmadan önce NULL kontrolü. Thumb fonksiyon adreslerinin en düşük biti 1'dir.
- STM32F4'te NULL okuması hata vermez (0 adresi Flash'tır). Sarkan ve başıboş işaretçiler için `-Wall -Wextra` ve `-fanalyzer`. Hizasız erişim ve tip dönüşümüyle erişim için `memcpy`.

| Akılda kalsın | |
|---|---|
| Register'a erişim | `(*(volatile uint32_t *)(BASE + OFS))` |
| Eleman sayısı | `sizeof(a) / sizeof(a[0])` (sadece dizinin kendisinde) |
| Salt okunan parametre | `const uint8_t *data, size_t len` |
| Fonksiyon işaretçisi tipi | `typedef void (*cb_t)(void *ctx);` |
| Flash'ta tablo | `static const handler_t table[] = {...};` |
| Hizasız/tip değiştiren okuma | `memcpy(&v, buf + k, sizeof v);` |
| Çakışan kopyalama | `memmove` |

---

## 7.11 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Register'a yazılıyor ama hiçbir şey değişmiyor | Adres yanlış: ofset işaretçiye eklenmiş (×4), yanlış taban | Listede adresi kontrol et; `(tip *)(TABAN + OFSET)` |
| Fonksiyon içinde dizinin sadece ilk 4 (veya 8) byte'ı işleniyor | Parametrede `sizeof(dizi)` | Uzunluğu parametre olarak ver |
| Metin sonunda çöp karakterler | `'\0'` yok (`strncpy`, elle kopyalama) | `strlcpy` benzeri fonksiyon; tampon boyutunu `size - 1` sınırla |
| Kopyalanan veri tekrar eden bir desene dönüşüyor | Çakışan bölgelerde `memcpy` | `memmove` |
| Kendi `memset`'li proje açılışta HardFault | `memset` döngüsü kendini çağıran koda dönüştü (sonsuz özyineleme, stack taşması) | `-fno-tree-loop-distribute-patterns` veya `-ffreestanding` |
| Fonksiyonun döndürdüğü metin bir süre sonra bozuluyor | Yerel dizinin adresi döndürülmüş (sarkan işaretçi) | Tamponu çağıran versin veya `static` kullan (reentrant değil) |
| Callback çağrısında HardFault/UsageFault | Kayıtlı olmayan (NULL) callback çağrıldı veya en düşük biti 0 olan adres | Çağırmadan önce `!= NULL` kontrolü; adresleri elle yazma |
| Dışarıdan gelen komut numarasıyla program çöküyor | Atlama tablosunda sınır kontrolü yok | `if (idx >= COUNT) return;` |
| Paket ayrıştırmada `-O0`'da çalışan kod `-O2`'de UsageFault | Hizasız adreste `LDRD`/`LDM` | `memcpy` ile oku |
| `-O2`'de tip dönüşümüyle okunan değer yanlış, "used uninitialized" uyarısı | Strict aliasing ihlali | `memcpy`, `union` veya `-fno-strict-aliasing` |
| NULL'dan okunan değer hep `0x20020000` | STM32F4'te 0 adresi Flash'ın aynası; vektör tablosunun ilk kelimesi okunuyor | NULL kontrolü; MPU ile 0 bölgesini kapat (Bölüm 29) |

---

## 7.12 Mini Proje

### Gereksinim

Metin olarak gelen komutları (`led green on`, `blink red 3`, `status`, `help`) çalıştıran bir komut yorumlayıcı yaz. Komutlar `switch`/`if` zinciriyle değil, <b>fonksiyon işaretçisi tablosuyla</b> seçilsin; yeni komut eklemek tabloya bir satır eklemek olsun. Yorumlayıcı donanımı bilmesin: aynı `cmd.c` hem bilgisayarda (girdi klavyeden/dosyadan, LED'ler ekrana yazılır) hem kartta (LED'ler PD12–PD15) derlensin. C kütüphanesine bağımlı olmasın (`strcmp`, `strtok`, `atoi` yok), çünkü kartta `-nostdlib` ile derlenecek.

UART sürücüsü Bölüm 22'de yazılacak; o zamana kadar kart sürümü komutları Flash'taki bir listeden okur. Bölüm 22'de aynı yorumlayıcıyı seri port üzerinden kullanacağız.

### Tasarım

```text
           main_host.c (fgets)              main_stm32.c (Flash'taki betik)
                     \                         /
                      v                       v
                  cmd_execute(char *line)            cmd.c
                  split_args -> find_command -> handler(argc, argv)
                                    |
                                    v
                port_led_set / port_led_get / port_delay_ms / port_puts    port.h
                     /                                  \
              port_host.c (printf)               port_stm32.c (GPIOD_BSRR, SysTick)
```

Dosyalar: [`code/07_pointers/cmd_shell/`](../code/07_pointers/cmd_shell/).

### Komut tablosu

Her komut adı, kullanım metni ve onu işleyen fonksiyonun adresinden oluşur. Bütün işleyiciler aynı imzaya sahiptir; tablo bu yüzden tek tip bir dizi olabilir:

```c
typedef int (*cmd_handler_t)(int argc, char *argv[]);

struct command {
    const char    *name;
    const char    *usage;
    cmd_handler_t  handler;
};

static const struct command commands[] = {
    { "help",   "help",                      cmd_help   },
    { "led",    "led <renk> on|off|toggle",  cmd_led    },
    { "blink",  "blink <renk> <1..20>",      cmd_blink  },
    { "status", "status",                    cmd_status },
};
```

`cmd_execute` satırı kelimelere böler, adı tabloda arar ve bulduğu işleyiciyi işaretçi üzerinden çağırır:

```c
int cmd_execute(char *line)
{
    char *argv[CMD_MAX_ARGS];
    int argc = split_args(line, argv, CMD_MAX_ARGS);

    if (argc < 0) {
        port_puts("hata: çok fazla argüman\n");
        return CMD_TOO_MANY;
    }
    if (argc == 0) {
        return CMD_EMPTY;
    }

    const struct command *cmd = find_command(argv[0]);
    if (cmd == NULL) {
        port_puts("hata: bilinmeyen komut '");
        port_puts(argv[0]);
        port_puts("' (help yaz)\n");
        return CMD_UNKNOWN;
    }

    int rc = cmd->handler(argc, argv);         /* fonksiyon işaretçisi üzerinden çağrı */
    if (rc == CMD_BAD_ARGS) {
        port_puts("kullanım: ");
        port_puts(cmd->usage);
        port_puts("\n");
    }
    return rc;
}
```

### Satırı yerinde bölmek

`split_args`, yeni bellek ayırmadan satırın kendisini böler: ayırıcıların (boşluk, sekme, satır sonu) yerine `'\0'` yazar ve her kelimenin başının adresini `argv`'ye koyar. `"led green on\n"` satırı bölündükten sonra:

```text
line:  l e d \0 g r e e n \0 o n \0
       ^        ^            ^
    argv[0]  argv[1]      argv[2]          argc = 3
```

```c
static int split_args(char *line, char *argv[], int max)
{
    int argc = 0;
    char *p = line;
    for (;;) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            *p++ = '\0';               /* ayırıcıları sonlandırıcıya çevir */
        }
        if (*p == '\0') {
            return argc;
        }
        if (argc == max) {
            return -1;
        }
        argv[argc++] = p;              /* kelimenin başı */
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
            p++;
        }
    }
}
```

Standart `strtok` aynı işi yapar ama kaldığı yeri gizli bir `static` değişkende tutar; iki görev veya bir kesme aynı anda kullanırsa birbirinin durumunu bozar (reentrant değildir). Kendi fonksiyonumuzun bütün durumu parametrelerde ve yerel değişkenlerdedir.

Bu tasarımın bir sonucu: `cmd_execute`'a verilen satır <b>değiştirilir</b>, bu yüzden parametre `const char *` değil `char *`'dır. Kart sürümünde komutlar Flash'taki `const` metinlerdir; değiştirilemedikleri için `main_stm32.c` her komutu önce RAM'deki bir tampona kopyalıyor. Bu, [7.3](#73-dizgiler-ve-kendi-string-fonksiyonlarımız)'teki "metin sabiti değiştirilemez" kuralının pratikteki karşılığıdır.

Sayı okuyan `parse_u32` de `atoi`'den farklı olarak hatayı bildirir: boş metin, rakam olmayan karakter ve 32 biti aşan sayı reddedilir. `atoi("abc")` 0 döndürür ve "0" ile "hatalı girdi"yi ayırt etmenin yolu yoktur.

### Bilgisayarda çalıştırma

![cmd_shell: make ile bilgisayar ve kart sürümünün derlenmesi, ./shell < demo.txt ile komutların çalışması; led, blink, status çıktıları ve hatalı komutlara verilen kullanım mesajları](../images/pointers/09_shell.png)

```bash
cd ~/Embedded_System/code/07_pointers/cmd_shell
make
./shell < demo.txt
./shell                 # elle komut yaz; çıkmak için Ctrl+D
```

Kart sürümü (`shell.elf`) 1720 byte. Bilgisayar sürümünde `blink` zamanı sadece sayıyor (`t=250 ms`), gerçekten beklemiyor. Bilinmeyen komut, hatalı renk ve sınır dışı sayı için yorumlayıcı doğru mesajı veriyor.

### Tablo Flash'ta mı?

Tablo `static const` olduğu için `.rodata`'ya, yani Flash'a yerleşmeli. Kart sürümünde bakalım:

![shell.elf: nm ile cmd_ fonksiyonlarının ve commands tablosunun adresleri; objdump ile tablonun ilk 48 byte'ı](../images/pointers/10_shell_table.png)

`commands` `0x0800 0678`'de, küçük `r` harfi: `.rodata`, dosyaya özel. Her satırı 12 byte (üç işaretçi). İlk satırı little-endian olarak oku: `f4050008 f4050008 91000008` → `name = 0x0800 05F4`, `usage = 0x0800 05F4`, `handler = 0x0800 0091`. İki ilginç gözlem:

- `handler` = `cmd_help`'in adresi (`0x0800 0090`) + 1: Thumb biti ([7.8](#78-fonksiyon-adresleri-ve-callbackler)).
- `name` ve `usage` aynı adres: ikisi de `"help"` metni ve derleyici aynı metni bir kez sakladı.

Tablo RAM'de olsaydı, bir tampon taşması `handler` alanını ezebilir ve bir sonraki komutta işlemciyi rastgele bir adrese gönderebilirdi. Flash'taki tablo çalışma anında bozulamaz.

### Kartta test

```bash
make flash
```

Kartta betik sırayla çalışır: yeşil LED yanar, kırmızı LED 3 kez yanıp söner, turuncu yanar, mavi 2 kez yanıp söner, turuncu ve yeşil söner; yarım saniye sonra betik baştan başlar.

<b>Genişletme:</b>

1. `led all on|off` komutunu ekle. Kaç dosyayı değiştirmen gerekti?
2. Tabloyu `name` alanına göre alfabetik sırala ve `find_command`'ı ikili aramaya (binary search) çevir. Bu, kaç komuttan sonra fark eder?
3. Her komuta bir `uint8_t min_args, max_args` alanı ekle ve argüman sayısı kontrolünü işleyicilerden alıp `cmd_execute`'a taşı.

---

## 7.13 Teorik Değerlendirme Soruları

1. `int x = 5; int *p = &x;` sonrası `p`, `*p`, `&p` ve `&x` ifadelerinin her biri neyi verir?
2. `uint32_t *p` `0x2000 0000`'ı gösteriyorsa `p + 3` hangi adrestir? `(uint8_t *)p + 3` ve `(uint32_t)p + 3` ne olur?
3. `a[i]` ifadesi standarda göre neye eşittir? `i[a]` neden derlenir?
4. Bir dizi ile bir işaretçi arasında üç fark say.
5. `void f(char s[100])` fonksiyonunun içinde `sizeof(s)` kaçtır (Cortex-M4)? Neden?
6. `*p++`, `(*p)++` ve `++*p` ifadelerini açıkla.
7. `char a[] = "STM32";` ve `const char *b = "STM32";` için `sizeof(a)`, `sizeof(b)`, `strlen(a)` ve `strlen(b)` kaçtır (Cortex-M4)? Hangisi Flash'ta?
8. `memcpy` ile `memmove` arasındaki fark nedir? `memmove` çakışmayı nasıl çözer?
9. `const int *p`, `int *const p` ve `const int *const p` için hangi atamalar yasaktır?
10. Bir fonksiyonun çağıranın işaretçisini değiştirebilmesi için parametre tipi ne olmalıdır? Bir örnek ver.
11. `void *` ile neden doğrudan `*p` veya `p + 1` yapılamaz?
12. `(volatile uint32_t *)0x40020C00 + 0x14` hangi adresi gösterir? Doğrusu nedir?
13. Vektör tablosundaki adresler neden tek sayıdır?
14. STM32F4'te `*(uint32_t *)0` okuması ne döndürür? Neden hata oluşmaz?
15. Cortex-M4'te hizasız bir adresten `LDR` ve `LDRD` ile okumanın sonucu nedir?

### Cevap Anahtarı

1. `p`: x'in adresi; `*p`: 5 (x'in değeri); `&p`: p'nin kendi adresi; `&x`: x'in adresi (`p` ile aynı).
2. `p + 3` = `0x2000 000C` (3 × 4 byte). `(uint8_t *)p + 3` = `0x2000 0003` (byte işaretçisi). `(uint32_t)p + 3` = `0x2000 0003` ama bir işaretçi değil, tamsayıdır.
3. `*((a) + (i))`. Toplama değişmeli olduğu için `*((i) + (a))` de aynıdır; `i[a]` bunun yazımıdır.
4. (1) `sizeof`: dizi bütün elemanların boyutu, işaretçi adres boyutu (4). (2) Dizinin adı atanamaz, işaretçi atanabilir. (3) Dizi elemanları kendisinde saklar, işaretçi başka yerdeki veriyi gösterir. (Ayrıca `&a`'nın tipi diziye işaretçidir.)
5. `sizeof(s)` = 4. Parametrede dizi bildirimi işaretçiye dönüşür (`char *s`); `100` yok sayılır.
6. `*p++`: `*p`'yi verir, sonra `p`'yi ilerletir. `(*p)++`: gösterilen değeri artırır (eski değeri verir), `p` değişmez. `++*p`: gösterilen değeri artırır ve yeni değeri verir.
7. `sizeof(a)` = 6 (5 karakter + `'\0'`), `sizeof(b)` = 4 (işaretçi), `strlen` ikisinde de 5. `a` (global ise) RAM'dedir, ilk değeri Flash'tan kopyalanır; `b`'nin gösterdiği metin Flash'tadır (`.rodata`).
8. `memcpy`'de bölgeler çakışırsa davranış tanımsızdır; `memmove` çakışmada da doğrudur. Hedef kaynaktan önceyse baştan sona, sonraysa sondan başa kopyalar; böylece henüz okunmamış byte'lar ezilmez.
9. `const int *p`: `*p = ...` yasak. `int *const p`: `p = ...` yasak. `const int *const p`: ikisi de yasak.
10. İşaretçinin işaretçisi: `T **`. Örnek: `parse_number(const char **pp)` okuduğu kadar `*pp`'yi ilerletir; bağlı listede başı değiştirebilen `remove_all(struct node **pp, ...)`.
11. `void`'in boyutu yoktur; derleyici kaç byte okuyacağını ve `+ 1`'in kaç byte ilerleteceğini bilemez. (GCC aritmetiğe eklenti olarak 1 byte ile izin verir.)
12. `0x4002 0C00 + 0x14 × 4 = 0x4002 0C50`. Doğrusu `(volatile uint32_t *)(0x40020C00u + 0x14u)` = `0x4002 0C14`.
13. Cortex-M Thumb kodu çalıştırır; bir dallanma adresinin en düşük biti 1 olmalıdır (Thumb durumu). Derleyici ve linker fonksiyon adreslerini bu şekilde üretir. Bit 0 olursa UsageFault (INVSTATE) oluşur.
14. Vektör tablosunun ilk kelimesini (başlangıç SP değeri, kartımızda `0x2002 0000`). Açılışta Flash `0x0000 0000` adresine de eşlenir; bu adres geçerli ve okunabilirdir.
15. `LDR` çalışır (donanım erişimi böler, daha yavaştır; `UNALIGN_TRP = 1` ise fault). `LDRD` her durumda UsageFault üretir.

---

## 7.14 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/07_pointers/lab/`](../code/07_pointers/lab/). Hepsi bilgisayarda derlenip çalışır.

<b>Lab 6.1 — Çıktıyı tahmin et.</b> [`predict.c`](../code/07_pointers/lab/predict.c)'deki 12 satırın çıktısını önce kâğıda yaz, sonra çalıştır. Derlerken çıkan uyarıyı da açıkla.

```c
uint32_t w[4] = { 0x11223344u, 0x55667788u, 0x99AABBCCu, 0xDDEEFF00u };
uint32_t *pw = w;
uint8_t  *pb = (uint8_t *)w;
uint16_t *ph = (uint16_t *)&w[1];

(a) *(pw + 2)    (b) *(pb + 2)    (c) pb[4]    (d) *ph    (e) ph[1]
(f) &w[3] - pw   (g) (uint8_t *)&w[3] - pb

char s[] = "GPIO";
char *p = s;
(h) *p++    (i) *++p    (j) ++*p    (k) s    (l) sizeof(s)
```

![predict programı: GCC strict aliasing yüzünden w is used uninitialized uyarısı veriyor; on iki satırın çıktısı](../images/pointers/11_lab_predict.png)

```bash
cd ~/Embedded_System/code/07_pointers/lab
make predict
./predict
```

<b>Çözüm:</b> (a) `0x99AABBCC`: 2 eleman ileri. (b) `0x22`: little-endian; `w[0]`'ın byte'ları bellekte `44 33 22 11`. (c) `0x88`: 4. byte, `w[1]`'in en düşük byte'ı. (d) `0x7788`, (e) `0x5566`: `w[1]`'in alt ve üst yarısı. (f) 3 (eleman), (g) 12 (byte). (h) `G`, sonra `p` → `P`. (i) `p` önce `I`'ya ilerler: `I`. (j) `I` bir artar: `J`. (k) `GPJO`. (l) 5. Uyarı, (d) ve (e) satırlarındaki strict aliasing ihlalinden geliyor ([7.9](#79-tehlikeli-adresler-null-sarkan-hizasız)): `uint32_t` dizisine `uint16_t *` ile erişmek tanımsız davranıştır; bu derlemede sonuç doğru çıktı ama derleyici okumayı ilklendirmeden önceye taşımakta serbesttir. `uint8_t *` ile yapılan (b) ve (c) ise güvenlidir. Düzeltme: `uint16_t h; memcpy(&h, (uint8_t *)&w[1], 2);`.

<b>Lab 6.2 — Bildirim yaz.</b> [`decl.c`](../code/07_pointers/lab/decl.c)'de her satırın üstünde Türkçe bir tarif var. Satırı sil, tarife göre bildirimi kendin yaz ve `make decl` ile derle. Dosya, her bildirimi `typedef`'lerle adım adım kurulmuş doğru tiple karşılaştırır (`__builtin_types_compatible_p`); yanlış yazarsan `_Static_assert` derlemeyi durdurur.

| | Tarif |
|---|---|
| (a) | int'e işaretçi dizisi, 4 eleman |
| (b) | 4 elemanlı int dizisine işaretçi |
| (c) | 4 elemanlı, her biri int alıp int döndüren fonksiyon işaretçisi dizisi |
| (d) | int alıp, "int alıp int döndüren fonksiyon işaretçisi" döndüren fonksiyona işaretçi |
| (e) | Sabit adresli, salt okunur 32 bitlik register'a sabit işaretçi |
| (f) | 16 elemanlı, Flash'ta duran sabit vektör tablosu |
| (g) | char işaretçisine işaretçi |

<b>Çözüm:</b> (a) `int *a[4];` (b) `int (*b)[4];` (c) `int (*c[4])(int);` (d) `int (*(*d)(int))(int);` (e) `volatile const unsigned *const e = ...;` (f) `void (*const f[16])(void);` (`typedef` ile: `handler_t const f[16];`) (g) `char **g;`. (d) gibi bildirimler gerçek kodda `typedef`'siz yazılmamalıdır: `typedef int (*int_fn_int)(int); int_fn_int (*d)(int);` çok daha okunur.

<b>Lab 6.3 — `memmove` yaz.</b> `memcpy`'yi kullanmadan, geçici dizi ayırmadan `my_memmove(void *dst, const void *src, size_t n)` yaz. Hem sağa hem sola kaydırmayı ve `dst == src` durumunu test et.

<b>Çözüm:</b> [7.3](#73-dizgiler-ve-kendi-string-fonksiyonlarımız)'te ve [`mystring.c`](../code/07_pointers/mystring.c)'de. Test: `my_memmove(a + 2, a, 7)` → `"121234567"`, `my_memmove(a, a + 2, 7)` → `"345678989"`. Not: İlgisiz iki nesnenin adreslerini `<` ile karşılaştırmak standarda göre tanımsızdır; pratikte bütün düz adres uzaylı sistemlerde (Cortex-M dahil) çalışır ve kütüphane gerçeklemeleri de böyle yazılır. Tam taşınabilir sürüm `uintptr_t`'ye çevirip karşılaştırır.

<b>Lab 6.4 — Bağlı listeyi ters çevir.</b> Tek yönlü bir bağlı listeyi, yeni düğüm ayırmadan, yerinde ters çeviren `struct node *reverse(struct node *head)` fonksiyonunu yaz. Ardından değeri `v` olan bütün düğümleri silen `remove_all`'u baş düğüm için özel durum yazmadan gerçekle.

![list programı: liste 3 1 4 1 5 3, ters çevrilmiş hali 3 5 1 4 1 3, 3'ler ve 1'ler silinmiş halleri ve OK](../images/pointers/12_lab_list.png)

<b>Çözüm</b> ([`list.c`](../code/07_pointers/lab/list.c)): Üç işaretçi yeter: `prev` (ters çevrilmiş kısmın başı), `head` (şu anki düğüm), `next` (kaybetmemek için sonraki düğüm).

```c
static struct node *reverse(struct node *head)
{
    struct node *prev = NULL;
    while (head != NULL) {
        struct node *next = head->next;   /* 1) sonrakini kaybetme */
        head->next = prev;                /* 2) bağı ters çevir */
        prev = head;                      /* 3) ikisini de bir adım ilerlet */
        head = next;
    }
    return prev;                          /* yeni baş: eski son */
}
```

O(n) zaman, O(1) ek bellek. Kenar durumlar: boş liste (`NULL` döner), tek düğüm (kendisi döner). Özyinelemeli çözüm daha kısadır ama her düğüm için bir stack çerçevesi harcar; 1000 düğümlük bir liste küçük bir MCU stack'ini taşırabilir ([Bölüm 9](09_memory.md)). `remove_all` için [7.5](#75-adresin-adresi-adres-dizileri-ve-çok-boyutlu-diziler)'e bak.

<b>Lab 6.5 — Hata avı.</b> [`ptr_bugs.c`](../code/07_pointers/lab/ptr_bugs.c)'deki beş fonksiyonun her birinde bir işaretçi hatası var. Hataları bul; GCC'nin hangilerini yakaladığına bak ve düzelt.

```c
char *to_upper_copy(const char *s)        /* (1) yerel char out[32] döndürüyor */
void swap(int a, int b)                   /* (2) */
uint32_t checksum(const uint8_t buf[64])  /* (3) sizeof(buf) kullanıyor */
void make_msg(char *dst)                  /* (4) char *msg = "LED ON"; msg[0] = 'l'; */
int average(const int *p, int n)          /* (5) for (i = 0; i <= n; i++) */
```

![make ptr_bugs: GCC yerel değişken adresini döndürmeyi, parametrede sizeof'u ve -Wwrite-strings ile metin sabitine const'suz işaretçiyi yakalıyor](../images/pointers/13_lab_bugs.png)

```bash
make ptr_bugs
```

<b>Çözüm</b> ([`ptr_fixed.c`](../code/07_pointers/lab/ptr_fixed.c)):

1. Sarkan işaretçi: tamponu çağıran versin: `char *to_upper_copy(char *out, size_t size, const char *s)`. GCC yakaladı.
2. `swap` kopyaları takas ediyor, çağıranın değişkenleri değişmiyor. `void swap(int *a, int *b)`. GCC yakalayamaz: kod geçerli C, sadece yanlış.
3. `sizeof(buf)` işaretçinin boyutu: uzunluğu parametre olarak al. GCC yakaladı.
4. Metin sabitine yazma: `char msg[] = "LED ON";`. GCC ancak `-Wwrite-strings` ile uyardı (görüntüde); `-fanalyzer` da "write to string literal" der.
5. `i <= n` bir eleman fazla okuyor (off-by-one): `i < n`. GCC yakalayamaz; bu tür hatalar için birim testi ve sınır denetleyicileri (bilgisayarda `-fsanitize=address`) gerekir.

Ders: Derleyici uyarıları hataların bir kısmını bulur. Hepsini bulmaz; bu yüzden uyarıları açık tut, statik analiz kullan ve test yaz.

<b>Lab 6.6 — Register adresi.</b> RM0090'den `GPIOA_IDR` ve `RCC_AHB1ENR`'nin adreslerini bul. Mavi butonun (PA0) durumunu okuyan bir makro ve fonksiyon yaz. Sonra şu satırdaki hatayı bul:

```c
#define GPIOA_IDR   (*(volatile uint32_t *)0x40020000u + 0x10u)
```

<b>Çözüm:</b> GPIOA tabanı `0x4002 0000` (Tablo 1), `IDR` ofseti `0x10` (RM0090 8.4.5) → `0x4002 0010`. `RCC` tabanı `0x4002 3800`, `AHB1ENR` ofseti `0x30` → `0x4002 3830`.

```c
#define GPIOA_IDR   (*(volatile uint32_t *)(0x40020000u + 0x10u))

static inline bool button_pressed(void)
{
    return (GPIOA_IDR & (1u << 0)) != 0u;       /* IDR0: PA0 */
}
```

Hatalı makroda parantez yanlış yerde: `*` önce `0x40020000`'daki register'ı (`GPIOA_MODER`) okuyor, sonra okunan <b>değere</b> 0x10 ekliyor. Makro artık bir nesne değil bir değer; `GPIOA_IDR = 5;` derlenmez, okuma ise yanlış register'dan ve 16 fazlasıyla döner. Bu, makroların bütün gövdesini paranteze almanın sebebidir ([Bölüm 10](10_preprocessor.md)).

---

## 7.15 Mülakat Soruları ve Cevapları

<b>S1. İşaretçi nedir? `sizeof(int *)` ve `sizeof(char *)` kaçtır?</b>

<b>İdeal cevap:</b> Değeri bir bellek adresi olan değişkendir; tipi, o adreste ne tür bir nesne olduğunu ve işaretçi aritmetiğinin kaç byte ilerleyeceğini belirler. Boyutu gösterilen tipten bağımsızdır, adres genişliğine bağlıdır: Cortex-M gibi 32 bitlik bir sistemde 4, 64 bitlik bir bilgisayarda 8 byte. Tamsayı olarak saklanacaksa `uintptr_t` kullanılır.

<b>Sık yapılan hata:</b> `sizeof(char *)`'ın 1 olduğunu söylemek; ya da `int *`'ın boyutunu `int`'in boyutuyla karıştırmak.

---

<b>S2. Dizi ile işaretçi aynı şey midir?</b>

<b>İdeal cevap:</b> Hayır. Dizi elemanları kendisinde tutan bir bellek bloğudur; işaretçi başka yerdeki veriyi gösteren bir adrestir. Karışmalarının sebebi, dizinin adının çoğu ifadede ilk elemanın adresine dönüşmesi ve `a[i]`'nin `*(a + i)` ile tanımlanmasıdır. Farklar: `sizeof` (dizi bütün blok, işaretçi 4 byte), dizi adı atanamaz, `&a`'nın tipi `int (*)[N]`'dir. Fonksiyon parametresinde dizi gerçekten işaretçiye dönüşür; bu yüzden `sizeof` orada işe yaramaz ve uzunluk ayrıca verilir. Klasik bir link tuzağı da bir dosyada `char buf[16];` tanımlayıp diğerinde `extern char *buf;` bildirmektir: ikinci dosya dizinin ilk 4 byte'ını adres sanar.

<b>Mülakatçı neyi ölçüyor?</b> Dönüşüm kuralını (decay) ve bunun `sizeof` ile parametrelerdeki sonuçlarını bilip bilmediğini.

---

<b>S3. (Canlı kodlama) `memcpy` yaz. Sonra çakışan bölgelerde de çalışacak şekilde değiştir.</b>

<b>İdeal cevap:</b>

```c
void *my_memcpy(void *dst, const void *src, size_t n)
{
    uint8_t *d = dst;
    const uint8_t *s = src;
    while (n--) {
        *d++ = *s++;
    }
    return dst;
}
```

Çakışma için `memmove`: hedef kaynaktan sonraysa sondan başa kopyala ([7.3](#73-dizgiler-ve-kendi-string-fonksiyonlarımız)). Konuşulması gerekenler: `const` kaynak, `void *` parametreler ve içeride `uint8_t *`, `n == 0` kenar durumu, dönüş değeri, `memcpy`'de çakışmanın tanımsız olduğu. İyileştirme: adresler hizalıysa 4'er byte kopyalamak (hizalama kontrolü `((uintptr_t)d | (uintptr_t)s) & 3u`), kalanları byte byte bitirmek. Gömülü bir ayrıntı: bu fonksiyon `-O2`'de kendini çağıran koda dönüşebilir; `-fno-tree-loop-distribute-patterns` ile derlenmelidir.

<b>Sık yapılan hata:</b> `void *` üzerinde doğrudan `*d++ = *s++` yazmak (derlenmez); `memmove`'da yönü ters seçmek.

---

<b>S4. (Canlı kodlama) Tek yönlü bağlı listeyi ters çevir.</b>

<b>İdeal cevap:</b> Üç işaretçiyle yerinde, O(n) zaman ve O(1) bellek ([Lab 6.4](#714-uygulamalı-lab-ve-kodlama-soruları)). Önce `next`'i sakla, sonra bağı `prev`'e çevir, sonra ikisini ilerlet; döngü bitince yeni baş `prev`'dir. Boş ve tek elemanlı listeyi test et. Özyinelemeli çözümü de bildiğini ama gömülü sistemde stack derinliği yüzünden tercih etmediğini söyle.

<b>Mülakatçı neyi ölçüyor?</b> İşaretçileri kaybetmeden sırayla güncelleyebilmeni, kenar durumları kendiliğinden düşünmeni ve kodu örnek bir listeyle elde "çalıştırmanı".

---

<b>S5. Şu bildirimleri oku: `int (*fp[4])(int);`, `int *(*fp2)(char *);`, `void (*signal(int sig, void (*handler)(int)))(int);`</b>

<b>İdeal cevap:</b> Sağ-sol kuralıyla: (1) `fp`, 4 elemanlı bir dizi; elemanları int alıp int döndüren fonksiyonlara işaretçi (atlama tablosu). (2) `fp2`, char işaretçisi alıp int işaretçisi döndüren bir fonksiyona işaretçi. (3) `signal`, bir int ve bir "int alıp void döndüren fonksiyon işaretçisi" alan, aynı türden bir fonksiyon işaretçisi döndüren bir fonksiyondur. Gerçek kodda bunları `typedef void (*sighandler_t)(int); sighandler_t signal(int, sighandler_t);` diye yazardım.

<b>Sık yapılan hata:</b> `int *fp[4](int)` gibi parantezsiz yazmak: "fonksiyon dizisi" C'de geçersizdir.

---

<b>S6. Mutlak adres 0x20000000'a 16 bitlik 0xAA55 değerini yaz. (Nigel Jones'un "0x67a9 adresine 0xaa55 yaz" sorusunun Cortex-M sürümü.)</b>

<b>İdeal cevap:</b>

```c
*(volatile uint16_t *)0x20000000u = 0xAA55u;
```

Açıklama: tamsayı önce `volatile uint16_t *`'a çevrilir, sonra `*` ile yazılır. `uint16_t` çünkü değer 16 bit; `volatile` çünkü adresler genellikle donanımdır ve derleyici "kimse okumuyor" diye yazmayı silmemelidir; adres 2'ye bölündüğü için erişim hizalıdır. Derleyici bunu tek bir `STRH` komutuna çevirir. Okunurluk için: `#define SRAM_FLAG (*(volatile uint16_t *)0x20000000u)` ve `SRAM_FLAG = 0xAA55u;`. Orijinal sorudaki `0x67a9` tek bir adrestir: orada `uint16_t` yazmak hizasız erişimdir; Cortex-M4'te `STRH` ile çalışır ama yavaştır, Cortex-M0'da HardFault verir. Bunu söylemek artı puandır.

---

<b>S7. `const char *p`, `char const *p`, `char *const p` ve `const char *const p` arasındaki fark nedir?</b>

<b>İdeal cevap:</b> İlk ikisi aynıdır: gösterilen karakterler `const`, işaretçi değiştirilebilir (salt okunur metin parametresi). Üçüncüsü: işaretçi `const`, karakterler değiştirilebilir (sabit bir tampon). Dördüncüsü: ikisi de `const` (Flash'taki sabit metin tablosu). Kural: `const` `*`'ın solundaysa veriye, sağındaysa işaretçiye aittir; bildirimi sağdan sola oku.

---

<b>S8. `void *` nedir, nerede kullanırsın? `void *` üzerinde aritmetik yapılabilir mi?</b>

<b>İdeal cevap:</b> Tipi belirtilmemiş bir nesneye işaretçidir; her nesne işaretçisi ona ve geri dönüştürülebilir (C'de cast gerekmeden). Her tiple çalışan fonksiyonlarda kullanılır: `memcpy`, `memset`, `qsort`, `malloc`'un dönüşü, callback'lere verilen kullanıcı bağlamı (`void *ctx`), RTOS kuyruk API'leri. Erişmeden önce gerçek tipe çevrilir. Aritmetik standart C'de yoktur (boyutu bilinmez); GCC eklenti olarak byte aritmetiği yapar. Taşınabilir kodda `uint8_t *` kullanılır. Ayrıca fonksiyon işaretçileri `void *`'a standart olarak dönüştürülemez.

---

<b>S9. NULL işaretçiye erişirsen ne olur? Bir MCU'da durum farklı mıdır?</b>

<b>İdeal cevap:</b> C standardına göre tanımsız davranıştır. Masaüstünde işletim sistemi 0 sayfasını eşlemediği için program "segmentation fault" ile durur. STM32F4'te 0 adresi açılış belleğinin (normalde Flash'ın) aynasıdır; okuma hata vermez ve vektör tablosunun ilk kelimesini (başlangıç SP) döndürür, yazma Flash denetleyicisinde iptal edilir. Yani hata sessizdir. Korunma: NULL döndürebilen her fonksiyonun sonucunu kontrol etmek, işaretçileri NULL ile başlatmak ve `free` sonrası NULL yapmak; daha güçlüsü MPU ile 0 bölgesine erişimi kapatıp NULL erişimini MemManage fault'a çevirmek. NULL fonksiyon işaretçisini çağırmak Cortex-M'de UsageFault/HardFault ile sonuçlanır.

<b>Mülakatçı neyi ölçüyor?</b> Bellek haritasını ve masaüstü varsayımlarının MCU'da geçerli olmadığını bilmeni.

---

<b>S10. Fonksiyon işaretçilerini gömülü sistemde nerede kullanırsın?</b>

<b>İdeal cevap:</b> (1) Vektör tablosu: kesme işleyicilerinin adresleri, `const` bir fonksiyon işaretçisi dizisi. (2) Callback'ler: sürücü olay olunca (veri geldi, DMA bitti, buton basıldı) uygulamanın kaydettiği fonksiyonu çağırır; katmanlar birbirinden ayrılır. (3) Atlama tabloları: komut/mesaj koduna göre işleyici seçmek. (4) Durum makineleri: her durumun giriş/işleme fonksiyonu tabloda. (5) Sürücü arayüzleri: `struct uart_ops { int (*write)(...); int (*read)(...); }` ile aynı API'nin farklı donanımlar için gerçeklenmesi (Linux çekirdeğinin `file_operations`'ı gibi). Dikkat edilecekler: çağırmadan önce NULL kontrolü, tablo indeksinin sınır kontrolü, tabloların `const` (Flash'ta) olması ve Thumb biti.

---

<b>S11. `char s[] = "hello";` ve `char *p = "hello";` için `sizeof` ve `strlen` kaçtır? Hangisinde `s[0] = 'H'` yapılabilir?</b>

<b>İdeal cevap:</b> `sizeof(s)` = 6 (sonlandırıcı dahil), `strlen(s)` = 5. `sizeof(p)` = işaretçi boyutu (Cortex-M'de 4), `strlen(p)` = 5. `s` değiştirilebilir bir dizidir; `p` ise bir metin sabitini gösterir ve ona yazmak tanımsız davranıştır (kartta Flash'tadır). Doğru bildirim `const char *p = "hello";`; `-Wwrite-strings` bu hatayı yakalar.

---

<b>S12. Cortex-M4'te hizasız erişim ne olur? Bir sensör paketinin 1. byte'ından başlayan `uint32_t`'yi nasıl okursun?</b>

<b>İdeal cevap:</b> Cortex-M4 `LDR`/`STR`/`LDRH`/`STRH` için hizasız erişimi donanımda destekler (daha yavaş, ve `CCR.UNALIGN_TRP` ile kapatılabilir); `LDRD`, `STRD`, `LDM`, `STM` ise hizasız adreste UsageFault verir. Hangi komutun üretileceğine derleyici karar verdiği için `*(uint32_t *)&buf[1]` hem hizalama hem strict aliasing açısından güvensizdir. Doğrusu `memcpy(&v, &buf[1], 4);` (GCC bunu tek komuta çevirir) veya byte'ları kaydırarak birleştirmek: `v = buf[1] | (buf[2] << 8) | ((uint32_t)buf[3] << 16) | ((uint32_t)buf[4] << 24);`. İkinci yol paketin byte sırasını da açıkça belirler ([Bölüm 4](04_data_types.md), endianness).

<b>Mülakatçı neyi ölçüyor?</b> Mimari bilgiyi (hangi komut fault verir) C kuralıyla (aliasing) birleştirip taşınabilir bir çözüm üretebilmeni.

---

## 7.16 Kaynakça

<b>Standartlar ve belgeler</b>

- ISO/IEC 9899:2011 (C11), taslak N1570. §6.3.2.1 (dizi → işaretçi dönüşümü), §6.3.2.3 (işaretçi dönüşümleri, null işaretçi), §6.5 paragraf 7 (strict aliasing), §6.5.2.1 (dizi indeksleme), §6.5.6 (işaretçi aritmetiği), §6.7.6 (bildiriciler), §7.24.2 (`memcpy`, `memmove`, `strcpy`).
- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 2.3 Tablo 1 (register sınır adresleri), 2.4 (açılış yapılandırması ve 0 adresinin eşlenmesi), 3.6.4 (Flash programlama hataları, `PGSERR`), 8.4.5–8.4.6 (`GPIOx_IDR`, `GPIOx_ODR`).
- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.3.4 (vektör tablosu), 3.3.5 (adres hizalama), 4.4.7 (`CCR`, `UNALIGN_TRP`).
- GCC belgeleri: [`-ffreestanding`, `-fno-tree-loop-distribute-patterns`](https://gcc.gnu.org/onlinedocs/gcc/Optimize-Options.html), [`-fanalyzer`](https://gcc.gnu.org/onlinedocs/gcc/Static-Analyzer-Options.html), `-Wwrite-strings`, `-Wpointer-arith`.
- MISRA C:2023, Rule 11.x (işaretçi dönüşümleri), Rule 18.1–18.6 (işaretçi aritmetiği ve ömrü), Rule 21.x (kütüphane fonksiyonları).

<b>Kitaplar ve makaleler</b>

- Brian W. Kernighan, Dennis M. Ritchie, <i>The C Programming Language</i>, 2. baskı, Bölüm 5 ("Pointers and Arrays"): `strcpy`'nin `while ((*s++ = *t++))` sürümü buradan gelir.
- Peter van der Linden, <i>Expert C Programming: Deep C Secrets</i>, Bölüm 3 (bildirimleri okumak), Bölüm 4 ve 9 ("arrays and pointers are not the same").
- Kenneth Reek, <i>Pointers on C</i>, Bölüm 6 ve 13.
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions for Would-be Embedded Programmers"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/) (soru 7: bildirimler, soru 12: mutlak adrese yazmak).
- Nigel Jones, ["Efficient C Tip: Use lookup tables of function pointers"](https://embeddedgurus.com/stack-overflow/) ve "Jump tables via function pointer arrays in C/C++", Embedded Systems Programming, 1999.
- Linus Torvalds, TED 2016 röportajı: işaretçinin işaretçisiyle bağlı listeden özel durumsuz silme ("good taste" örneği).
- John Regehr, ["The Strict Aliasing Situation is Pretty Bad"](https://blog.regehr.org/archives/1307).
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı. Bölüm 6.6 (hizasız erişim), Bölüm 7.5 (vektör tablosu).
- Interrupt (Memfault), ["How to write a bootloader from scratch"](https://interrupt.memfault.com/blog/how-to-write-a-bootloader-from-scratch) (vektör tablosundan uygulamaya atlamak).

---

[← Bölüm 6: `volatile`, `const`, `static`, `extern`: Anahtar Kelimeler ve Bellek](06_keywords.md) · [İçindekiler](README.md) · [Bölüm 8: Struct, Union, Bit-field ve Register Haritalama →](08_structs.md)
