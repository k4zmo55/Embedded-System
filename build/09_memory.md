<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 9 — Bellek Yönetimi: Stack, Heap ve Statik Bellek

> <b>Bu bölümde:</b>
> - STM32F407'nin bellek haritasını datasheet'ten okuyacak; Flash, SRAM1/SRAM2 ve CCM RAM'in ne işe yaradığını, linker script'in RAM'i `.data`, `.bss`, heap ve stack arasında nasıl paylaştırdığını göreceksin.
> - Bir fonksiyon çağrısının stack'te ne bıraktığını Cortex-M4 assembly'sinde okuyacak, her fonksiyonun stack kullanımını GCC'ye (`-fstack-usage`) hesaplatacaksın.
> - Özyinelemenin ve kesmelerin stack maliyetini, stack taşmasının belirtilerini ve stack'i "boyayarak" en yüksek kullanımı ölçmeyi öğreneceksin.
> - `malloc`/`free`'nin bare-metal'de nasıl çalıştığını (`_sbrk`), kod boyutuna maliyetini ve parçalanmayı (fragmentation) bir simülasyonda göreceksin.
> - Gömülü sistemlerde dinamik bellekten neden kaçınıldığını ve alternatiflerini (statik ayırma, blok havuzu, arena) öğreneceksin.
> - O(1) çalışan, birim testli bir sabit boyutlu blok havuzu (memory pool) yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 6](06_keywords.md) — bellek bölümleri, [Bölüm 7](07_pointers.md) — işaretçiler, [Bölüm 8](08_structs.md) — hizalama.

---

## 9.1 Bir Programın Bellek Düzeni

Masaüstünde her program kendi sanal adres uzayında çalışır; işletim sistemi stack'i büyütür, heap'e sayfa ekler, geçersiz bir erişimde programı durdurur. Bir mikrodenetleyicide bunların hiçbiri yoktur: fiziksel bellek, sabit adreslerde, olduğu gibi programındır. Nereye ne konacağına <b>sen</b> (linker script ile) karar verirsin.

### Belgeden: STM32F407'nin belleği

![DS8626 Figure 18: STM32F40xxx bellek haritası; 0x2000 0000'daki 112 KB ve 16 KB SRAM, 0x1000 0000'daki 64 KB CCM data RAM ve 0x0800 0000'daki Flash işaretli](../images/memory/ds_memory_map_full.png)

<sub>Kaynak: DS8626 Rev 12, Bölüm 5, Figure 18 "STM32F40xxx memory map", s. 73</sub>

① SRAM `0x2000 0000`'dan başlar: önce 112 KB (SRAM1), hemen arkasından 16 KB (SRAM2): toplam 128 KB'lık kesintisiz bir blok. `0x2002 0000`'dan sonrası ayrılmış. ② CCM (core coupled memory) data RAM, 64 KB, `0x1000 0000`'da, ayrı bir yerde. ③ Flash `0x0800 0000`'dan başlar (1 MB).

RM0090 bu blokların farkını anlatıyor:

![RM0090 2.3.1: 192 KB sistem SRAM'i; SRAM1 ve SRAM2 0x2000 0000'da ve bütün AHB master'larınca erişilebilir; CCM 0x1000 0000'da ve sadece CPU tarafından D-bus üzerinden erişilebilir](../images/memory/rm_sram.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 2.3.1 "Embedded SRAM", s. 68</sub>

① Kartın "192 KB RAM"i tek bir blok değil: 128 KB + 64 KB. ② SRAM1/SRAM2'ye bütün bus master'lar (CPU, DMA, USB, Ethernet) erişebilir. ③ CCM'ye <b>sadece CPU</b> erişebilir: DMA oradaki bir tampona yazamaz.

Bu son ayrıntının pratik bir sonucu var. CCM sıfır bekleme durumlu ve bus matrisinden bağımsız olduğu için stack'i, sık kullanılan değişkenleri veya bir RTOS'un görev stack'lerini koymak için iyi bir yerdir. Ama stack CCM'deyse, stack'teki yerel bir diziyi DMA'ya vermek sessizce çalışmaz (Bölüm 28). Kitaptaki linker script'ler şimdilik sadece 128 KB'lık SRAM'i kullanıyor.

### Linker script RAM'i nasıl paylaştırır?

[Bölüm 6](06_keywords.md)'daki linker script RAM'e sadece `.data` ve `.bss` koyuyordu; stack, RAM'in sonundan (`_estack`) aşağı büyüyordu ve ne kadar yer kaldığını kimse kontrol etmiyordu. Bu bölümün linker script'i ([`code/09_memory/common/linker.ld`](../code/09_memory/common/linker.ld)) heap ve stack için açıkça yer ayırıyor:

```ld
HEAP_SIZE  = DEFINED(HEAP_SIZE)  ? HEAP_SIZE  : 4K;
STACK_SIZE = DEFINED(STACK_SIZE) ? STACK_SIZE : 4K;

_estack = ORIGIN(SRAM) + LENGTH(SRAM);      /* stack'in tepesi: RAM'in sonu */
_sstack = _estack - STACK_SIZE;             /* stack için ayrılan alanın en alt adresi */
...
    ._heap (NOLOAD) :
    {
        . = ALIGN(8);
        _sheap = .;
        end = .;                            /* newlib'in beklediği ad */
        . = . + HEAP_SIZE;
        _eheap = .;
    } > SRAM

    ASSERT(_eheap <= _sstack, "RAM yetmiyor: .data + .bss + heap + stack > 128 KB")
```

Sonuçta RAM şöyle bölünür:

```text
0x2000 0000  +------------------+
             | .data            |  ilk değerli global/static (Flash'tan kopyalanır)
             | .bss             |  ilk değersiz global/static (sıfırlanır)
  _sheap ->  +------------------+
             | heap      (4 KB) |  malloc buradan verir, YUKARI büyür
  _eheap ->  +------------------+
             |                  |
             |  kullanılmayan   |  (ASSERT: heap ile stack çakışamaz)
             |                  |
 _sstack ->  +------------------+
             | stack     (4 KB) |  AŞAĞI büyür
 _estack ->  +------------------+  0x2002 0000 = başlangıç SP (vektör tablosunun ilk kelimesi)
```

`ASSERT` sayesinde `.data + .bss + heap + stack` 128 KB'ı aşarsa program <b>link aşamasında</b> hata verir. Ama dikkat: bu, ayrılan alanların sığdığını garanti eder, stack'in 4 KB'ı aşmayacağını değil. Stack'in gerçekte ne kadar büyüdüğünü kimse kontrol etmez; [9.3](#93-stack-taşması)'te onu ölçeceğiz.

---

## 9.2 Stack: Fonksiyon Çağrısı ve Stack Çerçevesi

Stack, fonksiyonların yerel değişkenlerini, kaydedilmesi gereken register'larını ve dönüş adreslerini tutan bellek bölgesidir. Cortex-M4'ün stack'i <b>tam azalan</b> (full descending) bir stack'tir:

![PM0214 2.1.2: işlemci tam azalan stack kullanır; SP son yazılan elemanı gösterir, push önce SP'yi azaltır sonra yazar](../images/memory/pm_stack.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.1.2 "Stacks", s. 17</sub>

① "Azalan": stack düşük adreslere doğru büyür. "Tam": SP, en son yazılan elemanı gösterir; `push` önce SP'yi 4 azaltır, sonra yazar. Bu yüzden başlangıç SP'si RAM'in sonunun <b>bir ötesi</b> olabilir (`0x2002 0000`): ilk `push` `0x2001 FFFC`'ye yazar.

### Bir çağrının stack'te bıraktığı iz

[`stack_usage.c`](../code/09_memory/stack_usage.c)'deki iki fonksiyonun Cortex-M4 koduna bakalım:

![stack_usage.lst: with_buffer LR'yi push ediyor ve SP'den 68 çıkarıyor, buf SP'nin gösterdiği yer; sum_rec r4 ve LR'yi push ediyor, SP'den 8 çıkarıyor ve kendini çağırıyor](../images/memory/02_stack_frame.png)

```bash
cd ~/Embedded_System/code/09_memory
make stack_usage.lst
```

`with_buffer` 64 byte'lık yerel bir dizi kullanıyor ve başka bir fonksiyonu (`consume`) çağırıyor:

```text
push {lr}          LR'yi (dönüş adresini) sakla: bl consume LR'yi ezecek
sub  sp, #68       64 byte dizi + 4 byte: SP 8'in katı kalsın
...                buf = SP; dizi stack'te
add  sp, #68       çerçeveyi kaldır
ldr.w pc, [sp], #4 kaydedilen LR'yi PC'ye yükle: geri dön
```

Bir fonksiyonun stack çerçevesinde (stack frame) şunlar olabilir: kaydedilmesi gereken register'lar (AAPCS'e göre `r4`–`r11` çağrılan fonksiyonun sorumluluğundadır), dönüş adresi (LR, fonksiyon başka bir fonksiyon çağırıyorsa), register'lara sığmayan yerel değişkenler, adresi alınan yereller ve dördüncüden sonraki argümanlar. Yaprak fonksiyonlar (başka fonksiyon çağırmayanlar) çoğu zaman hiç stack kullanmaz: her şey register'larda biter.

Neden 64 değil 68? AAPCS, bir fonksiyon çağrılırken SP'nin 8'in katı olmasını şart koşar:

![AAPCS32 6.2.1.2: genel bir arayüzde SP mod 8 = 0; stack çift kelime hizalı olmalı](../images/memory/aapcs_stack_align.png)

<sub>Kaynak: Arm IHI 0042 AAPCS32, 2024Q3, Bölüm 6.2.1.2 "Stack constraints at a public interface", s. 21</sub>

`push {lr}` 4 byte, dizi 64 byte: toplam 68 de 8'in katı değil; 4 byte daha eklenince 72 olur. (`double` ve `uint64_t`'nin hizası 8 olduğu için, stack'te onlara hizalı yer açılabilmesi gerekir.)

### GCC'ye stack kullanımını sormak

Her fonksiyonun çerçeve boyutunu listeden hesaplamak zahmetlidir. GCC'nin `-fstack-usage` seçeneği bunu her fonksiyon için bir `.su` dosyasına yazar:

![make stack_usage.su: leaf 0, with_buffer 72, big_local 1032, sum_rec 16, sum_iter 0 static; vla 8 dynamic](../images/memory/01_stack_usage.png)

```bash
make stack_usage.su
cat stack_usage.su
```

| Fonksiyon | Byte | Yorum |
|---|---|---|
| `leaf` | 0 | Yaprak fonksiyon, her şey register'larda |
| `with_buffer` | 72 | 64 byte dizi + LR + hiza |
| `big_local` | 1032 | 1 KB'lık yerel dizi: 4 KB'lık stack'in dörtte biri tek bir fonksiyonda |
| `sum_rec` | 16 | <b>Çağrı başına</b>; listenin uzunluğuyla çarpılır |
| `sum_iter` | 0 | Aynı iş döngüyle |
| `vla` | 8, <b>dynamic</b> | Değişken uzunluklu dizi (`uint8_t tmp[n]`): boyut çalışma anında belli olur, üst sınır yok |

`.su` dosyası her fonksiyonun <b>kendi</b> çerçevesini verir. Programın toplam stack ihtiyacı, çağrı grafiğindeki en derin yolun üzerindeki çerçevelerin toplamıdır: `main` → `a` → `b` → `c` zincirinde `su(main) + su(a) + su(b) + su(c)`. Bunu elle veya araçlarla (GCC `-fcallgraph-info`, puncover, ticari statik analizörler) hesaplarsın ([Lab 8.4](#912-uygulamalı-lab-ve-kodlama-soruları)).

### Özyinelemenin bedeli

`sum_rec` her düğüm için kendini çağırır ve her çağrı 16 byte'lık yeni bir çerçeve açar. 100 düğümlük bir liste 1,6 KB; 1000 düğümlük bir liste 16 KB stack ister: 4 KB'lık stack'i dört kez taşırır. Aynı işi yapan `sum_iter`'in stack kullanımı sıfırdır ve liste uzunluğundan bağımsızdır.

> [!NOTE]
> GCC bazen özyinelemeyi kendisi döngüye çevirir. Bu bölümün kart programında (`watermark.elf`) `return n->value + sum_rec(n->next);` satırı `-O2`'de tam olarak böyle bir döngüye dönüştü; bu yüzden orada `-fno-optimize-sibling-calls` ile derleniyor. `stack_usage.c`'de ise GCC özyinelemeyi kendi içine 7 kat açıp 48 byte'lık bir çerçeve üretmişti (`noinline` bunu engelliyor). Derleyicinin seni kurtarmasına güvenme: stack ihtiyacı belirsiz olan özyinelemeyi gömülü kodda kullanma ya da derinliğini sınırla. MISRA C Rule 17.2 özyinelemeyi tamamen yasaklar.

### Kesmeler de stack kullanır

Bir kesme geldiğinde işlemci, o an çalışan kodun register'larını otomatik olarak stack'e yazar:

![PM0214 Figure 12: Cortex-M4 istisna stack çerçevesi; FPU kullanılmıyorsa 8 kelime (R0-R3, R12, LR, PC, xPSR), kullanılıyorsa S0-S15 ve FPSCR ile 26 kelime](../images/memory/pm_stack_frame.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.3.7 "Exception entry and return", Figure 12, s. 43</sub>

① FPU kullanılmıyorsa 8 kelime (32 byte): `R0`–`R3`, `R12`, `LR`, `PC`, `xPSR`. ② Kesilen kod FPU kullanıyorsa kayan nokta register'ları da eklenir: 26 kelime (104 byte), hizalama ile 108 byte'a kadar. Bunun üzerine kesme fonksiyonunun kendi çerçevesi gelir.

Bare-metal bir programda (RTOS'suz) hem ana kod hem kesmeler aynı stack'i (MSP) kullanır. İç içe kesmeler (yüksek öncelikli bir kesme düşük öncelikliyi keserse) bu maliyetleri üst üste koyar. Bu yüzden en kötü durum stack ihtiyacı:

```text
en derin ana kod yolu  +  her öncelik seviyesi için (istisna çerçevesi + en derin ISR yolu)
```

Bölüm 16'da kesme öncelikleri, Bölüm 31'de RTOS'ta her görevin ayrı stack'i bu hesabın parçası olacak.

---

## 9.3 Stack Taşması

Stack ayrılan alanı aşarsa altındaki belleğe yazar. Masaüstünde bu "segmentation fault" demektir; MCU'da genellikle <b>hiçbir şey olmaz</b>, en azından hemen. Bizim yerleşimimizde stack'in altında boş alan, onun altında heap, onun altında `.bss` ve `.data` var. Taşan stack önce heap'teki verileri, sonra global değişkenleri sessizce ezer. Belirtiler:

- Global bir değişken veya bir durum bayrağı, kimse yazmadığı halde değişiyor.
- Program bazı girdilerde (uzun bir komut, derin bir menü, çok sayıda iç içe kesme) rastgele çöküyor; hata ayıklayıcıda bakınca çöküş yeri her seferinde farklı.
- HardFault: ezilen bir dönüş adresi (LR) veya fonksiyon işaretçisi geçersiz bir yere atlatıyor.
- Hata `-O0`'da çıkmıyor, `-O2`'de çıkıyor (veya tersi): optimizasyon çerçeve boyutlarını değiştirdi.

### Statik analiz: derleme anında

GCC'ye bir sınır verip onu aşan fonksiyonlar için uyarı istemek en ucuz önlemdir:

![make stack_warn: big_local için stack usage is 1032 bytes, vla için stack usage might be unbounded uyarısı](../images/memory/03_stack_warn.png)

```bash
make stack_warn
```

`-Wstack-usage=256` her fonksiyonu tek tek kontrol eder; toplam derinliği bilmez. Büyük yerel dizileri ve VLA'ları yakalamak için yeterlidir. Büyük bir tampon gerçekten gerekiyorsa onu `static` yap (`.bss`'e taşınır, boyutu `size` çıktısında görünür) veya bir havuzdan al.

### Dinamik ölçüm: stack'i boyamak

Statik analiz fonksiyon işaretçilerini, özyinelemeyi ve kesmeleri tam göremez. Pratikte en güvenilir yöntem, programı gerçekçi bir yük altında çalıştırıp stack'in <b>en çok</b> nereye kadar indiğini ölçmektir. Fikir basit:

1. Açılışta stack bölgesinin kullanılmayan kısmını bilinen bir desenle (`0xC5C5C5C5`) doldur.
2. Programı çalıştır.
3. Bölgenin en altından yukarı doğru tara: desenin bozulmadığı ilk kelimenin üstü bir şekilde kullanılmıştır. Bu, şimdiye kadarki <b>en yüksek su seviyesidir</b> (high-water mark).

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

Fonksiyonlar donanımdan bağımsız olduğu için önce bilgisayarda, sahte bir stack (dizi) üzerinde test ediliyor ([`watermark_test.c`](../code/09_memory/watermark_test.c)):

![watermark_test: boyandıktan sonra 0, 200 byte kullanınca 200, sonra 64 byte kullanınca yine 200 (en yüksek seviye kalır), bütün bölge kullanılınca 1024 byte; OK](../images/memory/04_watermark_test.png)

```bash
make watermark_test && ./watermark_test
```

Kartta aynı fonksiyonlar linker script'in verdiği sınırlarla kullanılıyor ([`watermark_main.c`](../code/09_memory/watermark_main.c)): `main` başında `_sstack`'ten o anki SP'nin biraz altına kadar boya, 200 düğümlük bir listeyi özyinelemeyle topla, en yüksek kullanımı `g_stack_used`'a yaz; kullanım ayrılan alanın %75'inin altındaysa yeşil, üstündeyse kırmızı LED'i yak.

![make watermark.elf: program boyutu ve nm ile _ebss, _sheap, _eheap, _sstack ve _estack adresleri; g_stack_used değişkeninin adresi](../images/memory/05_watermark_elf.png)

```bash
make watermark.elf
```

Sembollerden yerleşimi okuyabiliyorsun: `.bss` `0x2000 0648`'de bitiyor, heap `0x2000 0648`–`0x2000 1648` (4 KB), stack için ayrılan alan `0x2001 F000`–`0x2002 0000` (4 KB). Bu derlemede `sum_rec` çağrı başına 8 byte (`push {r4, lr}`) kullanıyor: 200 düğüm × 8 = 1600 byte, artı `main`'in ve açılış kodunun çerçeveleri. Kartta `g_stack_used`'ı GDB ile okuyabilirsin (Bölüm 35):

```text
(gdb) print g_stack_used
```

Beklenen değer 1,6–1,7 KB civarıdır; yeşil LED yanmalı. `NODES`'u 500'e çıkarırsan kullanım 4 KB'ı geçer ve stack taşar: büyük ihtimalle `.bss`'teki `s_pool` listesinin son düğümleri ezilir ve program ya yanlış toplam hesaplar ya da HardFault'a düşer. Bu deneyi yapıp sonucu gözlemle.

> [!TIP]
> Profesyonel projelerde aynı ölçüm sürekli yapılır: bir görev periyodik olarak su seviyesini kontrol eder ve bir eşiği aşarsa uyarı kaydeder. FreeRTOS'un `uxTaskGetStackHighWaterMark()` fonksiyonu tam olarak bu tekniği kullanır (Bölüm 32).

### Taşmayı yakalamak

Ölçmek, taşmayı <b>önlemez</b>. Taşma anında hemen bir fault almak için üç yöntem var:

- <b>Stack'i RAM'in en altına koymak.</b> Stack `0x2000 0000`'dan yukarıda başlar ve `.data`/`.bss` onun üstüne konursa, taşan stack `0x2000 0000`'ın altına iner. Bellek haritasına göre ([9.1](#91-bir-programın-bellek-düzeni)) orası ayrılmış (reserved) bir bölgedir: ilk yazma bir BusFault üretir. Maliyetsiz ve etkili bir yöntemdir; linker script'te sadece bölümlerin sırası değişir (Bölüm 13).
- <b>MPU koruma bölgesi.</b> Stack'in altına 32 byte'lık erişimsiz bir MPU bölgesi koymak; taşma MemManage fault'a dönüşür (Bölüm 29).
- <b>Kanarya.</b> Stack'in en altına bilinen bir değer yazıp periyodik olarak kontrol etmek. Taşmayı sonradan fark eder, ama hiçbir donanım gerektirmez. (`-fstack-protector` ise fonksiyon içindeki tampon taşmalarını yakalamak için her çerçeveye kanarya koyar; ayrı bir konudur.)

Cortex-M33 gibi Armv8-M çekirdeklerinde `MSPLIM`/`PSPLIM` register'ları stack sınırını donanımla denetler; Cortex-M4'te bu yoktur.

---

## 9.4 Heap: `malloc` ve `free` Nasıl Çalışır?

Heap, program çalışırken istendiği kadar ayrılan, istendiğinde geri verilen bellektir. Masaüstünde `malloc` işletim sisteminden bellek ister. Bare-metal'de işletim sistemi yoktur; C kütüphanesi (Arm GCC ile gelen newlib/newlib-nano) bellek ihtiyacını tek bir fonksiyona bırakır: `_sbrk`. Onu sen yazarsın ([`heap_cost/sbrk.c`](../code/09_memory/heap_cost/sbrk.c)):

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

`malloc` boş bir blok bulamazsa `_sbrk` ile heap'in sonunu ileri iter; `_sbrk` linker script'in ayırdığı `_sheap`–`_eheap` aralığını aşmaz. Birçok hazır `_sbrk` gerçeklemesi (eski CubeIDE şablonları gibi) sınır olarak heap'in sonu yerine <b>o anki SP</b>'yi kullanır: heap stack'e kadar büyüyebilir ve ikisi sessizce çarpışır.

### Kod boyutuna maliyeti

Aynı işi statik bir diziyle ve `malloc`/`free` ile yapan iki program ([`heap_cost/main.c`](../code/09_memory/heap_cost/main.c)):

![heap_cost: static.elf 212 byte text ve 72 byte bss; heap.elf 880 byte text, 84 byte data ve 4116 byte bss; nm ile _malloc_r, _free_r, sbrk_aligned ve _impure_data'nın newlib-nano'dan geldiği görülüyor](../images/memory/07_heap_cost.png)

```bash
cd ~/Embedded_System/code/09_memory/heap_cost
make
make syms
```

`malloc` kullanmak (newlib-nano, en küçük C kütüphanesiyle) Flash'a yaklaşık 670 byte ve RAM'e 84 byte (`_impure_data`: kütüphanenin her iş parçacığı için tuttuğu durum) ekledi; bunun üzerine 4 KB heap. 1 MB Flash'lı bir STM32F407'de bu önemsiz görünebilir, ama 16 KB Flash'lı bir MCU'da değildir. Asıl maliyet ise boyutta değil, davranışta.

### Parçalanma (fragmentation)

`malloc`'un en büyük sorunu, uzun süre çalışan bir sistemde belleğin parçalanmasıdır. Toplam boş bellek yeterli olduğu halde, istenen boyutta <b>bitişik</b> bir boş alan kalmayabilir. [`heap_sim.c`](../code/09_memory/heap_sim.c) 512 byte'lık bir dizi üzerinde basit bir "ilk sığan" (first-fit) ayırıcıyla bunu gösteriyor. Her bloğun önünde 8 byte'lık bir başlık var:

![heap_sim: 7 x malloc(64) heap'i dolduruyor; B, D, F serbest bırakılınca 192 byte boş ama en büyük blok 64 byte ve malloc(128) NULL dönüyor; C de serbest kalınca bloklar birleşip 208 byte oluyor ve malloc(128) başarılı](../images/memory/06_heap_sim.png)

```bash
cd ~/Embedded_System/code/09_memory
make heap_sim && ./heap_sim
```

- 7 tane 64 byte'lık blok heap'i dolduruyor (her biri 64 + 8 başlık = 72 byte). Son blok 72 byte: kalan 8 byte ayrı bir bloğa bölünmeye değmedi.
- B, D ve F serbest bırakılınca 192 byte boş, ama en büyük boş blok 64 byte. `malloc(128)` <b>NULL</b> dönüyor.
- C de serbest bırakılınca B, C ve D birleşiyor (208 byte) ve istek karşılanıyor.

Gerçek bir cihazda bu durum günler sonra, belirli bir mesaj sırasından sonra ortaya çıkar: test sırasında hiç görülmemiş bir "bellek yetmedi" hatası. Bu tür hataları laboratuvarda tekrar üretmek neredeyse imkânsızdır.

İki terim: <b>Dış parçalanma</b> (external fragmentation) yukarıdaki durumdur: boş alanlar küçük parçalara bölünmüş. <b>İç parçalanma</b> (internal fragmentation), ayrılan bloğun istenenden büyük olmasıyla boşa giden alandır: 20 byte istenip 24 byte verilmesi, her blok başına 8 byte'lık başlık.

### Sızıntı (memory leak)

`free` edilmeyen her blok, program bitene kadar kayıptır; gömülü bir cihazda program hiç bitmez. Sızıntılar genellikle hata yollarında olur: fonksiyon bir hata bulup erken döner ve ayırdığı belleği bırakmayı unutur ([Lab 8.3](#912-uygulamalı-lab-ve-kodlama-soruları)). Masaüstünde Valgrind ve AddressSanitizer bunu bulur; MCU'da genellikle bunlar yoktur. Bu yüzden gömülü kod `malloc` sarmalayıcıları ve heap istatistikleriyle (açık blok sayısı, en düşük boş bellek) izlenir.

---

## 9.5 Gömülü Sistemde Neden Dinamik Bellekten Kaçınılır?

| Sorun | Neden önemli? |
|---|---|
| Parçalanma | Uzun süre çalışan sistemde zamanla `malloc` başarısız olur; test sırasında görülmez |
| Belirsiz süre | `malloc` uygun bloğu ararken listeyi dolaşır; süresi heap'in durumuna bağlıdır. Gerçek zamanlı bir döngüde (motor kontrolü, ses) kabul edilemez |
| Hata yönetimi | Her `malloc` çağrısı NULL dönebilir. Bir kesme içinde veya bir sürücünün derinliklerinde "bellek yok" durumunda ne yapılacak? |
| Sızıntı | Hata yollarındaki eksik `free`'ler cihazı günler sonra çökertir |
| Kesme/görev güvenliği | newlib'in `malloc`'u kesmeden çağrılamaz; RTOS'ta kilit gerektirir (`__malloc_lock`) |
| Doğrulama | Toplam RAM ihtiyacı derleme anında bilinemez; `size` çıktısı gerçeği söylemez |

Bu yüzden güvenlik kritik standartlar dinamik belleği kısıtlar veya yasaklar:

- <b>MISRA C:2023 Rule 21.3</b>: `<stdlib.h>`'nin bellek ayırma fonksiyonları (`malloc`, `calloc`, `realloc`, `free`) kullanılmamalıdır.
- <b>NASA/JPL "The Power of 10" Kural 3</b>: başlatma tamamlandıktan sonra dinamik bellek ayırma yapılmamalıdır.
- Otomotivde (ISO 26262), havacılıkta (DO-178C) ve tıbbi cihazlarda (IEC 62304) dinamik bellek, ya tamamen yasaktır ya da ayrıntılı gerekçe ister.

Yaygın ve kabul gören bir uzlaşma: <b>sadece açılışta ayır, hiç serbest bırakma</b>. Sistem başlarken yapılandırmaya göre tamponlar ayrılır; sonra hiç `free` yapılmaz. Parçalanma olamaz, sızıntı olamaz, açılışta yetmezse hemen fark edilir. FreeRTOS'un `heap_1.c` şeması tam olarak budur.

---

## 9.6 Alternatifler: Statik Ayırma, Blok Havuzu ve Arena

<b>Statik ayırma.</b> Bellek ihtiyacı derleme anında biliniyorsa en iyisi budur: global veya `static` diziler. Boyut `size` çıktısında görünür, linker sığmazsa hata verir, çalışma anında hiçbir maliyet yoktur.

```c
static uint8_t s_rx_buffer[256];             /* UART alım tamponu */
static struct sensor_sample s_log[128];      /* son 128 ölçüm */
```

<b>Sabit boyutlu blok havuzu (memory pool).</b> Çalışma anında ayırma gerekiyorsa ama nesnelerin boyutu belliyse (mesajlar, paketler, zamanlayıcılar): N tane eşit boyutlu blok önceden ayrılır, `alloc` ve `free` bunlardan birini verir/geri alır. Bütün bloklar aynı boyutta olduğu için parçalanma olamaz; hem `alloc` hem `free` O(1)'dir. Bu bölümün mini projesi ([9.10](#910-mini-proje)).

<b>Arena (bump) ayırıcı.</b> Büyük bir bloktan sırayla parça verilir; tek tek serbest bırakma yoktur, hepsi birlikte sıfırlanır. Bir mesajı ayrıştırmak, bir komutu işlemek gibi "başla – kullan – hepsini bırak" işleri için idealdir. `alloc` bir toplama işlemidir ([Lab 8.2](#912-uygulamalı-lab-ve-kodlama-soruları)).

<b>RTOS heap şemaları.</b> FreeRTOS beş tane sunar: `heap_1` (sadece ayır), `heap_2` (eski, birleştirmesiz), `heap_3` (`malloc`'u kilitle sarar), `heap_4` (birleştirmeli first-fit, en yaygın), `heap_5` (birden fazla bellek bölgesi, ör. SRAM + CCM). Bölüm 32'de.

| Yöntem | Ayırma süresi | Parçalanma | Serbest bırakma | Tipik kullanım |
|---|---|---|---|---|
| Statik | Yok (derleme anı) | Yok | Yok | Tamponlar, tablolar, sürücü durumları |
| Blok havuzu | O(1) | Yok (iç parçalanma olabilir) | Tek tek, O(1) | Mesajlar, paketler, olaylar |
| Arena | O(1) | Yok | Hepsi birden | Ayrıştırma, istek başına geçici veri |
| `malloc`/`free` | Belirsiz | Var | Tek tek | Masaüstü; gömülüde sadece açılışta |

---

## 9.7 "Segmentation Fault" MCU'da Neye Karşılık Gelir?

Bir MCU'da işletim sistemi olmadığı için "segmentation fault" mesajı da yoktur. Geçersiz bir bellek erişiminin sonucu, adresin bellek haritasında nereye düştüğüne bağlıdır:

| Erişim | Ne olur? |
|---|---|
| Geçerli RAM'in içinde ama başka bir değişkenin üzerinde (taşma, sarkan işaretçi) | <b>Hiçbir şey</b>: sessiz bozulma. En tehlikelisi |
| `0x0000 0000` (NULL) | Okuma Flash'ın aynasından değer döndürür, yazma iptal edilir ([7.9](07_pointers.md#79-tehlikeli-adresler-null-sarkan-hizasız)) |
| Ayrılmış (reserved) bir bölge, ör. `0x2002 0000` – `0x3FFF FFFF` | <b>BusFault</b>; BusFault açılmadıysa <b>HardFault</b> |
| Saati kapalı bir çevre biriminin register'ı | Okuma 0 döner, yazma etkisizdir; hata yok |
| MPU'nun yasakladığı bir bölge | <b>MemManage</b> fault (MPU yapılandırılmışsa) |
| Hizasız `LDRD`/`LDM` veya en düşük biti 0 olan bir dallanma adresi | <b>UsageFault</b> |

Fault işleyicisi yazılmadıysa bütün bunlar startup kodundaki `Default_Handler`'ın sonsuz döngüsünde biter ([Bölüm 6](06_keywords.md)): program "donmuş" görünür. Bölüm 29'da fault register'larını (`CFSR`, `HFSR`, `BFAR`) okuyup hatanın hangi adresten ve hangi komuttan kaynaklandığını bulan bir fault işleyicisi yazacağız. Masaüstündeki "segmentation fault"un MCU'daki en yakın karşılığı budur: ama onu senin kurman gerekir.

---

## 9.8 Özet

- STM32F407: 128 KB SRAM (`0x2000 0000`, DMA erişebilir) + 64 KB CCM (`0x1000 0000`, sadece CPU). Linker script RAM'i `.data`, `.bss`, heap ve stack arasında paylaştırır; `ASSERT` ayrılan alanların sığdığını denetler, stack'in gerçek kullanımını değil.
- Cortex-M stack'i tam azalan; SP genel arayüzlerde 8'in katı. Çerçevede kaydedilen register'lar, LR, yerel diziler ve hiza dolgusu olur.
- `-fstack-usage` fonksiyon başına kullanımı, `-Wstack-usage=N` sınırı aşanları gösterir. Toplam ihtiyaç = en derin çağrı yolu + her kesme seviyesi için istisna çerçevesi (32 veya 104+ byte) ve ISR'ın kendi yolu.
- Özyineleme ve VLA stack ihtiyacını belirsizleştirir; döngü ve sabit boyutlu tampon kullan.
- Stack taşması MCU'da genellikle sessizdir. Ölç (stack boyama), sınırla (`-Wstack-usage`), yakala (stack'i RAM'in altına koymak, MPU, kanarya).
- Bare-metal `malloc` `_sbrk` ile heap'ten bellek alır; kod ve RAM maliyeti, belirsiz süre, parçalanma ve sızıntı getirir. Gömülüde sadece açılışta kullan veya hiç kullanma.
- Alternatifler: statik ayırma, sabit boyutlu blok havuzu (O(1), parçalanmasız), arena.

| Akılda kalsın | |
|---|---|
| Fonksiyon başına stack | `-fstack-usage` → `.su` |
| Büyük çerçeve uyarısı | `-Wstack-usage=256` |
| Kesme çerçevesi | 8 kelime (32 B); FPU ile 26 kelime (104 B) |
| Stack ölçümü | Boya (`0xC5C5C5C5`), çalıştır, alttan tara |
| `_sbrk` sınırı | Linker'ın `_eheap`'i, SP değil |
| Dinamik bellek kuralı | Açılışta ayır, hiç serbest bırakma (veya havuz) |
| Parçalanma yok | Eşit boyutlu bloklar |

---

## 9.9 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Global değişkenler kendiliğinden değişiyor | Stack taşması `.bss`'i eziyor | Stack boyama ile ölç; büyük yerelleri `static` yap; `STACK_SIZE`'ı artır |
| Rastgele HardFault, yeri her seferinde farklı | Stack taşması dönüş adresini ezdi | Su seviyesini ölç; stack'i RAM'in altına taşı veya MPU koruma bölgesi |
| Sadece belirli girdilerde (uzun komut, derin menü) çökme | Özyineleme veya büyük VLA | Döngüye çevir; derinliği sınırla; `-Wstack-usage` |
| Kesmeler sıklaşınca çökme | İç içe kesmelerin istisna çerçeveleri stack'i taşırıyor | En kötü durum hesabına ISR'ları ekle; ISR'ları kısa tut |
| `malloc` günler sonra NULL dönüyor | Parçalanma veya sızıntı | Havuz/statik ayırma; heap istatistikleri; hata yollarında `free` |
| `region SRAM overflowed` veya `RAM yetmiyor` link hatası | `.data + .bss + heap + stack` > RAM | Büyük tabloları `const` yap (Flash), tamponları küçült, `HEAP_SIZE` gereksizse 0 |
| `undefined reference to '_sbrk'` | `malloc` kullanılıyor ama `_sbrk` yazılmamış | `_sbrk`'i yaz veya `malloc`'tan kurtul (`printf` de `malloc` çekebilir) |
| Heap ile stack çarpışıyor | `_sbrk` sınır olarak SP kullanıyor | Sınır olarak linker'ın `_eheap`'ini kullan |
| DMA, stack'teki tampona yazmıyor | Stack CCM'de; DMA CCM'ye erişemez | DMA tamponlarını SRAM1/SRAM2'de `static` tanımla |

---

## 9.10 Mini Proje

### Gereksinim

Sabit boyutlu bloklardan oluşan bir bellek havuzu (memory pool) yaz:

- Bellek dışarıdan, statik bir diziden verilsin; heap ve `_sbrk` kullanılmasın.
- `pool_alloc` ve `pool_free` O(1) çalışsın: süreleri blok sayısından bağımsız olsun.
- Bloklar 8 byte hizalı olsun (içine `double` veya `uint64_t` içeren yapılar konabilsin).
- `pool_free` geçersiz işaretçileri (havuz dışı, blok başı olmayan) ve iki kez serbest bırakmayı reddetsin.
- En düşük boş blok sayısı (su seviyesi) izlensin: havuzun boyutu buna göre ayarlanır.
- Birim testleri bilgisayarda çalışsın; aynı kod kart için derlensin.

Dosyalar: [`code/09_memory/mempool/`](../code/09_memory/mempool/).

### Tasarım: boş blokların içinden geçen liste

Boş blokların listesini tutmak için ayrı bir dizi gerekmez. Bir blok boşken içindeki veri önemsizdir; o halde ilk kelimesine <b>bir sonraki boş bloğun adresini</b> yazabiliriz. Boş bloklar böylece kendi içlerinden geçen tek yönlü bir liste (free list) oluşturur:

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
    void    *free_list;     /* ilk boş blok; her boş bloğun ilk kelimesi sonrakini gösterir */
    size_t   free_count;
    size_t   min_free;      /* şimdiye kadarki en düşük boş blok sayısı (su seviyesi) */
} pool_t;
```

Blok boyutu, bir işaretçiyi tutabilecek kadar büyük ve 8'in katı olacak şekilde yuvarlanır:

```c
#define POOL_BLOCK_SIZE(n) \
    ((((n) < sizeof(void *) ? sizeof(void *) : (n)) + POOL_ALIGN - 1u) & ~(size_t)(POOL_ALIGN - 1u))
```

### Ayırma ve serbest bırakma

```c
void *pool_alloc(pool_t *p)
{
    void **blk = p->free_list;
    if (blk == NULL) {
        return NULL;                          /* havuz boş */
    }
    p->free_list = *blk;                      /* listenin başını çıkar: O(1) */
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
#if POOL_CHECK_DOUBLE_FREE
    if (is_in_free_list(p, block)) {
        return false;                         /* iki kez serbest bırakma */
    }
#endif
    void **blk = block;
    *blk = p->free_list;                      /* listenin başına ekle: O(1) */
    p->free_list = blk;
    p->free_count++;
    return true;
}
```

`is_valid_block`, işaretçinin havuzun sınırları içinde ve bir bloğun tam başında olduğunu kontrol eder (`(b - mem) % block_size == 0`). İki kez serbest bırakma kontrolü boş listeyi dolaştığı için O(n)'dir; geliştirme sırasında açık tutulur, üretimde `POOL_CHECK_DOUBLE_FREE=0` ile kapatılabilir.

### Kullanım

```c
#define MSG_SIZE  sizeof(struct can_msg)
#define MSG_COUNT 16

static _Alignas(POOL_ALIGN) uint8_t s_msg_mem[POOL_STORAGE_SIZE(MSG_SIZE, MSG_COUNT)];
static pool_t s_msg_pool;

pool_init(&s_msg_pool, s_msg_mem, sizeof(s_msg_mem), MSG_SIZE);

struct can_msg *m = pool_alloc(&s_msg_pool);
if (m != NULL) {
    /* doldur, bir kuyruğa koy; işleyen taraf işi bitince pool_free(&s_msg_pool, m) */
}
```

Havuzun belleği `static` bir dizi: `size` çıktısında `.bss` olarak görünür, linker sığmazsa hata verir.

### Test

[`test_pool.c`](../code/09_memory/mempool/test_pool.c) dört test fonksiyonu ve küçük bir `CHECK` makrosuyla (Bölüm 34'te Unity çerçevesine geçeceğiz) havuzu sınıyor: başlatma ve yuvarlama, havuz boşalana kadar ayırma (blokların hizalı ve çakışmasız olduğu, bütün bloğun kullanılabildiği), serbest bırakıp yeniden ayırma (su seviyesi), geçersiz ve çift serbest bırakma.

![test_pool: init, alloc_until_empty, free_and_reuse ve invalid_free testleri geçti; 31 kontrol, 0 hata](../images/memory/08_pool_test.png)

```bash
cd ~/Embedded_System/code/09_memory/mempool
make && ./test_pool
```

### Kartta: kod ve süre

![pool_arm.lst: 212 byte; pool_alloc döngüsüz, 10 komut: free_list'i oku, boşsa NULL, sonraki boş bloğu al, free_list ve free_count'u yaz, gerekirse min_free'yi güncelle](../images/memory/09_pool_arm.png)

```bash
make pool_arm.lst
```

Bütün havuz 212 byte; `malloc`'un 670 byte'ının üçte biri. `pool_alloc` <b>döngüsüz</b> 10 komut: süresi havuzda kaç blok olduğundan bağımsız. Bir kesme içinden bile çağrılabilir; tek şart, kesme ile ana kodun aynı havuzu aynı anda değiştirmemesidir: `free_list`'in okunup yazılması arasına bir kesme girerse liste bozulur. Ortak kullanımda çağrılar kısa bir kritik bölgeye alınır (Bölüm 16 ve 33).

<b>Genişletme:</b>

1. Farklı boyutlarda üç havuz (32, 128, 512 byte) kur ve istenen boyuta göre en küçük uygun havuzdan veren bir `mem_alloc(size_t n)` yaz. Bu, birçok RTOS'un "çok havuzlu" ayırıcısıdır.
2. Çift serbest bırakmayı O(1)'de yakalamak için her blok için bir bitlik "dolu" haritası (bitmap) ekle ([Bölüm 5](05_bitwise_operations.md)).
3. `pool_alloc`'u kesmeleri kısa süre kapatarak (PRIMASK sakla-geri yükle, [Bölüm 6](06_keywords.md) Lab 5.4) güvenli hale getir.

---

## 9.11 Teorik Değerlendirme Soruları

1. STM32F407'nin 192 KB RAM'i hangi bloklardan oluşur? CCM'nin diğerlerinden farkı nedir?
2. "Tam azalan stack" ne demektir? Başlangıç SP'si neden `0x2002 0000` olabilir?
3. Bir fonksiyonun stack çerçevesinde neler bulunabilir? Yaprak fonksiyonlar neden çoğu zaman hiç stack kullanmaz?
4. `-fstack-usage` çıktısındaki `static` ve `dynamic` ne anlama gelir?
5. 64 byte'lık yerel dizi kullanan bir fonksiyonun çerçevesi neden 72 byte olabilir?
6. 16 byte çerçeveli özyinelemeli bir fonksiyon 500 elemanlı bir liste için kaç byte stack kullanır?
7. Bir kesme geldiğinde stack'e ne yazılır? FPU kullanılıyorsa ne değişir?
8. Bir programın en kötü durum stack ihtiyacı nasıl hesaplanır?
9. Stack boyama yöntemini anlat. Ölçülen değer neden bir alt sınırdır?
10. Stack taşmasını anında yakalamanın üç yolunu yaz.
11. Bare-metal'de `malloc` belleği nereden alır? `_sbrk`'in sınır olarak SP kullanmasının tehlikesi nedir?
12. Dış ve iç parçalanmayı birer örnekle açıkla.
13. Gömülü sistemlerde dinamik bellekten kaçınılmasının dört sebebini yaz.
14. Sabit boyutlu blok havuzu neden parçalanmaz? `alloc` neden O(1)'dir?
15. Geçersiz bir adrese erişim Cortex-M4'te hangi sonuçları doğurabilir?

### Cevap Anahtarı

1. SRAM1 (112 KB) + SRAM2 (16 KB) `0x2000 0000`'da kesintisiz 128 KB; CCM 64 KB `0x1000 0000`'da. CCM'ye sadece CPU (D-bus) erişebilir, DMA ve diğer bus master'lar erişemez.
2. Stack düşük adreslere doğru büyür (azalan) ve SP son yazılan elemanı gösterir (tam); `push` önce SP'yi azaltır sonra yazar. Bu yüzden SP RAM'in sonunun bir ötesinden başlayabilir; ilk yazma `0x2001 FFFC`'ye yapılır.
3. Çağrılanın kaydetmesi gereken register'lar (`r4`–`r11`), LR (başka fonksiyon çağrılıyorsa), register'lara sığmayan veya adresi alınan yereller, yerel diziler, dördüncüden sonraki argümanlar, hiza dolgusu. Yaprak fonksiyon LR'yi kaydetmek zorunda değildir ve yerelleri genellikle `r0`–`r3`, `r12`'ye sığar.
4. `static`: çerçeve boyutu derleme anında sabit ve belli. `dynamic`: boyut çalışma anında belirlenir (VLA, `alloca`); `dynamic,bounded` ise üst sınırı bilinen dinamik kullanım.
5. LR için 4 byte ve SP'nin 8'in katı kalması için 4 byte dolgu: 64 + 4 + 4 = 72.
6. 500 × 16 = 8000 byte (+ ilk çağıranın çerçevesi): 4 KB'lık stack'i taşırır.
7. `R0`–`R3`, `R12`, `LR`, `PC`, `xPSR`: 8 kelime, 32 byte. FPU kullanılıyorsa `S0`–`S15` ve `FPSCR` de: 26 kelime (104 byte), hizayla 108'e kadar.
8. Çağrı grafiğindeki en derin yolun çerçeveleri toplamı + iç içe geçebilecek her kesme önceliği için istisna çerçevesi + o ISR'ın en derin yolu (+ güvenlik payı).
9. Bölge bilinen bir desenle doldurulur, program çalıştırılır, en alttan yukarı taranarak desenin bozulmadığı son nokta bulunur. Sadece o ana kadar <b>gerçekleşmiş</b> en kötü durumu gösterir; test edilmemiş bir yol veya kesme zamanlaması daha fazlasını kullanabilir. Ayrıca desenle aynı değeri yazan bir kullanım fark edilmez.
10. Stack'i RAM'in en altına koymak (taşma ayrılmış bölgeye yazar → BusFault); MPU koruma bölgesi (MemManage); kanarya değerini periyodik kontrol (anında olmasa da). (Armv8-M'de `MSPLIM`.)
11. `_sbrk` ile linker'ın ayırdığı heap bölgesinden (`_sheap`–`_eheap`). Sınır SP olursa heap stack'e kadar büyür; çarpışma anında hiçbir hata olmadan iki taraf birbirini ezer.
12. Dış: B, D, F'nin serbest olduğu heap'te 192 byte boş ama en büyük blok 64 byte, 128 byte'lık istek başarısız. İç: 20 byte istendiğinde 24 byte'lık blok verilmesi ve her bloğun 8 byte'lık başlığı.
13. Parçalanma, belirsiz ayırma süresi, NULL dönüşünün yönetilmesi zorluğu, sızıntılar, kesme/görev güvenliği, toplam RAM ihtiyacının derleme anında bilinmemesi, standartların (MISRA, JPL) yasaklaması.
14. Bütün bloklar aynı boyutta; boşalan her blok, istenen her bloğun yerini tam olarak doldurur. Boş bloklar bir listede; `alloc` listenin başını alır, arama yapılmaz.
15. Geçerli RAM'de sessiz bozulma; ayrılmış bölgede BusFault (açık değilse HardFault); MPU ihlalinde MemManage; hizasız `LDRD`/`LDM` veya geçersiz dallanmada UsageFault; saati kapalı çevre biriminde etkisiz erişim.

---

## 9.12 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/09_memory/`](../code/09_memory/) ve [`code/09_memory/lab/`](../code/09_memory/lab/).

<b>Lab 8.1 — Stack kullanımını tahmin et.</b> [`stack_usage.c`](../code/09_memory/stack_usage.c)'deki altı fonksiyonun Cortex-M4'teki çerçeve boyutunu tahmin et, sonra `make stack_usage.su` ile karşılaştır. Ardından `with_buffer`'daki diziyi 60 byte'a indir: çerçeve kaç olur? `static uint8_t buf[64];` yaparsan?

<b>Çözüm:</b> Tahminler [9.2](#92-stack-fonksiyon-çağrısı-ve-stack-çerçevesi)'deki tablodaki gibi. 60 byte'lık dizi: 60 + 4 (LR) = 64, zaten 8'in katı → 64 byte. `static` dizi: `.bss`'e taşınır, çerçeve 8 byte'a (LR + hiza) iner; ama fonksiyon artık reentrant değildir (iki kesme aynı anda çağırırsa aynı tamponu paylaşır).

<b>Lab 8.2 — Arena ayırıcı.</b> Bir bellek bloğundan hizalı parçalar veren `arena_alloc(arena_t *a, size_t n, size_t align)`, hepsini birden geri alan `arena_reset` yaz. Taşmaya karşı güvenli bir sığma kontrolü yap ve en yüksek kullanımı izle.

<b>Çözüm</b> ([`arena.c`](../code/09_memory/lab/arena.c)):

```c
static void *arena_alloc(arena_t *a, size_t n, size_t align)
{
    uintptr_t cur = (uintptr_t)(a->base + a->used);
    uintptr_t aligned = (cur + (align - 1u)) & ~(uintptr_t)(align - 1u);
    size_t pad = (size_t)(aligned - cur);
    if (n > a->size - a->used || pad > a->size - a->used - n) {
        return NULL;                                  /* yer yok (taşmasız kontrol) */
    }
    a->used += pad + n;
    if (a->used > a->peak) {
        a->peak = a->used;
    }
    return (void *)aligned;
}
```

![arena: name ofset 0, vals ofset 8 (4'e hizalı), d ofset 24 (8'e hizalı), kullanım 32/64; 64 byte daha istenince NULL; reset sonrası kullanım 0, en yüksek 32; OK](../images/memory/10_lab_arena.png)

Kontrolü `a->used + pad + n > a->size` diye yazmak, çok büyük bir `n` için toplamayı taşırıp yanlışlıkla "sığar" dedirtebilir. Çıkarmalarla yazılmış hali taşmaz. Hizalama `(x + a - 1) & ~(a - 1)` kalıbıdır: `a - 1` alt bitleri seçen maske, `~(a - 1)` onları temizleyen maske ([Bölüm 5](05_bitwise_operations.md)); `align` 2'nin kuvveti olmalı.

<b>Lab 8.3 — Sızıntıyı bul.</b> [`leak.c`](../code/09_memory/lab/leak.c) 1000 çerçeveyi işliyor, her çerçevede 32 byte'lık bir tampon ayırıp bırakıyor. Program sonunda kaç blok açık kalıyor? Sızıntının yerini bul ve düzelt. Böyle hataları kod yapısıyla nasıl önlersin?

![leak: 1000 çerçeve, 100 hatalı, 100 blok ve 3200 byte açık; leak_fixed: 0 blok açık](../images/memory/11_lab_leak.png)

```bash
cd ~/Embedded_System/code/09_memory/lab
make leak && ./leak
make leak_fixed && ./leak_fixed
```

<b>Çözüm:</b> Her bozuk çerçevede (`copy[0] != 0xA5`) fonksiyon `tracked_free` çağırmadan dönüyor: 100 bozuk çerçeve = 100 blok, 3200 byte. Düzeltme o yola `free` eklemek. Yapısal önlemler: (1) tek çıkış noktası (`goto cleanup;` deseni: bütün hata yolları aynı temizlik koduna atlar); (2) tamponu çağıranın vermesi (fonksiyon hiç bellek ayırmaz); (3) burada olduğu gibi `malloc` hiç gerekmiyor: 32 byte'lık bir yerel dizi veya bir havuz bloğu yeterdi.

<b>Lab 8.4 — En kötü durum stack hesabı.</b> Bir projenin `.su` dosyalarından ve çağrı grafiğinden şu bilgiler çıkarıldı (FPU kullanılıyor):

```text
main (24) -> app_loop (40) -> parse_cmd (96) -> format_reply (152)
main (24) -> app_loop (40) -> log_write (64) -> uart_send (16)
USART2_IRQHandler (32) -> ring_put (8)              öncelik 5
SysTick_Handler (16)                                 öncelik 15 (en düşük)
```

İki kesme birbirini kesebilir mi? En kötü durum stack ihtiyacı nedir? `STACK_SIZE` olarak ne verirsin?

<b>Çözüm:</b> Ana kodun en derin yolu: 24 + 40 + 96 + 152 = 312 byte. Daha düşük sayı daha yüksek öncelik olduğu için USART2 kesmesi (5) SysTick'i (15) kesebilir, tersi olamaz. En kötü durum: ana kod en derinde, SysTick gelir, onu da USART2 keser. FPU kullanıldığı için her istisna çerçevesi 104 byte (+ olası 4 byte hiza):

```text
312                       ana kod
+ 108 + 16                SysTick: istisna çerçevesi + işleyici
+ 108 + 32 + 8            USART2: istisna çerçevesi + işleyici + ring_put
= 584 byte
```

Ölçülmemiş yollar (fonksiyon işaretçileri, kütüphane fonksiyonları) ve gelecekteki değişiklikler için en az %50–100 pay eklenir: 1 KB'lık bir `STACK_SIZE` makul bir başlangıçtır; stack boyama ile doğrulanır.

---

## 9.13 Mülakat Soruları ve Cevapları

<b>S1. Stack ile heap arasındaki farklar nelerdir?</b>

<b>İdeal cevap:</b> Stack, fonksiyon çağrılarının yerel değişkenlerini, kaydedilen register'larını ve dönüş adreslerini tutar; ayırma ve geri verme derleyicinin ürettiği `sub sp`/`add sp` ile otomatiktir, çok hızlıdır ve LIFO sırasındadır; ömür fonksiyonla sınırlıdır. Heap, programın açıkça istediği (`malloc`) ve açıkça bıraktığı (`free`) bellektir; ömür programcıya bağlıdır, ayırma süresi belirsizdir, parçalanma ve sızıntı olabilir. Cortex-M'de ikisi de aynı SRAM'dedir: linker script heap'i `.bss`'in arkasına, stack'i RAM'in sonuna koyar; stack aşağı, heap yukarı büyür. MCU'da ikisinin de taşması donanımca otomatik yakalanmaz.

<b>Mülakatçı neyi ölçüyor?</b> Kavramları bellek haritasıyla ilişkilendirebilmeni. "Stack hızlıdır, heap yavaştır" demek yetmez; neden (ayırma süresi, arama) ve gömülüdeki sonuçları beklenir.

---

<b>S2. Stack taşması nedir? Bir MCU'da nasıl tespit eder ve önlersin?</b>

<b>İdeal cevap:</b> Stack'in ayrılan alanı aşıp altındaki belleğe (heap, `.bss`, `.data`) yazmasıdır. MCU'da çoğu zaman sessizdir: global değişkenler bozulur, dönüş adresi ezilirse HardFault olur. Önleme: büyük yerel dizilerden, VLA'dan ve özyinelemeden kaçınmak; `-fstack-usage` ve `-Wstack-usage` ile statik analiz; en kötü durum hesabına kesmeleri dahil etmek. Tespit: stack boyama ile su seviyesi ölçmek, stack'in dibine kanarya koymak. Anında yakalama: stack'i RAM'in en altına yerleştirip taşmayı ayrılmış bölgede BusFault'a çevirmek veya MPU ile koruma bölgesi. RTOS'ta her görevin stack'i ayrı ölçülür (FreeRTOS `uxTaskGetStackHighWaterMark`, `configCHECK_FOR_STACK_OVERFLOW`).

---

<b>S3. Bir projenin stack boyutunu nasıl belirlersin?</b>

<b>İdeal cevap:</b> İki yönden. Statik: her fonksiyonun çerçevesini `-fstack-usage` ile al, çağrı grafiğindeki en derin yolu topla, her kesme öncelik seviyesi için istisna çerçevesini (32 byte; FPU'yla 104+) ve ISR'ın kendi yolunu ekle. Fonksiyon işaretçileri ve özyineleme bu hesabı zorlaştırır. Dinamik: stack'i boyayıp gerçekçi en kötü senaryolarda (en uzun komutlar, en yoğun kesme yükü) çalıştır, su seviyesini ölç. Sonuca güvenlik payı (%50–100) ekle ve ölçümü sahadaki cihazda periyodik olarak tekrarla.

---

<b>S4. Gömülü sistemlerde neden `malloc` kullanılmaz? Kullanılıyorsa nasıl?</b>

<b>İdeal cevap:</b> Parçalanma (uzun süre çalışan sistemde zamanla başarısızlık), belirsiz ayırma süresi (gerçek zamanlılığı bozar), sızıntı riski, NULL'u her yerde ele alma zorluğu, kesme/görev güvenliği (newlib `malloc`'u ISR'da çağrılamaz), RAM ihtiyacının derleme anında bilinememesi ve kod boyutu. MISRA C Rule 21.3 yasaklar. Kullanılıyorsa: sadece açılışta ayırıp hiç serbest bırakmamak (FreeRTOS `heap_1`); veya sabit boyutlu havuzlar; RTOS'ta kilitli ve istatistikli bir heap (`heap_4`) ve `vApplicationMallocFailedHook` ile başarısızlığın ele alınması.

<b>Sık yapılan hata:</b> "Yavaş olduğu için" demekle yetinmek. Asıl sorun parçalanma ve belirsizliktir.

---

<b>S5. (Canlı kodlama) Sabit boyutlu bloklar veren bir bellek havuzu yaz: `init`, `alloc`, `free`.</b>

<b>İdeal cevap:</b> Bloklar statik bir diziden; boş bloklar, her boş bloğun ilk kelimesinde bir sonrakinin adresini tutan bir listeye (free list) bağlı. `alloc` listenin başını alır, `free` bloğu başa ekler: ikisi de O(1). Konuşulması gerekenler: blok boyutunun işaretçiyi tutacak kadar büyük ve hizalı (8'in katı) olması; `free`'de işaretçinin havuza ait ve blok başı olduğunun kontrolü; çift `free`'nin tespiti (O(n) liste taraması veya bir bitmap); su seviyesi istatistiği; kesme ile ana kod arasında kullanılacaksa kritik bölge. Çözüm [9.10](#910-mini-proje)'da.

<b>Mülakatçı neyi ölçüyor?</b> İşaretçilerle rahat çalışmanı (boş bloğun içine işaretçi yazmak), hizalama bilgini ve kenar durumları (boş havuz, geçersiz `free`) kendiliğinden düşünmeni.

---

<b>S6. Bellek parçalanması (fragmentation) nedir? İç ve dış parçalanma farkı?</b>

<b>İdeal cevap:</b> Dış parçalanma: farklı boyutlarda ayırıp serbest bırakmak, boş belleği küçük, bitişik olmayan parçalara böler; toplam boş bellek yeterli olsa da büyük bir istek karşılanamaz. İç parçalanma: ayrılan bloğun istenenden büyük olması (yuvarlama, blok başlığı, sabit boyutlu havuzda küçük nesneye büyük blok vermek). Sabit boyutlu havuz dış parçalanmayı tamamen ortadan kaldırır, karşılığında iç parçalanmayı kabul eder. Çok havuzlu tasarım (32/128/512 byte) ikisini dengeler.

---

<b>S7. Bir fonksiyon içinde 4 KB'lık yerel bir dizi tanımlamak doğru mudur?</b>

<b>İdeal cevap:</b> Genellikle hayır. Tipik bir Cortex-M stack'i 1–8 KB'dır; 4 KB'lık tek bir çerçeve stack'i neredeyse tek başına doldurur, üstüne gelen bir kesme taşırır. Ayrıca kullanım `-fstack-usage` dışında görünmez. Seçenekler: dizi `static` (`.bss`'te, boyutu `size` çıktısında görünür; fonksiyon reentrant olmaz), modül düzeyinde statik tampon, havuzdan blok veya çağıranın verdiği tampon. Derleme sırasında `-Wstack-usage=N` ile bu tür fonksiyonları yakalarım.

---

<b>S8. Gömülü sistemde özyineleme (recursion) kullanır mısın?</b>

<b>İdeal cevap:</b> Genellikle hayır. Her çağrı yeni bir stack çerçevesi açar; derinlik veriye bağlıysa (liste uzunluğu, ağaç derinliği, gelen mesaj) stack ihtiyacı derleme anında sınırlanamaz ve taşma riski oluşur. MISRA C Rule 17.2 doğrudan ve dolaylı özyinelemeyi yasaklar. Derinliği küçük ve kesin sınırlı bir durumda (ör. en fazla 3 seviyeli bir menü) kabul edilebilir; bunu belgelerim ve stack hesabına eklerim. Diğer durumlarda döngü veya sabit boyutlu açık bir stack (dizi) ile iteratif çözüm yazarım. Derleyici bazen kuyruk özyinelemesini döngüye çevirir, ama buna güvenilmez.

---

<b>S9. Cortex-M'de bir kesme geldiğinde stack'te ne olur?</b>

<b>İdeal cevap:</b> İşlemci donanımsal olarak 8 kelimelik bir istisna çerçevesini o an kullanılan stack'e (Thread modunda MSP veya PSP) yazar: `R0`–`R3`, `R12`, `LR`, `PC`, `xPSR`. Kesilen kod FPU kullanıyorsa `S0`–`S15` ve `FPSCR` de eklenir (lazy stacking ile bu yazma ertelenebilir); toplam 26 kelime. Gerekirse 8 byte hizalama için bir kelime daha eklenir. LR'ye `EXC_RETURN` değeri yazılır; işleyici dönerken bu değer sayesinde çerçeve geri yüklenir. İşleyici Handler modunda her zaman MSP'yi kullanır; bu yüzden RTOS'ta bile kesmelerin stack ihtiyacı MSP'nin boyutuna eklenir. Bu donanım davranışı sayesinde ISR'lar sıradan C fonksiyonları olarak yazılabilir.

---

<b>S10. Bare-metal bir projede `malloc` çağırınca hangi fonksiyon çalışır? `undefined reference to _sbrk` hatası neden çıkar?</b>

<b>İdeal cevap:</b> newlib'in `malloc`'u (`_malloc_r`) boş bir blok bulamazsa heap'i büyütmek için `_sbrk`'i çağırır. Bu, işletim sistemine özgü bir "sistem çağrısı"dır ve bare-metal'de kütüphane onu sağlamaz; uygulama yazmalıdır. `_sbrk` yazılmadıysa link hatası çıkar. `_sbrk` linker script'in ayırdığı heap bölgesinden (`end`/`_sheap` ile `_eheap` arası) parça vermeli, sınırı aşınca `-1` döndürüp `errno = ENOMEM` yapmalıdır. Dikkat: `printf`, `sprintf`'in bazı biçimleri ve `strdup` gibi fonksiyonlar dolaylı olarak `malloc` çağırabilir.

---

<b>S11. MCU'da "segmentation fault" olur mu?</b>

<b>İdeal cevap:</b> O adla olmaz; MMU ve işletim sistemi yoktur. Geçersiz erişimin sonucu adrese bağlıdır: geçerli RAM içindeki yanlış bir adrese yazmak hiçbir hata vermez (en tehlikelisi), ayrılmış bir bölgeye erişmek BusFault üretir, MPU yapılandırılmışsa yasak bölgeye erişim MemManage fault, hizasız çoklu erişim veya geçersiz dallanma UsageFault üretir. Ayrı fault işleyicileri açılmadıysa hepsi HardFault'a dönüşür. Bir fault işleyicisi `CFSR`, `HFSR`, `BFAR`/`MMFAR` register'larını ve stack'teki istisna çerçevesinden PC'yi okuyarak hatanın yerini bulabilir. MPU, MCU'daki en yakın "segmentation fault" mekanizmasıdır.

---

<b>S12. Global değişkenler, yerel değişkenler ve `malloc` ile alınan bellek nerede durur? Kartın RAM'i yetmezse ilk neye bakarsın?</b>

<b>İdeal cevap:</b> İlk değerli global/static'ler `.data`'da (RAM, ilk değerleri Flash'ta), ilk değersizler `.bss`'te (RAM); yereller stack'te veya register'larda; `malloc` belleği heap'te. `const` veriler Flash'ta (`.rodata`). RAM yetmezse önce `arm-none-eabi-size` ve `nm --size-sort` ile en büyük `.data`/`.bss` sembollerine bakarım: değişmeyen tablolar `const` yapılmamış olabilir (RAM'den Flash'a taşınır), tamponlar gereğinden büyük olabilir, heap ihtiyaçtan fazla ayrılmış olabilir. Sonra stack su seviyesini ölçüp `STACK_SIZE`'ı gerçek ihtiyaca indiririm. Son çare olarak bazı verileri CCM'ye taşırım (DMA erişmiyorsa).

---

## 9.14 Kaynakça

<b>Standartlar ve belgeler</b>

- STMicroelectronics, <i>DS8626</i>, Rev 12. Bölüm 5, Figure 18 (bellek haritası).
- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 2.3 (bellek haritası, gömülü SRAM, CCM).
- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.1.2 (stack'ler), 2.3.7 (istisna girişi, dönüşü ve stack çerçevesi), 4.4.7 (`CCR.STKALIGN`).
- Arm, <i>AAPCS32</i>, IHI 0042, 2024Q3. Bölüm 6.1 (çekirdek register'lar, çağrılanın kaydetmesi gerekenler), 6.2.1 (stack kısıtları).
- GCC belgeleri: [`-fstack-usage`](https://gcc.gnu.org/onlinedocs/gcc/Developer-Options.html), [`-Wstack-usage`](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html), `-fcallgraph-info`, `-foptimize-sibling-calls`.
- newlib belgeleri: [System Calls](https://sourceware.org/newlib/libc.html#Syscalls) (`_sbrk` ve diğer stub'lar).
- MISRA C:2023, Rule 17.2 (özyineleme), Rule 18.8 (VLA), Rule 21.3 (dinamik bellek).
- Gerard J. Holzmann, ["The Power of 10: Rules for Developing Safety-Critical Code"](https://spinroot.com/gerard/pdf/P10.pdf), IEEE Computer, 2006 (Kural 1, 3).

<b>Kitaplar ve makaleler</b>

- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı. Bölüm 4.3 (stack), 8.4 (istisna sırası, stack çerçevesi), 13.3 (lazy stacking).
- Michael Barr, Anthony Massa, <i>Programming Embedded Systems</i>, 2. baskı, O'Reilly. Bellek bölümü.
- Interrupt (Memfault), ["Measuring Stack Usage the Hard Way"](https://interrupt.memfault.com/blog/measuring-stack-usage) ve ["From Zero to main(): Bare metal C"](https://interrupt.memfault.com/blog/zero-to-main-1).
- Interrupt (Memfault), ["Using the MPU to detect stack overflows"](https://interrupt.memfault.com/blog/fix-bugs-and-secure-firmware-with-the-mpu).
- FreeRTOS belgeleri: [Memory Management](https://www.freertos.org/a00111.html) (`heap_1` … `heap_5`), [Stack Usage and Stack Overflow Checking](https://www.freertos.org/Stacks-and-stack-overflow-checking.html).
- Niall Murphy, "Safe Memory Utilization", Embedded Systems Programming, 2000; Jack Ganssle, "The Embedded Muse" sayıları (stack boyama).

---

[← Bölüm 8: Struct, Union, Bit-field ve Register Haritalama](08_structs.md) · [İçindekiler](README.md) · [Bölüm 10: Önişlemci, Makrolar ve Inline Fonksiyonlar →](10_preprocessor.md)
