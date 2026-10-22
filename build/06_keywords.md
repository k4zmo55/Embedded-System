<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 6 — `volatile`, `const`, `static`, `extern`: Anahtar Kelimeler ve Bellek

> <b>Bu bölümde:</b>
> - Farklı türdeki değişkenlerin Flash'ta mı RAM'de mi yaşadığını `nm` ile göreceksin.
> - `volatile` olmadan derleyicinin bir bekleme döngüsünü sonsuz döngüye çevirdiğini gerçek Cortex-M4 koduyla göreceksin.
> - `volatile`'ın ne zaman gerektiğini ve neyi <b>çözmediğini</b> öğreneceksin.
> - `const` ile tabloları Flash'a koymayı, `static` ile bir modülün iç durumunu gizlemeyi, `extern` ile değişkeni dosyalar arasında paylaşmayı öğreneceksin.
> - SysTick kesmesiyle çalışan bir LED programını önce `volatile`'sız (donuyor), sonra `volatile`'lı (çalışıyor) yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 2](02_build_system.md) — section'lar ve startup, [Bölüm 5](05_bitwise_operations.md) — oku-değiştir-yaz'ın atomik olmaması.

---

## 6.1 Bir Değişken Bellekte Nerede Yaşar?

[2.6](02_build_system.md#26-linkerld-neyi-nereye-koyacağını-söylemek)'da gördüğümüz section'ları hatırlayalım: kod `.text`'te ve `const` veri `.rodata`'da (Flash), ilk değerli değişkenler `.data`'da, ilk değersizler `.bss`'te (RAM), yerel değişkenler stack'te. Bu bölümün anahtar kelimeleri bir değişkenin hangi kutuya gideceğini değiştirir. [`sections.c`](../code/06_keywords/sections/sections.c):

```c
uint32_t        boot_count = 7;              /* .data   : ilk değerli global      */
uint32_t        error_count;                 /* .bss    : ilk değersiz global     */
uint32_t        zero_init = 0;               /* .bss    : 0 ile başlayan global   */
const uint8_t   crc_table[256] = { 1, 2 };   /* .rodata : const dizi (Flash)      */
static uint16_t file_local = 3;              /* .data   : static global           */

uint32_t next_id(void)                       /* .text   : kod                     */
{
    static uint32_t id;                      /* .bss    : fonksiyon içi static     */
    uint32_t step = 1;                       /* stack (veya register)              */
    id += step;
    return id + file_local;
}
```

Bu bölümün kodları, [Bölüm 2](02_build_system.md)'deki gibi `.data`'yı kopyalayıp `.bss`'i sıfırlayan bir startup kullanır ([`code/06_keywords/common/`](../code/06_keywords/common/)).

![sections programının boyutu ve nm çıktısı: her sembolün adresi, boyutu ve bölümü](../images/keywords/01_sections.png)

```bash
cd ~/Embedded_System/code/06_keywords/sections
make
make nm
```

`nm`'in harf sütunu: `T` kod, `R` `.rodata`, `D` `.data`, `B` `.bss` (küçük harf: sadece o dosyaya ait). Adres `0x0800 xxxx` ise Flash, `0x2000 xxxx` ise RAM. Gözlemler:

- `zero_init = 0` açıkça ilklendirilmiş olsa da `.bss`'te: 0'ı Flash'ta saklamaya gerek yok.
- Fonksiyon içindeki `static uint32_t id;` bir global gibi `.bss`'te, sabit bir RAM adresinde yaşıyor (adı `id.0`). <b>Fonksiyon içi `static` değişken stack'te değildir.</b>
- `crc_table` Flash'ta: `const` olduğu için RAM harcamıyor.
- `file_local` listede <b>yok</b>. `static` olduğu için başka dosya onu göremez ve bu dosyada hiç değişmiyor; derleyici onu silip yerine 3 sabitini kullanmış.

> [!TIP]
> RAM kıttır. Değişmeyecek her tabloyu `const` yap: `.data`'dan `.rodata`'ya geçer. 256 byte'lık `crc_table` `const` olmasaydı 256 byte Flash <b>ve</b> 256 byte RAM harcardı.

---

## 6.2 `volatile`: Derleyicinin Göremediği Değişiklikler

Optimizasyon yapan bir derleyici, programın sonucu değişmediği sürece kodu istediği gibi dönüştürebilir:

- Bir değişkeni bir kez okuyup değerini register'da tutar, tekrar bellekten okumaz.
- Sonucu kullanılmayan hesapları ve "boş" döngüleri siler.
- Art arda iki yazmanın ilkini, ikincisi onu ezeceği için siler.

Ama derleyici sadece <b>kendi gördüğü kodu</b> bilir. Bir değişkeni bir kesme fonksiyonu veya donanımın kendisi değiştiriyorsa bu varsayımlar yanlış olur. <b>`volatile`</b> derleyiciye şunu söyler: "Bu değer senin bilmediğin yollarla değişebilir. Her okumayı ve her yazmayı, tam yazıldığı gibi ve yazıldığı sırada yap."

[`volatile_demo.c`](../code/06_keywords/volatile/volatile_demo.c) aynı işi `volatile`'lı ve `volatile`'sız yazıyor; `-O2` ile derleyip karşılaştıralım.

<b>1. Bir bayrağı beklemek.</b> Bir kesmenin 1 yapacağı bayrağı bekleyen döngü:

```c
uint32_t ready_plain;
volatile uint32_t ready_vol;

void wait_plain(void) { while (ready_plain == 0u) { } }
void wait_vol(void)   { while (ready_vol == 0u) { } }
```

![wait_plain bayrağı bir kez okuyup kendine dallanan sonsuz döngüye dönüşür; wait_vol bayrağı her turda yeniden okur](../images/keywords/03_wait_flag.png)

```bash
cd ~/Embedded_System/code/06_keywords/volatile
make
```

`wait_plain` bayrağı <b>bir kez</b> okuyor; değer 0 ise `b.n 8` ile kendine dallanan bir sonsuz döngüye giriyor. Derleyiciye göre döngüde bayrağı değiştiren bir şey yok, o halde 0 ise sonsuza kadar 0 kalır. Kesmenin bayrağı 1 yapması hiçbir şeyi değiştirmez, çünkü bayrak bir daha okunmaz. `wait_vol` ise her turda `ldr` ile bayrağı yeniden okuyor.

<b>2. Register'a art arda iki yazma, boş döngü, çift okuma.</b>

```c
#define REG_PLAIN  (*(uint32_t *)0x40023C04u)          /* FLASH_KEYR */
#define REG_VOL    (*(volatile uint32_t *)0x40023C04u)

void unlock_plain(void) { REG_PLAIN = 0x45670123u; REG_PLAIN = 0xCDEF89ABu; }
void unlock_vol(void)   { REG_VOL   = 0x45670123u; REG_VOL   = 0xCDEF89ABu; }
```

![unlock_plain'de birinci yazma silinmiş, sadece ikinci kalmış; delay_plain boş fonksiyon olmuş; read_twice_plain tek okuma yapıyor](../images/keywords/04_dead_store.png)

- `unlock_plain`: Flash kilidini açmak için bu register'a sırayla iki anahtar yazılmalı. Derleyici ilk yazmayı "nasılsa üzerine yazılıyor" diye silmiş; kilit hiç açılmaz.
- `delay_plain`: Boş bekleme döngüsü tamamen silinmiş, geriye sadece `bx lr` (dön) kalmış. [Bölüm 1](01_introduction.md)'deki `delay()`'in parametresini bu yüzden `volatile` yapmıştık.
- `read_twice_plain`: İki okuma bire inmiş. Donanım register'larında her okumanın bir anlamı vardır; değer iki okuma arasında değişmiş olabilir.

> [!NOTE]
> `-O0` ile derlediğinde hepsi `volatile`'sız da "doğru" çalışır, çünkü optimizasyon yapılmaz. `volatile` hatalarının en sinsi yanı budur: debug derlemede (`-O0`) her şey çalışır, release derlemede (`-O2`) cihaz kilitlenir.

---

## 6.3 `volatile` Ne Zaman Kullanılır, Neyi Çözmez?

Üç kullanım yeri vardır:

| Durum | Neden? | Örnek |
|---|---|---|
| <b>Donanım register'ları</b> | Değeri donanım değiştirir; her okumanın ve yazmanın bir etkisi vardır | `#define GPIOD_ODR (*(volatile uint32_t *)0x40020C14u)` |
| <b>Kesme ile ana kodun paylaştığı değişkenler</b> | Kesme, derleyicinin "görmediği" bir anda değeri değiştirir | `static volatile uint32_t g_ticks;` |
| <b>RTOS görevleri veya DMA ile paylaşılan bellek</b> | Başka bir görev veya donanım değeri değiştirir | Bölüm 28 ve 32 |

[Bölüm 1](01_introduction.md)'den beri kullandığımız register makrosunu artık okuyabiliriz:

```c
#define GPIOD_ODR   (*(volatile uint32_t *)0x40020C14u)
```

`0x40020C14u` bir sayıdır. `(volatile uint32_t *)` onu "volatile bir 32 bitlik değerin adresi" yapar. Baştaki `*` o adresteki değeri alır; sonuç bir değişken gibi okunup yazılabilir. İşaretçilerin ayrıntısı [Bölüm 7](07_pointers.md)'de.

### `volatile` atomiklik sağlamaz

[5.6](05_bitwise_operations.md#56-okudeğiştiryaz-atomik-değildir)'daki yarış durumu `volatile` ile düzelmez. `volatile`'ın garantisi her erişimin <b>yapılmasıdır</b>. Ama `g_counter++` yine üç komuttur (oku, artır, yaz) ve arasına kesme girebilir:

```c
static volatile uint32_t g_counter;

void TIM2_IRQHandler(void) { g_counter++; }   /* kesme */
void main_loop(void)       { g_counter++; }   /* ana kod: oku-artır-yaz, kesilebilir */
```

Ana kod değeri okuduktan sonra kesme gelip artırırsa, ana kod eski değerin bir fazlasını yazar; kesmenin artırması kaybolur. Çözümler: kesmeleri kısa süre kapatmak (kritik bölge, [Bölüm 16](16_nvic.md)) veya her değişkene sadece tek bir yerin yazmasını sağlamak.

> [!IMPORTANT]
> Mülakat cümlesi: <b>"`volatile` her erişimin yapılmasını sağlar; atomiklik sağlamaz."</b> Derleyiciye "bu değişkeni önbelleğe alma" der, eşzamanlı erişimi güvenli hale getirmez.

`volatile`'ı gereksiz yere her yere koymak da çözüm değildir: Derleyicinin optimizasyonlarını o değişken için kapatır, kodu yavaşlatır ve büyütür. Sadece derleyicinin göremediği bir değiştiricisi olan nesnelere koy.

---

## 6.4 `const`: Salt Okunur

`const` "bu nesneyi değiştirmeyeceğim" sözüdür. İki faydası vardır: Derleyici değiştirme girişimini derleme anında yakalar ve global `const` nesneler <b>Flash'a</b> yerleşir:

```c
const uint8_t crc_table[256] = { ... };   /* .rodata: Flash, 0 byte RAM          */
uint8_t       crc_table[256] = { ... };   /* .data:  256 byte Flash + 256 byte RAM */
```

Konfigürasyon tabloları, font bitmap'leri, sinüs tabloları, metinler... hepsi `const` olmalı.

Fonksiyon parametrelerinde `const`, fonksiyonun veriyi değiştirmeyeceğini hem okura hem derleyiciye söyler:

```c
void uart_send(const uint8_t *data, size_t len);   /* tamponu değiştirmez */
```

`const`'un işaretçilerle birlikte nasıl okunduğu [Bölüm 7](07_pointers.md)'de.

### `const volatile`: Çelişki değil

İkisi bir arada kullanılabilir; anlamları farklıdır:

- `const`: <b>Benim kodum</b> bu nesneyi değiştirmeyecek.
- `volatile`: <b>Başka biri</b> (donanım) bu nesneyi değiştirebilir.

Salt okunur bir donanım durum register'ı tam olarak budur: Kod ona yazmaz ama değeri donanım tarafından sürekli değişir. Arm'ın CMSIS başlıkları bunun için `__I` (`volatile const`, sadece okunur) ve `__IO` (`volatile`, okunur-yazılır) makrolarını tanımlar; [Bölüm 8](08_structs.md)'de kendi başlığımızda kullanacağız.

---

## 6.5 `static`: Üç Farklı Anlam

`static` nerede kullanıldığına göre farklı iş yapar:

| Nerede? | Anlamı |
|---|---|
| <b>Fonksiyon içindeki değişken</b> | Değişken stack'te değil `.data`/`.bss`'te yaşar; değeri çağrılar arasında korunur; ilk değeri programın başında <b>bir kez</b> verilir |
| <b>Dosya kapsamındaki değişken</b> | Sadece bu `.c` dosyasından görülebilir; başka dosyadaki aynı adlı değişkenle çakışmaz |
| <b>Fonksiyon</b> | Sadece bu dosyadan çağrılabilir |

### Fonksiyon içi `static`

```c
uint32_t next_id(void)
{
    static uint32_t id;       /* programın başında 0, sonra her çağrıda korunur */
    uint32_t step = 1;        /* her çağrıda yeniden 1 */
    id += step;
    return id;
}
```

Durumunu hatırlaması gereken fonksiyonlar için kullanılır: bir debounce sayacı, bir durum makinesinin durumu.

> [!WARNING]
> Fonksiyon içi `static` değişken kullanan bir fonksiyon hem ana koddan hem bir kesmeden çağrılırsa, ikisi aynı değişkeni paylaşır ve birbirinin durumunu bozar.

### Dosya kapsamında `static`: Gizleme

C'de `private` yoktur; bir modülün iç durumunu gizlemenin yolu `static`'tir. Bir sürücünün iç değişkenleri ve yardımcı fonksiyonları `static` olmalı, dışarıya sadece başlık dosyasındaki fonksiyonlar açılmalıdır. Böylece:

1. `uart.c` ve `spi.c`'nin ikisi de `static uint8_t s_buffer[64];` tanımlayabilir, çakışmaz.
2. Değişkeni kimin değiştirdiği tek dosyaya bakarak bulunur.
3. Derleyici daha iyi optimize eder (`file_local` örneği).

Kitabın kod stilinde dosyaya özel değişkenler `s_` önekiyle (`s_peak`), global değişkenler `g_` önekiyle (`g_ticks`) adlandırılır.

---

## 6.6 `extern` ve Bağlantı: Birden Fazla Dosyada Çalışmak

Her `.c` dosyası ayrı derlenir, linker hepsini birleştirir ([Bölüm 2](02_build_system.md)). Bir dosyadaki değişkeni başka dosyada kullanmak için iki kavramı ayırt etmek gerekir:

| | Tanım (definition) | Bildirim (declaration) |
|---|---|---|
| Ne yapar? | Nesneyi <b>oluşturur</b>, bellek ayırır | Derleyiciye nesnenin <b>var olduğunu ve tipini</b> söyler |
| Kaç tane? | Programda <b>tam bir tane</b> | İstediğin kadar |
| Nerede? | Tek bir `.c` dosyasında | Başlık dosyasında |
| Örnek | `uint32_t g_event_count;` | `extern uint32_t g_event_count;` |

Doğru düzen ([`code/06_keywords/linkage/`](../code/06_keywords/linkage/)):

```c
/* counter.h — arayüz: sadece bildirimler */
extern uint32_t g_event_count;
void     counter_add(uint32_t n);

/* counter.c — tanımlar */
#include "counter.h"
uint32_t g_event_count;               /* TANIM: bellek burada ayrılır */
static uint32_t s_peak;               /* dosyaya özel */

/* main.c — kullanan */
#include "counter.h"
uint32_t total = g_event_count;       /* extern bildirim sayesinde erişilebilir */
```

Fonksiyon bildirimlerinde `extern` yazmaya gerek yoktur; fonksiyonlar zaten dışarıdan görülebilir.

İki tipik linker hatası:

![nm çıktısı: global semboller büyük, static semboller küçük harfli; başka dosyanın static değişkenine erişim "undefined reference", başlıkta tanım "multiple definition" hatası veriyor](../images/keywords/07_linkage.png)

```bash
cd ~/Embedded_System/code/06_keywords/linkage
make nm
make try_private
make bad
```

- <b>"undefined reference to 's_peak'"</b>: `main.c`, `counter.c`'deki `static` değişkene ulaşmaya çalıştı. `static` değişkenler linker'a görünmez. Aynı hata, bir `.c` dosyasını derlemeye (Makefile'daki `SRCS`'e) eklemeyi unuttuğunda da çıkar.
- <b>"multiple definition of 'g_mode'"</b>: Başlık dosyası bir değişken <b>tanımı</b> içeriyor (`uint8_t g_mode;`). İki `.c` dosyası bu başlığı ekleyince iki tanım oluşuyor. Başlıkta `extern uint8_t g_mode;` olmalı, tanım tek bir `.c`'de.

---

## 6.7 Kapsam, Ömür ve Bağlantı

Bir değişkenin üç ayrı özelliği vardır:

- <b>Kapsam</b> (scope): Adının kaynak kodda <b>nereden görülebildiği</b>.
- <b>Ömür</b> (lifetime): Belleğin <b>ne zamandan ne zamana</b> ayrıldığı.
- <b>Bağlantı</b> (linkage): Aynı adın farklı dosyalarda <b>aynı nesneyi gösterip göstermediği</b>.

| Bildirim | Kapsam | Ömür | Bağlantı | Section | İlk değeri yoksa |
|---|---|---|---|---|---|
| Dosyada `uint32_t x;` | Dosya | Program boyunca | Dış | `.bss` | 0 |
| Dosyada `uint32_t x = 5;` | Dosya | Program boyunca | Dış | `.data` | — |
| Dosyada `static uint32_t x;` | Dosya | Program boyunca | İç | `.bss` | 0 |
| Fonksiyonda `uint32_t x;` | Blok | Blok boyunca | Yok | stack / register | <b>Belirsiz</b> |
| Fonksiyonda `static uint32_t x;` | Blok | Program boyunca | Yok | `.bss` | 0 |
| Dosyada `const uint8_t t[] = {...};` | Dosya | Program boyunca | Dış | `.rodata` | — |

Son sütun önemlidir: Global ve `static` değişkenler ilk değer verilmezse 0'dır (startup `.bss`'i sıfırladığı için). İlk değeri verilmemiş bir <b>yerel</b> değişkeni okumak ise stack'te o adreste ne kaldıysa onu okumak demektir.

---

## 6.8 Özet

- Kod ve `const` veri Flash'ta; ilk değerli globaller `.data`, ilk değersizler `.bss` (RAM); yereller stack'te. Fonksiyon içi `static` değişken stack'te değil, `.data`/`.bss`'tedir.
- `volatile`: Her erişim kaynak koddaki gibi yapılır. Olmazsa derleyici okumaları birleştirir, yazmaları ve boş döngüleri siler. Hatalar `-O0`'da görünmez, `-O2`'de çıkar.
- `volatile`'ın yeri: donanım register'ları, kesme ile paylaşılan değişkenler, görevler/DMA ile paylaşılan bellek. Atomiklik sağlamaz.
- `const`: Derleme anında koruma ve Flash'a yerleşim. `const volatile` = salt okunur donanım register'ı.
- `static`: fonksiyon içinde kalıcı değişken; dosya kapsamında ve fonksiyonlarda gizleme.
- Başlıkta bildirim (`extern`), tek bir `.c`'de tanım.

| Akılda kalsın | |
|---|---|
| Register makrosu | `(*(volatile uint32_t *)ADRES)` |
| Kesmeyle paylaşılan sayaç | `static volatile uint32_t g_ticks;` |
| Flash'ta tablo | `static const uint8_t table[] = {...};` |
| Paylaşılan global | başlıkta `extern T x;`, bir `.c`'de `T x;` |

---

## 6.9 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| `-O0`'da çalışan program `-O2`'de donuyor | Kesmenin veya donanımın değiştirdiği değişken `volatile` değil | Paylaşılan değişkeni `volatile` yap |
| `delay` fonksiyonu hiç beklemiyor | Boş döngü optimizasyonla silindi | Sayaç `volatile`; daha iyisi SysTick |
| Bir kilit açma veya komut dizisi çalışmıyor | Art arda yazmaların ilki silindi | Register'a `volatile` ile eriş |
| Sayaç ara sıra bir değer kaybediyor | `volatile` değişkende oku-artır-yaz yarışı | Kritik bölge veya tek yazar |
| RAM yetmiyor | Değişmeyen tablolar `const` değil | Tabloları `const` yap |
| `multiple definition of 'x'` | Başlıkta değişken tanımı | Başlıkta `extern`, tanım tek `.c`'de |
| `undefined reference to 'x'` | Tanım yok, `static` değişkene erişim veya `.c` derlemeye eklenmemiş | Tanımı ve Makefile'daki kaynak listesini kontrol et |

---

## 6.10 Mini Proje

### Gereksinim

SysTick kesmesi her 1 ms'de bir sayacı artırsın. Ana döngü bu sayaca bakarak yarım saniyede bir yeşil ve kırmızı LED'i dönüşümlü yaksın. Aynı programı sayaç `volatile` olmadan da derle; farkı kartta ve derleyici çıktısında göster.

### Belgeden: SysTick

SysTick, Cortex-M çekirdeğinin içindeki 24 bitlik, aşağı sayan bir zamanlayıcıdır; register'ları PM0214'dadır. Ayrıntısı Bölüm 18'de; burada iki register yeter:

![PM0214 STK_CTRL: CLKSOURCE, TICKINT ve ENABLE bitleri işaretli](../images/keywords/pm_stk_ctrl.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.5.1 "SysTick control and status register (STK_CTRL)", s. 247</sub>

① `CTRL`'nin üç biti: `CLKSOURCE` = 1 işlemci saati, `TICKINT` = 1 sıfıra ulaşınca kesme üret, `ENABLE` = 1 sayacı başlat.

![PM0214 STK_LOAD: RELOAD alanı ve N çevrimlik periyot için RELOAD = N − 1 kuralı vurgulu](../images/keywords/pm_stk_load.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.5.2 "SysTick reload value register (STK_LOAD)", s. 248</sub>

N saat çevriminde bir kesme için `RELOAD = N − 1`. Reset sonrası işlemci 16 MHz ile çalışır: 1 ms = 16 000 çevrim, `RELOAD = 15 999`.

Kesme fonksiyonunun adı `SysTick_Handler`'dır. Startup'ta bu ad `weak` olarak tanımlı; bizim yazdığımız aynı adlı fonksiyon onun yerini alır ([2.7](02_build_system.md#27-startupc-resetten-maine)).

### Kod

[`code/06_keywords/systick_blink/main.c`](../code/06_keywords/systick_blink/main.c):

```c
#ifdef NO_VOLATILE
static uint32_t g_ticks;                    /* HATALI: derleyici değişmez sanar */
#else
static volatile uint32_t g_ticks;           /* kesme tarafından değiştiriliyor */
#endif

void SysTick_Handler(void)
{
    g_ticks++;
}

static void wait_ms(uint32_t ms)
{
    uint32_t start = g_ticks;
    while ((g_ticks - start) < ms) {
        /* bekle */
    }
}

static void systick_init_1ms(void)
{
    STK_LOAD = HSI_HZ / 1000u - 1u;          /* 15999 */
    STK_VAL  = 0u;                           /* sayacı sıfırla */
    STK_CTRL = STK_CTRL_CLKSOURCE | STK_CTRL_TICKINT | STK_CTRL_ENABLE;
}

int main(void)
{
    /* GPIOD saati, PD12 ve PD14 çıkış ... */
    GPIOD_BSRR = (1u << LED_GREEN);          /* yeşil yanık başla */
    systick_init_1ms();

    for (;;) {
        wait_ms(500);
        GPIOD_BSRR = (1u << (LED_GREEN + 16)) | (1u << LED_RED);
        wait_ms(500);
        GPIOD_BSRR = (1u << LED_GREEN) | (1u << (LED_RED + 16));
    }
}
```

- `g_ticks`: `static` (başka dosya dokunamaz) ve `volatile` (ana kod onu her turda bellekten okumak zorunda).
- LED'ler `BSRR` ile sürülüyor; oku-değiştir-yaz yok.
- `(g_ticks - start) < ms`, sayaç sarsa bile doğru çalışır ([4.3](04_data_types.md#43-sarma-wrap-around)).

### Derleme ve karşılaştırma

![make ile blink_ok ve blink_bug programlarının derlenmesi ve boyutları](../images/keywords/05_blink_build.png)

```bash
cd ~/Embedded_System/code/06_keywords/systick_blink
make
make lst
```

![blink_ok'ta wait_ms her turda g_ticks'i okuyor; blink_bug'da wait_ms tek bir b.n komutuyla kendine dallanan sonsuz döngü](../images/keywords/06_blink_wait.png)

- `blink_ok`: Döngüde her turda `g_ticks` okunuyor; fark 500'den küçükse tekrar.
- `blink_bug`: Fonksiyonun tamamı <b>tek komut</b>: `b.n`, kendi adresine dallan. Derleyici "döngüde `g_ticks`'i değiştiren bir şey yok, o halde fark hep 0, 0 < 500 hep doğru" diye düşündü.

### Kartta test

```bash
make flash P=blink_ok
make flash P=blink_bug
```

- `blink_ok`: Yeşil ve kırmızı LED yarım saniyede bir yer değiştirir.
- `blink_bug`: <b>Yeşil LED yanar ve öyle kalır.</b> Program ilk `wait_ms(500)`'de takılır.

`blink_bug` takılıyken SysTick kesmesi çalışmaya devam eder; sayaç artar ama ana kod ona bakmaz. "`volatile`'ı unuttum" hatasının kartta görüntüsü budur: Program donmuş gibidir, kesme ise kusursuz çalışıyordur.

---

## 6.11 Teorik Değerlendirme Soruları

1. `uint32_t x = 0;` hangi section'a gider? Fonksiyon içindeki `static uint32_t n = 5;` bellekte nerededir ve satır her çağrıda çalışır mı?
2. Derleyici `while (flag == 0) {}` döngüsünü (`flag` `volatile` değil) nasıl dönüştürebilir?
3. `volatile`'ın üç tipik kullanım yerini say.
4. `volatile` bir değişkende `x++` atomik midir? Neden?
5. `const volatile` bir değişken mantıklı mıdır? Bir örnek ver.
6. "undefined reference" ve "multiple definition" hatalarının birer sebebini yaz.

### Cevap Anahtarı

1. `.bss`'e (0 değerini saklamaya gerek yok). `n` `.data`'dadır, stack'te değil; ilk değeri programın başında bir kez verilir, satır her çağrıda çalışmaz.
2. Bayrağı bir kez okuyup sonsuz döngüye çevirebilir: Döngüde bayrağı değiştiren bir şey göremediği için değerin değişmeyeceğini varsayar.
3. Donanım register'ları; kesme ile ana kodun paylaştığı değişkenler; RTOS görevleri veya DMA ile paylaşılan bellek.
4. Hayır. `x++` oku-artır-yaz dizisidir; `volatile` her erişimin yapılmasını sağlar ama araya kesme girmesini engellemez.
5. Evet. `const` "benim kodum değiştirmez", `volatile` "başkası değiştirebilir" demektir. Örnek: salt okunur bir donanım durum register'ı.
6. "undefined reference": sembolün tanımı yok (`.c` dosyası derlemeye eklenmemiş, başka dosyanın `static` değişkenine erişim). "multiple definition": başlık dosyasında değişken tanımı, iki `.c` onu ekleyince iki tanım.

---

## 6.12 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/06_keywords/lab/`](../code/06_keywords/lab/). Hepsi ARM derleyicisiyle derlenir; kart gerekmez.

<b>Lab 6.1 — Section tahmini.</b> Her nesne için section'ı (`.text`, `.rodata`, `.data`, `.bss`, stack) tahmin et. Sonra [`sections.c`](../code/06_keywords/sections/sections.c)'ye ekleyip `make nm` ile doğrula.

```c
int16_t       calib_offset = -12;          /* (a) */
static char   rx_line[80];                 /* (b) */
const float   gain = 1.25f;                /* (c) */
void handler(void)
{
    static uint8_t state = 1;              /* (d) */
    uint8_t tmp[16];                       /* (e) */
    ...
}
```

<b>Çözüm:</b> (a) `.data`, (b) `.bss`, (c) `.rodata`, (d) `.data`, (e) stack.

<b>Lab 6.2 — `square()` hatası.</b> Bu fonksiyonun bir donanım register'ının (veya kesmenin değiştirdiği bir değişkenin) karesini alması isteniyor. Ne yanlış? Düzelt.

```c
int square(volatile int *ptr)
{
    return *ptr * *ptr;
}
```

![square iki ayrı okuma yapıyor; square_fixed tek okuma](../images/keywords/08_lab_square.png)

<b>Çözüm</b> ([`square.c`](../code/06_keywords/lab/square.c)): `*ptr` `volatile` olduğu için iki ayrı okuma yapılır (listede iki `ldr`). Arada değer değişirse sonuç bir sayının karesi olmaz (3 × 4 = 12 gibi). Değeri bir kez yerel değişkene oku:

```c
int square_fixed(volatile int *ptr)
{
    int value = *ptr;
    return value * value;
}
```

<b>Lab 6.3 — Başlık dosyasını düzelt.</b> [`linkage/bad/`](../code/06_keywords/linkage/bad/) klasöründeki proje "multiple definition of 'g_mode'" hatası veriyor. Düzelt; `g_mode`'u sadece `uart.c` değiştirebilsin, `main.c` sadece okuyabilsin.

<b>Çözüm:</b> Değişkeni hiç dışarı açmayıp okuma ve yazma fonksiyonları vermek en temiz yoldur:

```c
/* config.h */
uint8_t uart_get_mode(void);
void    uart_set_mode(uint8_t m);

/* uart.c */
static uint8_t s_mode;
uint8_t uart_get_mode(void)      { return s_mode; }
void    uart_set_mode(uint8_t m) { s_mode = m; }
```

---

## 6.13 Mülakat Soruları ve Cevapları

<b>S1. `volatile` ne işe yarar? Ne zaman kullanırsın?</b>

<b>İdeal cevap:</b> Derleyiciye bir nesnenin programın kendi kodu dışında (donanım, kesme, başka bir görev, DMA) değişebileceğini söyler. Derleyici her okumayı ve yazmayı kaynak koddaki gibi yapmak zorunda kalır; değeri register'da tutamaz, okumaları birleştiremez, "gereksiz" yazmaları silemez. Kullanım yerleri: donanım register'ları, kesme ile ana kodun paylaştığı değişkenler, görevler veya DMA ile paylaşılan bellek. Örnek: `volatile` olmayan bir bayrağı bekleyen döngü `-O2`'de sonsuz döngüye dönüşür.

<b>Sık yapılan hata:</b> "volatile thread-safe yapar" demek.

<b>Mülakatçı neyi ölçüyor?</b> Derleyici optimizasyonunu ve donanımla ilişkiyi anlamanı. En iyi cevaplar somut bir örnekle biter.

---

<b>S2. `volatile int counter; counter++;` atomik midir?</b>

<b>İdeal cevap:</b> Hayır. `counter++` oku-artır-yaz dizisidir; arasına kesme girerse artırmalardan biri kaybolur. Çözümler: kısa kritik bölge (kesmeleri kapatmak), atomik komutlar veya her değişkenin tek bir yazarı olacak tasarım. Ayrıca 32 bitlik işlemcide 64 bitlik bir değişkeni okumak bile tek işlem değildir.

---

<b>S3. `static` anahtar kelimesinin anlamları nelerdir?</b>

<b>İdeal cevap:</b> (1) Fonksiyon içindeki değişken: stack yerine `.data`/`.bss`'te yaşar, değeri çağrılar arasında korunur, ilk değeri bir kez verilir. (2) Dosya kapsamındaki değişken: sadece o dosyadan görülür. (3) Fonksiyon: sadece o dosyadan çağrılabilir. (2) ve (3) modülün iç durumunu gizlemek ve ad çakışmalarını önlemek için kullanılır.

<b>Sık yapılan hata:</b> Fonksiyon içi `static` değişkenin stack'te olduğunu söylemek.

---

<b>S4. Bir global değişkeni birden fazla dosyada nasıl paylaşırsın?</b>

<b>İdeal cevap:</b> Başlık dosyasında `extern uint32_t g_x;` bildirimi, tek bir `.c` dosyasında `uint32_t g_x;` tanımı; kullanan dosyalar başlığı ekler. Başlıkta tanım yapmak "multiple definition" hatası verir. Mümkünse global değişken yerine `static` değişken ve erişim fonksiyonları kullanırım; değişikliği kimin yaptığı kontrol altında olur.

---

<b>S5. (Canlı kodlama) Bir buton kesmesi her basışta bir bayrak kuruyor. Ana döngü her basışı işleyip bayrağı temizliyor. Kodu yaz; olası hataları tartış.</b>

<b>İdeal cevap:</b> İlk akla gelen:

```c
static volatile bool s_pressed;

void EXTI0_IRQHandler(void) { s_pressed = true; }

void loop(void)
{
    if (s_pressed) {
        s_pressed = false;
        handle_press();
    }
}
```

Sorun: `if` ile `s_pressed = false` arasında ikinci bir basış gelirse bayrak tekrar `true` olur ve hemen ardından silinir; <b>bir basış kaybolur</b>. Daha sağlamı, kesmenin sadece artırdığı, ana kodun sadece okuduğu bir sayaçtır:

```c
static volatile uint32_t s_press_count;      /* sadece kesme yazar */

void EXTI0_IRQHandler(void) { s_press_count++; }

void loop(void)
{
    static uint32_t handled;                 /* sadece ana kod yazar */
    uint32_t now = s_press_count;            /* tek, atomik 32 bit okuma */
    while (handled != now) {
        handled++;
        handle_press();
    }
}
```

Her değişkenin tek yazarı var; 32 bitlik okuma atomik. Hiçbir basış kaybolmaz ve kesmeleri kapatmaya gerek kalmaz.

<b>Mülakatçı neyi ölçüyor?</b> Kesme ile ana kod arasındaki veri paylaşımını bütün olarak düşünmeni. Sadece "volatile kullanırım" eksik cevaptır.

---

<b>S6. Kodun debug derlemesi çalışıyor, release derlemesi çalışmıyor. Aklına ilk gelen sebepler neler?</b>

<b>İdeal cevap:</b> (1) Eksik `volatile`: kesmenin veya donanımın değiştirdiği bir değişken ya da register. (2) Tanımsız davranış: işaretli taşma, ilklendirilmemiş yerel değişken, dizi sınırı dışına yazma; optimizasyon bunları farklı sonuçlara dönüştürür ([Bölüm 4](04_data_types.md)). (3) Zamanlama: Optimize kod daha hızlıdır, boş bekleme döngüleri silinmiş olabilir. Teşhis için `-Wall -Wextra` ve `-O2 -g` ile GDB.

---

## 6.14 Kaynakça

- ISO/IEC 9899:2011 (C11), taslak N1570. §6.2.2 (bağlantı), §6.2.4 (saklama süreleri), §6.7.3 (`const`, `volatile`).
- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 4.5 (SysTick).
- Arm, <i>CMSIS-Core</i>: `__I`, `__O`, `__IO` niteleyici makroları.
- Michael Barr, <i>Embedded C Coding Standard (BARR-C:2018)</i>: `volatile` kullanımı, `g_`/`s_` önekleri.
- Nigel Jones, ["Introduction to the volatile keyword"](https://barrgroup.com/), Embedded Systems Programming, 2001.
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions for Would-be Embedded Programmers"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/) (sorular 8–12).
- John Regehr, ["Nine ways to break your systems code using volatile"](https://blog.regehr.org/archives/28).

---

[← Bölüm 5: Bit Düzeyinde İşlemler](05_bitwise_operations.md) · [İçindekiler](README.md) · [Bölüm 7: İşaretçiler ve Fonksiyon İşaretçileri →](07_pointers.md)
