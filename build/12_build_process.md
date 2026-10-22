<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 12 — Derleme Süreci ve Bellek Haritası

> <b>Bu bölümde:</b>
> - Bir `.c` dosyasının makine koduna dönüşürken geçtiği dört aşamayı (önişleme, derleme, assembly, bağlama) ara dosyalarıyla göreceksin.
> - Nesne dosyasının içine bakacak, linker'ın "boş bıraktığı" adresleri nasıl doldurduğunu izleyeceksin.
> - ELF, BIN ve HEX dosyalarının farkını öğreneceksin.
> - En önemli GCC bayraklarını (optimizasyon, uyarılar, kullanılmayan kodu atma) gerçek boyut çıktılarıyla karşılaştıracaksın.
> - Cortex-M'nin adres uzayını, STM32F407'nin bus yapısını ve bit-banding'i öğreneceksin.
> - Mini projede şablon Makefile'a debug ve release yapılandırması ekleyeceksin.
>
> <b>Ön koşul:</b> [Bölüm 2](02_build_system.md) — Makefile ve linker script, [Bölüm 11](11_cortex_m4.md) — Thumb komutları.

---

## 12.1 Dört Aşama

[Bölüm 2](02_build_system.md)'de `gcc -c` ile derleyip linker ile bağladık. Aslında `gcc` tek bir program değil, dört aracı sırayla çalıştıran bir <b>sürücüdür</b>:

```text
main.c ──(önişlemci)──> main.i ──(derleyici)──> main.s ──(assembler)──> main.o
                                                                           │
util.o, startup.o ────────────────────────────────────(linker)──────────> prog.elf
```

| Aşama | Ne yapar? | Durmak için | Çıktı |
|---|---|---|---|
| Önişleme | `#include`'ları kopyalar, makroları açar ([Bölüm 10](10_preprocessor.md)) | `-E` | `.i`: saf C metni |
| Derleme | C'yi assembly'ye çevirir | `-S` | `.s`: assembly metni |
| Assembly | Assembly'yi makine koduna çevirir | `-c` | `.o`: nesne dosyası |
| Bağlama | `.o`'ları birleştirir, adres verir | (hiçbiri) | `.elf` |

Bu bölümün ilk örneği iki dosyalı küçük bir program ([`code/12_build_process/stages/`](../code/12_build_process/stages/)): `main.c`, `util.c`'deki `scale()` fonksiyonunu çağırıyor:

```c
/* util.h */
#define SCALE_NUM   3u
extern uint32_t g_calls;
uint32_t scale(uint32_t x);

/* main.c */
#include "util.h"
volatile uint32_t g_result;

int main(void)
{
    g_result = scale(14u);
    for (;;) {
    }
}
```

`make stages` aşamaları tek tek çalıştırıp her birinin çıktısını bırakıyor:

![make stages: -E ile main.i, -S ile main.s, -c ile main.o; main.i'nin sonunda include ve makro kalmamış C kodu; main.s'te bl scale satırı](../images/buildproc/01_stages.png)

```bash
cd ~/Embedded_System/code/12_build_process/stages
make stages
tail -7 main.i
grep -A9 '^main:' main.s
```

- `main.i`: `#include` yok, makrolar açılmış; derleyiciye giden saf C. (Dosyanın başında `util.h` ve `stdint.h`'nin içeriği var.)
- `main.s`: Okunabilir assembly. `bl scale` satırında dikkat: `scale` başka bir dosyada; derleyici onun nerede olduğunu bilmiyor, sadece <b>adını</b> yazıyor.
- `main.o`: Makine kodu. Henüz çalıştırılamaz: adresler eksik.

<b>`arm-none-eabi` adı:</b> Bu araçlar bilgisayarda (x86) çalışıp ARM için kod üretir; buna <b>çapraz derleme</b> (cross-compile) denir. Ad, hedefi söyler: `arm` (mimari), `none` (işletim sistemi yok), `eabi` (Arm'ın gömülü çağrı kuralı).

---

## 12.2 Nesne Dosyası ve Bağlama

Bir nesne dosyasının içinde makine kodundan fazlası vardır: section'lar, bir sembol tablosu ve linker'a bırakılmış "notlar". Üç araçla bakalım:

![readelf -S main.o: .text, .rel.text, .data ve .bss section'ları, hepsinin adresi 0; nm main.o: g_result B, main T, scale U; objdump -dr: bl 0 <scale> altında R_ARM_THM_CALL scale ve .word 0 altında R_ARM_ABS32 .bss](../images/buildproc/02_object.png)

```bash
arm-none-eabi-readelf -S main.o
arm-none-eabi-nm main.o
arm-none-eabi-objdump -dr main.o
```

- <b>`readelf -S`</b>: Section'lar ([2.6](02_build_system.md#26-linkerld-neyi-nereye-koyacağını-söylemek)). Hepsinin adresi `00000000`: Nesne dosyası henüz belleğin neresine konacağını bilmez.
- <b>`nm`</b>: Sembol tablosu. `T` kod, `B` `.bss`. <b>`U`</b> "undefined" demektir: `scale` bu dosyada kullanılıyor ama tanımı yok.
- <b>`objdump -dr`</b>: `bl 0 <scale>`; çağrının hedefi 0. Hemen altındaki kırmızı satır bir <b>relocation</b> kaydıdır: "Bu komuttaki adresi, `scale`'in gerçek adresi belli olunca doldur." `.word 0` altındaki kayıt da `g_result`'un adresi için aynı notu bırakıyor.

Linker bütün `.o` dosyalarını yan yana koyar, linker script'e göre her section'a adres verir ve bu notlardaki boşlukları doldurur. Buna <b>bağlama</b> (link) denir. Sonuç:

![objdump -d prog.elf: main 0x08000040'ta, bl 8000054 <scale> artık gerçek adres; nm: main 0x08000040, scale 0x08000054, g_result 0x20000000, g_calls 0x20000004](../images/buildproc/03_linked.png)

```bash
make
arm-none-eabi-objdump -d prog.elf | grep -A8 '<main>:'
arm-none-eabi-nm -n prog.elf | grep -E 'main|scale|g_'
```

`bl 8000054 <scale>`: Adres doldu. Kod Flash'ta (`0x0800 xxxx`), değişkenler RAM'de (`0x2000 xxxx`).

Linker hataları da bu adımdan gelir: Bir `U` sembolün tanımını hiçbir dosyada bulamazsa "undefined reference", iki dosyada bulursa "multiple definition" der ([6.6](06_keywords.md#66-extern-ve-bağlantı-birden-fazla-dosyada-çalışmak)).

---

## 12.3 ELF, BIN, HEX: Karta Ne Yüklenir?

`make` üç dosya üretti:

![ls -l: prog.elf 9736 byte, prog.bin 204 byte, prog.hex 628 byte; xxd prog.bin'in ilk 16 byte'ı vektör tablosu; prog.hex'in ilk satırları adres kaydı ve 16 byte'lık veri kayıtları](../images/buildproc/04_formats.png)

| Dosya | İçinde ne var? | Kim kullanır? |
|---|---|---|
| <b>ELF</b> | Kod ve verinin yanında adresler, semboller, hata ayıklama bilgisi | GDB, OpenOCD, `objdump`, `nm` |
| <b>BIN</b> | Sadece Flash'a yazılacak byte'lar, sırayla; adres bilgisi yok | Bootloader'lar, bazı programlayıcılar |
| <b>HEX</b> | Aynı byte'lar, metin olarak; her satırda adres ve sağlama toplamı | Üretim programlayıcıları, STM32CubeProgrammer |

```bash
arm-none-eabi-objcopy -O binary prog.elf prog.bin
arm-none-eabi-objcopy -O ihex   prog.elf prog.hex
```

ELF büyüktür ama karta yazılan kısmı BIN kadardır; geri kalanı bilgisayarda kalır. BIN'in adres bilgisi olmadığı için onu yükleyen araca "`0x0800 0000`'a yaz" demek gerekir. ELF ve HEX adresi kendileri taşır. Kitapta OpenOCD'ye hep ELF veriyoruz.

> [!WARNING]
> BIN dosyası, adres boşluklarını sıfırla doldurur. Linker script bir şeyi Flash'tan çok uzağa (ör. RAM'e) koyar ve onu "yüklenecek" olarak işaretlerse BIN dosyası yüzlerce megabayta çıkabilir. Bir BIN dosyası beklenmedik kadar büyükse önce section'ların adreslerine (`objdump -h`) bak.

---

## 12.4 GCC Bayrakları

### Optimizasyon seviyeleri

| Bayrak | Ne yapar? | Ne zaman? |
|---|---|---|
| `-O0` | Optimizasyon yok; her satır olduğu gibi | İlk geliştirme; GDB'de satır satır izleme |
| `-Og` | Hata ayıklamayı bozmayan optimizasyonlar | Günlük geliştirme |
| `-O2` | Hız için optimizasyon | Hızın önemli olduğu sürümler |
| `-Os` | Boyut için optimizasyon | Gömülü sistemlerde en yaygın release ayarı |

Aynı programı ([`opt.c`](../code/12_build_process/opt/opt.c)) dört seviyeyle derleyelim:

![make sizes: opt_O0.elf 308 byte, opt_Og 208, opt_O2 252, opt_Os 204](../images/buildproc/05_sizes.png)

```bash
cd ~/Embedded_System/code/12_build_process/opt
make sizes
```

`-O0` en büyük; `-Os` en küçük. `-O2`'nin `-Og`'den büyük çıkması şaşırtıcı değil: `-O2` hız için kodu büyütmeyi göze alır (ör. döngüleri açmak, fonksiyonları çağrı yerine gömmek).

Optimizasyonla bozulan kod neredeyse her zaman koddaki bir hatadır, derleyicinin değil: eksik `volatile` ([Bölüm 6](06_keywords.md)) veya tanımsız davranış ([Bölüm 4](04_data_types.md)). Kodunu en baştan `-Og` veya `-O2` ile de dene.

### Kullanılmayan kodu atmak: `--gc-sections`

Linker normalde bir `.o` dosyasının `.text` section'ını bütün olarak alır; içindeki bir fonksiyon hiç çağrılmasa bile. İki bayrak birlikte bunu düzeltir:

- `-ffunction-sections -fdata-sections` (derleyiciye): Her fonksiyonu ve değişkeni kendi küçük section'ına koy (`.text.checksum`, `.text.unused_helper`...).
- `-Wl,--gc-sections` (linker'a): Hiçbir yerden ulaşılamayan section'ları at.

![make gc: nogc.elf 204, gc.elf 196 byte; unused_helper sadece nogc.elf'te; gc.map'in Discarded input sections bölümünde .text.unused_helper atılmış](../images/buildproc/06_gc.png)

```bash
make gc
grep -A6 'Discarded input' gc.map
```

`unused_helper` hiç çağrılmıyor; `gc.elf`'te yok. Map dosyasının "Discarded input sections" kısmı neyin atıldığını listeler. Bu örnekte kazanç 8 byte; ama hazır bir kütüphane kullanan gerçek projelerde kilobaytlar eder. Vektör tablosu da kimse tarafından çağrılmadığı için atılırdı; linker script'teki `KEEP` onu korur ([2.6](02_build_system.md#26-linkerld-neyi-nereye-koyacağını-söylemek)).

### Ek uyarılar

`-Wall -Wextra` her şeyi yakalamaz. Gömülü kodda üç uyarı daha çok işe yarar ([`warn.c`](../code/12_build_process/opt/warn.c)):

![make warn: -Wconversion 32 bitten uint8_t'ye kırpmayı, -Wshadow global count'u gölgeleyen yerel değişkeni, -Wdouble-promotion float'ın double'a yükseltilmesini yakalıyor](../images/buildproc/07_warn.png)

```bash
make warn
```

| Bayrak | Neyi yakalar? |
|---|---|
| `-Wconversion` | Büyük tipten küçüğe sessiz kırpma (`uint32_t` → `uint8_t`) |
| `-Wshadow` | Dıştaki bir değişkeni gölgeleyen aynı adlı yerel değişken |
| `-Wdouble-promotion` | `float` hesabın sessizce `double`'a çıkması ([4.9](04_data_types.md#49-kayan-nokta-float)) |

Bu üç dosya da `-Wall -Wextra` ile <b>uyarısız</b> derleniyor. Uyarıları hata yapmak için `-Werror` eklenir; ekip projelerinde yaygındır.

### Mimari bayrakları

| Bayrak | Anlamı |
|---|---|
| `-mcpu=cortex-m4 -mthumb` | Cortex-M4 için Thumb kodu üret |
| `-mfpu=fpv4-sp-d16` | Kartın FPU'su (tek duyarlık) |
| `-mfloat-abi=hard` | `float` işlemleri için FPU komutlarını kullan ([11.9](11_cortex_m4.md#119-fpuyu-açmak)) |
| `--specs=nano.specs` | C kütüphanesinin küçük sürümünü (newlib-nano) kullan; `printf` gibi fonksiyonlar gerektiğinde |

Kitaptaki programlar şimdiye kadar C kütüphanesini hiç kullanmadı (`-nostdlib`). [Bölüm 13](13_linker_startup.md)'te `printf`'i kullanmak için newlib-nano'yu ekleyeceğiz.

---

## 12.5 Cortex-M'nin Adres Uzayı

32 bitlik bir adres 4 GB'lık bir alanı gösterebilir. Cortex-M bu alanı sabit bölgelere ayırır; her üretici kendi belleğini ve çevre birimlerini bu bölgelere yerleştirir:

![PM0214 Figure 8: Cortex-M4 bellek haritası; 0x0000 0000'dan Code, 0x2000 0000'dan SRAM, 0x4000 0000'dan Peripheral bölgeleri ve 0xE000 0000'da Private peripheral bus](../images/buildproc/pm_memory_map.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.2, Figure 8 "Memory map", s. 28</sub>

| Bölge | Adres | STM32F407'de ne var? |
|---|---|---|
| ① Code | `0x0000 0000` – `0x1FFF FFFF` | Flash (`0x0800 0000`), CCM RAM (`0x1000 0000`), sistem belleği (ST'nin bootloader'ı) |
| ② SRAM | `0x2000 0000` – `0x3FFF FFFF` | SRAM1 + SRAM2 (128 KB) |
| ③ Peripheral | `0x4000 0000` – `0x5FFF FFFF` | GPIO, RCC, UART... bütün ST çevre birimleri |
| ④ Private peripheral bus | `0xE000 0000` – `0xE00F FFFF` | Çekirdeğin kendi birimleri: NVIC, SysTick, SCB (CPACR dahil) |

Bölgelerin çoğu boştur: 4 GB'lık alanın sadece birkaç megabaytında gerçek bir şey vardır. Boş bir adrese erişmek fault üretir ([9.7](09_memory.md#97-segmentation-fault-mcuda-neye-karşılık-gelir)).

<b>Memory-mapped I/O.</b> Kitabın ilk satırından beri yaptığımız şey budur: Çevre birimlerinin register'ları bu haritada birer adrestir ve onlara sıradan `LDR`/`STR` komutlarıyla, sıradan bir değişken gibi erişiriz. Bazı işlemcilerde (x86 gibi) çevre birimleri ayrı bir adres uzayında durur ve özel komutlarla (`IN`, `OUT`) erişilir; buna <b>port-mapped I/O</b> denir. ARM'da böyle bir şey yoktur.

---

## 12.6 Bus Matrisi: Kim Neye Erişir?

İşlemci, DMA ve diğer birimler belleklere ve çevre birimlerine bir <b>bus matrisi</b> üzerinden bağlıdır:

![RM0090 Figure 1: STM32F405/407 sistem mimarisi; Cortex-M4'ün I-bus, D-bus ve S-bus'ı, DMA'lar, Ethernet ve USB bus matrisine bağlı; Flash ICODE ve DCODE üzerinden, SRAM'ler, AHB1/AHB2 çevre birimleri ve APB1/APB2 köprüleri](../images/buildproc/rm_system_arch.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 2.1, Figure 1 "System architecture for STM32F405xx/07xx and STM32F415xx/17xx devices", s. 60</sub>

- ① Cortex-M4'ün üç bus'ı: <b>I-bus</b> (Flash'tan komut), <b>D-bus</b> (Flash'tan sabit veri, CCM RAM) ve <b>S-bus</b> (SRAM ve çevre birimleri). Ayrı yollar olduğu için işlemci aynı anda hem komut çekip hem veri okuyabilir. CCM RAM'in sadece D-bus'a bağlı olduğuna dikkat et: DMA oraya erişemez ([9.1](09_memory.md#91-bir-programın-bellek-düzeni)).
- ② Flash, ICODE ve DCODE yollarıyla bağlı; aradaki ART hızlandırıcı (ACCEL), Flash'ın yavaşlığını önbellekle gizler.
- ③ Çevre birimleri hızlarına göre gruplanmıştır. <b>AHB</b> yüksek hızlı bus'tır (GPIO'lar AHB1'de). <b>APB1</b> ve <b>APB2</b> daha yavaş bus'lardır (UART, I2C, SPI, zamanlayıcılar); AHB1'e köprülerle bağlıdırlar.

Bu ayrım iki yerde karşına çıkar:

| Nerede? | Ne demek? |
|---|---|
| Saati açmak | Her çevre biriminin saati bağlı olduğu bus'ın register'ında açılır: GPIOD AHB1'de → `RCC_AHB1ENR`; USART2 APB1'de → `RCC_APB1ENR` ([Bölüm 14](14_rcc.md)) |
| Saat hızı | APB1 en çok 42 MHz, APB2 84 MHz, AHB 168 MHz; baud rate ve zamanlayıcı hesapları buna göre yapılır ([Bölüm 14](14_rcc.md), 19, 22) |

Hangi çevre biriminin hangi bus'ta olduğunu RM0090'deki register sınır adresleri tablosu (Table 1) söyler; 1.7'de GPIOD'nin satırında AHB1 yazdığını görmüştük.

---

## 12.7 Bit-Banding

[5.6](05_bitwise_operations.md#56-okudeğiştiryaz-atomik-değildir)'da oku-değiştir-yaz'ın atomik olmadığını, GPIO için çözümün BSRR olduğunu gördük. Cortex-M3/M4'ün her register için işe yarayan bir çözümü daha var: <b>bit-banding</b>. SRAM'in ve çevre birimi bölgesinin ilk 1 MB'ındaki <b>her bit</b>, ayrı bir 32 bitlik "takma ad" (alias) adresine sahiptir. Bu adrese 1 yazmak o biti kurar, 0 yazmak temizler; diğer bitlere dokunulmaz ve işlemi donanım tek seferde yapar.

![PM0214 Bölüm 2.2.5: çevre birimi bit-band bölgesi ve alias bölgesi tablosu, alias adresinin hesap formülü](../images/bitwise/pm_bitband.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.2.5 "Bit-banding", Table 15, s. 32</sub>

Çevre birimleri için bit-band bölgesi `0x4000 0000`'da, alias bölgesi `0x4200 0000`'da başlar (SRAM için `0x2000 0000` ve `0x2200 0000`). Formül: Her byte 8 bit, her bit alias'ta 4 byte yer kapladığı için

```text
alias = alias_tabanı + (byte_ofseti × 32) + (bit_numarası × 4)
```

Belgedeki örnek bunu SRAM için uyguluyor:

![RM0090 Bölüm 2.3.3: SRAM'deki 0x2000 0300 adresinin bit 2'si için alias adresi hesabı örneği](../images/bitwise/rm_bitband_example.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 2.3.3 "Bit banding", s. 69</sub>

`GPIOD_ODR`'nin bit 12'si (yeşil LED) için: `GPIOD_ODR` = `0x4002 0C14`, bölgenin başından ofseti `0x0002 0C14`.

```text
alias = 0x4200 0000 + (0x0002 0C14 × 32) + (12 × 4)
      = 0x4200 0000 + 0x0041 8280 + 0x30
      = 0x4241 82B0
```

[`bitband/main.c`](../code/12_build_process/bitband/main.c) yeşil LED'i üç yolla yakıyor; derleyicinin ürettiği komutlar:

```c
#define BITBAND_PERIPH(addr, bit) \
    (*(volatile uint32_t *)(0x42000000u + (((addr) - 0x40000000u) * 32u) + ((bit) * 4u)))
#define PD12_BB   BITBAND_PERIPH(0x40020C14u, 12u)    /* = 0x424182B0 */

void led_on_odr(void)     { GPIOD_ODR |= (1u << 12); }
void led_on_bsrr(void)    { GPIOD_BSRR = (1u << 12); }
void led_on_bitband(void) { PD12_BB = 1u; }
```

![bitband.lst: led_on_odr ldr, orr, str ile oku-değiştir-yaz; led_on_bsrr tek str; led_on_bitband 0x42418000 tabanına 0x2B0 ofsetiyle tek str](../images/buildproc/08_bitband.png)

```bash
cd ~/Embedded_System/code/12_build_process/bitband
make lst
make flash
```

ODR yolu üç komut (oku, değiştir, yaz); BSRR ve bit-band yolları tek yazma. Kartta yeşil LED bit-band adresi üzerinden yanıp söner.

> [!NOTE]
> Bit-banding sadece Cortex-M3 ve M4'te vardır; Cortex-M0, M7 ve M33'te yoktur. Taşınabilir kodda kritik bölge ([Bölüm 16](16_nvic.md)) daha yaygın bir çözümdür. GPIO için BSRR her zaman en basit yoldur.

---

## 12.8 Özet

- `gcc` dört aşamayı sırayla çalıştırır: önişleme (`-E`, `.i`), derleme (`-S`, `.s`), assembly (`-c`, `.o`), bağlama (`.elf`).
- Nesne dosyasında adresler 0'dır; başka dosyadaki semboller `U` (tanımsız) olarak durur ve relocation kayıtları "burayı sonra doldur" der. Linker section'lara adres verip bu boşlukları doldurur.
- ELF: adres + semboller + hata ayıklama bilgisi; BIN: sadece byte'lar; HEX: byte'lar + adresler, metin olarak.
- `-O0` hata ayıklama, `-Os` boyut, `-O2` hız. `-ffunction-sections -fdata-sections` + `--gc-sections` kullanılmayan kodu atar. `-Wconversion`, `-Wshadow`, `-Wdouble-promotion` `-Wall -Wextra`'nın kaçırdıklarını yakalar.
- Cortex-M adres uzayı: Code `0x0`, SRAM `0x2000 0000`, Peripheral `0x4000 0000`, çekirdek birimleri `0xE000 0000`. Register'lara sıradan bellek gibi erişilir (memory-mapped I/O).
- Çevre birimleri AHB (hızlı) ve APB1/APB2 (yavaş) bus'larındadır; saatleri ilgili `RCC_xxxENR`'de açılır.
- Bit-banding: Her bitin bir alias adresi var; `alias = taban + ofset × 32 + bit × 4`; tek yazma, atomik.

| Akılda kalsın | |
|---|---|
| Aşamaları gör | `-E`, `-S`, `-c` |
| Tanımsız sembol | `nm` → `U` |
| Kullanılmayanı at | `-ffunction-sections -fdata-sections -Wl,--gc-sections` |
| Release ayarı | `-Os -g`, `--gc-sections` |
| Çevre birimi bit-band | `0x4200 0000 + (adres − 0x4000 0000) × 32 + bit × 4` |
| GPIOD saati | AHB1 → `RCC_AHB1ENR` |

---

## 12.9 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| `-O0`'da çalışan program `-O2`'de bozuluyor | Eksik `volatile` veya tanımsız davranış | Bölüm 4 ve 6; ek uyarılarla derle |
| BIN dosyası yüzlerce MB | Bir section Flash'tan uzak bir adrese "yüklenecek" olarak konmuş | `objdump -h` ile adreslere bak; linker script'i düzelt |
| `--gc-sections` sonrası program açılışta çöküyor | Vektör tablosu atıldı | Linker script'te `KEEP(*(.isr_vector))` |
| Linker: "uses VFP register arguments, ... does not" | Dosyalar farklı `-mfloat-abi` ile derlenmiş | Bütün proje aynı mimari bayraklarıyla |
| Bir çevre birimi hiç çalışmıyor | Saati yanlış bus'ın register'ında açıldı | RM0090 Table 1'de bus'ına bak |
| Bit-band adresine yazınca etkisiz | Adres 1 MB'lık bölgenin dışında veya formül yanlış | Ofseti ve ×32, ×4'ü kontrol et |

---

## 12.10 Mini Proje

### Gereksinim

[Bölüm 2](02_build_system.md)'nin proje şablonuna iki yapılandırma ekle:

- <b>debug</b> (varsayılan): optimizasyon yok, tam hata ayıklama bilgisi, `DEBUG` makrosu tanımlı.
- <b>release</b>: boyut optimizasyonu, kullanılmayan kodun atılması, `NDEBUG` tanımlı.

İkisi ayrı klasörlere derlensin (`build/debug/`, `build/release/`); birbirini ezmesin. Debug derlemede turuncu LED de yansın: karttaki programın hangi yapılandırmayla derlendiği bir bakışta görülsün.

### Kod

[`code/12_build_process/mini/Makefile`](../code/12_build_process/mini/Makefile)'ın yeni kısmı:

```make
MODE ?= debug

ifeq ($(MODE),release)
  OPT     = -Os -g -DNDEBUG -ffunction-sections -fdata-sections
  LDOPT   = -Wl,--gc-sections
else ifeq ($(MODE),debug)
  OPT     = -O0 -g3 -DDEBUG
  LDOPT   =
else
  $(error MODE debug veya release olmalı)
endif

WARNINGS = -Wall -Wextra -Wshadow -Wconversion -Wdouble-promotion
CFLAGS   = $(CPU) $(OPT) $(WARNINGS) -ffreestanding $(INCS) -MMD -MP
LDFLAGS  = $(CPU) -nostdlib -T $(LDSCRIPT) $(LDOPT) -Wl,-Map=$(BUILD)/$(PROG).map
BUILD    = build/$(MODE)
```

- `MODE ?= debug`: `?=` "dışarıdan verilmediyse bu değeri kullan" demektir. `make MODE=release` ile değiştirilir.
- `ifeq ... else ifeq ... endif`: make'in koşul yapısı; yanlış bir değerde `$(error ...)` derlemeyi durdurur.
- `BUILD = build/$(MODE)`: İki yapılandırma ayrı klasörlerde.
- Release'te bile `-g` var: Hata ayıklama bilgisi sadece ELF'te durur, karta yazılmaz. Sahadan gelen bir hatayı release ELF'iyle çözebilmek için saklanır.

`main.c`'de:

```c
    led_init();
#ifdef DEBUG
    led_on(LED_ORANGE);                 /* debug derleme göstergesi */
#endif
```

### Test

![make sizes: debug 464 byte (-O0 -g3 -DDEBUG), release 300 byte (-Os + --gc-sections); led_off debug'da var, release'te atılmış](../images/buildproc/09_mini.png)

```bash
cd ~/Embedded_System/code/12_build_process/mini
make sizes
make flash                  # debug: yeşil yanıp söner, turuncu sürekli yanar
make MODE=release flash     # release: sadece yeşil
```

Release %35 daha küçük. Hiç çağrılmayan `led_off` release'te atılmış.

---

## 12.11 Teorik Değerlendirme Soruları

1. Derlemenin dört aşaması nedir? Her birinin çıktısını görmek için hangi bayrak kullanılır?
2. `nm` çıktısında `U` ne demektir? Bu sembolün adresi ne zaman belli olur?
3. ELF, BIN ve HEX dosyaları arasındaki fark nedir?
4. `--gc-sections`'ın işe yaraması için derleyiciye hangi bayraklar verilmelidir? Neden?
5. Memory-mapped I/O ile port-mapped I/O farkı nedir? ARM hangisini kullanır?
6. USART2'nin saatini açmak için neden `RCC_AHB1ENR` değil `RCC_APB1ENR` kullanılır?

### Cevap Anahtarı

1. Önişleme (`-E`, `.i`), derleme (`-S`, `.s`), assembly (`-c`, `.o`), bağlama (`.elf`).
2. Sembol bu dosyada kullanılıyor ama tanımlı değil (başka dosyada). Adresi bağlama sırasında, linker tanımı bulup relocation'ı doldurunca belli olur.
3. ELF: kod ve verinin yanında adresler, semboller, hata ayıklama bilgisi. BIN: sadece Flash'a yazılacak byte'lar, adres yok. HEX: aynı byte'lar metin olarak, satır satır adres ve sağlama toplamıyla.
4. `-ffunction-sections -fdata-sections`. Linker section bazında atar; her fonksiyon kendi section'ında değilse bir dosyanın bütün kodu tek section olur ve atılamaz.
5. Memory-mapped: register'lar normal adres uzayında, sıradan yükle/sakla komutlarıyla erişilir. Port-mapped: ayrı bir adres uzayı ve özel komutlar (x86 `IN`/`OUT`). ARM memory-mapped kullanır.
6. Her çevre biriminin saati bağlı olduğu bus'ın enable register'ında açılır; USART2 APB1 bus'ına bağlıdır.

---

## 12.12 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/12_build_process/lab/`](../code/12_build_process/lab/).

<b>Lab 12.1 — Bit-band adresi hesapla.</b> Aşağıdakilerin alias adreslerini hesapla:

- (a) `GPIOA_IDR` (`0x4002 0010`), bit 0: butonun durumu
- (b) `RCC_AHB1ENR` (`0x4002 3830`), bit 3: `GPIODEN`
- (c) SRAM'deki `0x2000 0004` adresli değişkenin bit 7'si

<b>Çözüm</b> ([`bitband_calc.c`](../code/12_build_process/lab/bitband_calc.c), cevapları `_Static_assert` ile doğrular; `make bitband_calc`):

- (a) `0x4200 0000 + 0x2 0010 × 32 + 0 × 4` = `0x4200 0000 + 0x40 0200` = `0x4240 0200`
- (b) `0x4200 0000 + 0x2 3830 × 32 + 3 × 4` = `0x4200 0000 + 0x47 0600 + 0xC` = `0x4247 060C`
- (c) `0x2200 0000 + 0x4 × 32 + 7 × 4` = `0x2200 0000 + 0x80 + 0x1C` = `0x2200 009C`

<b>Lab 12.2 — Sembol nerede?</b> [12.2](#122-nesne-dosyası-ve-bağlama)'deki `nm -n prog.elf` çıktısına bakarak her sembol için şunu söyle: Flash'ta mı RAM'de mi? Hangi section'da? Açılışta değeri ne olur?

```text
08000040 T main
08000054 T scale
20000000 B g_result
20000004 B g_calls
```

<b>Çözüm:</b> `main` ve `scale`: `T`, `.text`, Flash (`0x0800 xxxx`). `g_result` ve `g_calls`: `B`, `.bss`, RAM (`0x2000 xxxx`); açılışta startup tarafından 0 yapılır ([2.7](02_build_system.md#27-startupc-resetten-maine)).

<b>Lab 12.3 — Uyarıları düzelt.</b> [`opt/warn.c`](../code/12_build_process/opt/warn.c)'deki üç uyarıyı düzelt; dosya `-Wshadow -Wconversion -Wdouble-promotion -Werror` ile derlensin.

<b>Çözüm</b> ([`warn_fixed.c`](../code/12_build_process/lab/warn_fixed.c), `make warn_fixed`):

```c
return (uint8_t)(raw * 100u / 4095u);   /* kırpma bilinçli: açık dönüşüm */
uint32_t next = n + 1u;                 /* farklı ad: gölgeleme yok */
return x * 0.5f;                        /* f soneki: hesap float'ta */
```

İlk düzeltmede uyarıyı susturmak için değil, sonucun gerçekten 0–100 aralığında olduğunu bildiğimiz için dönüşüm yazıyoruz. Bunu bilmeden her uyarıyı bir cast ile susturmak hatayı gizler.

---

## 12.13 Mülakat Soruları ve Cevapları

<b>S1. Derleme ile bağlama arasındaki fark nedir?</b>

<b>İdeal cevap:</b> Derleme her `.c` dosyasını ayrı ayrı makine koduna (nesne dosyası) çevirir; başka dosyalardaki fonksiyon ve değişkenlerin adresleri bilinmez, yerlerine relocation kayıtları bırakılır. Bağlama bütün nesne dosyalarını birleştirir, linker script'e göre her section'a adres verir, relocation'ları doldurur ve çalıştırılabilir dosyayı (ELF) üretir. "Undefined reference" ve "multiple definition" hataları bu yüzden linker'dan gelir.

<b>Mülakatçı neyi ölçüyor?</b> Build sürecinin iç işleyişini bilip bilmediğini.

---

<b>S2. Kodun `-O0`'da çalışıyor, `-O2`'de çalışmıyor. Ne olabilir?</b>

<b>İdeal cevap:</b> Neredeyse her zaman koddaki bir hata: (1) Eksik `volatile`: kesmenin veya donanımın değiştirdiği bir değişkeni derleyici bir kez okuyup register'da tutuyor. (2) Tanımsız davranış: işaretli taşma, ilklendirilmemiş değişken, dizi sınırı dışı; optimizasyon bunları farklı sonuçlara çevirir. (3) Boş bekleme döngülerinin silinmesi. Önce `-Wall -Wextra` ve ek uyarılarla derlerim, sonra sorunlu fonksiyonu listede inceleyip daraltırım.

<b>Sık yapılan hata:</b> "Derleyici hatası" demek.

---

<b>S3. ELF ile BIN dosyası arasındaki fark nedir? Karta hangisi yüklenir?</b>

<b>İdeal cevap:</b> ELF; kod, veri, her section'ın adresi, semboller ve hata ayıklama bilgisini içerir. BIN sadece Flash'a yazılacak ham byte'lardır, adres bilgisi yoktur. Karta her durumda aynı byte'lar yazılır: OpenOCD veya GDB ELF'ten adresleri okuyup yazar; BIN kullanılıyorsa adres (`0x0800 0000`) ayrıca verilir. Hata ayıklama için ELF saklanmalıdır.

---

<b>S4. Memory-mapped I/O ile port-mapped I/O farkı nedir?</b>

<b>İdeal cevap:</b> Memory-mapped I/O'da çevre birimlerinin register'ları normal adres uzayındadır ve sıradan yükle/sakla komutlarıyla, C'de bir işaretçiyle erişilir; ARM ve çoğu mikrodenetleyici böyle çalışır. Port-mapped I/O'da çevre birimleri ayrı bir adres uzayında durur ve özel komutlarla (x86'da `IN`/`OUT`) erişilir. Memory-mapped yaklaşımda register erişiminin derleyici tarafından optimize edilmemesi için `volatile` gerekir.

---

<b>S5. GPIOD_ODR'nin (0x40020C14) bit 12'si için bit-band alias adresi nedir?</b>

<b>İdeal cevap:</b> Çevre birimi bit-band bölgesi `0x4000 0000`, alias bölgesi `0x4200 0000`. Ofset = `0x4002 0C14 − 0x4000 0000` = `0x2 0C14`. Alias = `0x4200 0000 + 0x2 0C14 × 32 + 12 × 4` = `0x4241 82B0`. Bu adrese 1 yazmak sadece bit 12'yi kurar, tek bir yazmayla; araya kesme giremez. Sadece Cortex-M3/M4'te ve bölgelerin ilk 1 MB'ında vardır.

<b>Mülakatçı neyi ölçüyor?</b> Formülü ezbere değil, mantığıyla (her bit için 4 byte'lık bir kelime) bilmeni.

---

<b>S6. AHB ile APB arasındaki fark nedir?</b>

<b>İdeal cevap:</b> AHB, işlemci, DMA ve belleklerin bağlı olduğu yüksek hızlı bus'tır; STM32F4'te GPIO'lar ve DMA AHB1'dedir, 168 MHz'e kadar çalışır. APB, daha yavaş ve basit çevre birimleri için (UART, I2C, SPI, zamanlayıcılar) köprüyle AHB'ye bağlanan bus'tır; APB1 en çok 42 MHz, APB2 84 MHz. Pratik sonuçları: Bir çevre biriminin saati bağlı olduğu bus'ın `RCC_xxxENR` register'ında açılır ve baud rate gibi hesaplarda o bus'ın saati kullanılır.

---

## 12.14 Kaynakça

- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.2 (bellek haritası), 2.2.5 (bit-banding).
- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 2.1 (sistem mimarisi, bus matrisi), 2.3 (bellek haritası, Table 1), 2.3.3 (bit-banding).
- GCC belgeleri: [Overall Options](https://gcc.gnu.org/onlinedocs/gcc/Overall-Options.html) (`-E`, `-S`, `-c`), [Optimize Options](https://gcc.gnu.org/onlinedocs/gcc/Optimize-Options.html), [Warning Options](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html), [ARM Options](https://gcc.gnu.org/onlinedocs/gcc/ARM-Options.html).
- GNU Binutils belgeleri: `objdump`, `readelf`, `nm`, `objcopy`, `size`.
- John R. Levine, <i>Linkers and Loaders</i>, Morgan Kaufmann, 1999. Bölüm 1 ve 7 (relocation).
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı. Bölüm 6 (bellek sistemi, bit-banding).
- Interrupt (Memfault), ["Code Size Optimization: GCC Compiler Flags"](https://interrupt.memfault.com/blog/code-size-optimization-gcc-flags).

---

[← Bölüm 11: ARM Cortex-M4 Mimarisi](11_cortex_m4.md) · [İçindekiler](README.md) · [Bölüm 13: Linker Script ve Startup: İleri Konular →](13_linker_startup.md)
