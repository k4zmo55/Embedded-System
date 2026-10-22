<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 6 — `volatile`, `const`, `static`, `extern`: Anahtar Kelimeler ve Bellek

> <b>Bu bölümde:</b>
> - Bir değişkenin Flash'ta mı RAM'de mi, `.text`, `.rodata`, `.data`, `.bss` bölümlerinden hangisinde yaşadığını `nm`, `size` ve `objdump` ile göreceksin.
> - `volatile` olmadan derleyicinin -O2'de bir bekleme döngüsünü sonsuz döngüye çevirdiğini, bir register yazmasını sildiğini gerçek Cortex-M4 koduyla göreceksin.
> - `volatile`'ın üç kullanım yerini ve <b>çözmediği</b> sorunları (atomiklik, sıralama) öğreneceksin.
> - `const`'un Flash'a yerleşimini, işaretçilerle birlikte okunmasını ve `const volatile`'ı çözeceksin.
> - `static`'in üç farklı anlamını, `extern` ile değişken paylaşmayı ve linker'ın "undefined reference", "multiple definition" hatalarını öğreneceksin.
> - SysTick kesmesiyle çalışan bir LED programını önce `volatile`'sız (donuyor), sonra `volatile`'lı (çalışıyor) yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 1](01_introduction.md) — ilk program ve vektör tablosu, [Bölüm 4](04_data_types.md) — tipler, [Bölüm 5](05_bitwise_operations.md) — oku-değiştir-yaz'ın atomik olmaması.

---

## 6.1 Bir Değişken Bellekte Nerede Yaşar?

Masaüstü programlarında değişkenlerin nerede durduğu pek düşünülmez. Mikrodenetleyicide ise iki çok farklı bellek vardır: kalıcı ama yazması zahmetli <b>Flash</b> (1 MB) ve hızlı ama sınırlı, elektrik kesilince silinen <b>SRAM</b> (192 KB). Derleyici her değişkeni ve fonksiyonu bir <b>bölüme</b> (section) koyar, linker bu bölümleri belleğe yerleştirir:

| Bölüm | İçinde ne var? | Nerede? | Örnek |
|---|---|---|---|
| `.text` | Makine kodu (fonksiyonlar) | Flash | `int main(void) { ... }` |
| `.rodata` | Salt okunur veri: `const` global diziler, metin sabitleri | Flash | `const uint8_t table[256]`, `"STM32F407"` |
| `.data` | İlk değeri sıfırdan farklı global ve `static` değişkenler | RAM'de çalışır, ilk değerleri Flash'ta saklanır | `uint32_t boot_count = 7;` |
| `.bss` | İlk değeri olmayan veya 0 olan global ve `static` değişkenler | RAM, açılışta sıfırlanır | `uint32_t error_count;` |
| stack | Fonksiyonların yerel değişkenleri, dönüş adresleri | RAM'in sonundan aşağı büyür | `uint32_t local[4];` |
| heap | `malloc` ile ayrılan bellek | RAM (varsa) | [Bölüm 9](09_memory.md) |

Teori yerine doğrudan bakalım. [`sections.c`](../code/06_keywords/sections/sections.c) farklı türde değişkenler tanımlıyor:

```c
uint32_t        boot_count = 7;              /* .data   : ilk değerli global      */
uint32_t        error_count;                 /* .bss    : ilk değersiz global     */
uint32_t        zero_init = 0;               /* .bss    : 0 ile başlayan global   */
const uint8_t   crc_table[256] = { 1, 2 };   /* .rodata : const dizi (Flash)      */
const char     *banner = "STM32F407";        /* .data   : işaretçi değişken (RAM),
                                                .rodata : gösterdiği metin (Flash) */
static uint16_t file_local = 3;              /* .data   : static global           */

uint32_t next_id(void)                       /* .text   : kod                     */
{
    static uint32_t id;                      /* .bss    : fonksiyon içi static     */
    uint32_t step = 1;                       /* stack (veya register)              */
    id += step;
    return id + file_local;
}
```

Bu programı derleyip linker'ın hangi adresi verdiğine bakıyoruz. Bu bölümden itibaren kodlar, `.data`'yı kopyalayıp `.bss`'i sıfırlayan biraz daha gelişmiş bir startup ve linker script kullanıyor ([`code/06_keywords/common/`](../code/06_keywords/common/)); ikisinin ayrıntısı Bölüm 13'te.

![sections programının boyutu ve nm çıktısı: her sembolün adresi, boyutu ve bölümü](../images/keywords/01_sections.png)

```bash
cd ~/Embedded_System/code/06_keywords/sections
make
make nm
```

`nm` çıktısının ikinci harf sütunu sembolün bölümünü söyler:

| Harf | Bölüm | Bizim örnekte |
|---|---|---|
| `T` / `t` | `.text` (büyük harf: global, küçük harf: dosyaya özel) | `next_id`, `main` |
| `R` / `r` | `.rodata` | `crc_table` |
| `D` / `d` | `.data` | `boot_count`, `banner` |
| `B` / `b` | `.bss` | `error_count`, `zero_init`, `id.0` |

Adreslerden belleği okumak kolay: `0x0800 xxxx` Flash, `0x2000 xxxx` RAM. Birkaç ilginç gözlem:

- `zero_init = 0` açıkça 0 ile ilklendirilmiş olmasına rağmen `.bss`'te. Derleyici 0 değerini Flash'ta saklamaya gerek görmez; `.bss` zaten açılışta sıfırlanır.
- Fonksiyon içindeki `static uint32_t id;` bir global gibi `.bss`'e yerleşti; adı `id.0` oldu (başka fonksiyondaki `id` ile çakışmasın diye). Yani <b>fonksiyon içi `static` değişken stack'te değil, sabit bir RAM adresinde yaşar</b>.
- `banner` (bir işaretçi) `.data`'da, RAM'de; gösterdiği `"STM32F407"` metni ise `.rodata`'da, Flash'ta. `const char *` "gösterilen karakterler const" demektir, işaretçinin kendisi değil ([6.4](#64-const-salt-okunur)).
- `file_local` listede <b>hiç yok</b>. `static` olduğu için başka dosya onu göremez; bu dosyada da hiç değiştirilmiyor. Derleyici bunu fark edip değişkeni tamamen silmiş, yerine doğrudan 3 sabitini kullanmış. `static`, derleyiciye optimizasyon için çok değerli bir bilgi verir ([6.5](#65-static-üç-farklı-anlam)).

### `size` ve bölüm başlıkları

`size` çıktısındaki sütunlar artık anlamlı:

| Sütun | İçerik | Flash'ta yer kaplar mı? | RAM'de yer kaplar mı? |
|---|---|---|---|
| `text` | `.isr_vector` + `.text` + `.rodata` | Evet | Hayır |
| `data` | `.data` | <b>Evet</b> (ilk değerler) | <b>Evet</b> (çalışan kopya) |
| `bss` | `.bss` | Hayır | Evet |

Flash kullanımı = `text + data`, statik RAM kullanımı = `data + bss` (stack ve heap hariç). `.data`'nın iki yerde birden yer kapladığını bölüm başlıkları açıkça gösterir:

![objdump -h çıktısı: .data bölümünün VMA'sı RAM'de (0x2000 0000), LMA'sı Flash'ta (0x0800 0204)](../images/keywords/02_headers.png)

```bash
make headers
```

`.data`'nın <b>VMA</b>'sı (virtual memory address, çalışırken bulunduğu adres) `0x2000 0000`, <b>LMA</b>'sı (load memory address, karta yüklendiği adres) `0x0800 0204`'tür. Program karta yüklenirken ilk değerler Flash'a yazılır; reset'ten sonra startup kodu onları RAM'e kopyalar:

```c
void Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata) {            /* .data: Flash -> RAM */
        *dst++ = *src++;
    }
    for (dst = &_sbss; dst < &_ebss; dst++) {   /* .bss = 0 */
        *dst = 0;
    }
    main();
    ...
}
```

[Bölüm 1](01_introduction.md)'deki en küçük startup bu iki döngüyü içermediği için global değişken kullanmamıştık. C standardı, statik ömürlü bir değişkenin değerinin programın başında hazır olmasını şart koşar ([6.7](#67-kapsam-ömür-ve-bağlantı)); işletim sistemsiz bir sistemde bu vaadi yerine getiren <b>senin startup kodundur</b>.

> [!TIP]
> RAM kıt bir kaynaktır. Değişmeyecek her tabloyu `const` yap: `.data`'dan `.rodata`'ya geçer, RAM kullanımı düşer ve startup'ın kopyalama süresi kısalır. 256 byte'lık `crc_table` `const` olmasaydı 256 byte Flash <b>ve</b> 256 byte RAM harcardı.

---

## 6.2 `volatile`: Derleyiciye "Bu Değer Senin Bilmediğin Yollarla Değişir" Demek

### Derleyicinin hakkı: "as-if" kuralı

C standardı derleyiciye büyük bir serbestlik tanır: Program, <b>gözlemlenebilir davranışı</b> aynı kaldığı sürece istediği gibi dönüştürülebilir ("as-if" kuralı). Optimizasyon yapan bir derleyici bu yüzden:

- Bir değişkeni bir kez okuyup değerini register'da tutar, tekrar tekrar bellekten okumaz.
- Sonucu hiç kullanılmayan hesapları ve "boş" döngüleri siler.
- Art arda iki yazmanın ilkini, ikincisi onu ezeceği için siler.
- Bellek erişimlerinin sırasını değiştirir.

Masaüstü programında bunların hepsi zararsız ve faydalıdır. Ama derleyici sadece <b>kendi gördüğü kodu</b> bilir. Bir değişkeni bir kesme fonksiyonu, bir DMA denetleyicisi veya donanımın kendisi değiştiriyorsa (bir durum register'ı gibi), derleyicinin varsayımları yanlış olur.

<b>`volatile`</b> bu varsayımları kaldırır. C standardı şöyle der:

![C11 standardı 6.7.3p6-7, örnek ve dipnot 134: const nesneyi değiştirmek tanımsızdır; volatile nesneye her erişim soyut makinenin kurallarına göre yapılmalıdır; volatile bellek eşlemeli giriş/çıkış portu veya kesme fonksiyonunun eriştiği nesne için kullanılır](../images/keywords/c11_volatile.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.7.3 paragraf 6–7, örnek 1 ve dipnot 134, s. 122</sub>

- ① `const` bir nesneyi `const` olmayan bir yoldan değiştirmeye çalışmak tanımsız davranıştır ([6.4](#64-const-salt-okunur)).
- ② `volatile` bir nesne "uygulamanın bilmediği yollarla değiştirilebilir"; ona yapılan her erişim kaynak koddaki gibi, <b>tam olarak yazıldığı kadar ve yazıldığı sırada</b> değerlendirilmelidir.
- ③ Standardın kendi örneği: `extern const volatile int real_time_clock;` (sadece okunan ama donanımın sürekli değiştirdiği bir saat).
- ④ Dipnot: `volatile`, <b>bellek eşlemeli bir giriş/çıkış portu</b> veya <b>asenkron bir kesme fonksiyonunun eriştiği nesne</b> için kullanılır; böyle nesnelere yapılan işlemler "optimize edilip atılamaz".

### Dört örnek, gerçek Cortex-M4 kodu

[`volatile_demo.c`](../code/06_keywords/volatile/volatile_demo.c) aynı işi `volatile`'lı ve `volatile`'sız iki sürümle yazıyor; `-O2` ile derleyip karşılaştıralım.

<b>1. Bir bayrağı beklemek.</b> Bir kesmenin veya donanımın 1 yapacağı bayrağı bekleyen döngü:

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

`wait_plain` bayrağı <b>bir kez</b> okuyor; değer 0 ise `b.n 8` komutuyla kendi kendine dallanan bir sonsuz döngüye giriyor. Derleyicinin mantığı kusursuz: döngünün içinde `ready_plain`'i değiştiren hiçbir şey yok, o halde 0 ise sonsuza kadar 0 kalır. Kesmenin bayrağı 1 yapması hiçbir şeyi değiştirmez, çünkü bayrak bir daha okunmaz. `wait_vol` ise her turda `ldr` ile bayrağı bellekten yeniden okuyor.

<b>2. Bir register'a art arda iki yazma.</b> STM32'nin Flash belleğine yazmadan önce kilit, `FLASH_KEYR` register'ına sırayla iki anahtar yazılarak açılır (RM0090 3.6.1):

```c
#define REG_PLAIN  (*(uint32_t *)0x40023C04u)          /* FLASH_KEYR */
#define REG_VOL    (*(volatile uint32_t *)0x40023C04u)

void unlock_plain(void) { REG_PLAIN = 0x45670123u; REG_PLAIN = 0xCDEF89ABu; }
void unlock_vol(void)   { REG_VOL   = 0x45670123u; REG_VOL   = 0xCDEF89ABu; }
```

![unlock_plain'de birinci yazma silinmiş, sadece ikinci kalmış; delay_plain boş fonksiyon olmuş; read_twice_plain tek okuma yapıyor](../images/keywords/04_dead_store.png)

`unlock_plain`'de sadece <b>ikinci</b> `str` kaldı: derleyiciye göre ilk yazma "ölü" bir yazmadır, çünkü hemen üzerine yazılıyor. Kilit hiçbir zaman açılmaz ve Flash'a yazma girişimi bir hata bayrağıyla reddedilir. `volatile`'lı sürüm iki yazmayı da sırasıyla yapıyor.

<b>3. Boş bekleme döngüsü.</b> `delay_plain` tamamen silindi: geriye sadece `bx lr` (fonksiyondan dön) kaldı. [Bölüm 1](01_introduction.md)'deki `delay()` fonksiyonunun parametresini bu yüzden `volatile` yapmıştık. (Zamanlama için doğru araç SysTick ve zamanlayıcılardır; bu bölümün mini projesi bunun ilk örneği.)

<b>4. Bir durum register'ını iki kez okumak.</b> `read_twice_plain` register'ı bir kez okuyup sonucu ikiyle çarpıyor (`lsls r0, r0, #1`). Donanım register'larında <b>her okumanın bir anlamı vardır</b>: bir sonraki okumada değer değişmiş olabilir ve bazı register'larda okumanın kendisi bir etki yaratır (USART'ın `SR`'den sonra `DR`'yi okuyarak bayrak temizleme sırası, Bölüm 22). `volatile`'lı sürüm iki ayrı `ldr` yapıyor.

> [!NOTE]
> `-O0` ile derlediğinde dört örneğin hepsi `volatile`'sız da "doğru" çalışır, çünkü optimizasyon yapılmaz. Bu, `volatile` hatalarının en sinsi yanıdır: debug derlemede (`-O0`) her şey çalışır, release derlemede (`-O2`) cihaz kilitlenir. `make O=0` ile kendin dene.

---

## 6.3 `volatile` Ne Zaman Kullanılır, Neyi Çözmez?

### Üç kullanım yeri

| Durum | Neden? | Örnek |
|---|---|---|
| <b>Donanım register'ları</b> | Değeri donanım değiştirir; yazmaların ve okumaların her birinin bir etkisi vardır | `#define GPIOD_ODR (*(volatile uint32_t *)0x40020C14u)` |
| <b>Kesme ile ana kod arasında paylaşılan değişkenler</b> | Kesme, derleyicinin "görmediği" bir anda değeri değiştirir | `static volatile uint32_t g_ticks;` |
| <b>Birden fazla görev (RTOS) veya DMA ile paylaşılan bellek</b> | Başka bir yürütme bağlamı veya bus master değeri değiştirir | DMA'nın doldurduğu tampon, görevler arası bayrak (Bölüm 28 ve 32) |

Bir de daha nadir bir kullanım: `setjmp`/`longjmp` arasında değeri korunması gereken yerel değişkenler.

### `volatile` ile işaretçiler

`volatile` (ve `const`) bir bildirimde nerede durduğuna göre farklı şeyi niteler. Kural: <b>bildirimi sağdan sola oku</b>, niteleyici solundaki şeyi (en solda ise sağındaki tipi) niteler.

| Bildirim | Sağdan sola okuma | Ne zaman? |
|---|---|---|
| `volatile uint32_t *p;` | p, volatile uint32_t'ye işaretçi | Register'ı gösteren işaretçi: <b>en sık kullanılan</b> |
| `uint32_t *volatile p;` | p, uint32_t'ye volatile işaretçi | İşaretçinin kendisini bir kesme değiştiriyorsa (ör. ISR'ın güncellediği tampon işaretçisi) |
| `volatile uint32_t *volatile p;` | p, volatile uint32_t'ye volatile işaretçi | İkisi birden |
| `volatile uint32_t *const p = ...;` | p, volatile uint32_t'ye const işaretçi | Sabit adresteki bir register: işaretçi değişmez, gösterdiği değer değişir |

[Bölüm 1](01_introduction.md)'den beri kullandığımız makronun anlamı artık tam olarak okunabilir:

```c
#define GPIOD_ODR   (*(volatile uint32_t *)0x40020C14u)
```

| Parça | Anlamı |
|---|---|
| `0x40020C14u` | Register'ın adresi, işaretsiz bir tamsayı |
| `(volatile uint32_t *)` | Bu sayıyı "volatile uint32_t'ye işaretçi" tipine çevir |
| `*( ... )` | O adresteki değeri al: okunabilir ve yazılabilir bir nesne ([Bölüm 7](07_pointers.md)) |

### `volatile` atomiklik sağlamaz

[5.6](05_bitwise_operations.md#56-okudeğiştiryaz-atomik-değildir)'da gördüğümüz yarış durumu `volatile` ile düzelmez. `volatile`'ın garantisi şudur: her erişim <b>yapılır</b> ve kaynak koddaki sıradadır. Ama `g_counter++` yine üç komuttur (oku, artır, yaz) ve arasına kesme girebilir:

```c
static volatile uint32_t g_counter;

void TIM2_IRQHandler(void) { g_counter++; }   /* kesme */
void main_loop(void)       { g_counter++; }   /* ana kod: oku-artır-yaz, kesilebilir */
```

Ana kod `g_counter`'ı okuduktan sonra kesme gelir ve onu artırırsa, ana kod eski değerin bir fazlasını yazar; kesmenin artırması kaybolur. Çözüm: kritik bölge (kesmeleri kısa süre kapatmak), `LDREX/STREX` ile atomik işlem, C11 `_Atomic` ([6.8](#68-kısaca-register-restrict-inline-_atomic)) veya tasarımı "her değişkene tek bir yer yazar" kuralıyla yapmak.

Daha da sinsi bir durum: 32 bitlik işlemcide 64 bitlik bir değişkeni okumak <b>tek bir işlem değildir</b>. Bu durum [Lab 5.4](#613-uygulamalı-lab-ve-kodlama-soruları)'te gerçek derleyici çıktısıyla inceleniyor.

### `volatile` sıralamayı da tam garanti etmez

`volatile` erişimler kendi aralarında yeniden sıralanmaz. Ama derleyici <b>volatile olmayan</b> erişimleri volatile olanların önüne veya arkasına taşıyabilir. Tipik hata, bir DMA tamponunu doldurup DMA'yı başlatan koddur:

```c
uint8_t buf[64];                     /* volatile değil */
fill(buf);                           /* tampona yaz */
DMA_S0CR |= DMA_SxCR_EN;             /* volatile: DMA'yı başlat */
```

Derleyici `buf`'a yazmaları `EN` bitinin yazılmasından sonraya taşıyabilir (veya bir kısmını register'da bekletebilir); DMA eksik veriyi gönderir. Çözüm bir <b>bellek bariyeri</b>dir: derleyici için `__asm__ volatile("" ::: "memory")`, işlemci ve bus için `DMB`/`DSB` komutları (CMSIS'te `__DMB()`, `__DSB()`). Ayrıntısı Bölüm 16 ve 28'de.

> [!IMPORTANT]
> Mülakat cümlesi: <b>"`volatile` görünürlük (visibility) sağlar, atomiklik (atomicity) ve sıralama (ordering) sağlamaz."</b> Derleyiciye "bu değişkeni önbelleğe alma, her erişimi yap" der; eşzamanlı erişimi güvenli hale getirmez.

### Her şeyi `volatile` yapmak çözüm değildir

`volatile`, derleyicinin optimizasyonlarını o değişken için kapatır; gereksiz yere kullanmak kodu yavaşlatır ve büyütür. Mini projede `volatile`'lı program 308, `volatile`'sız program 264 byte çıkacak. Bir kural olarak: `volatile`'ı sadece derleyicinin bilmediği bir değiştiricisi olan nesnelere koy, kesme ile paylaşılan değişkeni ise fonksiyon içinde yerel bir kopyaya alıp onunla çalış ([Lab 5.3](#613-uygulamalı-lab-ve-kodlama-soruları)).

---

## 6.4 `const`: Salt Okunur

`const` "bu nesneyi değiştirmeyeceğim" sözüdür. İki faydası vardır: derleyici yanlışlıkla değiştirme girişimini derleme anında yakalar ve statik ömürlü `const` nesneler <b>Flash'a</b> yerleştirilir.

### Flash'a yerleşim

```c
const uint8_t crc_table[256] = { ... };   /* .rodata, Flash, 0 byte RAM          */
uint8_t       crc_table[256] = { ... };   /* .data, 256 byte Flash + 256 byte RAM */
```

Konfigürasyon tabloları, font bitmap'leri, sinüs tabloları, metinler... hepsi `const` olmalı. [6.1](#61-bir-değişken-bellekte-nerede-yaşar)'deki `nm` çıktısında `crc_table`'ın `0x0800 0104` adresinde, Flash'ta olduğunu gördük.

> [!WARNING]
> `const` bir nesneyi işaretçi dönüşümüyle (`*(uint8_t *)&crc_table[0] = 5;`) değiştirmeye çalışmak tanımsız davranıştır ([6.2](#62-volatile-derleyiciye-bu-değer-senin-bilmediğin-yollarla-değişir-demek)'deki alıntıda ①). Bilgisayarda bu genellikle "segmentation fault" ile biter; Cortex-M4'te Flash'a sıradan bir `STR` komutuyla yazmak sessizce etkisiz kalır veya bir BusFault üretir (Bölüm 29). Aynı durum metin sabitleri için de geçerlidir: `char *s = "abc"; s[0] = 'x';` tanımsızdır; `const char *s` yaz.

### `const` ile işaretçiler

[6.3](#63-volatile-ne-zaman-kullanılır-neyi-çözmez)'teki sağdan sola okuma kuralı `const` için de geçerli:

| Bildirim | Okuma | İşaretçiyi değiştirebilir miyim? | Gösterilen değeri değiştirebilir miyim? |
|---|---|---|---|
| `const uint32_t *p` | const uint32_t'ye işaretçi | Evet | Hayır |
| `uint32_t const *p` | (aynısı) | Evet | Hayır |
| `uint32_t *const p` | uint32_t'ye const işaretçi | Hayır | Evet |
| `const uint32_t *const p` | const uint32_t'ye const işaretçi | Hayır | Hayır |

En sık kullanılan biçim fonksiyon parametrelerindedir: `void uart_send(const uint8_t *data, size_t len);` imzası, fonksiyonun tamponu değiştirmeyeceğini hem okura hem derleyiciye söyler. Bu yüzden `const` bir dizi de güvenle verilebilir. Buna <b>const-correctness</b> denir ve iyi bir sürücü API'sinin işaretidir.

Hangi satırın derlenmeyeceğini [Lab 5.2](#613-uygulamalı-lab-ve-kodlama-soruları)'de derleyicinin hata mesajlarıyla göreceksin.

### `const volatile`: Çelişki değil

İkisi bir arada kullanılabilir mi? Evet; anlamları farklı eksenlerdedir:

- `const`: <b>Benim kodum</b> bu nesneyi değiştirmeyecek.
- `volatile`: <b>Başka biri</b> (donanım) bu nesneyi değiştirebilir.

Salt okunur bir donanım register'ı tam olarak budur. Örneğin `USART_SR`'nin `TXE` biti `r` (salt okunur) erişim tipindedir ([3.5](03_reading_datasheets.md#35-register-açıklamasını-okumak)), ama değeri donanım tarafından sürekli değişir:

```c
volatile const uint32_t *const USART2_SR = (volatile const uint32_t *)0x40004400u;

while ((*USART2_SR & (1u << 7)) == 0u) { }   /* TXE'yi bekle: her turda okunur */
*USART2_SR = 0;                              /* derleme hatası: salt okunur */
```

[6.2](#62-volatile-derleyiciye-bu-değer-senin-bilmediğin-yollarla-değişir-demek)'teki C11 örneği de aynı fikirdir: `extern const volatile int real_time_clock;`. CMSIS başlıkları bunun için `__I` (`volatile const`), `__O` (`volatile`, sadece yazılır), `__IO` (`volatile`) makrolarını tanımlar; [Bölüm 8](08_structs.md)'de kendi başlığımızda kullanacağız.

### `const` C'de "sabit ifade" değildir

C'de (C++'ın aksine) `const int N = 10;` bir <b>derleme anı sabiti</b> sayılmaz: statik ömürlü bir dizinin boyutu, `case` etiketi veya bit-field genişliği olarak kullanılamaz. Bunlar için `#define`, `enum` veya C23'teki `constexpr` kullanılır:

| Yöntem | Tip denetimi | Hata ayıklayıcıda görünür mü? | Dizi boyutu olabilir mi? | Bellek |
|---|---|---|---|---|
| `#define N 10` | Yok (metin değiştirme) | Hayır | Evet | Yok |
| `enum { N = 10 };` | `int` | Evet | Evet | Yok |
| `static const int N = 10;` | Var | Evet | Hayır (C'de) | Optimizasyonla genellikle yok |

---

## 6.5 `static`: Üç Farklı Anlam

`static` C'nin en çok anlam yüklenmiş anahtar kelimesidir. Nerede kullanıldığına göre üç farklı iş yapar:

| Nerede? | Anlamı | Ne değişir? |
|---|---|---|
| <b>Fonksiyon içindeki değişken</b> | Statik saklama süresi | Değişken stack'te değil `.data`/`.bss`'te yaşar; değeri çağrılar arasında korunur; <b>ilk değeri programın başında bir kez</b> verilir |
| <b>Dosya kapsamındaki değişken</b> | İç bağlantı (internal linkage) | Değişken sadece bu `.c` dosyasından görülebilir; başka dosyalardaki aynı adlı değişkenlerle çakışmaz |
| <b>Fonksiyon</b> | İç bağlantı | Fonksiyon sadece bu dosyadan çağrılabilir |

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

`static uint32_t id = 0;` satırı fonksiyon her çağrıldığında çalışmaz: `id` programın başında startup tarafından ilklendirilir ([6.1](#61-bir-değişken-bellekte-nerede-yaşar)'de `.bss`'te `id.0` olarak görmüştük). Fonksiyon içi `static` değişkenler, durumunu hatırlaması gereken fonksiyonlar için kullanılır: bir debounce sayacı, bir durum makinesinin durumu, ilk çağrıyı algılayan bir bayrak.

> [!WARNING]
> Fonksiyon içi `static` değişken kullanan bir fonksiyon <b>yeniden girilebilir (reentrant) değildir</b>: Hem ana koddan hem bir kesmeden (veya iki RTOS görevinden) çağrılırsa ikisi aynı değişkeni paylaşır ve birbirinin durumunu bozar. Bölüm 33'te bu konuya geri döneceğiz.

### Dosya kapsamında `static`: Kapsülleme

C'de sınıf veya `private` yoktur; bir modülün iç durumunu gizlemenin yolu `static`'tir. Bir sürücünün bütün iç değişkenleri ve yardımcı fonksiyonları `static` olmalı, dışarıya sadece başlık dosyasındaki arayüz açılmalıdır. Bu kuralın üç faydası var:

1. <b>Ad çakışması olmaz:</b> `uart.c` ve `spi.c` dosyalarında ikisi de `static uint8_t s_buffer[64];` tanımlayabilir.
2. <b>Değişikliği kim yapıyor?</b> sorusunun cevabı tek dosyadadır; hata ayıklama kolaylaşır.
3. <b>Derleyici daha iyi optimize eder:</b> [6.1](#61-bir-değişken-bellekte-nerede-yaşar)'deki `file_local` gibi hiç değişmeyen `static` değişkenler sabitlere dönüşür, tek yerden çağrılan `static` fonksiyonlar çağıranın içine gömülür (inline).

Bu kitabın kod stili (BARR-C ile uyumlu): dosyaya özel değişkenler `s_` önekiyle (`s_peak`), global değişkenler `g_` önekiyle (`g_event_count`) adlandırılır; global değişkenlerden mümkün olduğunca kaçınılır.

---

## 6.6 `extern` ve Bağlantı: Birden Fazla Dosyada Çalışmak

Gerçek projeler onlarca `.c` dosyasından oluşur. Her dosya ayrı ayrı derlenir (bir "çeviri birimi", translation unit) ve linker bunları birleştirir (Bölüm 12). Bir dosyadaki değişkeni başka bir dosyada kullanmak için iki kavramı ayırt etmek gerekir:

| | Tanım (definition) | Bildirim (declaration) |
|---|---|---|
| Ne yapar? | Nesneyi <b>oluşturur</b>, bellek ayırır | Derleyiciye nesnenin <b>var olduğunu ve tipini</b> söyler |
| Kaç tane olabilir? | Programda <b>tam bir tane</b> | İstediğin kadar |
| Nerede? | Tek bir `.c` dosyasında | Başlık dosyasında |
| Değişken | `uint32_t g_event_count;` | `extern uint32_t g_event_count;` |
| Fonksiyon | `void counter_add(uint32_t n) { ... }` | `void counter_add(uint32_t n);` |

Doğru düzen ([`code/06_keywords/linkage/`](../code/06_keywords/linkage/)):

```c
/* counter.h — arayüz: sadece bildirimler */
extern uint32_t g_event_count;
void     counter_add(uint32_t n);
uint32_t counter_peak(void);

/* counter.c — gerçekleştirim: tanımlar */
#include "counter.h"
uint32_t g_event_count;               /* TANIM: bellek burada ayrılır */
static uint32_t s_peak;               /* dosyaya özel */
static void update_peak(uint32_t n) { ... }

/* main.c — kullanan */
#include "counter.h"
uint32_t total = g_event_count;       /* extern bildirim sayesinde erişilebilir */
```

### Linker'ın gözünden

`nm`, her sembolün bağlantı türünü büyük/küçük harfle gösterir:

![nm çıktısı: global semboller büyük, static semboller küçük harfli; başka dosyanın static değişkenine erişim "undefined reference", başlıkta tanım "multiple definition" hatası veriyor](../images/keywords/07_linkage.png)

```bash
cd ~/Embedded_System/code/06_keywords/linkage
make nm
make try_private
make bad
```

İki tipik linker hatası:

<b>"undefined reference to 's_peak'"</b>: `main.c`, `extern uint32_t s_peak;` bildirimiyle `counter.c`'deki `static` değişkene ulaşmaya çalıştı. Derleyici bildirimi kabul etti (bir sorun göremez), ama linker dış bağlantılı bir `s_peak` bulamadı: `static` değişkenler linker'a "görünmez". Aynı hata, bir fonksiyonu bildirip tanımını içeren `.c` dosyasını derlemeye eklemeyi unuttuğunda da çıkar.

<b>"multiple definition of 'g_mode'"</b>: `bad/config.h` başlığı bir değişken <b>tanımı</b> içeriyor (`uint8_t g_mode;`). İki `.c` dosyası bu başlığı include edince iki tanım oluşuyor:

```c
/* config.h — YANLIŞ */
uint8_t g_mode;            /* her include eden dosyada bir tanım */

/* config.h — DOĞRU */
extern uint8_t g_mode;     /* bildirim; tanımı tek bir .c dosyasında: uint8_t g_mode; */
```

> [!NOTE]
> GCC 10'dan önce, ilk değeri olmayan global tanımlar varsayılan olarak "common" sembol sayılır ve linker bunları sessizce birleştirirdi; yukarıdaki hatalı başlık eski derleyicilerde hata vermeden çalışırdı. GCC 10 ile varsayılan `-fno-common` oldu ve bu hata görünür hale geldi. Eski bir proje yeni derleyiciyle "multiple definition" hataları veriyorsa sebebi budur. Çözümü `-fcommon` bayrağı değil, başlıkları düzeltmektir.

### `extern` fonksiyonlarda

Fonksiyonlar varsayılan olarak dış bağlantılıdır; `extern void f(void);` ile `void f(void);` aynı şeydir. Fonksiyon bildirimlerinde `extern` yazmak gereksizdir ama bazı kod standartları okunurluk için ister.

---

## 6.7 Kapsam, Ömür ve Bağlantı

Bir değişkenin üç ayrı özelliği vardır ve bu üçü sık karıştırılır:

- <b>Kapsam</b> (scope): Kaynak kodda adının <b>nereden görülebildiği</b> (blok, dosya, fonksiyon prototipi).
- <b>Ömür</b> (storage duration): Belleğin <b>ne zamandan ne zamana</b> ayrıldığı (statik, otomatik, ayrılmış, thread).
- <b>Bağlantı</b> (linkage): Aynı adın farklı dosyalarda <b>aynı nesneyi gösterip göstermediği</b> (dış, iç, yok).

Standardın ömür tanımları:

![C11 standardı 6.2.4p3, p5-6: static ile veya dosya kapsamında bildirilen nesnenin ömrü bütün programdır ve ilk değeri programın başında bir kez verilir; blok içindeki nesnenin ömrü bloğun sonuna kadardır ve ilk değeri belirsizdir](../images/keywords/c11_storage.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.2.4 paragraf 3, 5–6, s. 38</sub>

- ① <b>Statik ömür</b>: Programın tamamı boyunca yaşar; ilk değeri "programın başlangıcından önce" bir kez verilir. Bunu yapan startup kodudur.
- ② <b>Otomatik ömür</b>: Bloğa girişten çıkışa kadar yaşar; ilk değeri verilmemişse <b>belirsizdir</b> (indeterminate). Yerel bir değişkeni ilklendirmeden okumak, stack'te o adreste daha önce ne kaldıysa onu okumak demektir.

Bağlantı türleri:

![C11 standardı 6.2.2p1-3: üç bağlantı türü (dış, iç, yok); dosya kapsamında static ile bildirilen tanımlayıcı iç bağlantılıdır](../images/keywords/c11_linkage.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.2.2 paragraf 1–3, s. 36</sub>

Bütün kombinasyonlar tek tabloda:

| Bildirim | Kapsam | Ömür | Bağlantı | Bölüm | İlk değeri yoksa |
|---|---|---|---|---|---|
| Dosya kapsamında `uint32_t x;` | Dosya | Statik | Dış | `.bss` | 0 |
| Dosya kapsamında `uint32_t x = 5;` | Dosya | Statik | Dış | `.data` | — |
| Dosya kapsamında `static uint32_t x;` | Dosya | Statik | İç | `.bss` | 0 |
| Dosya kapsamında `extern uint32_t x;` | Dosya | (tanım başka yerde) | Dış | — | — |
| Fonksiyon içinde `uint32_t x;` | Blok | Otomatik | Yok | stack / register | <b>Belirsiz</b> |
| Fonksiyon içinde `static uint32_t x;` | Blok | Statik | Yok | `.bss` | 0 |
| Fonksiyon içinde `extern uint32_t x;` | Blok | (tanım başka yerde) | Dış | — | — |
| Dosya kapsamında `const uint8_t t[] = {...};` | Dosya | Statik | Dış | `.rodata` | — |
| Fonksiyon parametresi | Blok | Otomatik | Yok | register (R0–R3) / stack | — |

---

## 6.8 Kısaca: `register`, `restrict`, `inline`, `_Atomic`

| Anahtar kelime | Anlamı | Gömülüde |
|---|---|---|
| `register` | "Bu değişkeni register'da tut" önerisi; adresi alınamaz | Modern derleyiciler yok sayar; kullanma (C++17'de kaldırıldı) |
| `restrict` (C99) | Bu işaretçinin gösterdiği belleğe başka bir işaretçiden erişilmeyecek sözü | DSP ve `memcpy` gibi fonksiyonlarda derleyicinin daha agresif optimize etmesini sağlar. Söz tutulmazsa tanımsız davranış. `memcpy`'nin parametreleri `restrict`'tir; çakışan bölgeler için `memmove` gerekir ([Bölüm 7](07_pointers.md)). |
| `inline` (C99) | Fonksiyonun çağrı yerine gömülmesi önerisi | Başlıklarda `static inline` olarak kullanılır; makrolara tip denetimli alternatif ([Bölüm 10](10_preprocessor.md)) |
| `_Atomic` (C11) | Atomik nesne: işlemleri kesintisiz yapılır | Cortex-M3/M4'te 32 bitlik işlemler `LDREX/STREX` ile yapılır; 64 bit ve Cortex-M0'da kütüphane çağrısı gerekir. `<stdatomic.h>`. Bölüm 32. |

---

## 6.9 Özet

- Bölümler: kod `.text`, `const` veri `.rodata` (ikisi Flash'ta), ilk değerli global/static `.data` (RAM, ilk değerleri Flash'ta), ilk değersiz `.bss` (RAM, sıfırlanır), yereller stack'te. `.data`'yı kopyalayıp `.bss`'i sıfırlayan startup kodudur.
- `volatile`: Her erişim kaynak koddaki gibi yapılır. Olmazsa derleyici okumaları birleştirir, ölü yazmaları ve boş döngüleri siler; bekleme döngüsü sonsuz döngüye dönüşebilir. Hatalar `-O0`'da görünmez, `-O2`'de ortaya çıkar.
- Kullanım yerleri: donanım register'ları, ISR ile paylaşılan değişkenler, görevler/DMA ile paylaşılan bellek. `volatile` atomiklik ve tam sıralama sağlamaz.
- `const`: Derleme anı koruması ve Flash'a yerleşim. İşaretçili bildirimleri sağdan sola oku. `const volatile` = salt okunur donanım register'ı.
- `static`: fonksiyon içinde kalıcı (statik ömürlü) değişken; dosya kapsamında ve fonksiyonlarda iç bağlantı (gizleme).
- Başlıkta bildirim (`extern`), tek bir `.c` dosyasında tanım. "undefined reference" tanımın bulunamadığını, "multiple definition" iki tanımı gösterir.

| Akılda kalsın | |
|---|---|
| Register makrosu | `(*(volatile uint32_t *)ADRES)` |
| ISR ile paylaşılan sayaç | `static volatile uint32_t g_ticks;` |
| Salt okunur register | `volatile const uint32_t *const SR` |
| Flash'ta tablo | `static const uint8_t table[] = {...};` |
| Paylaşılan global | başlıkta `extern T x;`, bir `.c`'de `T x;` |
| Flash kullanımı | `text + data` |
| Statik RAM kullanımı | `data + bss` |

---

## 6.10 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Debug (`-O0`) derlemede çalışan program release (`-O2`) derlemede donuyor | ISR veya donanımın değiştirdiği değişken `volatile` değil | Paylaşılan değişkenleri `volatile` yap; register erişimlerinde `volatile` işaretçi kullan |
| Bekleme (`delay`) fonksiyonu hiç beklemiyor | Boş döngü optimizasyonla silindi | Sayaç `volatile` veya doğru araç: SysTick/timer |
| Bir kilit açma veya komut dizisi çalışmıyor | Art arda yazmaların ilki silindi (register `volatile` değil) | Register'a `volatile` ile eriş |
| Sayaç ara sıra bir değer kaybediyor | `volatile` değişkende oku-değiştir-yaz yarışı | Kritik bölge, tek yazar veya `_Atomic` |
| 64 bitlik zaman damgası ara sıra büyük sıçrama yapıyor | 32 bitlik çekirdekte 64 bitlik okuma iki parça | Tekrar okuma veya kritik bölge ([Lab 5.4](#613-uygulamalı-lab-ve-kodlama-soruları)) |
| Global değişken açılışta rastgele değerli | Startup `.data`'yı kopyalamıyor veya `.bss`'i sıfırlamıyor | Startup kodunu kontrol et (Bölüm 13) |
| RAM yetmiyor, `.data` büyük | Değişmeyen tablolar `const` değil | Tabloları `const` yap: `.rodata`'ya geçer |
| `multiple definition of 'x'` | Başlıkta değişken tanımı | Başlıkta `extern`, tanım tek `.c`'de |
| `undefined reference to 'x'` | Tanım yok, `static` değişkene erişim veya `.c` dosyası derlemeye eklenmemiş | Tanımı ve bağlantıyı kontrol et; Makefile'daki kaynak listesini kontrol et |
| Eski proje yeni GCC'de link hatası veriyor | GCC 10+ varsayılan `-fno-common` | Başlıklardaki tanımları `extern` bildirime çevir |

---

## 6.11 Mini Proje

### Gereksinim

SysTick kesmesi her 1 ms'de bir sayacı artırsın. Ana döngü bu sayaca bakarak yarım saniyede bir yeşil ve kırmızı LED'i dönüşümlü yaksın. Aynı programı sayaç `volatile` olmadan da derle ve farkı hem kartta hem derleyici çıktısında göster.

### Belgeden: SysTick

SysTick, Cortex-M çekirdeğinin içindeki 24 bitlik, aşağı sayan bir zamanlayıcıdır; register'ları çekirdek çevre birimi olduğu için PM0214'dadır ([3.8](03_reading_datasheets.md#38-programming-manual-çekirdek-çevre-birimleri)). Ayrıntısı Bölüm 19'da; burada sadece üç register yeterli:

![PM0214 STK_CTRL: CLKSOURCE, TICKINT ve ENABLE bitleri işaretli](../images/keywords/pm_stk_ctrl.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.5.1 "SysTick control and status register (STK_CTRL)", s. 247</sub>

① `CTRL`'nin üç biti: `CLKSOURCE` = 1 işlemci saati (AHB), `TICKINT` = 1 sıfıra ulaşınca kesme üret, `ENABLE` = 1 sayacı başlat.

![PM0214 STK_LOAD: RELOAD alanı ve N çevrimlik periyot için RELOAD = N − 1 kuralı vurgulu](../images/keywords/pm_stk_load.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.5.2 "SysTick reload value register (STK_LOAD)", s. 248</sub>

N saat çevriminde bir kesme için `RELOAD = N − 1`. Reset sonrası işlemci 16 MHz HSI ile çalıştığı için 1 ms = 16 000 çevrim, `RELOAD = 15 999`.

Kesme fonksiyonunun adı `SysTick_Handler`'dır; startup kodundaki vektör tablosunun 15. girişi bu adı gösterir. Startup'ta bu ad `weak` olarak `Default_Handler`'a bağlı; bizim yazdığımız aynı adlı fonksiyon onun yerini alır ([Bölüm 2](02_build_system.md) ve [Bölüm 10](10_preprocessor.md)).

### Kod

Bölümün kodu: [`code/06_keywords/systick_blink/main.c`](../code/06_keywords/systick_blink/main.c).

```c
#ifdef NO_VOLATILE
static uint32_t g_ticks;                    /* HATALI: derleyici değişmez sanar */
#else
static volatile uint32_t g_ticks;           /* ISR tarafından değiştiriliyor */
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
    STK_LOAD = HSI_HZ / 1000u - 1u;          /* 15999: 0'a kadar sayınca 16000 çevrim */
    STK_VAL  = 0u;                           /* sayacı sıfırla */
    STK_CTRL = STK_CTRL_CLKSOURCE | STK_CTRL_TICKINT | STK_CTRL_ENABLE;
}

int main(void)
{
    /* GPIOD saati, PD12 ve PD14 çıkış ... */
    GPIOD_BSRR = (1u << LED_GREEN);          /* yeşil yanık, kırmızı sönük başla */
    systick_init_1ms();

    for (;;) {
        wait_ms(500);
        GPIOD_BSRR = (1u << (LED_GREEN + 16)) | (1u << LED_RED);
        wait_ms(500);
        GPIOD_BSRR = (1u << LED_GREEN) | (1u << (LED_RED + 16));
    }
}
```

Dikkat edilecek noktalar:

- `g_ticks` `static`: başka dosya ona doğrudan dokunamaz. `volatile`: ana kod onu her turda bellekten okumak zorunda.
- LED'ler `BSRR` ile sürülüyor ([5.6](05_bitwise_operations.md#56-okudeğiştiryaz-atomik-değildir)); oku-değiştir-yaz yok.
- `(g_ticks - start) < ms` karşılaştırması, sayaç 2<sup>32</sup>'de sarsa bile doğru çalışır; çünkü işaretsiz çıkarma modülo 2<sup>32</sup>'dir ([Bölüm 4](04_data_types.md), 3.3). Bölüm 18'de ayrıntısıyla.
- `g_ticks` 32 bit olduğu için Cortex-M4'te tek `LDR` ile okunur; okuma atomiktir.

### Derleme ve karşılaştırma

![make ile blink_ok ve blink_bug programlarının derlenmesi ve boyutları](../images/keywords/05_blink_build.png)

```bash
cd ~/Embedded_System/code/06_keywords/systick_blink
make
make lst
```

`volatile`'sız program 44 byte daha küçük. Nedenini `wait_ms` fonksiyonunda görüyoruz (derleyici fonksiyonu `ms = 500` için özelleştirip adını `wait_ms.constprop.0` yapmış):

![blink_ok'ta wait_ms her turda g_ticks'i okuyor; blink_bug'da wait_ms tek bir b.n komutuyla kendine dallanan sonsuz döngü](../images/keywords/06_blink_wait.png)

- `blink_ok`: `start` için bir kez, döngüde her turda bir kez `g_ticks` okunuyor; fark 500'den küçükse (`bcc.n`) tekrar.
- `blink_bug`: fonksiyonun tamamı <b>tek komut</b>: `b.n 8000040`, yani kendi adresine dallan. Derleyici "döngüde `g_ticks`'i değiştiren bir şey yok; o halde `g_ticks - start` her zaman 0'dır ve 0 < 500 her zaman doğrudur" diye düşündü. `g_ticks`'i okumaya bile gerek görmedi.

### Kartta test

```bash
make flash P=blink_ok
make flash P=blink_bug
```

- `blink_ok`: Yeşil ve kırmızı LED yarım saniyede bir yer değiştirir.
- `blink_bug`: <b>Yeşil LED yanar ve öyle kalır.</b> Program ilk `wait_ms(500)` çağrısında takılır.

İlginç olan şu: `blink_bug` takılıyken SysTick kesmesi <b>çalışmaya devam eder</b>. GDB ile bağlanıp (`make debug` benzeri bir hedefle veya Bölüm 35'teki yöntemle) `print g_ticks` komutunu birkaç saniye arayla çalıştırırsan değerin arttığını görürsün. Sayaç artıyor, ama ana kod ona bakmıyor. Bu deney "`volatile`'ı unuttum" hatasının kartta nasıl göründüğünü bir kez görmen için tasarlandı: belirti genellikle "program donuyor" veya "bir yerde takılıyor"dur ve kesme fonksiyonu kusursuz çalışıyormuş gibi görünür.

<b>Genişletme:</b> `g_ticks`'i `volatile` bırak ama `wait_ms`'te `g_ticks`'i yerel bir değişkene <b>bir kez</b> kopyalayıp döngüde o kopyayı karşılaştır. Ne olur? Neden?

---

## 6.12 Teorik Değerlendirme Soruları

1. `.data` ve `.bss` arasındaki fark nedir? `uint32_t x = 0;` hangisine gider? Neden `.bss` Flash'ta yer kaplamaz?
2. `size` çıktısında `text = 1200, data = 40, bss = 300` ise Flash ve statik RAM kullanımı ne kadardır?
3. Bir fonksiyon içindeki `static uint32_t n = 5;` satırı fonksiyon her çağrıldığında çalışır mı? `n` bellekte nerededir?
4. Derleyici `while (flag == 0) {}` döngüsünü (flag `volatile` değil) nasıl dönüştürebilir? Hangi kural buna izin verir?
5. `volatile`'ın üç tipik kullanım yerini say.
6. `volatile` bir değişkende `x++` atomik midir? Neden?
7. `volatile uint32_t *p`, `uint32_t *volatile p` ve `volatile uint32_t *const p` arasındaki fark nedir?
8. `const volatile` bir değişken mantıklı mıdır? Bir örnek ver.
9. `const char *s = "abc";` ile `char s[] = "abc";` bellekte nasıl farklılaşır?
10. Dosya kapsamındaki `static` ile fonksiyon içindeki `static` arasındaki fark nedir?
11. `extern` neden başlık dosyasında, tanım neden `.c` dosyasında olur? Başlıkta tanım olursa ne olur?
12. "undefined reference" ve "multiple definition" hataları derleyiciden mi linker'dan mı gelir? Birer sebep yaz.
13. Yerel (otomatik) bir değişken ilk değer verilmeden okunursa ne olur? Global bir değişken için durum nedir?

### Cevap Anahtarı

1. `.data` ilk değeri sıfırdan farklı statik değişkenleri tutar: ilk değerler Flash'ta saklanır, açılışta RAM'e kopyalanır. `.bss` ilk değeri olmayan veya 0 olanları tutar; açılışta sıfırlanır. `x = 0` `.bss`'e gider. Bütün değerler 0 olduğu için Flash'ta saklanacak bir şey yoktur; startup sadece başlangıç ve bitiş adresini bilip alanı sıfırlar.
2. Flash = text + data = 1240 byte. Statik RAM = data + bss = 340 byte (stack ve heap hariç).
3. Hayır. `n` statik ömürlüdür; ilk değeri programın başında bir kez verilir (startup `.data`'yı kopyalarken). `.data`'dadır, stack'te değil.
4. Bayrağı bir kez okuyup sonsuz döngüye çevirebilir (veya döngüyü tamamen kaldırıp bayrak 0 ise sonsuza dek bekleyebilir). "As-if" kuralı: döngüde bayrağı değiştiren bir şey olmadığı için gözlemlenebilir davranış aynıdır (derleyicinin bildiği kadarıyla).
5. Donanım register'ları; kesme ile ana kod arasında paylaşılan değişkenler; görevler (RTOS) veya DMA ile paylaşılan bellek.
6. Hayır. `x++` oku-artır-yaz dizisidir (üç komut); `volatile` her erişimin yapılmasını garanti eder ama araya kesme girmesini engellemez.
7. Birincisi: gösterilen değer volatile (register'a işaretçi). İkincisi: işaretçinin kendisi volatile (onu bir ISR değiştiriyor olabilir). Üçüncüsü: gösterilen değer volatile, işaretçi const (sabit adresli register).
8. Evet. `const` "ben değiştirmem", `volatile` "başkası değiştirebilir" demektir. Salt okunur bir donanım durum register'ı veya donanımın güncellediği bir saat.
9. `const char *s`: `s` bir işaretçidir (global ise `.data`'da), metin `.rodata`'da, Flash'ta ve değiştirilemez. `char s[] = "abc"`: 4 byte'lık bir dizidir (global ise `.data`'da: ilk değerleri Flash'ta, çalışan kopya RAM'de) ve değiştirilebilir.
10. Dosya kapsamında `static` bağlantıyı iç yapar (sadece o dosya görür); fonksiyon içinde `static` ömrü statik yapar (değer çağrılar arasında korunur). İkisinde de değişken `.data`/`.bss`'tedir.
11. Başlık birden fazla `.c` dosyasına dahil edilir; her dahil edilişte içindeki tanım yeni bir nesne oluşturur. Bildirim bellek ayırmadığı için güvenle tekrarlanabilir. Başlıkta tanım varsa linker "multiple definition" hatası verir (GCC 10+).
12. İkisi de linker'dan gelir. "undefined reference": sembolün tanımı yok (`.c` dosyası derlemeye eklenmemiş, `static` bir sembole dışarıdan erişim, adı yanlış yazılmış). "multiple definition": aynı dış bağlantılı sembolün iki tanımı var (başlıkta tanım, aynı fonksiyon iki dosyada).
13. Yerel değişkenin değeri belirsizdir: o stack adresinde önceden ne varsa okunur (ve standarda göre bazı durumlarda tanımsız davranıştır). Global/static değişken ilk değer verilmezse 0'dır (startup `.bss`'i sıfırladığı sürece).

---

## 6.13 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/06_keywords/lab/`](../code/06_keywords/lab/). Hepsi sadece ARM derleyicisiyle derlenir; kart gerekmez.

<b>Lab 5.1 — Bölüm tahmini.</b> Aşağıdaki her nesne için bölümü (`.text`, `.rodata`, `.data`, `.bss`, stack) tahmin et. Sonra [`sections.c`](../code/06_keywords/sections/sections.c)'ye ekleyip `make nm` ile doğrula.

```c
int16_t       calib_offset = -12;          /* (a) */
static char   rx_line[80];                 /* (b) */
const float   gain = 1.25f;                /* (c) */
const char   *const names[] = { "LED", "BTN" };   /* (d) dizi ve metinler */
void handler(void)
{
    static uint8_t state = 1;              /* (e) */
    uint8_t tmp[16];                       /* (f) */
    const uint8_t mask = 0x0F;             /* (g) */
    ...
}
```

<b>Çözüm:</b> (a) `.data`, (b) `.bss`, (c) `.rodata`, (d) dizinin kendisi `.rodata` (elemanları ve dizi `const`), metinler `.rodata`, (e) `.data`, (f) stack, (g) stack veya register; büyük ihtimalle derleyici onu tamamen sabite çevirir (`const` yerel değişken statik ömürlü değildir, Flash'a gitmez).

<b>Lab 5.2 — Niteleyicileri oku.</b> [`qualifiers.c`](../code/06_keywords/lab/qualifiers.c)'deki `illegal()` fonksiyonunun altı satırından hangileri derlenir? Önce tahmin et, sonra derleyiciye sor:

```c
const uint32_t *p1 = &a;
uint32_t *const p2 = &a;
const uint32_t *const p3 = &a;
volatile const uint32_t *const USART2_SR_P = ...;
volatile uint32_t *const       USART2_DR_P = ...;

*p1 = 5;           /* (1) */
p2 = &b;           /* (2) */
*p3 = 5;           /* (3) */
p3 = &b;           /* (4) */
*USART2_SR_P = 0;  /* (5) */
USART2_DR_P = 0;   /* (6) */
```

![qualifiers.c'nin QUAL_ERRORS ile derlenmesi: altı satırın altısı da salt okunur hata veriyor](../images/keywords/10_lab_qualifiers.png)

```bash
cd ~/Embedded_System/code/06_keywords/lab
make qual_errors
```

<b>Çözüm:</b> Hiçbiri derlenmez. (1), (3), (5): gösterilen değer `const` ("read-only location"). (2), (4), (6): işaretçinin kendisi `const` ("read-only variable"). `legal()` fonksiyonundaki karşılıkları (işaretçiyi değiştirmek, register'a yazmak, register'dan okumak) ise derlenir.

<b>Lab 5.3 — `square()` hatası.</b> Bu fonksiyonun bir donanım register'ının (veya ISR'ın değiştirdiği bir değişkenin) karesini alması isteniyor. Ne yanlış? Düzelt.

```c
int square(volatile int *ptr)
{
    return *ptr * *ptr;
}
```

![square iki ayrı okuma yapıyor; square_fixed tek okuma](../images/keywords/08_lab_square.png)

<b>Çözüm</b> ([`square.c`](../code/06_keywords/lab/square.c)): `*ptr` `volatile` olduğu için derleyici iki ayrı okuma yapmak zorundadır (listede iki `ldr`). İki okuma arasında değer değişirse fonksiyon bir sayının karesi olmayan bir sonuç döndürür (3 × 4 = 12 gibi). Düzeltme: değeri bir kez yerel değişkene oku.

```c
int square_fixed(volatile int *ptr)
{
    int value = *ptr;
    return value * value;
}
```

<b>Lab 5.4 — 64 bitlik sayaç.</b> SysTick kesmesi `static volatile uint64_t g_ticks64;` sayacını artırıyor. Ana kod `return g_ticks64;` ile okuyor. Hangi durumda ana kod hiç var olmamış bir değer görebilir? Kesmeleri kapatmadan ve kapatarak iki doğru okuma fonksiyonu yaz.

![ticks_read_bad'in Cortex-M4'te tek LDRD, Cortex-M0'da iki ayrı LDR komutuna derlenmesi](../images/keywords/09_lab_ticks64.png)

```bash
make ticks64.lst ticks64_m0.lst
```

<b>Çözüm</b> ([`ticks64.c`](../code/06_keywords/lab/ticks64.c)): 32 bitlik bir çekirdek 64 bitlik değeri iki 32 bitlik parça halinde okur. Cortex-M0 için derlenen kod bunu açıkça gösteriyor: önce alt yarı (`[r3, #0]`), sonra üst yarı (`[r3, #4]`). Alt yarı `0xFFFF FFFF` iken okunup araya giren kesme sayacı `0x1 0000 0000` yaparsa, üst yarı 1 okunur ve sonuç `0x1 FFFF FFFF` olur: gerçeğinden yaklaşık 49,7 gün ileride bir zaman. Cortex-M4 için GCC bu derlemede tek bir `LDRD` komutu üretti; ama ne C standardı ne de Armv7-M mimarisi 64 bitlik okumanın kesmeye karşı tek parça olduğunu garanti eder. Derleyici sürümü, optimizasyon seviyesi veya çekirdek değiştiğinde kod bozulur. Taşınabilir iki çözüm:

```c
/* 1) Üst yarı değişmeyene kadar tekrar oku (kesmeleri kapatmadan) */
uint64_t ticks_read_retry(void)
{
    volatile uint32_t *const half = (volatile uint32_t *)&g_ticks64;   /* [0] alt, [1] üst */
    uint32_t hi, lo;
    do {
        hi = half[1];
        lo = half[0];
    } while (hi != half[1]);
    return ((uint64_t)hi << 32) | lo;
}

/* 2) Kısa kritik bölge: PRIMASK'ı sakla, kesmeleri kapat, oku, geri yükle */
uint64_t ticks_read_irqoff(void)
{
    uint32_t primask;
    uint64_t value;
    __asm__ volatile("mrs %0, primask" : "=r"(primask));
    __asm__ volatile("cpsid i" ::: "memory");
    value = g_ticks64;
    __asm__ volatile("msr primask, %0" :: "r"(primask) : "memory");
    return value;
}
```

Birinci yöntemde kesmeler hiç kapanmaz; ikinci yöntem daha basittir ama kesme gecikmesini birkaç çevrim artırır. PRIMASK'ı "kapat-aç" yerine "sakla-geri yükle" şeklinde kullanmak, fonksiyonun zaten kesmelerin kapalı olduğu bir yerden çağrılması durumunda yanlışlıkla kesmeleri açmasını önler (Bölüm 16).

<b>Lab 5.5 — Başlık dosyasını düzelt.</b> [`linkage/bad/`](../code/06_keywords/linkage/bad/) klasöründeki proje "multiple definition of 'g_mode'" hatası veriyor ([6.6](#66-extern-ve-bağlantı-birden-fazla-dosyada-çalışmak)). Hatayı düzelt; `g_mode`'u sadece `uart.c` değiştirebilsin, `main.c` sadece okuyabilsin.

<b>Çözüm:</b> Başlıkta tanım yerine bildirim; tanım `uart.c`'de. "Sadece okuyabilsin" şartı için değişkeni hiç dışarı açmayıp bir okuma fonksiyonu vermek en temiz yoldur:

```c
/* config.h */
uint8_t uart_get_mode(void);
void    uart_set_mode(uint8_t m);

/* uart.c */
static uint8_t s_mode;
uint8_t uart_get_mode(void)    { return s_mode; }
void    uart_set_mode(uint8_t m) { s_mode = m; }
```

---

## 6.14 Mülakat Soruları ve Cevapları

<b>S1. `volatile` anahtar kelimesi ne işe yarar? Ne zaman kullanırsın?</b>

<b>İdeal cevap:</b> Derleyiciye bir nesnenin, programın kendi kodu dışında (donanım, kesme, başka bir görev, DMA) değiştirilebileceğini söyler. Derleyici bu nesneye yapılan her okumayı ve yazmayı kaynak koddaki gibi, aynı sırayla yapmak zorunda kalır; değeri register'da önbelleğe alamaz, okumaları birleştiremez, "gereksiz" yazmaları silemez. Üç kullanım yeri: memory-mapped donanım register'ları, ISR ile ana kod arasında paylaşılan değişkenler, çok görevli sistemlerde veya DMA ile paylaşılan bellek. Örnek: `volatile` olmayan bir bayrağı bekleyen döngü `-O2`'de tek okuma + sonsuz döngüye dönüşür.

<b>Sık yapılan hata:</b> "volatile değişkeni RAM'de tutar" veya "volatile thread-safe yapar" demek.

<b>Mülakatçı neyi ölçüyor?</b> Derleyici optimizasyonunu ve donanımla ilişkiyi anlamanı. En iyi cevaplar somut bir örnekle (bekleme döngüsü, register'a çift yazma) biter.

---

<b>S2. Bir değişken hem `const` hem `volatile` olabilir mi?</b>

<b>İdeal cevap:</b> Evet. `const` "bu kod değiştirmeyecek", `volatile` "başka biri değiştirebilir" demektir; çelişmezler. Örnek: salt okunur bir donanım durum register'ı (`USART_SR` gibi) veya donanımın güncellediği bir saat sayacı. CMSIS'teki `__I` makrosu tam olarak `volatile const`'tur.

---

<b>S3. Bir işaretçi `volatile` olabilir mi? Şu bildirimlerin farkı nedir: `volatile int *p;`, `int *volatile p;`, `volatile int *volatile p;`</b>

<b>İdeal cevap:</b> Evet. Sağdan sola okunur: birincisi volatile int'e işaretçi (gösterilen değer değişebilir, register işaretçisi); ikincisi int'e volatile işaretçi (işaretçinin kendisini bir ISR değiştirebilir, ör. bir tampon işaretçisi); üçüncüsü ikisi birden. En sık kullanılan birincisidir; register'lar için ayrıca `volatile uint32_t *const` (adresi sabit işaretçi) yaygındır.

---

<b>S4. Bu fonksiyonda ne yanlış? (Nigel Jones / Barr Group klasiği)</b>

```c
int square(volatile int *ptr)
{
    return *ptr * *ptr;
}
```

<b>İdeal cevap:</b> `*ptr` volatile olduğu için iki ayrı okuma yapılır; arada değer değişirse sonuç iki farklı sayının çarpımı olur, kare değil. Değer bir kez yerel değişkene okunmalı: `int v = *ptr; return v * v;`. Ayrıca `int` çarpımı taşabilir; gerçek bir sürücüde dönüş tipi `long long` veya `uint32_t` değer için `uint64_t` olmalıdır ([Bölüm 4](04_data_types.md)).

---

<b>S5. `volatile` bir değişken thread-safe midir? `volatile int counter; counter++;` atomik midir?</b>

<b>İdeal cevap:</b> Hayır. `volatile` görünürlük sağlar, atomiklik ve sıralama sağlamaz. `counter++` oku-artır-yaz dizisidir; arasına kesme veya görev değişimi girebilir ve artırmalardan biri kaybolur. Çözümler: kısa kritik bölge (kesmeleri kapatmak veya RTOS'ta mutex), atomik komutlar (Cortex-M3/M4'te `LDREX/STREX`, C11 `_Atomic`/`atomic_fetch_add`), veya tasarımı her değişkenin tek bir yazarı olacak şekilde yapmak. Ayrıca 32 bitten geniş tipler (`uint64_t`) 32 bitlik işlemcide tek okumada bile atomik değildir. Volatile olmayan erişimlerin volatile erişimlere göre yeniden sıralanabildiğini ve bunun için bellek bariyerleri gerektiğini eklemek ek puan getirir.

---

<b>S6. `static` anahtar kelimesinin C'deki anlamları nelerdir?</b>

<b>İdeal cevap:</b> Üç kullanım: (1) Fonksiyon içindeki değişken: statik ömür; değişken stack yerine `.data`/`.bss`'te yaşar, değeri çağrılar arasında korunur, ilk değeri bir kez verilir. (2) Dosya kapsamındaki değişken: iç bağlantı; sadece o dosyadan görülür. (3) Fonksiyon: iç bağlantı; sadece o dosyadan çağrılabilir. (2) ve (3) modül içi kapsülleme ve ad çakışmalarını önlemek için kullanılır; derleyiciye de optimizasyon imkânı verir. (C99'da bir de dizi parametrelerinde `int a[static 10]` kullanımı vardır: "en az 10 eleman garanti".)

<b>Sık yapılan hata:</b> Fonksiyon içi `static` değişkenin stack'te olduğunu söylemek; fonksiyon içi `static` kullanan fonksiyonların reentrant olmadığını unutmak.

---

<b>S7. `extern` ne işe yarar? Bir global değişkeni birden fazla dosyada nasıl paylaşırsın?</b>

<b>İdeal cevap:</b> `extern`, bir nesnenin başka bir yerde tanımlandığını bildirir; bellek ayırmaz. Doğru düzen: başlık dosyasında `extern uint32_t g_x;` bildirimi, tek bir `.c` dosyasında `uint32_t g_x;` tanımı; kullanan dosyalar başlığı include eder. Başlıkta tanım yapmak "multiple definition" hatasına yol açar (GCC 10+ varsayılan `-fno-common`). Mümkünse global değişken yerine `static` değişken + erişim fonksiyonları (getter/setter) tercih ederim; değişikliği kimin yaptığı kontrol altında olur.

---

<b>S8. Global, `static` global, yerel ve `static` yerel değişkenler bellekte nerede tutulur? İlk değerleri yoksa değerleri nedir?</b>

<b>İdeal cevap:</b> Global ve `static` (global veya yerel) değişkenler statik ömürlüdür: ilk değeri sıfırdan farklıysa `.data`'da (ilk değerler Flash'ta, çalışan kopya RAM'de), değilse `.bss`'te (RAM, açılışta sıfırlanır); ilk değeri yoksa 0'dır. Yerel değişkenler otomatik ömürlüdür: stack'te veya register'da; ilk değeri yoksa değeri belirsizdir. `const` global veriler `.rodata`'da, Flash'tadır. Bu garantileri startup kodu sağlar: `.data`'yı kopyalar, `.bss`'i sıfırlar.

---

<b>S9. Bir ISR ile ana döngü arasında veri paylaşırken nelere dikkat edersin?</b>

<b>İdeal cevap:</b> (1) Paylaşılan değişken `volatile` olmalı. (2) Erişim atomik olmalı: tek bir hizalı 32 bitlik okuma/yazma Cortex-M'de atomiktir, ama oku-değiştir-yaz ve 32 bitten geniş tipler değildir; gerekirse kısa kritik bölge veya atomik komut. (3) Mümkünse her değişkenin tek yazarı olsun (ör. ISR yazar, ana kod okur; ya da ring buffer'da ISR sadece `head`'i, ana kod sadece `tail`'i yazar, Bölüm 23). (4) ISR kısa olsun; ağır işi ana döngüye bırak. (5) Ana kodda volatile değişkeni bir kez yerel kopyaya alıp onunla çalış ki tutarlı bir değer üzerinde işlem yapılsın.

<b>Mülakatçı neyi ölçüyor?</b> Eşzamanlılığı bütün olarak düşünmeni. Sadece "volatile kullanırım" demek eksik cevaptır.

---

<b>S10. `const` bir değişken nerede saklanır? `#define`, `enum` ve `const` arasında nasıl seçim yaparsın?</b>

<b>İdeal cevap:</b> Statik ömürlü `const` nesneler `.rodata`'da, Flash'ta saklanır; RAM harcamaz. Yerel `const` değişkenler stack'te veya register'dadır, genellikle derleyici onları tamamen sabite çevirir. Seçim: tip denetimi ve hata ayıklayıcıda görünürlük istiyorsam `const` veya `enum`; dizi boyutu veya `case` etiketi gereken tamsayı sabitleri için `enum` (C'de `const int` sabit ifade değildir); koşullu derleme veya tip bağımsız sabit için `#define`. Büyük tablolar her zaman `static const`.

---

<b>S11. (Canlı kodlama) Bir buton kesmesi her basışta bir bayrak kuruyor. Ana döngü her basışı işleyip bayrağı temizliyor. Kodu yaz; olası hataları tartış.</b>

<b>İdeal cevap:</b> İlk akla gelen:

```c
static volatile bool s_pressed;

void EXTI0_IRQHandler(void) { s_pressed = true; /* + EXTI bayrağını temizle */ }

void loop(void)
{
    if (s_pressed) {
        s_pressed = false;
        handle_press();
    }
}
```

Sorun: `if` ile `s_pressed = false` arasında ikinci bir basış gelirse bayrak tekrar `true` olur ve hemen ardından `false` yapılarak <b>bir basış kaybolur</b>. Daha sağlam çözüm, ISR'ın sadece artırdığı, ana kodun sadece okuduğu bir sayaçtır (her değişkenin tek yazarı):

```c
static volatile uint32_t s_press_count;      /* sadece ISR yazar */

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

Sayaç 32 bit ve hizalı olduğu için okuma atomik; ISR'ın `++`'ı ana kod tarafından kesilemez (ana kod ISR'ı kesemez). Hiçbir basış kaybolmaz ve kesmeleri kapatmaya gerek kalmaz. Gerçek bir sistemde buton için debounce da gerekir (Bölüm 15 ve 17).

---

<b>S12. Kodun debug derlemesi çalışıyor, release derlemesi çalışmıyor. Aklına ilk gelen sebepler neler?</b>

<b>İdeal cevap:</b> (1) Eksik `volatile`: ISR veya donanımın değiştirdiği bir değişken ya da register. (2) Tanımsız davranış: işaretli taşma, ilklendirilmemiş yerel değişken, dizi sınırı dışına yazma, strict aliasing ihlali; optimizasyon bunları farklı sonuçlara dönüştürür ([Bölüm 4](04_data_types.md)). (3) Zamanlama: optimize kod daha hızlı çalıştığı için bir çevre birimine çok erken erişiliyor (ör. saat açma gecikmesi, [3.9](03_reading_datasheets.md#39-errata-okumak)) veya boş bekleme döngüleri silinmiş. (4) Stack kullanımının değişmesi ve taşma. Teşhis için: `-Wall -Wextra`, UBSan (bilgisayarda), `-O2 -g` ile GDB, sorunlu fonksiyonu `-O0` ile derleyip daraltmak.

---

## 6.15 Kaynakça

<b>Standartlar ve belgeler</b>

- ISO/IEC 9899:2011 (C11), taslak N1570. §5.1.2.3 (program yürütme, "as-if"), §6.2.2 (bağlantı), §6.2.4 (saklama süreleri), §6.7.1 (saklama sınıfı belirteçleri), §6.7.3 (tip niteleyicileri), §6.7.4 (`inline`).
- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 4.5 (SysTick).
- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 3.6.1 (Flash kilidini açma sırası, `FLASH_KEYR`).
- Arm, <i>CMSIS-Core</i>: `__I`, `__O`, `__IO` niteleyici makroları; `__DMB()`, `__DSB()`, `__disable_irq()`.
- GCC 10 sürüm notları: [`-fno-common` varsayılan oldu](https://gcc.gnu.org/gcc-10/porting_to.html).
- Michael Barr, <i>Embedded C Coding Standard (BARR-C:2018)</i>, Kural 1.8 (`volatile`), 7.1 (`g_`, `s_` önekleri), 8.1 (`static` kullanımı).
- MISRA C:2023, Rule 8.4–8.9 (tanım ve bildirimler), Rule 8.7 (tek dosyada kullanılan nesneler `static` olmalı).

<b>Kitaplar ve makaleler</b>

- Nigel Jones, ["Introduction to the volatile keyword"](https://barrgroup.com/), Embedded Systems Programming, 2001.
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions for Would-be Embedded Programmers"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/) (sorular 8–12: `static`, `const`, `volatile`, `square()`).
- John Regehr, ["Nine ways to break your systems code using volatile"](https://blog.regehr.org/archives/28).
- Eric Eide, John Regehr, "Volatiles Are Miscompiled, and What to Do about It", EMSOFT 2008.
- Interrupt (Memfault), ["From Zero to main(): Demystifying Firmware Linker Scripts"](https://interrupt.memfault.com/blog/how-to-write-linker-scripts-for-firmware) (`.data`/`.bss` yerleşimi).
- Peter van der Linden, <i>Expert C Programming</i>, Bölüm 3 ("Unscrambling Declarations in C": `const`/`volatile` okuma kuralı).
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı. Bölüm 5.7 (exclusive erişim), Bölüm 9.5 (SysTick).

---

[← Bölüm 5: Bit Düzeyinde İşlemler](05_bitwise_operations.md) · [İçindekiler](README.md) · [Bölüm 7: İşaretçiler ve Fonksiyon İşaretçileri →](07_pointers.md)
