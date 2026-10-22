<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 9 — Bellek Yönetimi: Stack, Heap ve Statik Bellek

> <b>Bu bölümde:</b>
> - RAM'in `.data`, `.bss`, heap ve stack arasında nasıl paylaştırıldığını göreceksin.
> - Bir fonksiyonun ne kadar stack kullandığını GCC'ye hesaplatacak, stack taşmasının belirtilerini ve stack'i "boyayarak" ölçmeyi öğreneceksin.
> - `malloc`/`free`'nin bare-metal'de nasıl çalıştığını ve parçalanmayı (fragmentation) bir simülasyonda göreceksin.
> - Gömülü sistemlerde dinamik bellekten neden kaçınıldığını öğrenecek, yerine kullanılan sabit boyutlu blok havuzunu (memory pool) yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 2](02_build_system.md) — linker script, [Bölüm 7](07_pointers.md) — işaretçiler.

---

## 9.1 Bir Programın Bellek Düzeni

Masaüstünde işletim sistemi stack'i büyütür, heap'e bellek ekler, geçersiz bir erişimde programı durdurur. Mikrodenetleyicide bunların hiçbiri yoktur: Nereye ne konacağına <b>sen</b>, linker script ile karar verirsin.

[2.6](02_build_system.md#26-linkerld-neyi-nereye-koyacağını-söylemek)'da gördüğümüz gibi SRAM `0x2000 0000`'da başlar ve 128 KB'tır. Kartın "192 KB RAM"inin geri kalanı ayrı bir yerdedir:

![RM0090 2.3.1: 192 KB sistem SRAM'i; SRAM1 ve SRAM2 0x2000 0000'da ve bütün AHB master'larınca erişilebilir; CCM 0x1000 0000'da ve sadece CPU tarafından D-bus üzerinden erişilebilir](../images/memory/rm_sram.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 2.3.1 "Embedded SRAM", s. 68</sub>

① 192 KB = 128 KB + 64 KB. ② SRAM1/SRAM2'ye (`0x2000 0000`) işlemci de DMA da erişebilir. ③ 64 KB'lık CCM RAM'e (`0x1000 0000`) <b>sadece işlemci</b> erişebilir: DMA oradaki bir tampona yazamaz. Kitaptaki linker script'ler şimdilik sadece 128 KB'lık SRAM'i kullanıyor.

Bu bölümün linker script'i ([`code/09_memory/common/linker.ld`](../code/09_memory/common/linker.ld)), Bölüm 2'dekine heap ve stack için ayrılmış iki alan ekliyor. RAM şöyle bölünür:

```text
0x2000 0000  +------------------+
             | .data            |  ilk değerli global/static
             | .bss             |  ilk değersiz global/static
  _sheap ->  +------------------+
             | heap      (4 KB) |  malloc buradan verir, YUKARI büyür
  _eheap ->  +------------------+
             |  kullanılmayan   |
 _sstack ->  +------------------+
             | stack     (4 KB) |  AŞAĞI büyür
 _estack ->  +------------------+  0x2002 0000 = başlangıç SP
```

Linker script'teki bir `ASSERT` ([Lab 2.4](02_build_system.md#213-uygulamalı-lab-ve-kodlama-soruları)'teki gibi) hepsi RAM'e sığmazsa bağlamayı durdurur. Ama bu, stack'in gerçekte 4 KB'ı aşmayacağını garanti etmez; onu [9.3](#93-stack-taşması)'te ölçeceğiz.

---

## 9.2 Stack: Fonksiyon Çağrısı ve Stack Çerçevesi

Stack, fonksiyonların yerel değişkenlerini, kaydedilmesi gereken register'larını ve dönüş adreslerini tutan bölgedir. Cortex-M'de stack <b>aşağı doğru büyür</b>: Her `push` SP'yi önce 4 azaltır, sonra yazar.

Bir fonksiyon çağrıldığında stack'te kendine bir <b>çerçeve</b> (stack frame) açar. İçinde şunlar olabilir: dönüş adresi (LR, fonksiyon başka bir fonksiyonu çağırıyorsa), saklanması gereken register'lar, register'lara sığmayan yerel değişkenler ve diziler. [`stack_usage.c`](../code/09_memory/stack_usage.c)'deki `with_buffer` 64 byte'lık yerel bir dizi kullanıyor ve başka bir fonksiyonu çağırıyor:

![stack_usage.lst: with_buffer LR'yi push ediyor ve SP'den 68 çıkarıyor, buf SP'nin gösterdiği yer; sum_rec r4 ve LR'yi push ediyor, SP'den 8 çıkarıyor ve kendini çağırıyor](../images/memory/02_stack_frame.png)

```bash
cd ~/Embedded_System/code/09_memory
make stack_usage.lst
```

```text
push {lr}          LR'yi (dönüş adresini) sakla
sub  sp, #68       64 byte dizi + 4 byte hiza: SP 8'in katı kalsın
...                buf = SP; dizi stack'te
add  sp, #68       çerçeveyi kaldır
ldr.w pc, [sp], #4 kaydedilen LR'yi PC'ye yükle: geri dön
```

Neden 64 değil 68? Arm'ın çağrı kuralı, fonksiyon çağrılırken SP'nin 8'in katı olmasını ister: `push {lr}` 4 + 68 = 72.

### GCC'ye stack kullanımını sormak

Her fonksiyonun çerçevesini listeden hesaplamak zahmetlidir. GCC'nin `-fstack-usage` seçeneği bunu her fonksiyon için bir `.su` dosyasına yazar:

![make stack_usage.su: leaf 0, with_buffer 72, big_local 1032, sum_rec 16, sum_iter 0 static; vla 8 dynamic](../images/memory/01_stack_usage.png)

```bash
make stack_usage.su
cat stack_usage.su
```

| Fonksiyon | Byte | Yorum |
|---|---|---|
| `leaf` | 0 | Başka fonksiyon çağırmıyor, her şey register'larda |
| `with_buffer` | 72 | 64 byte dizi + LR + hiza |
| `big_local` | 1032 | 1 KB'lık yerel dizi: 4 KB'lık stack'in dörtte biri tek fonksiyonda |
| `sum_rec` | 16 | <b>Çağrı başına</b>; listenin uzunluğuyla çarpılır |
| `sum_iter` | 0 | Aynı iş döngüyle |
| `vla` | 8, <b>dynamic</b> | Boyutu çalışma anında belli olan dizi (`uint8_t tmp[n]`): üst sınır yok |

Programın toplam stack ihtiyacı, en derin çağrı zincirinin çerçevelerinin toplamıdır: `main` → `a` → `b` zincirinde `su(main) + su(a) + su(b)`.

<b>Özyinelemenin bedeli.</b> `sum_rec` her düğüm için kendini çağırır, her çağrı 16 byte'lık yeni bir çerçeve açar: 1000 düğümlük bir liste 16 KB stack ister ve 4 KB'lık stack'i dört kez taşırır. Aynı işi yapan `sum_iter`'in stack kullanımı sıfırdır. Gömülü kodda derinliği veriye bağlı özyinelemeyi kullanma.

<b>Kesmeler de stack kullanır.</b> Bir kesme geldiğinde işlemci, o an çalışan kodun 8 register'ını (32 byte) otomatik olarak stack'e yazar; FPU kullanılıyorsa 26 register (104 byte). Bunun üzerine kesme fonksiyonunun kendi çerçevesi gelir. Bu yüzden en kötü durum:

```text
en derin ana kod yolu  +  her kesme seviyesi için (kesme çerçevesi + kesme fonksiyonunun yolu)
```

---

## 9.3 Stack Taşması

Stack ayrılan alanı aşarsa altındaki belleğe yazar. MCU'da genellikle <b>hemen hiçbir şey olmaz</b>: Taşan stack önce heap'i, sonra global değişkenleri sessizce ezer. Belirtiler:

- Global bir değişken, kimse yazmadığı halde değişiyor.
- Program bazı girdilerde rastgele çöküyor; çöküş yeri her seferinde farklı.
- HardFault: ezilen bir dönüş adresi işlemciyi geçersiz bir yere atlatıyor.

### Derleme anında uyarı

GCC'ye bir sınır verip onu aşan fonksiyonlar için uyarı istemek en ucuz önlemdir:

![make stack_warn: big_local için stack usage is 1032 bytes, vla için stack usage might be unbounded uyarısı](../images/memory/03_stack_warn.png)

```bash
make stack_warn
```

`-Wstack-usage=256` her fonksiyonu tek tek kontrol eder. Büyük bir tampon gerçekten gerekiyorsa onu `static` yap (`.bss`'e taşınır, boyutu `size` çıktısında görünür).

### Stack'i boyayarak ölçmek

En güvenilir yöntem, programı çalıştırıp stack'in <b>en çok</b> nereye kadar indiğini ölçmektir:

1. Açılışta stack bölgesini bilinen bir desenle (`0xC5C5C5C5`) doldur.
2. Programı çalıştır.
3. Bölgenin en altından yukarı doğru tara: Desenin bozulduğu ilk yer, şimdiye kadarki <b>en yüksek seviyedir</b> (high-water mark).

```c
void stack_paint(uint32_t *bottom, uint32_t *top)
{
    for (volatile uint32_t *p = bottom; p < top; p++) {
        *p = STACK_PAINT_PATTERN;
    }
}

size_t stack_high_water(const uint32_t *bottom, const uint32_t *top)
{
    const volatile uint32_t *p = bottom;
    while (p < top && *p == STACK_PAINT_PATTERN) {   /* alttan yukarı: bozulmamış kelimeler */
        p++;
    }
    return (size_t)(top - (const uint32_t *)p) * sizeof(uint32_t);
}
```

Fonksiyonlar önce bilgisayarda, sahte bir stack (dizi) üzerinde test ediliyor ([`watermark_test.c`](../code/09_memory/watermark_test.c)):

![watermark_test: boyandıktan sonra 0, 200 byte kullanınca 200, sonra 64 byte kullanınca yine 200 (en yüksek seviye kalır), bütün bölge kullanılınca 1024 byte; OK](../images/memory/04_watermark_test.png)

```bash
make watermark_test && ./watermark_test
```

Kart sürümü ([`watermark_main.c`](../code/09_memory/watermark_main.c)) aynı fonksiyonları linker script'in `_sstack` ve `_estack` sınırlarıyla kullanıyor: 200 düğümlük bir listeyi özyinelemeyle topluyor, en yüksek kullanımı ölçüyor; ayrılan alanın %75'inin altındaysa yeşil, üstündeyse kırmızı LED'i yakıyor (`make watermark.elf`; karta [1.8](01_introduction.md#18-derle-yükle-çalıştır)'deki OpenOCD komutuyla yüklenir). Beklenen kullanım 1,6–1,7 KB, yani yeşil LED.

> [!TIP]
> Profesyonel projelerde bu ölçüm sürekli yapılır. FreeRTOS'un `uxTaskGetStackHighWaterMark()` fonksiyonu tam olarak bu tekniği kullanır (Bölüm 32). Taşmayı anında yakalamak için ise MPU kullanılır (Bölüm 29).

---

## 9.4 Heap: `malloc` ve `free` Nasıl Çalışır?

Heap, program çalışırken istendiği kadar ayrılan, istendiğinde geri verilen bellektir. Bare-metal'de işletim sistemi olmadığı için C kütüphanesi bellek ihtiyacını tek bir fonksiyona bırakır: `_sbrk`. Onu sen yazarsın ([`heap_cost/sbrk.c`](../code/09_memory/heap_cost/sbrk.c)):

```c
extern uint8_t _sheap[], _eheap[];          /* linker.ld */

void *_sbrk(ptrdiff_t incr)
{
    static uint8_t *brk = _sheap;           /* heap'in şu anki sonu */
    uint8_t *prev = brk;

    if (incr > _eheap - brk) {              /* heap bitti */
        errno = ENOMEM;
        return (void *)-1;
    }
    brk += incr;
    return prev;
}
```

`malloc` boş bir blok bulamazsa `_sbrk` ile heap'in sonunu ileri iter; `_sbrk` linker script'in ayırdığı alanı aşmaz. `malloc` kullanmak programa ayrıca yaklaşık 670 byte kod ekler. Asıl maliyet ise davranıştadır.

### Parçalanma (fragmentation)

Uzun süre çalışan bir sistemde toplam boş bellek yeterli olduğu halde, istenen boyutta <b>bitişik</b> bir boş alan kalmayabilir. [`heap_sim.c`](../code/09_memory/heap_sim.c) 512 byte'lık bir dizi üzerinde basit bir ayırıcıyla bunu gösteriyor:

![heap_sim: 7 x malloc(64) heap'i dolduruyor; B, D, F serbest bırakılınca 192 byte boş ama en büyük blok 64 byte ve malloc(128) NULL dönüyor; C de serbest kalınca bloklar birleşip 208 byte oluyor ve malloc(128) başarılı](../images/memory/06_heap_sim.png)

```bash
make heap_sim && ./heap_sim
```

- 7 tane 64 byte'lık blok heap'i dolduruyor.
- B, D ve F serbest bırakılınca 192 byte boş, ama en büyük boş parça 64 byte. `malloc(128)` <b>NULL</b> dönüyor.
- C de serbest bırakılınca B, C ve D birleşiyor ve istek karşılanıyor.

Gerçek bir cihazda bu durum günler sonra, belirli bir mesaj sırasından sonra ortaya çıkar; laboratuvarda tekrar üretmek neredeyse imkânsızdır.

<b>Sızıntı (memory leak).</b> `free` edilmeyen her blok kayıptır; gömülü bir cihazda program hiç bitmediği için sızıntı sonunda belleği tüketir. Sızıntılar genellikle hata yollarında olur: Fonksiyon erken döner ve ayırdığı belleği bırakmayı unutur ([Lab 9.2](#912-uygulamalı-lab-ve-kodlama-soruları)).

---

## 9.5 Gömülü Sistemde Neden Dinamik Bellekten Kaçınılır?

| Sorun | Neden önemli? |
|---|---|
| Parçalanma | Uzun süre çalışan sistemde zamanla `malloc` başarısız olur; test sırasında görülmez |
| Belirsiz süre | `malloc`'un süresi heap'in durumuna bağlıdır; zamana duyarlı kodda kabul edilemez |
| Hata yönetimi | Her `malloc` NULL dönebilir; bir kesme içinde "bellek yok" durumunda ne yapılacak? |
| Sızıntı | Hata yollarındaki eksik `free`'ler cihazı günler sonra çökertir |
| Doğrulama | Toplam RAM ihtiyacı derleme anında bilinemez |

Bu yüzden güvenlik kritik standartlar (MISRA C, otomotiv, havacılık) dinamik belleği kısıtlar veya yasaklar. Yaygın bir uzlaşma: <b>Sadece açılışta ayır, hiç serbest bırakma.</b> Parçalanma ve sızıntı olamaz; açılışta yetmezse hemen fark edilir.

---

## 9.6 Alternatifler: Statik Ayırma, Blok Havuzu ve Arena

<b>Statik ayırma.</b> Bellek ihtiyacı derleme anında biliniyorsa en iyisi budur: `static` diziler. Boyut `size` çıktısında görünür, sığmazsa linker hata verir, çalışma anında maliyet yoktur.

```c
static uint8_t s_rx_buffer[256];             /* UART alım tamponu */
```

<b>Sabit boyutlu blok havuzu (memory pool).</b> Çalışma anında ayırma gerekiyorsa ama nesnelerin boyutu belliyse (mesajlar, paketler): N tane eşit boyutlu blok önceden ayrılır; `alloc` ve `free` bunlardan birini verir/geri alır. Bütün bloklar aynı boyutta olduğu için parçalanma olamaz; ikisi de sabit sürede çalışır. Bu bölümün mini projesi.

<b>Arena.</b> Büyük bir bloktan sırayla parça verilir; tek tek serbest bırakma yoktur, iş bitince hepsi birden sıfırlanır. "Bir mesajı işle, sonra hepsini bırak" türü işler için idealdir.

| Yöntem | Ayırma süresi | Parçalanma | Serbest bırakma |
|---|---|---|---|
| Statik | Yok (derleme anı) | Yok | Yok |
| Blok havuzu | Sabit | Yok | Tek tek, sabit süre |
| Arena | Sabit | Yok | Hepsi birden |
| `malloc`/`free` | Belirsiz | Var | Tek tek |

---

## 9.7 "Segmentation Fault" MCU'da Neye Karşılık Gelir?

MCU'da işletim sistemi olmadığı için "segmentation fault" mesajı da yoktur. Geçersiz bir erişimin sonucu adrese bağlıdır:

| Erişim | Ne olur? |
|---|---|
| Geçerli RAM'de ama başka bir değişkenin üzerinde (taşma, sarkan işaretçi) | <b>Hiçbir şey</b>: sessiz bozulma. En tehlikelisi |
| `0x0000 0000` (NULL) | Okuma Flash'tan değer döndürür ([7.9](07_pointers.md#79-tehlikeli-adresler-null-sarkan-hizasız)) |
| Bellek haritasında boş (ayrılmış) bir bölge | Fault (BusFault, açılmadıysa HardFault) |
| Saati kapalı bir çevre biriminin register'ı | Okuma 0 döner, yazma etkisizdir |

Fault işleyicisi yazılmadıysa hepsi startup'taki `Default_Handler`'ın sonsuz döngüsünde biter: Program "donmuş" görünür. Bölüm 29'da hatanın hangi adresten ve hangi komuttan kaynaklandığını bulan bir fault işleyicisi yazacağız.

---

## 9.8 Özet

- STM32F407: 128 KB SRAM (`0x2000 0000`, DMA erişebilir) + 64 KB CCM (`0x1000 0000`, sadece işlemci). Linker script RAM'i `.data`, `.bss`, heap ve stack arasında paylaştırır.
- Her fonksiyon stack'te bir çerçeve açar. `-fstack-usage` fonksiyon başına kullanımı, `-Wstack-usage=N` sınırı aşanları gösterir. Toplam ihtiyaç = en derin çağrı yolu + kesmeler.
- Özyineleme ve boyutu çalışma anında belli olan diziler stack ihtiyacını belirsizleştirir.
- Stack taşması MCU'da genellikle sessizdir. Stack'i boyayarak ölç.
- Bare-metal `malloc` belleği `_sbrk` ile heap'ten alır; parçalanma, belirsiz süre ve sızıntı getirir. Gömülüde sadece açılışta kullan veya hiç kullanma.
- Alternatifler: statik ayırma, sabit boyutlu blok havuzu, arena.

| Akılda kalsın | |
|---|---|
| Fonksiyon başına stack | `-fstack-usage` → `.su` |
| Büyük çerçeve uyarısı | `-Wstack-usage=256` |
| Kesme çerçevesi | 8 kelime (32 B); FPU ile 26 kelime (104 B) |
| Stack ölçümü | Boya, çalıştır, alttan tara |
| Dinamik bellek kuralı | Açılışta ayır, hiç serbest bırakma (veya havuz) |

---

## 9.9 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Global değişkenler kendiliğinden değişiyor | Stack taşması `.bss`'i eziyor | Stack'i boyayarak ölç; büyük yerelleri `static` yap; `STACK_SIZE`'ı artır |
| Rastgele HardFault, yeri her seferinde farklı | Stack taşması dönüş adresini ezdi | Su seviyesini ölç |
| Sadece belirli girdilerde çökme | Özyineleme veya büyük değişken boyutlu dizi | Döngüye çevir; `-Wstack-usage` |
| `malloc` günler sonra NULL dönüyor | Parçalanma veya sızıntı | Havuz veya statik ayırma |
| `undefined reference to '_sbrk'` | `malloc` kullanılıyor ama `_sbrk` yazılmamış | `_sbrk`'i yaz veya `malloc`'tan kurtul (`printf` de `malloc` çekebilir) |
| DMA, stack'teki tampona yazmıyor | Stack CCM'de; DMA CCM'ye erişemez | DMA tamponlarını SRAM'de `static` tanımla |

---

## 9.10 Mini Proje

### Gereksinim

Sabit boyutlu bloklardan oluşan bir bellek havuzu yaz:

- Bellek statik bir diziden gelsin; heap kullanılmasın.
- `pool_alloc` ve `pool_free` sabit sürede çalışsın (blok sayısından bağımsız).
- Bloklar 8 byte hizalı olsun.
- `pool_free` havuza ait olmayan işaretçileri ve iki kez serbest bırakmayı reddetsin.
- Birim testleri bilgisayarda çalışsın; aynı kod kart için derlensin.

Dosyalar: [`code/09_memory/mempool/`](../code/09_memory/mempool/).

### Tasarım: boş blokların içinden geçen liste

Boş blokların listesini tutmak için ayrı bir dizi gerekmez. Bir blok boşken içindeki veri önemsizdir; o halde ilk kelimesine <b>bir sonraki boş bloğun adresini</b> yazabiliriz. Boş bloklar böylece kendi içlerinden geçen bir liste (free list) oluşturur:

```text
free_list
   |
   v
+--------+     +--------+     +--------+
| next ---+--> | next ---+--> | NULL   |      boş bloklar
| ...    |     | ...    |     | ...    |
+--------+     +--------+     +--------+

alloc: listenin başını al          free: bloğu listenin başına ekle
```

```c
typedef struct {
    uint8_t *mem;           /* blokların başladığı adres */
    size_t   block_size;    /* yuvarlanmış blok boyutu */
    size_t   num_blocks;
    void    *free_list;     /* ilk boş blok */
    size_t   free_count;
    size_t   min_free;      /* şimdiye kadarki en düşük boş blok sayısı */
} pool_t;
```

### Ayırma ve serbest bırakma

```c
void *pool_alloc(pool_t *p)
{
    void **blk = p->free_list;
    if (blk == NULL) {
        return NULL;                          /* havuz boş */
    }
    p->free_list = *blk;                      /* listenin başını çıkar */
    p->free_count--;
    if (p->free_count < p->min_free) {
        p->min_free = p->free_count;
    }
    return blk;
}

bool pool_free(pool_t *p, void *block)
{
    if (block == NULL || !is_valid_block(p, block)) {
        return false;
    }
    if (is_in_free_list(p, block)) {
        return false;                         /* iki kez serbest bırakma */
    }
    void **blk = block;
    *blk = p->free_list;                      /* listenin başına ekle */
    p->free_list = blk;
    p->free_count++;
    return true;
}
```

`is_valid_block`, işaretçinin havuzun sınırları içinde ve bir bloğun tam başında olduğunu kontrol eder. İki kez serbest bırakma kontrolü listeyi dolaştığı için yavaştır; geliştirme sırasında açık tutulur, üretimde `POOL_CHECK_DOUBLE_FREE=0` ile kapatılabilir.

Kullanım:

```c
static _Alignas(8) uint8_t s_msg_mem[POOL_STORAGE_SIZE(MSG_SIZE, MSG_COUNT)];
static pool_t s_msg_pool;

pool_init(&s_msg_pool, s_msg_mem, sizeof(s_msg_mem), MSG_SIZE);

struct can_msg *m = pool_alloc(&s_msg_pool);
if (m != NULL) {
    /* kullan; iş bitince pool_free(&s_msg_pool, m) */
}
```

### Test

[`test_pool.c`](../code/09_memory/mempool/test_pool.c) havuzu sınıyor: başlatma, havuz boşalana kadar ayırma (blokların hizalı ve çakışmasız olduğu), serbest bırakıp yeniden ayırma, geçersiz ve çift serbest bırakma.

![test_pool: init, alloc_until_empty, free_and_reuse ve invalid_free testleri geçti; 31 kontrol, 0 hata](../images/memory/08_pool_test.png)

```bash
cd ~/Embedded_System/code/09_memory/mempool
make && ./test_pool
```

Kart için derlenen sürümde (`make pool_arm.lst`) bütün havuz 212 byte; `pool_alloc` döngüsüz 10 komut, süresi blok sayısından bağımsız. Kesme ile ana kod aynı havuzu kullanacaksa çağrılar kısa bir kritik bölgeye alınır ([Bölüm 16](16_nvic.md)).

---

## 9.11 Teorik Değerlendirme Soruları

1. STM32F407'nin 192 KB RAM'i hangi bloklardan oluşur? CCM'nin farkı nedir?
2. Bir fonksiyonun stack çerçevesinde neler bulunabilir?
3. 16 byte çerçeveli özyinelemeli bir fonksiyon 500 elemanlı bir liste için kaç byte stack kullanır?
4. Stack boyama yöntemini anlat.
5. Parçalanma nedir? Bir örnekle açıkla.
6. Sabit boyutlu blok havuzu neden parçalanmaz?

### Cevap Anahtarı

1. 128 KB SRAM (`0x2000 0000`) ve 64 KB CCM (`0x1000 0000`). CCM'ye sadece işlemci erişebilir; DMA erişemez.
2. Dönüş adresi (LR), saklanması gereken register'lar, register'lara sığmayan yerel değişkenler ve diziler, hiza dolgusu.
3. 500 × 16 = 8000 byte: 4 KB'lık stack'i taşırır.
4. Stack bölgesi bilinen bir desenle doldurulur, program çalıştırılır, en alttan yukarı taranarak desenin bozulduğu ilk yer bulunur. Bu, o ana kadarki en yüksek kullanımdır.
5. Boş bellek küçük, bitişik olmayan parçalara bölünür: B, D, F serbestken 192 byte boş ama en büyük parça 64 byte; 128 byte'lık istek başarısız.
6. Bütün bloklar aynı boyutta; boşalan her blok, istenen her bloğun yerini tam olarak doldurur.

---

## 9.12 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/09_memory/`](../code/09_memory/) ve [`code/09_memory/lab/`](../code/09_memory/lab/).

<b>Lab 9.1 — Stack kullanımını tahmin et.</b> `with_buffer`'daki diziyi 60 byte'a indirirsen çerçeve kaç olur? `static uint8_t buf[64];` yaparsan? `make stack_usage.su` ile kontrol et.

<b>Çözüm:</b> 60 + 4 (LR) = 64, zaten 8'in katı → 64 byte. `static` dizi `.bss`'e taşınır, çerçeve 8 byte'a (LR + hiza) iner; ama fonksiyon artık iki yerden aynı anda çağrılırsa aynı tamponu paylaşır.

<b>Lab 9.2 — Sızıntıyı bul.</b> [`leak.c`](../code/09_memory/lab/leak.c) 1000 çerçeveyi işliyor, her çerçevede 32 byte'lık bir tampon ayırıp bırakıyor. Program sonunda kaç blok açık kalıyor? Sızıntıyı bul ve düzelt.

![leak: 1000 çerçeve, 100 hatalı, 100 blok ve 3200 byte açık; leak_fixed: 0 blok açık](../images/memory/11_lab_leak.png)

```bash
cd ~/Embedded_System/code/09_memory/lab
make leak && ./leak
make leak_fixed && ./leak_fixed
```

<b>Çözüm:</b> Her bozuk çerçevede fonksiyon `free` çağırmadan dönüyor: 100 bozuk çerçeve = 100 blok, 3200 byte. Düzeltme o yola `free` eklemek. Daha iyisi: Burada `malloc` hiç gerekmiyor; 32 byte'lık bir yerel dizi yeterdi.

<b>Lab 9.3 — En kötü durum stack hesabı.</b> Bir projede (FPU kullanılmıyor) şu bilgiler var:

```text
main (24) -> app_loop (40) -> parse_cmd (96) -> format_reply (152)
USART2_IRQHandler (32) -> ring_put (8)              öncelik 5
SysTick_Handler (16)                                 öncelik 15 (en düşük)
```

Öncelik numarası küçük olan kesme büyük olanı kesebilir. En kötü durum stack ihtiyacı nedir?

<b>Çözüm:</b> Ana kodun en derin yolu: 24 + 40 + 96 + 152 = 312 byte. En kötü durum: Ana kod en derindeyken SysTick gelir, onu da USART2 keser. Her kesme çerçevesi 32 byte:

```text
312                    ana kod
+ 32 + 16              SysTick: kesme çerçevesi + işleyici
+ 32 + 32 + 8          USART2: kesme çerçevesi + işleyici + ring_put
= 432 byte
```

Ölçülmemiş yollar için pay eklenir: 1 KB'lık bir stack makul bir başlangıçtır; stack boyama ile doğrulanır.

---

## 9.13 Mülakat Soruları ve Cevapları

<b>S1. Stack ile heap arasındaki farklar nelerdir?</b>

<b>İdeal cevap:</b> Stack, fonksiyonların yerel değişkenlerini ve dönüş adreslerini tutar; ayırma ve geri verme derleyicinin ürettiği tek bir komutla otomatik ve çok hızlıdır; ömür fonksiyonla sınırlıdır. Heap, programın açıkça istediği (`malloc`) ve bıraktığı (`free`) bellektir; ayırma süresi belirsizdir, parçalanma ve sızıntı olabilir. Cortex-M'de ikisi de aynı SRAM'dedir: heap `.bss`'in arkasında yukarı, stack RAM'in sonundan aşağı büyür. MCU'da ikisinin de taşması otomatik yakalanmaz.

<b>Mülakatçı neyi ölçüyor?</b> Kavramları bellek haritasıyla ilişkilendirebilmeni.

---

<b>S2. Stack taşması nedir? Bir MCU'da nasıl tespit eder ve önlersin?</b>

<b>İdeal cevap:</b> Stack'in ayrılan alanı aşıp altındaki belleğe yazmasıdır. MCU'da çoğu zaman sessizdir: global değişkenler bozulur, dönüş adresi ezilirse HardFault olur. Önleme: büyük yerel dizilerden ve özyinelemeden kaçınmak; `-fstack-usage` ve `-Wstack-usage` ile kontrol; hesaba kesmeleri dahil etmek. Tespit: stack boyama ile en yüksek kullanımı ölçmek. Anında yakalama: MPU ile koruma bölgesi.

---

<b>S3. Gömülü sistemlerde neden `malloc` kullanılmaz?</b>

<b>İdeal cevap:</b> Parçalanma (uzun süre çalışan sistemde zamanla başarısızlık), belirsiz ayırma süresi, sızıntı riski, NULL'u her yerde ele alma zorluğu ve RAM ihtiyacının derleme anında bilinememesi. MISRA C yasaklar. Kullanılıyorsa: sadece açılışta ayırıp hiç serbest bırakmamak veya sabit boyutlu havuzlar.

<b>Sık yapılan hata:</b> "Yavaş olduğu için" demekle yetinmek. Asıl sorun parçalanma ve belirsizliktir.

---

<b>S4. (Canlı kodlama) Sabit boyutlu bloklar veren bir bellek havuzu yaz.</b>

<b>İdeal cevap:</b> Bloklar statik bir diziden; boş bloklar, her boş bloğun ilk kelimesinde bir sonrakinin adresini tutan bir listeye bağlı. `alloc` listenin başını alır, `free` bloğu başa ekler: ikisi de sabit süre. Konuşulması gerekenler: blok boyutunun bir işaretçiyi tutacak kadar büyük ve hizalı olması; `free`'de işaretçinin havuza ait olduğunun kontrolü; çift `free`'nin tespiti; kesme ile paylaşılıyorsa kritik bölge. Çözüm [9.10](#910-mini-proje)'da.

<b>Mülakatçı neyi ölçüyor?</b> İşaretçilerle rahat çalışmanı ve kenar durumları (boş havuz, geçersiz `free`) kendiliğinden düşünmeni.

---

<b>S5. Bellek parçalanması nedir?</b>

<b>İdeal cevap:</b> Farklı boyutlarda ayırıp serbest bırakmak, boş belleği küçük, bitişik olmayan parçalara böler; toplam boş bellek yeterli olsa da büyük bir istek karşılanamaz. Sabit boyutlu havuz bunu tamamen ortadan kaldırır; karşılığında küçük nesneye büyük blok vermenin israfını kabul eder.

---

<b>S6. Gömülü sistemde özyineleme kullanır mısın?</b>

<b>İdeal cevap:</b> Genellikle hayır. Her çağrı yeni bir stack çerçevesi açar; derinlik veriye bağlıysa stack ihtiyacı derleme anında sınırlanamaz ve taşma riski oluşur. MISRA C özyinelemeyi yasaklar. Derinliği küçük ve kesin sınırlı bir durumda kabul edilebilir; diğer durumlarda döngüyle yazarım.

---

## 9.14 Kaynakça

- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 2.3.1 (gömülü SRAM, CCM).
- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.1.2 (stack'ler), 2.3.7 (kesme girişinde stack çerçevesi).
- GCC belgeleri: [`-fstack-usage`](https://gcc.gnu.org/onlinedocs/gcc/Developer-Options.html), [`-Wstack-usage`](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html).
- MISRA C:2023, Rule 17.2 (özyineleme), Rule 21.3 (dinamik bellek).
- Gerard J. Holzmann, ["The Power of 10: Rules for Developing Safety-Critical Code"](https://spinroot.com/gerard/pdf/P10.pdf), IEEE Computer, 2006.
- Interrupt (Memfault), ["Measuring Stack Usage the Hard Way"](https://interrupt.memfault.com/blog/measuring-stack-usage).
- FreeRTOS belgeleri: [Memory Management](https://www.freertos.org/a00111.html), [Stack Usage and Stack Overflow Checking](https://www.freertos.org/Stacks-and-stack-overflow-checking.html).

---

[← Bölüm 8: Struct, Union, Bit-field ve Register Haritalama](08_structs.md) · [İçindekiler](README.md) · [Bölüm 10: Önişlemci, Makrolar ve Inline Fonksiyonlar →](10_preprocessor.md)
