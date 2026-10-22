<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 7 — İşaretçiler ve Fonksiyon İşaretçileri

> <b>Bu bölümde:</b>
> - Adres, işaretçi, `*` ve `&` kavramlarını bellek şemasıyla öğreneceksin.
> - İşaretçi aritmetiğini, dizilerle ilişkisini ve dizinin fonksiyona geçerken neden işaretçiye dönüştüğünü göreceksin.
> - Mülakatların bir numaralı canlı kodlama sorularını (`strlen`, `strcpy`, `memcpy`, `memmove`) yazacaksın.
> - Reference manual'dan bir register adresini okuyup işaretçiyle erişecek, adrese ofset eklerken yapılan klasik hatayı yakalayacaksın.
> - Fonksiyon işaretçileriyle callback ve atlama tablosu kuracak, bunlarla bir komut yorumlayıcı yazacaksın.
> - NULL, sarkan ve hizasız işaretçilerin tehlikelerini öğreneceksin.
>
> <b>Ön koşul:</b> [Bölüm 4](04_data_types.md) — tip boyutları ve endianness, [Bölüm 6](06_keywords.md) — `volatile` ve `const`.

---

## 7.1 Adres, İşaretçi, `*` ve `&`

Bellek, her byte'ının bir numarası (<b>adresi</b>) olan uzun bir dizidir. STM32F407'de SRAM `0x2000 0000`'dan, Flash `0x0800 0000`'dan başlar; çevre birimlerinin register'ları da `0x4000 0000` civarında birer adrestir. <b>İşaretçi</b> (pointer), değeri bir adres olan değişkendir.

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

İki işleç birbirinin tersidir:

| İfade | Okunuşu | Değeri (yukarıdaki örnekte) |
|---|---|---|
| `&x` | x'in adresi | `0x2000 0100` |
| `p` | p'nin değeri | `0x2000 0100` |
| `*p` | p'nin gösterdiği nesne | `10`; `*p = 20` yazınca `x` 20 olur |

`*` iki yerde görünür: Bildirimde (`int *p`) "p bir işaretçidir" demektir; ifadede (`*p = 20`) "p'nin gösterdiği yere eriş" demektir.

C'de fonksiyon argümanları <b>her zaman kopyalanarak</b> geçer. Bir fonksiyonun çağıranın değişkenini değiştirebilmesinin tek yolu, o değişkenin adresini almasıdır:

```c
static void set_to_42(int *p)
{
    *p = 42;                 /* p'nin gösterdiği yere yaz */
}

set_to_42(&x);               /* x artık 42 */
```

[`basics.c`](../code/07_pointers/basics.c) bunları ve sonraki başlıkların konularını sırayla deniyor:

![basics programının çıktısı: işaretçiyle değer değiştirme, p + 1'in tipe göre kaç byte ilerlediği, dizi ve işaretçi eşdeğerliği ve *p++ ile (*p)++ farkı](../images/pointers/01_basics.png)

```bash
cd ~/Embedded_System/code/07_pointers
make basics
./basics
```

Bir işaretçinin boyutu, gösterdiği tipten bağımsızdır; adres genişliğidir. Cortex-M4'te her işaretçi <b>4 byte</b>'tır. Görüntüdeki `sizeof(q) = 8` 64 bitlik bilgisayara aittir.

---

## 7.2 Adres Aritmetiği ve Diziler

Bir işaretçiye 1 eklemek adresi 1 byte değil, <b>gösterilen tipin boyutu kadar</b> ilerletir: `char *` 1, `uint16_t *` 2, `uint32_t *` 4 byte. Yani `p + n`, `n` <b>eleman</b> ileridir.

Bir dizinin adı, çoğu ifadede <b>ilk elemanının adresine</b> dönüşür. Köşeli parantez de işaretçi aritmetiğinin kısaltmasıdır:

```c
int  a[5] = { 10, 20, 30, 40, 50 };
int *q = a;               /* q = &a[0] */

a[2]  ==  *(a + 2)  ==  q[2]  ==  *(q + 2)    /* hepsi 30 */
```

Ama dizi ile işaretçi aynı şey değildir:

| | `int a[5];` | `int *q = a;` |
|---|---|---|
| Bellekte ne var? | 5 tane `int` (20 byte) | Bir adres (4 byte) |
| `sizeof` | 20 | 4 |
| Atanabilir mi? | Hayır: `a = q;` derlenmez | Evet: `q = &a[2];` |

Eleman sayısını bulmanın klasik yolu `sizeof(a) / sizeof(a[0])`'dır. Bu sadece dizinin <b>kendisi</b> görünürken çalışır.

### Fonksiyon parametresindeki dizi

Bir fonksiyon parametresini dizi gibi yazsan da derleyici onu işaretçi olarak okur. `void print_size(int arr[10])` aslında `void print_size(int *arr)`'dır:

![decay programı: GCC sizeof on array function parameter uyarısı veriyor; main içinde sizeof 40, fonksiyon içinde 8](../images/pointers/02_decay.png)

```bash
make decay
./decay
```

Fonksiyon içindeki `sizeof(arr)` işaretçinin boyutudur. Bu yüzden C'de dizi alan her fonksiyon <b>uzunluğu ayrı bir parametre</b> olarak alır: `memcpy(dst, src, n)`, `sum(const int *arr, size_t n)`.

### `*p++` ve `(*p)++`

Tampon doldururken ve metin işlerken sürekli geçer:

| İfade | Ne yapar? |
|---|---|
| `v = *p++` | `*p`'yi oku, sonra `p`'yi bir eleman ilerlet |
| `(*p)++` | Gösterilen değeri artır, `p` yerinde kalır |

---

## 7.3 Dizgiler ve Kendi String Fonksiyonlarımız

C'de metin (string), sonu `'\0'` (değeri 0 olan byte) ile işaretlenmiş bir `char` dizisidir. `"LED"` bellekte 4 byte kaplar: `'L' 'E' 'D' '\0'`. Uzunluk hiçbir yerde saklanmaz; `'\0'`'a kadar sayılarak bulunur.

İki bildirim benzer görünür ama bellekte farklıdır:

```c
char        buf[] = "LED";   /* 4 byte'lık dizi: RAM'de, değiştirilebilir */
const char *msg   = "LED";   /* işaretçi: metin Flash'ta, DEĞİŞTİRİLEMEZ */
```

`msg[0] = 'l';` tanımsız davranıştır: Kartta metin Flash'tadır ve yazma etkisiz kalır.

### Dört fonksiyon

Mülakatlarda en sık istenen canlı kodlama soruları. [`mystring.c`](../code/07_pointers/mystring.c)'deki çözümler (kütüphanedekilerle karışmasın diye `my_` önekli):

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
        /* kopyala, '\0'a kadar */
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

Mülakatçının soracağı noktalar:

- Okunan taraf `const`: Fonksiyon kaynağı değiştirmez.
- `strcpy` hedefin yeterince büyük olduğunu <b>kontrol etmez</b>; gömülü kodda tampon taşmasının bir numaralı sebebidir.
- `memcpy` ve `memset` `void *` alır, her tiple çalışır; içeride `uint8_t *`'a çevrilir ([7.6](#76-void--ve-genel-fonksiyonlar)).

### Çakışan bölgeler: `memmove`

`memcpy`'de kaynak ile hedef çakışırsa davranış tanımsızdır. `memmove` ise çakışmada da doğru çalışır. Fikir: Hedef kaynaktan <b>önde</b> ise baştan sona, <b>arkada</b> ise sondan başa kopyala; böylece henüz okunmamış byte'lar ezilmez:

```c
void *my_memmove(void *dst, const void *src, size_t n)
{
    uint8_t *d = dst;
    const uint8_t *s = src;
    if (d < s) {                      /* hedef önde: baştan sona güvenli */
        while (n--) {
            *d++ = *s++;
        }
    } else if (d > s) {               /* hedef arkada: sondan başa */
        d += n;
        s += n;
        while (n--) {
            *--d = *--s;
        }
    }
    return dst;
}
```

`"123456789"` metnini 2 byte sağa kaydırınca fark açıkça görünüyor:

![mystring programı: my_memmove doğru sonuç verirken aynı kaydırmayı my_memcpy ile yapmak metni bozuyor; bütün testler OK](../images/pointers/03_mystring.png)

```bash
make mystring
./mystring
```

`my_memcpy` baştan kopyaladığı için `'1'`'i 3. byte'a yazarken oradaki `'3'`'ü okumadan ezer ve desen `"1212..."` diye tekrarlanır.

> [!WARNING]
> Kendi `memset`/`memcpy`'ni yazdığın kütüphanesiz projelerde bir tuzak var: `-O2`'de GCC "byte byte doldur" döngüsünü tanıyıp yerine `memset` çağrısı koyar. Fonksiyonun adı zaten `memset` ise kendini çağırır ve stack taşar. [Bölüm 2](02_build_system.md)'nin şablonundaki `-ffreestanding` bayrağı bunu önler.

---

## 7.4 `const` ile İşaretçiler: Dört Kombinasyon

Bir işaretçili bildirimde iki şey sabit olabilir: <b>gösterilen değer</b> ve <b>işaretçinin kendisi</b>. Bildirimi değişken adından başlayıp sağdan sola oku:

| Bildirim | Okunuşu | `*p = 5` | `p = &b` | Tipik kullanım |
|---|---|---|---|---|
| `int *p` | int'e işaretçi | ✓ | ✓ | Değiştirilecek çıktı parametresi |
| `const int *p` | const int'e işaretçi | ✗ | ✓ | Salt okunan girdi: `strlen(const char *s)` |
| `int *const p` | int'e const işaretçi | ✓ | ✗ | Sabit adresli register |
| `const int *const p` | const int'e const işaretçi | ✗ | ✗ | Flash'taki sabit tablo |

Kısa kural: `const`, `*`'ın solundaysa gösterilen değere, sağındaysa işaretçiye aittir.

---

## 7.5 İşaretçinin İşaretçisi

`int **pp` "int'e işaretçiye işaretçi"dir. En sık kullanımı: Bir fonksiyonun, çağıranın <b>işaretçisini</b> değiştirmesi. Bir ayrıştırıcının okuduğu kadar ilerlemesi gibi:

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

Kural genel: <b>Bir şeyi değiştirmek için onun adresini ver.</b> O şey bir işaretçiyse, işaretçinin adresini.

---

## 7.6 `void *` ve Genel Fonksiyonlar

`void *` "tipi belirtilmemiş bir şeye işaretçi"dir. Her nesne işaretçisi `void *`'a ve geri çevrilebilir; C'de bu dönüşüm otomatiktir. `void *` ile iki şey yapılamaz:

- <b>`*` ile erişilemez</b>: Derleyici kaç byte okuyacağını bilmez. Önce gerçek tipe çevrilir.
- <b>Aritmetik yapılamaz</b>: Byte byte ilerlemek için `uint8_t *` kullan.

`void *`'ın değeri, <b>her tiple çalışan</b> fonksiyonlar yazmaktır: `memcpy`, `memset`. Sürücülerde de sık görülür: Bir callback'e `void *ctx` (bağlam) verilir; aynı fonksiyon iki UART veya üç buton için kullanılabilir:

```c
typedef void (*uart_rx_cb_t)(void *ctx, uint8_t byte);
void uart_set_rx_callback(uart_rx_cb_t cb, void *ctx);
```

---

## 7.7 Tamsayıdan Adrese: Register'a Doğrudan Erişim

Gömülü C'nin masaüstü C'den en belirgin farkı: bir sayıyı adrese çevirip o adrese yazmak. Akış her zaman aynı: <b>belgeden oku → hesapla → kodla → doğrula</b>.

### Belgeden oku

Yeşil LED PD12'ye bağlı. `GPIOD_ODR`'nin adresi iki yerden gelir:

![RM0090 Tablo 1'de GPIOD satırı (0x4002 0C00 - 0x4002 0FFF) ve 8.4.6'da GPIOx_ODR'nin adres ofseti 0x14](../images/pointers/rm_gpiod_odr.png)

<sub>Kaynak: RM0090 Rev 22, Tablo 1 "STM32F4xx register boundary addresses", s. 65 ve Bölüm 8.4.6 "GPIO port output data register (GPIOx_ODR)", s. 285</sub>

① GPIOD bloğunun taban adresi `0x4002 0C00`. ② `ODR`'nin bu bloğun içindeki ofseti `0x14`; bit 12 = PD12.

### Hesapla

```text
GPIOD_ODR = 0x4002 0C00 + 0x14 = 0x4002 0C14
PD12 için maske = 1 << 12 = 0x0000 1000
```

### Kodla

Adres bir tamsayıdır; önce "volatile 32 bitlik nesneye işaretçi" tipine çevrilir, sonra `*` ile o nesneye erişilir:

```c
#define GPIOD_BASE      0x40020C00u
#define GPIOD_ODR_OFS   0x14u
#define GPIOD_ODR       (*(volatile uint32_t *)(GPIOD_BASE + GPIOD_ODR_OFS))

GPIOD_ODR |= (1u << 12);                 /* PD12 = 1: yeşil LED yanar */
```

### Doğrula

Derleyicinin ne ürettiğine bak ([`regaccess.c`](../code/07_pointers/regaccess.c)):

![regaccess.lst: led_on_macro 0x40020000 tabanına 0xC14 ofsetiyle erişiyor, led_on_wrong 0xC50'ye erişiyor, write_aa55 STRH ile 16 bit yazıyor](../images/pointers/05_regaccess.png)

```bash
make regaccess.lst
```

`led_on_macro`: GCC adresi `0x40020000` tabanı ve `0xC14` ofseti olarak ikiye bölmüş; toplamı `0x40020C14`, doğru register. Ardından oku (`ldr`), bit 12'yi kur (`orr`), yaz (`str`).

### Klasik hata: ofseti işaretçiye eklemek

`led_on_wrong`'daki tek fark parantezin yeri:

```c
volatile uint32_t *odr = (volatile uint32_t *)GPIOD_BASE + GPIOD_ODR_OFS;   /* HATA */
```

Önce işaretçiye çevirip <b>sonra</b> `0x14` eklemek, [7.2](#72-adres-aritmetiği-ve-diziler)'deki kural yüzünden 0x14 <b>eleman</b> ilerler: 0x14 × 4 = 0x50 byte. Listede ofset `0xc50`: kod `0x4002 0C50`'ye yazıyor. LED yanmaz, derleyici uyarı vermez. Doğrusu: önce byte adresini topla, sonra çevir: `(volatile uint32_t *)(GPIOD_BASE + GPIOD_ODR_OFS)`.

[Bölüm 8](08_structs.md)'de bu hesapları ortadan kaldıran yöntemi, register'ları bir `struct` ile haritalamayı göreceksin.

---

## 7.8 Fonksiyon Adresleri ve Callback'ler

Bir fonksiyon da Flash'ta bir adreste durur; fonksiyonun adı o adrese dönüşür. Bu adresi tutan değişkene <b>fonksiyon işaretçisi</b> denir.

### Söz dizimi

```c
int add(int a, int b);

int (*fp)(int, int) = add;    /* fp: iki int alıp int döndüren fonksiyona işaretçi */
int r = fp(7, 2);             /* çağrı: add(7, 2) */
```

`(*fp)`'deki parantez şarttır: `int *fp(int, int);` "int işaretçisi döndüren fonksiyon" bildirimidir. Bu söz dizimi zor okunduğu için hemen her zaman `typedef` kullanılır:

```c
typedef int (*binop_t)(int, int);    /* tip adı: binop_t */
binop_t op = add;
```

### İki temel kullanım

[`fnptr.c`](../code/07_pointers/fnptr.c):

<b>1. Callback.</b> Sürücü bir olay olduğunda ne yapılacağını bilmez; uygulama bir fonksiyon kaydeder, sürücü olay anında onu çağırır. Böylece buton sürücüsü uygulamayı tanımak zorunda kalmaz:

```c
typedef void (*button_cb_t)(uint32_t press_count);
static button_cb_t s_on_press;               /* NULL: kayıtlı fonksiyon yok */

void button_register(button_cb_t cb) { s_on_press = cb; }

/* Kesme fonksiyonunun içinde: */
if (s_on_press != NULL) {                    /* çağırmadan önce NULL kontrolü */
    s_on_press(count);
}
```

<b>2. Atlama tablosu.</b> Bir sayıya göre farklı fonksiyon çağırmak için uzun bir `switch` yerine fonksiyon işaretçisi dizisi:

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

Tablo `static const`: Flash'ta durur ve çalışma anında bozulamaz. Sınır kontrolü hayatidir: Dışarıdan (UART'tan) gelen bir sayı tablonun dışına taşarsa işlemci, tablonun arkasında ne varsa onu adres sanıp oraya atlar.

![fnptr programının çıktısı: fonksiyon işaretçisiyle çağrı, callback, qsort ile sıralanmış ADC değerleri, atlama tablosu ve trafik lambası durum makinesi](../images/pointers/06_fnptr.png)

```bash
make fnptr
./fnptr
```

`fnptr.c`'de ayrıca `qsort`'a karşılaştırma fonksiyonu vermek ve tabloyla çalışan bir trafik lambası durum makinesi var; ikisi de aynı fikrin uygulamasıdır.

### Vektör tablosu bir fonksiyon işaretçisi dizisidir

[2.7](02_build_system.md#27-startupc-resetten-maine)'de yazdığımız vektör tablosu (`const vector_t vector_table[16]`) tam olarak bir fonksiyon işaretçisi dizisidir. Bir kesme geldiğinde işlemci ilgili girişi okuyup oraya atlar: Her kesme, donanımın yaptığı bir "fonksiyon işaretçisi üzerinden çağrı"dır. Tablodaki adreslerin en düşük biti 1'dir (Thumb biti); derleyici ve linker bunu senin yerine yapar. Bu yüzden bir fonksiyon adresini elle bir sayıdan üretme: En düşük bit 0 kalırsa işlemci fault'a düşer.

---

## 7.9 Tehlikeli Adresler: NULL, Sarkan, Hizasız

İşaretçi hataları gömülü sistemde daha tehlikelidir: Çoğu zaman hata mesajı yoktur ve hata, bozulan bellekten çok uzakta ortaya çıkar.

### NULL işaretçi

`NULL`, hiçbir nesneyi göstermediği garanti edilen işaretçi değeridir (0). Bir fonksiyon "bulamadım" demek için NULL döndürür; çağıran kontrol etmelidir.

Bilgisayarda NULL'a erişmek programı anında durdurur. STM32F4'te ise 0 adresi geçerlidir: [2.6](02_build_system.md#26-linkerld-neyi-nereye-koyacağını-söylemek)'da gördüğümüz gibi orada Flash'ın görüntüsü durur. Sonuç:

- `*(uint32_t *)NULL` okuması <b>hata vermez</b>; vektör tablosunun ilk kelimesi (`0x2002 0000`) döner.
- NULL bir fonksiyon işaretçisini çağırmak, en düşük biti 0 olan bir adrese atlamaktır: İşlemci anında fault'a düşer.

Yani MCU'da NULL hatası seni durdurmaz; program sessizce yanlış veriyle çalışmaya devam eder. NULL kontrolü bu yüzden daha önemlidir.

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

Fonksiyon dönünce `label`'ın stack'teki yeri bir sonraki çağrıda başka verilerle ezilir.

![dangers.c: GCC -Wall sarkan işaretçiyi ve free sonrası kullanımı yakalıyor, programda make_label NULL döndürüyor; -fanalyzer ilk değersiz işaretçiyi de buluyor](../images/pointers/08_dangers.png)

```bash
make dangers
./dangers
```

GCC `-Wall` ile bunu yakalıyor. Korunma kuralları: İşaretçiyi tanımlarken ilk değer ver (bilmiyorsan `NULL`); yerel değişkenin adresini ömründen uzun yaşayacak bir yere koyma; tamponu çağıran versin.

### Hizasız erişim

Bir `uint32_t`'nin adresi 4'e, `uint16_t`'nin adresi 2'ye bölünebiliyorsa erişim <b>hizalıdır</b>. Bir byte tamponunun ortasındaki 4 byte'ı doğrudan `uint32_t` olarak okumak hizasız olabilir:

```c
uint8_t  rx[8];                                  /* UART'tan gelen paket */
uint32_t ts = *(uint32_t *)&rx[1];               /* TEHLİKELİ: adres 4'e bölünmüyor */
```

Cortex-M4 bazı komutlarda hizasız erişimi yavaşça yapar, bazılarında ise fault üretir; hangi komutun üretileceğine derleyici karar verir. Ayrıca bir değişkene başka bir tipin işaretçisiyle bakmak C'nin kurallarına aykırıdır ve optimizasyonda bozulabilir. Doğru ve güvenli yol `memcpy`'dir; GCC küçük `memcpy`'leri tek komuta çevirir, bedeli yoktur:

```c
uint32_t ts;
memcpy(&ts, &rx[1], sizeof(ts));                 /* hizadan bağımsız, doğru */
```

---

## 7.10 Özet

- İşaretçi bir adres tutar; `&x` adres alır, `*p` gösterilen nesneye erişir. Cortex-M4'te her işaretçi 4 byte'tır.
- `p + n`, `n` eleman ilerler. `a[i]` ≡ `*(a + i)`. Fonksiyon parametresindeki dizi bir işaretçidir: `sizeof` işe yaramaz, uzunluğu ayrıca ver.
- Metin sabiti Flash'tadır, değiştirilemez. `strcpy` sınır kontrolü yapmaz. Bölgeler çakışıyorsa `memmove`.
- `const` `*`'ın solundaysa veri, sağındaysa işaretçi sabittir.
- Bir şeyi değiştirmek için adresini ver; o şey işaretçiyse işaretçinin adresini (`**`).
- Register erişimi: `(*(volatile uint32_t *)(TABAN + OFSET))`. Ofseti işaretçiye eklemek onu 4 ile çarpar.
- Fonksiyon işaretçileri: callback, atlama tablosu, vektör tablosu. Tablolar `static const`, indeks sınır kontrollü, callback çağırmadan önce NULL kontrolü.
- STM32F4'te NULL okuması hata vermez. Hizasız veya farklı tipte okuma için `memcpy`.

| Akılda kalsın | |
|---|---|
| Register'a erişim | `(*(volatile uint32_t *)(BASE + OFS))` |
| Eleman sayısı | `sizeof(a) / sizeof(a[0])` (sadece dizinin kendisinde) |
| Salt okunan parametre | `const uint8_t *data, size_t len` |
| Fonksiyon işaretçisi tipi | `typedef void (*cb_t)(void);` |
| Hizasız okuma | `memcpy(&v, buf + k, sizeof v);` |

---

## 7.11 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Register'a yazılıyor ama hiçbir şey değişmiyor | Ofset işaretçiye eklenmiş (×4) veya taban yanlış | `(tip *)(TABAN + OFSET)`; listede adresi kontrol et |
| Fonksiyon içinde dizinin sadece ilk 4 byte'ı işleniyor | Parametrede `sizeof(dizi)` | Uzunluğu parametre olarak ver |
| Metin sonunda çöp karakterler | `'\0'` eksik | Tampon boyutunu `size - 1` ile sınırla, sona `'\0'` koy |
| Kopyalanan veri tekrar eden bir desene dönüşüyor | Çakışan bölgelerde `memcpy` | `memmove` |
| Fonksiyonun döndürdüğü metin bir süre sonra bozuluyor | Yerel dizinin adresi döndürülmüş | Tamponu çağıran versin |
| Callback çağrısında fault | NULL callback çağrıldı | Çağırmadan önce `!= NULL` kontrolü |
| Dışarıdan gelen komut numarasıyla program çöküyor | Atlama tablosunda sınır kontrolü yok | `if (idx >= COUNT) return;` |

---

## 7.12 Mini Proje

### Gereksinim

Metin olarak gelen komutları (`led green on`, `blink red 3`, `status`, `help`) çalıştıran bir komut yorumlayıcı yaz. Komutlar <b>fonksiyon işaretçisi tablosuyla</b> seçilsin; yeni komut eklemek tabloya bir satır eklemek olsun. Aynı `cmd.c` hem bilgisayarda (LED'ler ekrana yazılır) hem kartta (LED'ler PD12–PD15) derlensin.

UART sürücüsü Bölüm 22'de yazılacak; o zamana kadar kart sürümü komutları Flash'taki bir listeden okur.

### Tasarım

```text
           main_host.c (klavye)             main_stm32.c (Flash'taki komut listesi)
                     \                         /
                      v                       v
                  cmd_execute(char *line)            cmd.c
                  split_args -> find_command -> handler(argc, argv)
                                    |
                                    v
                port_led_set / port_delay_ms / port_puts                port.h
                     /                                  \
              port_host.c (printf)               port_stm32.c (GPIOD_BSRR, SysTick)
```

Yorumlayıcı donanımı bilmez; donanıma ait işler `port.h`'deki birkaç fonksiyonun arkasında. Dosyalar: [`code/07_pointers/cmd_shell/`](../code/07_pointers/cmd_shell/).

### Komut tablosu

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
    if (argc <= 0) {
        return CMD_EMPTY;
    }

    const struct command *cmd = find_command(argv[0]);
    if (cmd == NULL) {
        port_puts("hata: bilinmeyen komut (help yaz)\n");
        return CMD_UNKNOWN;
    }
    return cmd->handler(argc, argv);         /* fonksiyon işaretçisi üzerinden çağrı */
}
```

`split_args` yeni bellek ayırmadan satırın kendisini böler: Boşlukların yerine `'\0'` yazar ve her kelimenin başının adresini `argv`'ye koyar:

```text
line:  l e d \0 g r e e n \0 o n \0
       ^        ^            ^
    argv[0]  argv[1]      argv[2]          argc = 3
```

Satır değiştirildiği için parametre `const char *` değil `char *`'dır. Kart sürümünde komutlar Flash'taki `const` metinlerdir; bu yüzden `main_stm32.c` her komutu önce RAM'deki bir tampona kopyalar.

### Bilgisayarda çalıştırma

![cmd_shell: make ile bilgisayar ve kart sürümünün derlenmesi, ./shell < demo.txt ile komutların çalışması; led, blink, status çıktıları ve hatalı komutlara verilen kullanım mesajları](../images/pointers/09_shell.png)

```bash
cd ~/Embedded_System/code/07_pointers/cmd_shell
make
./shell < demo.txt
./shell                 # elle komut yaz; çıkmak için Ctrl+D
```

### Tablo Flash'ta mı?

![shell.elf: nm ile cmd_ fonksiyonlarının ve commands tablosunun adresleri; objdump ile tablonun ilk 48 byte'ı](../images/pointers/10_shell_table.png)

`commands` `0x0800 0678`'de, `r` harfi: `.rodata`, Flash. Her satır 12 byte (üç işaretçi). İlk satırın `handler` alanı `0x0800 0091`: `cmd_help`'in adresi (`0x0800 0090`) + 1, yani Thumb biti. Tablo RAM'de olsaydı bir tampon taşması `handler` alanını ezip işlemciyi rastgele bir adrese gönderebilirdi; Flash'taki tablo bozulamaz.

### Kartta test

```bash
make flash
```

Kartta komut listesi sırayla çalışır: yeşil LED yanar, kırmızı 3 kez yanıp söner, turuncu yanar, mavi 2 kez yanıp söner, turuncu ve yeşil söner; yarım saniye sonra baştan başlar.

<b>Genişletme:</b> `led all on|off` komutunu ekle. Kaç dosyayı değiştirmen gerekti?

---

## 7.13 Teorik Değerlendirme Soruları

1. `int x = 5; int *p = &x;` sonrası `p`, `*p` ve `&x` neyi verir?
2. `uint32_t *p` `0x2000 0000`'ı gösteriyorsa `p + 3` hangi adrestir? `(uint8_t *)p + 3` nedir?
3. `void f(char s[100])` fonksiyonunun içinde `sizeof(s)` kaçtır (Cortex-M4)? Neden?
4. `memcpy` ile `memmove` arasındaki fark nedir?
5. `const int *p` ve `int *const p` için hangi atamalar yasaktır?
6. `(volatile uint32_t *)0x40020C00 + 0x14` hangi adresi gösterir? Doğrusu nedir?

### Cevap Anahtarı

1. `p`: x'in adresi; `*p`: 5; `&x`: x'in adresi (`p` ile aynı).
2. `p + 3` = `0x2000 000C` (3 × 4 byte). `(uint8_t *)p + 3` = `0x2000 0003`.
3. 4. Parametrede dizi bir işaretçiye dönüşür; `100` yok sayılır.
4. `memcpy`'de bölgeler çakışırsa davranış tanımsızdır; `memmove` çakışmada da doğrudur (kopyalama yönünü seçer).
5. `const int *p`: `*p = ...` yasak. `int *const p`: `p = ...` yasak.
6. `0x4002 0C00 + 0x14 × 4 = 0x4002 0C50`. Doğrusu `(volatile uint32_t *)(0x40020C00u + 0x14u)` = `0x4002 0C14`.

---

## 7.14 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/07_pointers/lab/`](../code/07_pointers/lab/). Hepsi bilgisayarda derlenip çalışır.

<b>Lab 7.1 — Çıktıyı tahmin et.</b> [`predict.c`](../code/07_pointers/lab/predict.c)'deki satırların çıktısını önce kâğıda yaz, sonra çalıştır.

```c
uint32_t w[4] = { 0x11223344u, 0x55667788u, 0x99AABBCCu, 0xDDEEFF00u };
uint32_t *pw = w;
uint8_t  *pb = (uint8_t *)w;

(a) *(pw + 2)    (b) *(pb + 2)    (c) pb[4]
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

<b>Çözüm:</b> (a) `0x99AABBCC`: 2 eleman ileri. (b) `0x22`: little-endian; `w[0]`'ın byte'ları bellekte `44 33 22 11`. (c) `0x88`: 4. byte, `w[1]`'in en düşük byte'ı. (f) 3 (eleman), (g) 12 (byte). (h) `G`, sonra `p` `P`'ye ilerler. (i) `p` önce `I`'ya ilerler: `I`. (j) `I` bir artar: `J`. (k) `GPJO`. (l) 5. Dosyada ayrıca bir `uint32_t` dizisini `uint16_t *` ile okuyan iki satır (d, e) var; derleyicinin uyarısı, bir değişkene başka tipte işaretçiyle bakmanın neden güvensiz olduğunu gösteriyor ([7.9](#79-tehlikeli-adresler-null-sarkan-hizasız)).

<b>Lab 7.2 — Bağlı listeyi ters çevir.</b> Tek yönlü bir bağlı listeyi yeni düğüm ayırmadan, yerinde ters çeviren `struct node *reverse(struct node *head)` fonksiyonunu yaz.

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

O(n) zaman, O(1) ek bellek. Boş listede `NULL`, tek düğümde kendisi döner. Özyinelemeli çözüm her düğüm için bir stack çerçevesi harcar; küçük bir MCU stack'ini taşırabilir.

<b>Lab 7.3 — Hata avı.</b> [`ptr_bugs.c`](../code/07_pointers/lab/ptr_bugs.c)'deki beş fonksiyonun her birinde bir işaretçi hatası var. Hataları bul; GCC'nin hangilerini yakaladığına bak.

```c
char *to_upper_copy(const char *s)        /* (1) yerel char out[32] döndürüyor */
void swap(int a, int b)                   /* (2) */
uint32_t checksum(const uint8_t buf[64])  /* (3) sizeof(buf) kullanıyor */
void make_msg(char *dst)                  /* (4) char *msg = "LED ON"; msg[0] = 'l'; */
int average(const int *p, int n)          /* (5) for (i = 0; i <= n; i++) */
```

![make ptr_bugs: GCC yerel değişken adresini döndürmeyi, parametrede sizeof'u ve -Wwrite-strings ile metin sabitine const'suz işaretçiyi yakalıyor](../images/pointers/13_lab_bugs.png)

<b>Çözüm</b> ([`ptr_fixed.c`](../code/07_pointers/lab/ptr_fixed.c)):

1. Sarkan işaretçi: Tamponu çağıran versin. GCC yakaladı.
2. `swap` kopyaları takas ediyor: `void swap(int *a, int *b)`. GCC yakalayamaz; kod geçerli ama yanlış.
3. `sizeof(buf)` işaretçinin boyutu: uzunluğu parametre olarak al. GCC yakaladı.
4. Metin sabitine yazma: `char msg[] = "LED ON";`. GCC `-Wwrite-strings` ile uyardı.
5. `i <= n` bir eleman fazla okuyor: `i < n`. GCC yakalayamaz.

Ders: Derleyici uyarıları hataların bir kısmını bulur, hepsini değil.

<b>Lab 7.4 — Register adresi.</b> RM0090'den `GPIOA_IDR`'nin adresini bul ve mavi butonun (PA0) durumunu okuyan bir makro yaz. Sonra şu satırdaki hatayı bul:

```c
#define GPIOA_IDR   (*(volatile uint32_t *)0x40020000u + 0x10u)
```

<b>Çözüm:</b> GPIOA tabanı `0x4002 0000`, `IDR` ofseti `0x10` → `0x4002 0010`.

```c
#define GPIOA_IDR   (*(volatile uint32_t *)(0x40020000u + 0x10u))
#define BUTTON_PRESSED()   ((GPIOA_IDR & (1u << 0)) != 0u)      /* IDR0: PA0 */
```

Hatalı makroda parantez yanlış yerde: `*` önce `0x40020000`'daki register'ı (`GPIOA_MODER`) okuyor, sonra okunan <b>değere</b> 0x10 ekliyor.

---

## 7.15 Mülakat Soruları ve Cevapları

<b>S1. İşaretçi nedir? `sizeof(int *)` ve `sizeof(char *)` kaçtır?</b>

<b>İdeal cevap:</b> Değeri bir bellek adresi olan değişkendir; tipi, o adreste ne tür bir nesne olduğunu ve işaretçi aritmetiğinin kaç byte ilerleyeceğini belirler. Boyutu gösterilen tipten bağımsızdır: Cortex-M gibi 32 bitlik bir sistemde 4, 64 bitlik bir bilgisayarda 8 byte.

<b>Sık yapılan hata:</b> `sizeof(char *)`'ın 1 olduğunu söylemek.

---

<b>S2. Dizi ile işaretçi aynı şey midir?</b>

<b>İdeal cevap:</b> Hayır. Dizi elemanları kendisinde tutan bir bellek bloğudur; işaretçi başka yerdeki veriyi gösteren bir adrestir. Karışmalarının sebebi, dizinin adının çoğu ifadede ilk elemanın adresine dönüşmesi ve `a[i]`'nin `*(a + i)` demek olmasıdır. Farklar: `sizeof` (dizi bütün blok, işaretçi 4 byte), dizinin adı atanamaz. Fonksiyon parametresinde dizi gerçekten işaretçiye dönüşür; bu yüzden `sizeof` orada işe yaramaz.

<b>Mülakatçı neyi ölçüyor?</b> Bu dönüşümü ve `sizeof`'a etkisini bilip bilmediğini.

---

<b>S3. (Canlı kodlama) `memcpy` yaz. Sonra çakışan bölgelerde de çalışacak şekilde değiştir.</b>

<b>İdeal cevap:</b> [7.3](#73-dizgiler-ve-kendi-string-fonksiyonlarımız)'teki `my_memcpy`: `void *` parametreler içeride `uint8_t *`'a çevrilir, kaynak `const`, hedef döndürülür. Çakışma için `memmove`: Hedef kaynaktan sonraysa sondan başa kopyala. İyileştirme olarak adresler hizalıysa 4'er byte kopyalamaktan söz etmek artı puandır.

<b>Sık yapılan hata:</b> `void *` üzerinde doğrudan `*d++ = *s++` yazmak (derlenmez); `memmove`'da yönü ters seçmek.

---

<b>S4. (Canlı kodlama) Tek yönlü bağlı listeyi ters çevir.</b>

<b>İdeal cevap:</b> Üç işaretçiyle yerinde, O(n) zaman ve O(1) bellek ([Lab 7.2](#714-uygulamalı-lab-ve-kodlama-soruları)). Önce `next`'i sakla, sonra bağı `prev`'e çevir, sonra ikisini ilerlet; döngü bitince yeni baş `prev`'dir. Boş ve tek elemanlı listeyi test et.

<b>Mülakatçı neyi ölçüyor?</b> İşaretçileri kaybetmeden sırayla güncelleyebilmeni ve kenar durumları kendiliğinden düşünmeni.

---

<b>S5. 0x20000000 adresine 16 bitlik 0xAA55 değerini yaz.</b>

<b>İdeal cevap:</b>

```c
*(volatile uint16_t *)0x20000000u = 0xAA55u;
```

Tamsayı önce `volatile uint16_t *`'a çevrilir, sonra `*` ile yazılır. `uint16_t` çünkü değer 16 bit; `volatile` çünkü adres genellikle donanımdır ve derleyici yazmayı silmemelidir; adres 2'ye bölündüğü için erişim hizalıdır. Derleyici bunu tek bir `STRH` komutuna çevirir.

---

<b>S6. Fonksiyon işaretçilerini gömülü sistemde nerede kullanırsın?</b>

<b>İdeal cevap:</b> (1) Vektör tablosu: kesme işleyicilerinin adresleri. (2) Callback'ler: Sürücü olay olunca uygulamanın kaydettiği fonksiyonu çağırır; katmanlar birbirinden ayrılır. (3) Atlama tabloları: komut/mesaj koduna göre işleyici seçmek. (4) Durum makineleri. Dikkat edilecekler: çağırmadan önce NULL kontrolü, tablo indeksinin sınır kontrolü, tabloların `const` (Flash'ta) olması.

---

## 7.16 Kaynakça

- STMicroelectronics, <i>RM0090</i>, Rev 22. Tablo 1 (register sınır adresleri), 8.4.5–8.4.6 (`GPIOx_IDR`, `GPIOx_ODR`).
- ISO/IEC 9899:2011 (C11), taslak N1570. §6.5.6 (işaretçi aritmetiği), §7.24.2 (`memcpy`, `memmove`).
- Brian W. Kernighan, Dennis M. Ritchie, <i>The C Programming Language</i>, 2. baskı, Bölüm 5 ("Pointers and Arrays").
- Peter van der Linden, <i>Expert C Programming: Deep C Secrets</i>, Bölüm 3 (bildirimleri okumak) ve 4 ("arrays and pointers are not the same").
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions for Would-be Embedded Programmers"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/) (soru 12: mutlak adrese yazmak).
- Nigel Jones, "Jump tables via function pointer arrays in C/C++", Embedded Systems Programming, 1999.

---

[← Bölüm 6: `volatile`, `const`, `static`, `extern`: Anahtar Kelimeler ve Bellek](06_keywords.md) · [İçindekiler](README.md) · [Bölüm 8: Struct, Union, Bit-field ve Register Haritalama →](08_structs.md)
