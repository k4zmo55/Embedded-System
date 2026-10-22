<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 13 — Linker Script ve Startup: İleri Konular

> <b>Bu bölümde:</b>
> - Map dosyasını okuyup her sembolün nereye, hangi dosyadan ve kaç byte olarak yerleştiğini bulacaksın.
> - Bir fonksiyonu RAM'den çalıştırmayı, veriyi CCM RAM'e koymayı ve reset'te silinmeyen (`.noinit`) değişken tanımlamayı öğreneceksin.
> - Vektör tablosunu bütün çevre birimi kesmeleriyle tamamlayacak, `SystemInit` ile FPU'yu açacaksın.
> - BOOT pinlerini, ST'nin hazır bootloader'ını ve vektör tablosunu VTOR ile taşımayı göreceksin.
> - C kütüphanesini (newlib-nano) projeye ekleyip `snprintf` kullanacaksın.
>
> <b>Ön koşul:</b> [Bölüm 2](02_build_system.md) — linker.ld ve startup.c, [Bölüm 12](12_build_process.md) — section'lar, `nm`, `size`.

---

[Bölüm 2](02_build_system.md)'deki linker script ve startup, programı çalıştırmaya yetiyordu. Bu bölümde ikisini bir ürün projesinde kullanılacak hale getiriyoruz. Bütün örnekler aynı iki dosyayı kullanıyor: [`code/13_linker_startup/common/linker.ld`](../code/13_linker_startup/common/linker.ld) ve [`common/startup.c`](../code/13_linker_startup/common/startup.c).

## 13.1 Map Dosyası

`nm` sembollerin adresini, `size` section'ların boyunu verir. <b>Map dosyası</b> ikisini birleştirir ve bir adım öteye gider: Her section'a hangi dosyadan ne geldiğini, linker script'teki her satırın sonucunu yazar. Linker'a `-Wl,-Map=dosya.map` ile ürettirilir.

İlk örnek ([`code/13_linker_startup/placement/`](../code/13_linker_startup/placement/)) bu bölümdeki özel yerleşimlerin hepsini kullanıyor. Önce derleyip sonuca bakalım:

![make: --print-memory-usage tablosu (FLASH 644 B, SRAM 88 B, CCMRAM 4 KB); size -Ax ile .isr_vector 0x8000000, .data 0x20000000, .noinit 0x20000054, .ccmram 0x10000000; make syms: led_toggle_ram 0x20000000'da, __led_toggle_ram_veneer 0x08000268'de](../images/linkstart/01_placement.png)

```bash
cd ~/Embedded_System/code/13_linker_startup/placement
make
make syms
```

En üstteki tablo `-Wl,--print-memory-usage` bayrağından geliyor: Her bellek bölgesinin ne kadarının dolduğunu her derlemede gösterir. Projen büyüdükçe en çok bakacağın satırlar bunlar.

Map dosyası uzundur; ihtiyacın olan yeri `grep` ile bulursun:

![grep Memory Configuration: FLASH, SRAM, CCMRAM bölgeleri, başlangıç adresleri, boyları ve izinleri; grep .data: .data 0x20000000, boy 0x14, load address 0x08000270; içinde main.o'dan 0x14 byte .ramfunc ve led_toggle_ram sembolü; _edata ve _sidata değerleri](../images/linkstart/02_map.png)

```bash
grep -A5 'Memory Configuration' placement.map
grep -A12 '^.data' placement.map
```

- <b>Memory Configuration:</b> linker.ld'deki `MEMORY` bloğunun linker tarafından anlaşılmış hali.
- <b>`.data 0x20000000 0x14 load address 0x08000270`:</b> Section RAM'de `0x2000 0000`'da çalışacak, ama Flash'ta `0x0800 0270`'te saklanıyor ([2.6](02_build_system.md#26-linkerld-neyi-nereye-koyacağını-söylemek)'daki `> SRAM AT> FLASH`). Bu iki adres arasındaki kopyalamayı startup yapıyor.
- <b>Girintili satırlar:</b> Section'a hangi dosyanın hangi parçası, kaç byte ile girdi. Burada `.data`'nın tamamı `main.o`'dan gelen `.ramfunc`: değişken değil, bir fonksiyon ([13.2](#132-özel-yerleşimler)).
- <b>`_edata = .` gibi satırlar:</b> Linker script'teki atamaların sonucu. Startup'ın kullandığı `_sidata`, `_sdata`, `_edata` değerlerini buradan okursun.

Map dosyasının diğer işe yarar kısımları:

| Ne arıyorsun? | Map dosyasında nerede? |
|---|---|
| Hangi fonksiyon Flash'ı dolduruyor? | `.text` altında her dosyanın satırı ve boyu |
| `--gc-sections` neyi attı? | `Discarded input sections` ([12.4](12_build_process.md#124-gcc-bayrakları)) |
| Bir kütüphane fonksiyonu neden bağlandı? | `Archive member included to satisfy reference by file (symbol)` |

---

## 13.2 Özel Yerleşimler

Derleyici her şeyi `.text`, `.data`, `.bss`'e koyar. Bazen bir değişkenin veya fonksiyonun başka bir yerde durmasını isteriz. Yöntem her zaman aynı: C tarafında `__attribute__((section("ad")))` ile kutuya bir ad ver, linker.ld'de o kutuyu istediğin yere koy.

```c
#define NOINIT   __attribute__((section(".noinit")))
#define CCMRAM   __attribute__((section(".ccmram")))
#define RAMFUNC  __attribute__((section(".ramfunc"), noinline))

NOINIT uint32_t s_boot_count;           /* reset'ten sonra eski değer kalır */
CCMRAM uint32_t s_ccm_buffer[1024];     /* 4 KB, CCM'de */

RAMFUNC void led_toggle_ram(void)
{
    GPIOD_ODR ^= (1u << 12);            /* bu komutlar RAM'den çalışır */
}
```

### RAM'den çalışan fonksiyon: `.ramfunc`

Kod normalde Flash'tan çalışır. Bir fonksiyonu RAM'e almak için iki sebep vardır:

- <b>Flash'a yazarken:</b> Flash silinirken veya yazılırken okunamaz; işlemci o sırada Flash'tan komut çekemez ve bekler. Flash'a yazan kod (bootloader, ayar saklama) RAM'den çalışmalıdır.
- <b>Zamanlamanın sabit olması:</b> Yüksek saat hızında Flash bekleme durumları (wait state) ister. RAM'den çalışan kodun süresi her seferinde aynıdır.

Fonksiyonun kodu bir yerde saklanmalı, açılışta RAM'e kopyalanmalı. Bu tam olarak `.data`'nın yaşadığı hayat; bu yüzden linker.ld'de `.ramfunc`'ı `.data`'nın içine koyduk:

```ld
    .data :
    {
        _sdata = .;
        *(.data*)
        *(.ramfunc*)                        /* RAM'de çalışacak kod: .data ile birlikte kopyalanır */
        . = ALIGN(4);
        _edata = .;
    } > SRAM AT> FLASH
```

Startup'ın kopyalama döngüsü değişmedi: `_sdata`..`_edata` arasını kopyalıyor, fonksiyon da bu aralıkta.

<b>Köprü (veneer).</b> `make syms` çıktısında bizim yazmadığımız bir sembol var: `__led_toggle_ram_veneer`. Thumb'ın `bl` komutu en çok ±16 MB uzağa atlayabilir. `main` Flash'ta (`0x0800 0188`), hedef RAM'de (`0x2000 0000`); arada yaklaşık 384 MB var. Linker bunu görünce araya küçük bir köprü koyar:

![objdump: __led_toggle_ram_veneer iki satır, ldr.w pc, [pc] ve .word 0x20000001; readelf -S: .data PROGBITS WAX, .bss .noinit .ccmram NOBITS WA](../images/linkstart/03_veneer.png)

```bash
arm-none-eabi-objdump -d placement.elf | grep -A3 'veneer>:'
arm-none-eabi-readelf -S placement.elf
```

`ldr.w pc, [pc]` hemen arkasındaki kelimeyi PC'ye yükler: `0x2000 0001`. En düşük bit 1: Thumb kodu ([2.7](02_build_system.md#27-startupc-resetten-maine)). `main`, köprüyü `bl` ile çağırır, köprü de RAM'e atlar. Bedeli birkaç saat çevrimi.

> [!NOTE]
> RAM'de kod olunca linker "LOAD segment with RWX permissions" uyarısı verir: aynı bölge hem yazılabilir hem çalıştırılabilir. Masaüstünde bu bir güvenlik açığıdır; burada bilinçli bir tercih. Makefile'da `-Wl,--no-warn-rwx-segments` ile susturduk.

### CCM RAM: `.ccmram`

STM32F407'de 128 KB'lık ana SRAM'in yanında `0x1000 0000`'da 64 KB'lık bir <b>CCM RAM</b> (core coupled memory) daha var. Sadece işlemcinin D-bus'ına bağlıdır ([12.6](12_build_process.md#126-bus-matrisi-kim-neye-erişir)):

| Özellik | Sonuç |
|---|---|
| İşlemci beklemeden erişir | Sık kullanılan tablolar, stack için iyi yer |
| DMA erişemez | DMA tamponları <b>buraya konmaz</b> (Bölüm 28) |
| I-bus'a bağlı değil | Kod buradan çalışmaz |

linker.ld'de ayrı bir bölge ve section:

```ld
MEMORY
{
    ...
    CCMRAM (rw)  : ORIGIN = 0x10000000, LENGTH = 64K
}
    .ccmram (NOLOAD) :                      /* CCM: startup sıfırlamaz, ilk değeri program verir */
    {
        *(.ccmram*)
        . = ALIGN(4);
    } > CCMRAM
```

`NOLOAD`: Bu section'ın Flash'ta bir kopyası yok. Startup sadece `_sbss`..`_ebss` arasını sıfırladığı için CCM'deki değişkenler açılışta <b>rastgele</b> değerlidir; programın kendisi ilk değer vermelidir. Yukarıdaki `readelf -S` çıktısında bunu görüyorsun: `.data` `PROGBITS` (dosyada içeriği var), `.ccmram` ve `.noinit` `NOBITS` (sadece yer ayrılmış).

### Reset'te silinmeyen değişken: `.noinit`

Reset butonuna bastığında RAM'in elektriği kesilmez; içindeki değerler durur. Onları silen startup'tır: `.data`'yı yeniden kopyalar, `.bss`'i sıfırlar. Bir değişken ikisinin de dışında kalırsa değeri reset'ten sağ çıkar:

```ld
    .noinit (NOLOAD) :                      /* NOLOAD: Flash'ta yok, startup dokunmaz */
    {
        *(.noinit*)
        . = ALIGN(4);
    } > SRAM
```

Kullanım yerleri: reset sayacı, "neden reset oldum?" bilgisi (watchdog mı, HardFault mu?), bootloader ile uygulama arasında mesaj. Dikkat: Kart ilk kez enerjilendiğinde bu alan rastgeledir; değeri geçerli saymadan önce bir imzayla kontrol et ([13.8](#138-mini-proje)'deki mini proje).

### Heap ve stack: yer kaldı mı?

[9.4](09_memory.md#94-heap-malloc-ve-free-nasıl-çalışır)'te heap'i gördük. linker.ld'de ona da bir alan ayırdık; boyu dışarıdan verilir, varsayılanı 0:

```ld
HEAP_SIZE = DEFINED(HEAP_SIZE) ? HEAP_SIZE : 0;
STACK_MIN = 4K;
    ...
    ._heap (NOLOAD) :
    {
        . = ALIGN(8);
        _sheap = .;
        end = .;                            /* newlib'in _sbrk'i heap'in başını bu adla arar */
        . = . + HEAP_SIZE;
        _eheap = .;
    } > SRAM

    ASSERT(_eheap + STACK_MIN <= _estack, "RAM yetmiyor: stack icin 4 KB kalmadi")
```

Stack RAM'in sonundan aşağı büyür; `.data`, `.bss`, `.noinit` ve heap de RAM'in başından yukarı. Aradaki boşluk stack'e kalır. `ASSERT` bu boşluk 4 KB'tan azsa bağlamayı durdurur: Taşma, kart üzerinde rastgele bir çökme olarak değil, derleme anında bir hata olarak görünür. Deneyelim:

![make HEAP=125K: ld hatası RAM yetmiyor: stack icin 4 KB kalmadi; collect2: error: ld returned 1 exit status](../images/linkstart/04_assert.png)

```bash
make clean; make HEAP=125K
```

`ASSERT` mesajında Türkçe karakter kullanmadık: ld mesajı olduğu gibi basar, terminalin kodlaması uymazsa bozuk görünür.

---

## 13.3 Tam Vektör Tablosu ve SystemInit

[Bölüm 2](02_build_system.md)'deki vektör tablosunda sadece 16 Cortex-M istisnası vardı. STM32F407'nin çevre birimlerinin kesmeleri onların arkasından gelir. Listenin tamamı RM0090'de:

![RM0090 Table 62: vektör tablosunun ilk sayfası; Reset 0x0000 0004, NMI, HardFault, ..., SysTick 0x0000 003C, sonra pozisyon 0 WWDG 0x0000 0040, PVD, TAMP_STAMP, RTC_WKUP, FLASH, RCC, EXTI0...](../images/linkstart/rm_vector_table.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 12.1.3, Table 62 "Vector table for STM32F405xx/07xx and STM32F415xx/17xx", s. 374</sub>

- ① <b>Reset</b>, adres `0x0000 0004`: tablonun ikinci kelimesi. İlk kelime (`0x0000 0000`) başlangıç SP değeri.
- ② <b>SysTick</b>, `0x0000 003C`: Cortex-M istisnalarının sonuncusu (16. giriş). "Position" sütunu boş: bunlar çekirdeğin istisnaları.
- ③ <b>WWDG</b>, position 0, `0x0000 0040`: ilk çevre birimi kesmesi. "Position" IRQ numarasıdır; NVIC register'larında bu numara kullanılır ([Bölüm 16](16_nvic.md)). Adresi `0x40 + 4 × position`.

Tablo 82 IRQ ile biter (son giriş position 81, FPU). 16 + 82 = 98 giriş, 392 byte; `size -Ax` çıktısındaki `.isr_vector 0x188` bu. Bu kadar satırı elle yazmak hata davetiyesi; [`tools/gen_startup.py`](../tools/gen_startup.py) listeyi RM0090'nin metninden okuyup `startup.c`'ye yazıyor:

```c
/* STM32F407 çevre birimi kesmeleri (RM0090 Table 62) */
void WWDG_IRQHandler             (void) __attribute__((weak, alias("Default_Handler")));
void PVD_IRQHandler              (void) __attribute__((weak, alias("Default_Handler")));
...
const vector_t vector_table[16 + 82] = {
    (vector_t)&_estack,
    Reset_Handler,
    ...
    SysTick_Handler,
    WWDG_IRQHandler,             /*  0: Window Watchdog interrupt */
    PVD_IRQHandler,              /*  1: PVD through EXTI line detection interrupt */
    ...
```

Her işleyici [2.7](02_build_system.md#27-startupc-resetten-maine)'deki gibi `weak` ve `Default_Handler`'a takma ad. Bir kesmeyi kullanmak için aynı adla bir fonksiyon yazman yeter: `void TIM2_IRQHandler(void) { ... }`. Adı yanlış yazarsan (`TIM2_IRQhandler`) linker hata vermez; kesme `Default_Handler`'ın sonsuz döngüsüne düşer. İşleyici adlarını `startup.c`'den kopyala.

### SystemInit: main'den önce sistem ayarı

Reset_Handler'a bir adım ekledik:

```c
void Reset_Handler(void)
{
    ...                                 /* 1. .data kopyala, 2. .bss sıfırla */
    SystemInit();                       /* 3. sistem ayarları */
    main();                             /* 4. uygulama */
    for (;;) {
    }
}

__attribute__((weak)) void SystemInit(void)
{
    SCB_CPACR |= (0xFu << 20);          /* CP10, CP11 = 11: FPU tam erişim */
    __asm__ volatile("dsb\n\tisb");
}
```

- <b>Neden main'den önce?</b> Bazı ayarlar programın geri kalanından önce yapılmalı. FPU kapalıyken tek bir `float` komutu UsageFault üretir ([11.9](11_cortex_m4.md#119-fpuyu-açmak)); derleyici `-mfloat-abi=hard` ile `main`'in ilk satırlarında bile FPU komutu kullanabilir.
- <b>Neden weak?</b> Varsayılan sürüm sadece FPU'yu açıyor. [Bölüm 14](14_rcc.md)'te saati 168 MHz'e çıkaran kendi `SystemInit`'imizi yazacağız; aynı adla yazılan normal fonksiyon weak olanın yerini alır, startup'a dokunmak gerekmez (Lab 13.3).
- `main` dönerse: Reset_Handler'ın sonundaki sonsuz döngüye düşer. Gömülü programda `main` dönmemeli; dönerse bunun bir hata olduğunu bil.

> [!NOTE]
> ST'nin hazır projelerinde (CubeMX) aynı iş `startup_stm32f407xx.s` adlı bir <b>assembly</b> dosyasında yapılır; içinde aynı vektör tablosu, aynı kopyalama ve sıfırlama döngüleri ve `SystemInit`, `main` çağrıları vardır. Cortex-M'de SP'yi donanım ayarladığı için ilk komuttan itibaren C çalışabilir; bu kitapta okunması kolay olduğu için C sürümünü kullanıyoruz.

---

## 13.4 Açılış: BOOT Pinleri ve VTOR

İşlemci reset'te vektör tablosunu `0x0000 0000`'da arar. Oysa Flash'ımız `0x0800 0000`'da. Bunu [2.6](02_build_system.md#26-linkerld-neyi-nereye-koyacağını-söylemek)'da "BOOT0 = 0 olduğu için orada Flash görünür" diye geçtik. Belgeye bakalım:

![RM0090 Bölüm 2.4 Table 2: BOOT1 x, BOOT0 0 → main flash; BOOT1 0, BOOT0 1 → system memory; BOOT1 1, BOOT0 1 → embedded SRAM; işlemci 0x0000 0000'dan SP'yi okur, 0x0000 0004'ten kodu başlatır](../images/pointers/rm_boot_alias.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 2.4 "Boot configuration", Table 2, s. 69–70</sub>

- ① <b>BOOT0 = 0:</b> Flash, `0x0000 0000`'a da görünür (alias). Kartta BOOT0 bir dirençle 0'a çekilidir; her zaman bu mod.
- ② İşlemci SP'yi `0x0000 0000`'dan, Reset adresini `0x0000 0004`'ten okur. Hangi bellek oraya eşlenmişse tablo onunkidir.

Diğer iki mod:

| Mod | `0x0000 0000`'da ne var? | Ne zaman kullanılır? |
|---|---|---|
| System memory (BOOT0 = 1, BOOT1 = 0) | ST'nin fabrikada yazdığı <b>bootloader</b> (`0x1FFF 0000`) | Debugger olmadan, UART veya USB üzerinden Flash'a program yüklemek |
| Embedded SRAM (BOOT0 = 1, BOOT1 = 1) | SRAM | Nadiren: programı RAM'e yükleyip denemek |

ST'nin bootloader'ı silinemez ve her çipte vardır: Flash'taki program bozulsa bile BOOT0'ı 1 yapıp çipi kurtarabilirsin.

### VTOR: tabloyu taşımak

Vektör tablosunun yeri sadece açılışta sabittir. Çekirdekteki <b>VTOR</b> register'ı (vector table offset register) tablonun adresini tutar ve değiştirilebilir:

![PM0214 Bölüm 4.4.4: VTOR register'ı; bit 29:9 TBLOFF, bit 8:0 ayrılmış; TBLOFF açıklaması: ofset, tablodaki giriş sayısına hizalanmalı, en az 128 kelime](../images/linkstart/pm_vtor.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.4.4 "Vector table offset register (VTOR)", s. 227</sub>

- ① TBLOFF alanı bit 29:9. Bit 8:0 her zaman 0: Tablonun adresi en az 512'nin katı olmalı.
- ② Hizalama kuralı: Tablo, giriş sayısını kapsayan 2'nin kuvveti kadar kelimeye hizalanır, en az 128 kelime. Bizim 98 girişimiz 128'e yuvarlanır: 128 × 4 = <b>512 byte</b> hizalama.

VTOR'un adresi `0xE000 ED08` (SCB'nin `0x08` ofseti). Ne zaman taşınır?

- <b>Bootloader + uygulama:</b> Flash'ın başında bir bootloader, `0x0800 8000`'de uygulama. Bootloader, uygulamaya atlamadan önce VTOR'u `0x0800 8000` yapar; yoksa kesmeler bootloader'ın işleyicilerine gider.
- <b>Kesme işleyicisini çalışma anında değiştirmek:</b> Tabloyu RAM'e kopyala, VTOR'u RAM'deki kopyaya çevir; artık girişler değiştirilebilir (Lab 13.2).

---

## 13.5 C Kütüphanesini Eklemek

Şimdiye kadar `-nostdlib` ile derledik: `printf`, `memcpy`, `malloc` yoktu. Gömülü dünyanın standart C kütüphanesi <b>newlib</b>'dir ve `arm-none-eabi-gcc` ile birlikte gelir. İki sürümü var: tam newlib ve küçük sistemler için <b>newlib-nano</b>.

Örnek ([`code/13_linker_startup/libc/`](../code/13_linker_startup/libc/)) tek bir `snprintf` çağrısı:

```c
char g_text[48];
...
    g_len = snprintf(g_text, sizeof g_text, "boot=%lu temp=%ld C",
                     (unsigned long)boot, (long)temp);
```

İki sürümle derleyip boyutları karşılaştıralım:

![make sizes: libc_full.elf text 32348 data 1744 bss 1456; libc_nano.elf text 3156 data 84 bss 1092](../images/linkstart/05_libc.png)

```bash
cd ~/Embedded_System/code/13_linker_startup/libc
make sizes
```

Tek bir `snprintf` tam newlib ile 32 KB, newlib-nano ile 3 KB. Nano'nun `printf`'i `float` basmaz (istenirse `-u _printf_float` ile eklenir) ve daha basit bir `malloc` kullanır; gömülü projelerin çoğu için yeterlidir.

Makefile'daki önemli satırlar:

```make
LDFLAGS = $(CPU) -nostartfiles -T $(COMMON)/linker.ld -Wl,--defsym=HEAP_SIZE=1K -Wl,--gc-sections
SRCS    = main.c $(COMMON)/startup.c $(COMMON)/syscalls.c
	$(CC) $(CFLAGS) $(LDFLAGS) --specs=nano.specs $(SRCS) -o libc_nano.elf
```

| Bayrak | Anlamı |
|---|---|
| `-nostdlib` yerine `-nostartfiles` | Kütüphaneleri bağla, ama kütüphanenin kendi açılış kodunu (`crt0`) bağlama: açılış bizim `startup.c` |
| `--specs=nano.specs` | newlib yerine newlib-nano |
| `--defsym=HEAP_SIZE=1K` | linker.ld'deki heap alanı: `snprintf` içeride `malloc` kullanabilir |
| `syscalls.c` | newlib'in işletim sisteminden beklediği fonksiyonlar (aşağıda) |

### syscalls: işletim sistemi yerine biz

newlib bir masaüstü kütüphanesi gibi düşünür: Bellek isteyeceği, çıktı yazacağı bir işletim sistemi olduğunu varsayar. Bu işleri birkaç küçük fonksiyona bırakır; işletim sistemi olmadığı için onları biz yazarız ([`common/syscalls.c`](../code/13_linker_startup/common/syscalls.c)):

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

int _write(int fd, const char *buf, int len)
{
    (void)fd;
    (void)buf;
    return len;                             /* şimdilik çıktıyı at (Bölüm 22: UART) */
}
```

| Fonksiyon | Kim çağırır? | Bizim sürüm |
|---|---|---|
| `_sbrk` | `malloc`: "heap'i büyüt" | linker.ld'deki `_sheap`..`_eheap` arasından verir, bitince hata |
| `_write` | `printf`, `puts` | Şimdilik çıktıyı atar; Bölüm 22'de UART'a gönderecek |
| `_read`, `_close`, `_fstat`, `_isatty`, `_lseek` | Dosya işlemleri | Dosya sistemi yok: boş sürümler |

`_sbrk`'in heap'i linker.ld'deki sınırla kısıtlaması önemli: Sınırsız bir `_sbrk` heap'i stack'in içine kadar büyütebilir.

Hazır bir çözüm de var: `--specs=nosys.specs` bu fonksiyonların boş sürümlerini bağlar, ama her biri için "is not implemented and will always fail" uyarısı verir ve `_sbrk`'i sınırsızdır. Kendi `syscalls.c`'miz hem uyarısız hem güvenli.

> [!NOTE]
> Masaüstündeki C açılış kodu `main`'den önce bir iş daha yapar: `__libc_init_array()` ile "main'den önce çalışacak" fonksiyonları çağırır (C++'taki global nesnelerin kurucuları, `__attribute__((constructor))`). Bizim startup bunu yapmıyor; C++ kullanacaksan Reset_Handler'a `SystemInit`'ten sonra bu çağrıyı ekle.

---

## 13.6 Özet

- Map dosyası (`-Wl,-Map=...`) her section'a hangi dosyadan ne girdiğini ve linker script atamalarının sonucunu gösterir. `--print-memory-usage` bölgelerin doluluğunu her derlemede yazar.
- Özel yerleşim: C'de `section("ad")`, linker.ld'de o section'ı istenen bölgeye koy.
- `.ramfunc`: `.data`'nın içinde; startup kopyalar. Flash'tan RAM'e çağrı için linker köprü (veneer) ekler.
- `.ccmram`: 64 KB, hızlı, DMA erişemez, kod çalışmaz; `NOLOAD`, startup sıfırlamaz.
- `.noinit`: Startup dokunmaz; değer reset'ten sağ çıkar. İlk enerjide rastgeledir, imzayla kontrol et.
- `ASSERT` RAM taşmasını derleme anında yakalar.
- Tam vektör tablosu: 16 istisna + 82 IRQ = 98 giriş; IRQ'nun adresi `0x40 + 4 × position`. İşleyiciler weak; aynı adla yazınca yer değiştirir.
- `SystemInit` main'den önce çalışır; varsayılan sürüm FPU'yu açar.
- BOOT0 = 0: Flash `0x0000 0000`'da görünür. BOOT0 = 1: ST bootloader'ı. VTOR tabloyu taşır; adres 512'nin katı.
- newlib-nano: `--specs=nano.specs`, `-nostartfiles`, kendi `syscalls.c`'miz (`_sbrk`, `_write`...).

| Akılda kalsın | |
|---|---|
| Bellek doluluğu | `-Wl,--print-memory-usage` |
| RAM'de çalışan fonksiyon | `section(".ramfunc")` + `.data` içinde |
| Reset'te kalan değişken | `section(".noinit")` + `NOLOAD` |
| IRQ vektör adresi | `0x40 + 4 × IRQn` |
| VTOR | `0xE000 ED08`, adres 512'nin katı |
| C kütüphanesi | `--specs=nano.specs -nostartfiles` + `syscalls.c` |

---

## 13.7 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Kesme gelince program `Default_Handler`'da takılıyor | İşleyici adı yanlış yazılmış; weak varsayılan kullanıldı | Adı `startup.c`'den kopyala; `nm` ile işleyicinin `T` (kendi) mi `W` (weak) mi olduğuna bak |
| `undefined reference to memcpy` (Reset_Handler'da), `-nostdlib` ile | Derleyici kopyalama döngüsünü `memcpy` çağrısına çevirdi | `-ffreestanding` ile derle veya `memcpy`'yi sağla |
| CCM'deki dizi açılışta rastgele değerli | `.ccmram` `NOLOAD`; startup sıfırlamıyor | Kullanmadan önce ilk değer ver |
| DMA, CCM'deki tamponu okuyamıyor | CCM sadece işlemcinin D-bus'ında | DMA tamponlarını ana SRAM'e koy |
| VTOR'u değiştirdikten sonra kesmeler HardFault | Tablo 512'ye hizalı değil veya kopyalanmamış | `aligned(512)`, önce kopyala sonra VTOR |
| `.noinit` sayacı ilk açılışta saçma değerde | İlk enerjide RAM rastgele | İmza (magic) değeriyle kontrol |
| `printf` hiçbir şey basmıyor | `_write` çıktıyı atıyor | Bölüm 22'de UART'a yönlendirilecek |
| Linker: "RAM yetmiyor: stack icin 4 KB kalmadi" | Heap + değişkenler RAM'i doldurdu | `HEAP_SIZE`'ı küçült, büyük dizileri CCM'e taşı |

---

## 13.8 Mini Proje

### Gereksinim

"Kaç kez reset oldum?" sayacı. Kart her reset'te (B2 butonu) sayacı bir artırsın ve alt 4 bitini LED'lerde ikilik olarak göstersin: yeşil = bit 0, turuncu = bit 1, kırmızı = bit 2, mavi = bit 3. Kartın elektriği kesilip verilince sayaç sıfırdan başlasın.

### Tasarım

Sayaç `.noinit`'te durur: Startup onu ne kopyalar ne sıfırlar. Elektrik ilk geldiğinde RAM rastgeledir; "geçerli bir sayaç var mı?" sorusunu yanına konan sabit bir imza (magic) cevaplar. Rastgele 32 bitin tam olarak imzaya eşit çıkma ihtimali 4 milyarda 1.

```text
açılış ──> magic == 0xB007C0DE ? ──evet──> count++           (reset)
                │
               hayır ──> magic = 0xB007C0DE, count = 0        (ilk enerji)
```

### Kod

[`code/13_linker_startup/mini/main.c`](../code/13_linker_startup/mini/main.c):

```c
#define NOINIT        __attribute__((section(".noinit")))
#define BOOT_MAGIC    0xB007C0DEu       /* "ilk açılış değil" imzası */

typedef struct {
    uint32_t magic;
    uint32_t count;
} boot_info_t;

NOINIT boot_info_t g_boot;

static void leds_show(uint32_t value)
{
    GPIOD_ODR = (GPIOD_ODR & ~(0xFu << 12))             /* ODR12..15 = 0 */
              | ((value & 0xFu) << 12);                 /* alt 4 bit -> PD12..PD15 */
}

int main(void)
{
    if (g_boot.magic != BOOT_MAGIC) {   /* ilk enerji: RAM'de rastgele değer var */
        g_boot.magic = BOOT_MAGIC;
        g_boot.count = 0;
    } else {                            /* reset: eski değer duruyor */
        g_boot.count++;
    }

    leds_init();
    leds_show(g_boot.count);

    for (;;) {
    }
}
```

Sayaç ve imza tek bir struct'ta: Linker ikisini yan yana koyar, ikisi birlikte geçerli ya da geçersiz olur.

### Test

![make: text 608, bss 8; g_boot 0x20000000 B; map dosyasında .noinit 0x20000000, 8 byte, main.o'dan, g_boot sembolü](../images/linkstart/06_mini.png)

```bash
cd ~/Embedded_System/code/13_linker_startup/mini
make
grep -A3 '^.noinit' resetcount.map
make flash
```

`size`'ın `bss` sütunundaki 8 byte `.noinit`: `size` bütün `NOBITS` section'ları `bss` sayar. Map dosyası doğrusunu söylüyor: `g_boot` `.noinit`'te.

Beklenen davranış: İlk yüklemeden sonra LED'ler sönük (imza yok, sayaç 0). Her B2 basışında ikilik sayı bir artar; 15'ten sonra 0'a döner. USB kablosunu çıkarıp takınca sayaç yeniden 0'dan başlar. Programı yeniden yüklemek de bir reset'tir: RAM silinmediği için sayaç kaldığı yerden devam eder.

---

## 13.9 Teorik Değerlendirme Soruları

1. Map dosyasında `.data 0x20000000 0x14 load address 0x08000270` satırı ne söyler?
2. `.ramfunc` section'ı linker script'te neden `.data`'nın içine konur?
3. `.noinit` ve `.ccmram` section'ları neden `NOLOAD`? Bu, açılıştaki değerleri için ne demek?
4. TIM2'nin IRQ numarası 28'dir. Vektör tablosundaki adresi nedir?
5. VTOR'a yazılacak adres neden 512'nin katı olmalı?
6. `-nostdlib` ile `-nostartfiles` arasındaki fark nedir?

### Cevap Anahtarı

1. `.data` section'ı RAM'de `0x2000 0000`'da çalışacak, boyu `0x14` byte, içeriği Flash'ta `0x0800 0270`'te saklanıyor. Startup bu 20 byte'ı Flash'tan RAM'e kopyalar.
2. Fonksiyonun kodu Flash'ta saklanıp açılışta RAM'e kopyalanmalı; `.data` tam olarak böyle işler. `.data`'nın içine konunca startup'ın kopyalama döngüsü onu da kopyalar, ayrıca kod gerekmez.
3. `NOLOAD`: Flash'ta içerikleri yok, sadece RAM'de yer ayrılır. `_sbss`..`_ebss` aralığının dışında oldukları için startup sıfırlamaz da. Açılıştaki değerleri RAM'de ne varsa odur: ilk enerjide rastgele, reset'ten sonra eski değer.
4. `0x40 + 4 × 28` = `0x40 + 0x70` = `0x0000 00B0`.
5. VTOR'un bit 8:0'ı ayrılmıştır ve 0'dır. Tablo, giriş sayısını kapsayan 2'nin kuvvetine hizalanmalı: 98 giriş → 128 kelime → 512 byte.
6. `-nostdlib`: Ne açılış dosyaları (`crt0`) ne kütüphaneler (libc, libgcc) bağlanır. `-nostartfiles`: Kütüphaneler bağlanır, sadece açılış dosyaları bağlanmaz.

---

## 13.10 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/13_linker_startup/lab/`](../code/13_linker_startup/lab/).

<b>Lab 13.1 — Nereye yerleşir?</b> Bu bölümün `linker.ld`'siyle derlenen aşağıdaki her tanım için söyle: Hangi section? Flash mı, RAM mı, CCM mi? Açılışta değeri ne?

```c
const uint16_t sine[256] = { ... };                 /* (a) */
uint8_t rx_buf[512];                                /* (b) */
uint32_t baud = 115200;                             /* (c) */
__attribute__((section(".noinit"))) uint32_t err;   /* (d) */
__attribute__((section(".ccmram"))) float fft[1024];/* (e) */
void f(void) { static int calls; char tmp[8]; }     /* (f) calls, (g) tmp */
```

<b>Çözüm:</b>

| | Section | Bellek | Açılışta |
|---|---|---|---|
| (a) | `.rodata` (`.text`'in içinde) | Flash | Derleme anındaki değerler; RAM'de yer kaplamaz |
| (b) | `.bss` | RAM | 0 (startup sıfırlar) |
| (c) | `.data` | RAM, kopyası Flash'ta | 115200 (startup kopyalar) |
| (d) | `.noinit` | RAM | İlk enerjide rastgele, reset'te eski değer |
| (e) | `.ccmram` | CCM | Rastgele; program ilk değer vermeli |
| (f) | `.bss` | RAM | 0; `static` yerel değişken globallerle aynı yerde yaşar |
| (g) | Section yok | Stack | Belirsiz; her çağrıda yeniden ayrılır |

<b>Lab 13.2 — Vektör tablosunu RAM'e taşı.</b> Flash'taki vektör tablosunu RAM'e kopyala, VTOR'u kopyaya çevir ve SysTick işleyicisini çalışma anında `blink_handler` olarak ata. SysTick 0,25 saniyede bir kesme üretsin; yeşil LED yanıp sönsün.

<b>Çözüm</b> ([`vtor_ram.c`](../code/13_linker_startup/lab/vtor_ram.c), `make vtor_ram.elf`):

```c
extern const vector_t vector_table[VECTOR_COUNT];      /* startup.c, Flash'ta */

/* 98 giriş -> 128 giriş -> 512 byte hizalama */
__attribute__((aligned(512))) static vector_t s_ram_vectors[VECTOR_COUNT];

    for (uint32_t i = 0; i < VECTOR_COUNT; i++) {
        s_ram_vectors[i] = vector_table[i];             /* tabloyu RAM'e kopyala */
    }
    s_ram_vectors[SYSTICK_IRQ] = blink_handler;         /* SysTick işleyicisini değiştir */

    __asm__ volatile("cpsid i" ::: "memory");           /* taşıma sırasında kesme gelmesin */
    SCB_VTOR = (uint32_t)s_ram_vectors;                 /* TBLOFF: tablonun yeni adresi */
    __asm__ volatile("dsb\n\tisb\n\tcpsie i" ::: "memory");
```

![make vtor_ram.elf: text 664, bss 392; s_ram_vectors 0x20000000 b, vector_table 0x08000000 R](../images/linkstart/07_vtor.png)

`s_ram_vectors` `0x2000 0000`'da: 512'nin katı. SysTick'in kendisi [Bölüm 18](18_systick.md)'in konusu; burada sadece işleyicinin tablodan bulunduğunu görmek için kullanıyoruz. `startup.c`'deki `SysTick_Handler` hâlâ `Default_Handler`; tablo taşınmasaydı LED yanıp sönmez, program sonsuz döngüde takılırdı.

<b>Lab 13.3 — Kendi SystemInit'in.</b> Startup'ı değiştirmeden `SystemInit`'in yerine kendi sürümünü koy: FPU'yu açsın ve `main`'e gelmeden mavi LED'i yaksın. `main` bir `float` çarpması yapsın. Linker'ın senin sürümünü seçtiğini `nm` ile doğrula.

<b>Çözüm</b> ([`systeminit.c`](../code/13_linker_startup/lab/systeminit.c), `make systeminit.elf`):

```c
void SystemInit(void)                                   /* weak değil: startup'takini ezer */
{
    SCB_CPACR |= (0xFu << 20);                          /* CP10, CP11 = 11: FPU tam erişim */
    __asm__ volatile("dsb\n\tisb");

    RCC_AHB1ENR |= (1u << 3);                           /* GPIODEN = 1 */
    GPIOD_MODER = (GPIOD_MODER & ~(3u << 30)) | (1u << 30);  /* MODER15 = 01: çıkış */
    GPIOD_ODR |= (1u << 15);                            /* mavi LED: "SystemInit çalıştı" */
}
```

```text
$ arm-none-eabi-nm systeminit.elf | grep SystemInit
08000188 T SystemInit
```

`T`: güçlü tanım; startup'taki weak sürüm (`W`) kullanılmadı. Bu dosya `-mfpu=fpv4-sp-d16 -mfloat-abi=hard` ile derleniyor: `main`'deki çarpma `vmul.f32` komutu. FPU'yu açan satırı silersen mavi LED yine yanar, ama program bu komutta UsageFault'a düşer; GDB ile durdurduğunda `Default_Handler`'da olduğunu görürsün.

---

## 13.11 Mülakat Soruları ve Cevapları

<b>S1. `const` bir dizi nereye yerleşir? `const` olmayan, ilk değerli bir dizi?</b>

<b>İdeal cevap:</b> `const` dizi `.rodata`'ya gider; linker script onu Flash'a koyar, RAM'de yer kaplamaz. İlk değerli ama `const` olmayan dizi `.data`'dadır: RAM'de yaşar, ilk değerleri Flash'ta saklanır ve startup onları açılışta kopyalar; yani hem Flash'ta hem RAM'de yer kaplar. Büyük tablolar (sinüs, CRC, font) bu yüzden `const` yapılır.

<b>Sık yapılan hata:</b> "`const` değişken RAM'de ama değiştirilemez" demek.

<b>Mülakatçı neyi ölçüyor?</b> Kaynak kodun bellek haritasına nasıl dönüştüğünü bilip bilmediğini.

---

<b>S2. Gömülü bir programda `main` dönerse ne olur?</b>

<b>İdeal cevap:</b> Dönecek bir işletim sistemi yok; ne olacağını startup kodu belirler. Bizim startup'ta Reset_Handler'ın sonundaki sonsuz döngüye düşer; bazı startup'larda `exit()` çağrılır veya işlemci HardFault'a gider. Her durumda program durmuş olur, kesmeler çalışmaya devam edebilir. Bu yüzden gömülü `main` bir sonsuz döngüyle biter.

---

<b>S3. Vektör tablosu çalışma anında taşınabilir mi? Ne için?</b>

<b>İdeal cevap:</b> Evet, Cortex-M3/M4'te VTOR register'ıyla (`0xE000 ED08`). Adres, giriş sayısını kapsayan 2'nin kuvvetine hizalı olmalı (STM32F407'de 512 byte). İki tipik kullanım: (1) Bootloader, uygulamaya atlamadan önce VTOR'u uygulamanın tablosuna çevirir. (2) Tablo RAM'e kopyalanır, işleyiciler çalışma anında değiştirilir. Değiştirirken kesmeleri kapatmak ve `dsb`/`isb` ile değişikliğin etkili olmasını beklemek gerekir.

<b>Sık yapılan hata:</b> Bootloader'dan atlarken VTOR'u ayarlamayı unutmak: Uygulamanın kesmeleri bootloader'ın işleyicilerine gider.

---

<b>S4. Reset'ten sonra değeri korunan bir değişken nasıl tanımlanır?</b>

<b>İdeal cevap:</b> Değişkeni startup'ın kopyalamadığı ve sıfırlamadığı bir section'a koyarım: `__attribute__((section(".noinit")))` ve linker script'te `.noinit (NOLOAD)` olarak `.bss`'in dışında, RAM'e. Reset'te RAM'in elektriği kesilmediği için değer kalır. İlk enerjide değer rastgele olduğu için yanına bir imza (magic) koyup geçerliliği kontrol ederim. Reset sebebini, hata kodunu veya bootloader'a mesajı saklamak için kullanılır.

---

<b>S5. newlib-nano nedir? Gömülü projede `printf` kullanmak için ne gerekir?</b>

<b>İdeal cevap:</b> newlib-nano, `arm-none-eabi-gcc` ile gelen newlib C kütüphanesinin boyut için küçültülmüş sürümüdür (`--specs=nano.specs`): `printf` varsayılan olarak `float` basmaz, `malloc` basittir. Tek bir `snprintf` tam newlib'de ~32 KB, nano'da ~3 KB tutar. `printf` için ayrıca syscalls gerekir: `_write` çıktıyı bir yere (UART, SWO) gönderir, `_sbrk` `malloc`'a heap verir. İşletim sistemi olmadığı için bunları uygulama yazar.

<b>Mülakatçı neyi ölçüyor?</b> Kütüphane ile donanım arasındaki bağın (syscalls) farkında olup olmadığını.

---

<b>S6. Bir fonksiyonu neden RAM'den çalıştırırsın? Nasıl?</b>

<b>İdeal cevap:</b> İki sebep: Flash silinir veya yazılırken ondan komut okunamaz, bu yüzden Flash'a yazan kod RAM'den çalışmalı; ve RAM'den çalışan kodun süresi Flash bekleme durumlarından etkilenmez. Yöntem: Fonksiyonu `section(".ramfunc")` ile işaretler, linker script'te bu section'ı `.data`'nın içine koyarım; startup `.data` ile birlikte onu da Flash'tan RAM'e kopyalar. Flash'tan RAM'e mesafe `bl`'nin menzilini aştığı için linker araya bir köprü (veneer) ekler.

---

## 13.12 Kaynakça

- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 2.4 (boot yapılandırması), 12.1.3 (vektör tablosu, Table 62).
- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.3.4 (vektör tablosu), 4.4.4 (VTOR), 4.6.1 (CPACR).
- STMicroelectronics, AN2606 <i>STM32 microcontroller system memory boot mode</i> (ST bootloader'ı).
- GNU ld belgeleri: [Scripts](https://sourceware.org/binutils/docs/ld/Scripts.html) (`NOLOAD`, `ASSERT`, `AT>`), [Options](https://sourceware.org/binutils/docs/ld/Options.html) (`-Map`, `--print-memory-usage`, `--defsym`).
- newlib belgeleri: [System Calls](https://sourceware.org/newlib/libc.html#Syscalls).
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı. Vektör tablosu, VTOR, startup kodu ve C kütüphanesi konuları.
- Interrupt (Memfault), ["From Zero to main(): Bare metal C"](https://interrupt.memfault.com/blog/zero-to-main-1) ve ["From Zero to main(): Bootstrapping libc with Newlib"](https://interrupt.memfault.com/blog/boostrapping-libc-with-newlib).

---

[← Bölüm 12: Derleme Süreci ve Bellek Haritası](12_build_process.md) · [İçindekiler](README.md) · [Bölüm 14: RCC: Saat Ağacı ve Çevre Birimi Saatleri →](14_rcc.md)
