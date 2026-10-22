<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 2 — Proje Dosyaları: make, CMake, Linker Script ve Startup

> <b>Bu bölümde:</b>
> - Bir gömülü projenin hangi dosyalardan oluştuğunu ve her birinin ne işe yaradığını öğreneceksin.
> - `make`'in ne olduğunu öğrenecek, bir Makefile'ı en basit hâlinden gerçek projede kullanılacak hâline kadar adım adım yazacaksın.
> - Aynı projeyi CMake ile derleyeceksin.
> - `linker.ld` ile kodu Flash'a, değişkenleri RAM'e yerleştirecek; `startup.c` ile reset'ten `main`'e kadar olanları kendin yazacaksın.
> - Bölümün sonunda her yeni projede kopyalayıp kullanacağın bir proje şablonun olacak.
>
> <b>Ön koşul:</b> [Bölüm 1](01_introduction.md) — blink programını derleyip karta yüklemiş olmak.

---

## 2.1 Bir Proje Hangi Dosyalardan Oluşur?

[Bölüm 1](01_introduction.md)'deki blink projesi dört dosyadan oluşuyordu. Bilgisayarda çalışan bir C programında bunlardan sadece `main.c` olur; diğerlerini derleyici ve işletim sistemi senin yerine halleder. Mikrodenetleyicide işletim sistemi yok, bu yüzden hepsini sen yazarsın:

| Dosya | Ne işe yarar? | Kim okur? |
|---|---|---|
| `main.c` (ve diğer `.c`/`.h` dosyaları) | Programın kendisi | Derleyici (`arm-none-eabi-gcc`) |
| `startup.c` | Kart açılınca `main`'den önce çalışan kod | Derleyici |
| `linker.ld` | Kodun ve değişkenlerin bellekte nereye konacağı | Linker (`ld`) |
| `Makefile` <b>veya</b> `CMakeLists.txt` | Derleme komutlarının listesi | `make` veya `cmake` |

Bu dosyalardan karta yüklenecek programa giden yol şudur:

```text
  main.c ─────┐
  led.c ──────┼──► derleyici (gcc -c) ──► main.o  led.o  startup.o
  startup.c ──┘                                    │
                                                   ▼
                              linker.ld ──► linker (ld) ──► blink.elf ──► objcopy ──► blink.bin
                                                                │
                                                                ▼
                                                     OpenOCD ──► kartın Flash'ı
```

Üç kavram yeter:

- <b>Derleme (compile):</b> Her `.c` dosyası <b>ayrı ayrı</b> makine koduna çevrilir. Çıktı bir <b>nesne dosyasıdır</b> (`.o`). Nesne dosyasında kod vardır ama adresler henüz belli değildir.
- <b>Bağlama (link):</b> Linker bütün `.o` dosyalarını birleştirir, `linker.ld`'ye bakarak her fonksiyona ve değişkene bir adres verir. Çıktı `.elf` dosyasıdır. GDB ve OpenOCD bu dosyayı kullanır.
- <b>objcopy:</b> `.elf`'in içinden sadece Flash'a yazılacak byte'ları çıkarır (`.bin`).

`make` ve `cmake` bu komutları senin yerine, doğru sırayla ve sadece gerektiğinde çalıştıran araçlardır.

---

## 2.2 Elle Derlemek

Bu bölümün ilk örneği [`code/02_build_system/steps/`](../code/02_build_system/steps/) klasöründe. Bölüm 1'deki blink'in LED işlerini ayrı bir dosyaya (`led.c`, `led.h`) taşıdık; böylece birden fazla kaynak dosya var. `startup.c` ve `linker.ld`'yi şimdilik hazır al, [2.6](#26-linkerld-neyi-nereye-koyacağını-söylemek) ve [2.7](#27-startupc-resetten-maine)'de satır satır yazacağız.

Önce `make` olmadan, her adımı elle çalıştıralım:

![Elle derleme: üç .c dosyası -c ile ayrı ayrı .o'ya derleniyor, linker.ld ile blink.elf'e bağlanıyor, objcopy ile blink.bin çıkarılıyor](../images/buildsys/01_manual.png)

```bash
cd ~/Embedded_System/code/02_build_system/steps
arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -c main.c -o main.o
arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -c led.c -o led.o
arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -c startup.c -o startup.o
arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -nostdlib -T linker.ld main.o led.o startup.o -o blink.elf
arm-none-eabi-objcopy -O binary blink.elf blink.bin
```

| Parça | Anlamı |
|---|---|
| `-c` | Sadece derle, bağlama. Çıktı `.o` |
| `-o dosya` | Çıktının adı |
| `-mcpu=cortex-m4 -mthumb` | Cortex-M4 için Thumb komutları üret |
| `-T linker.ld` | Bağlarken bizim linker script'imizi kullan |
| `-nostdlib` | Hazır startup dosyalarını ve standart kütüphaneyi ekleme; hepsi bizim |

Son komutta `-c` olmadığı için `gcc` bu sefer derleyici değil <b>linker</b> olarak çalışır: `.o` dosyalarını alır, `blink.elf`'i üretir.

Beş komut, üç dosya için bile can sıkıcı. Asıl sorun şu: sadece `led.c`'yi değiştirdiysen hangi komutları tekrar çalıştırmalısın? `led.o`'yu yeniden derlemek ve bağlamak yeter; `main.o` ve `startup.o` değişmedi. Elli dosyalı bir projede bunu akılda tutmak imkânsızdır. `make` tam bu işi yapar.

---

## 2.3 make ve İlk Makefile

`make`, bulunduğun klasördeki `Makefile` adlı dosyayı okur. Makefile <b>kurallardan</b> oluşur. Her kural "bu dosyayı üretmek için şu dosyalar gerekir, şu komutla üretilir" der:

```make
hedef: bağımlılıklar
	tarif
```

- <b>Hedef</b> (target): Üretilecek dosya, ör. `main.o`.
- <b>Bağımlılıklar</b> (prerequisites): Hedefi üretmek için gereken dosyalar, ör. `main.c led.h`.
- <b>Tarif</b> (recipe): Hedefi üreten komut. Satırın başında <b>TAB</b> karakteri olmak zorundadır.

Elle yazdığımız komutları kurallara çevirelim ([`Makefile.1`](../code/02_build_system/steps/Makefile.1)):

```make
blink.elf: main.o led.o startup.o linker.ld
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -nostdlib -T linker.ld main.o led.o startup.o -o blink.elf

main.o: main.c led.h
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -O0 -g -Wall -Wextra -c main.c -o main.o

led.o: led.c led.h
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -O0 -g -Wall -Wextra -c led.c -o led.o

startup.o: startup.c
	arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -O0 -g -Wall -Wextra -c startup.c -o startup.o
```

`make` çalışınca dosyadaki <b>ilk hedefi</b> (`blink.elf`) üretmeye çalışır. Her hedef için şu soruyu sorar:

> Hedef dosya yok mu, ya da bağımlılıklarından biri hedeften <b>daha yeni</b> mi? Öyleyse tarifi çalıştır.

"Daha yeni" kararını dosyaların son değiştirilme zamanına bakarak verir. Bağımlılık da bir hedefse önce onu kontrol eder. Böylece zincir aşağıdan yukarıya çözülür:

![make -f Makefile.1: ilk çalışmada üç dosya derlenip bağlanıyor; ikinci çalışmada blink.elf güncel; led.c değişince sadece led.o derlenip yeniden bağlanıyor](../images/buildsys/02_make1.png)

```bash
make -f Makefile.1          # ilk derleme: her şey
make -f Makefile.1          # hiçbir şey değişmedi
touch led.c                 # led.c'nin değiştirilme zamanını şimdi yap
make -f Makefile.1          # sadece led.o ve blink.elf
```

`-f Makefile.1` "`Makefile` yerine bu dosyayı oku" demektir. Dosyanın adı `Makefile` olsaydı sadece `make` yazardık.

1. İlk çalışmada hiçbir `.o` yok: üç dosya derlenir, sonra bağlanır.
2. İkinci çalışmada her hedef bağımlılıklarından yeni: "is up to date", hiçbir komut çalışmaz.
3. `led.c` değişince sadece `led.o` eskir. `led.o` yeniden derlenir, `blink.elf` de `led.o`'dan eski kaldığı için yeniden bağlanır. `main.o` ve `startup.o`'ya dokunulmaz.

`led.h` bağımlılıklarda olduğu için o değişirse `main.o` ve `led.o` ikisi birden yeniden derlenir. `linker.ld` de `blink.elf`'in bağımlılığı: bellek yerleşimini değiştirirsen program yeniden bağlanır.

> [!WARNING]
> Tarif satırları <b>TAB</b> ile başlamalıdır, boşlukla değil. Boşluk kullanırsan `make` "`missing separator. Stop.`" hatası verir. Editörünün Makefile'da TAB'ı boşluğa çevirmediğinden emin ol (VS Code bunu Makefile'lar için kendiliğinden doğru yapar).

---

## 2.4 Makefile'ı Büyütmek

`Makefile.1` çalışıyor ama aynı derleme komutu üç kez tekrar ediyor. Yeni bir `.c` dosyası eklemek yeni bir kural yazmak demek. Üç adımda düzeltelim.

### Adım 1 — Değişkenler

`İSİM = değer` ile değişken tanımlanır, `$(İSİM)` ile kullanılır. Tekrar eden her şeyi bir kez yazarız:

```make
CC      = arm-none-eabi-gcc
CFLAGS  = -mcpu=cortex-m4 -mthumb -O0 -g -Wall -Wextra
LDFLAGS = -mcpu=cortex-m4 -mthumb -nostdlib -T linker.ld

OBJS = main.o led.o startup.o
```

Artık optimizasyon seviyesini değiştirmek için tek bir satırı düzeltmek yeter. `CC`, `CFLAGS`, `LDFLAGS` adları gelenekseldir; başka Makefile'larda da aynı adları görürsün.

### Adım 2 — Örüntü kuralı ve otomatik değişkenler

Üç derleme kuralı aynı kalıpta: "`X.o`, `X.c`'den derlenir." Bunu tek bir <b>örüntü kuralı</b> (pattern rule) ile yazarız. `%` herhangi bir isim yerine geçer:

```make
%.o: %.c led.h
	$(CC) $(CFLAGS) -c $< -o $@
```

Tarifte dosya adlarını tekrar yazmamak için `make`'in <b>otomatik değişkenleri</b> kullanılır:

| Değişken | Anlamı | `main.o` için değeri |
|---|---|---|
| `$@` | Hedefin adı | `main.o` |
| `$<` | İlk bağımlılık | `main.c` |
| `$^` | Bütün bağımlılıklar | `main.c led.h` |

İkisini birleştirince [`Makefile.2`](../code/02_build_system/steps/Makefile.2):

```make
CC      = arm-none-eabi-gcc
CFLAGS  = -mcpu=cortex-m4 -mthumb -O0 -g -Wall -Wextra
LDFLAGS = -mcpu=cortex-m4 -mthumb -nostdlib -T linker.ld

OBJS = main.o led.o startup.o

blink.elf: $(OBJS) linker.ld
	$(CC) $(LDFLAGS) $(OBJS) -o $@

%.o: %.c led.h
	$(CC) $(CFLAGS) -c $< -o $@
```

`make -f Makefile.2` aynı komutları üretir. Yeni bir kaynak dosya eklemek için artık `OBJS`'e bir isim eklemek yeter.

Bir eksik kaldı: örüntü kuralı her `.o`'yu `led.h`'ye bağlıyor. `startup.c` `led.h`'yi kullanmadığı halde `led.h` değişince o da yeniden derlenir. Elli başlık dosyalı bir projede hangi `.c`'nin hangi `.h`'yi eklediğini elle yazamayız.

### Adım 3 — Gerçek projeye hazır Makefile

Son hâli ([`steps/Makefile`](../code/02_build_system/steps/Makefile)):

```make
PROG     = blink
SRCS     = main.c led.c startup.c
LDSCRIPT = linker.ld
BUILD    = build

CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

CPU     = -mcpu=cortex-m4 -mthumb
CFLAGS  = $(CPU) -O0 -g -Wall -Wextra -ffreestanding -MMD -MP
LDFLAGS = $(CPU) -nostdlib -T $(LDSCRIPT) -Wl,-Map=$(BUILD)/$(PROG).map

OBJS = $(SRCS:%.c=$(BUILD)/%.o)
DEPS = $(OBJS:.o=.d)

all: $(BUILD)/$(PROG).bin

$(BUILD)/$(PROG).elf: $(OBJS) $(LDSCRIPT)
	$(CC) $(LDFLAGS) $(OBJS) -o $@
	$(SIZE) $@

$(BUILD)/$(PROG).bin: $(BUILD)/$(PROG).elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

flash: $(BUILD)/$(PROG).elf
	openocd -f board/stm32f4discovery.cfg -c "program $< verify reset exit"

clean:
	rm -rf $(BUILD)

-include $(DEPS)

.PHONY: all flash clean
```

Yeni olan her şey:

| Satır | Ne yapar? |
|---|---|
| `SRCS = main.c led.c startup.c` | Kaynak dosyaların listesi. Yeni dosya eklemek için değiştirdiğin tek yer. |
| `OBJS = $(SRCS:%.c=$(BUILD)/%.o)` | Listeyi dönüştürür: `main.c` → `build/main.o`. Bütün çıktılar `build/` klasörüne gider, kaynak klasörü temiz kalır. |
| `-MMD -MP` | Derleyici her `.o` için, o dosyanın eklediği başlıkları listeleyen bir `.d` dosyası yazar (`build/led.d`: `led.o: led.c led.h`). |
| `-include $(DEPS)` | Bu `.d` dosyalarını Makefile'a ekler. Böylece başlık bağımlılıklarını derleyici bizim yerimize yazar. Başındaki `-`: dosya henüz yoksa (ilk derleme) hata verme. |
| `all:` | İlk hedef: sadece `make` yazınca bu üretilir. `.bin` dosyasını ister, o da `.elf`'i ister. |
| `@mkdir -p $(dir $@)` | `build/` klasörü yoksa oluştur. Baştaki `@`: komutu ekrana yazma. |
| `flash:`, `clean:` | Dosya üretmeyen, iş yapan hedefler: `make flash`, `make clean`. |
| `.PHONY:` | "Bunlar dosya adı değil." Klasörde `clean` adlı bir dosya olsa bile `make clean` çalışır. |

![make: üç dosya build/ klasörüne derleniyor, bağlanıyor, boyut yazılıyor ve .bin üretiliyor; led.h değişince led.h'yi ekleyen main.c ve led.c yeniden derleniyor, startup.c derlenmiyor](../images/buildsys/03_make_final.png)

```bash
make
touch led.h
make
ls build
make clean
```

`led.h` değişince sadece onu ekleyen `main.c` ve `led.c` derlendi; `startup.c` derlenmedi. Bilgiyi `build/main.d` ve `build/led.d` dosyalarından aldı.

Derleme bayraklarının anlamı:

| Bayrak | Anlamı |
|---|---|
| `-O0 -g` | Optimizasyon yok, hata ayıklama bilgisi var: GDB'de satır satır izlenebilir kod |
| `-Wall -Wextra` | Uyarıların çoğunu aç. Kitaptaki bütün kod bu bayraklarla uyarısız derlenir. |
| `-ffreestanding` | İşletim sistemi ve standart kütüphane yok; derleyici `main` hakkında varsayım yapmasın |
| `-Wl,-Map=build/blink.map` | `-Wl,` ile başlayan bayrak linker'a gider. Map dosyası neyin hangi adrese konduğunu listeler. |

`-mcpu`, `-O` seviyeleri ve diğer bayraklar [Bölüm 12](12_build_process.md)'de ayrıntılı ele alınacak. Şimdilik bu Makefile'ı her projede kullanabilirsin.

---

## 2.5 Aynı Projeyi CMake ile Derlemek

CMake bir <b>build sistemi üreticisidir</b>: Derleme komutlarını kendisi çalıştırmaz, senin için bir Makefile (veya Ninja dosyası) <b>üretir</b>. Sen projeyi `CMakeLists.txt` adlı dosyada daha üst düzeyde tarif edersin: "Bu kaynaklardan şu programı yap, şu bayraklarla derle."

Küçük bir projede Makefile yeterlidir. CMake şu durumlarda öne çıkar:

- Proje büyüdükçe: FreeRTOS gibi dış kütüphaneler, alt klasörler, birden fazla hedef.
- Editör desteği: VS Code (CMake Tools eklentisi), CLion gibi araçlar `CMakeLists.txt`'i doğrudan açar.
- Endüstride: Zephyr, Raspberry Pi Pico SDK, STM32CubeMX'in ürettiği CMake projeleri ve çoğu şirket projesi CMake kullanır.

Kurulum:

```bash
sudo apt install cmake ninja-build          # Ubuntu
winget install Kitware.CMake Ninja-build.Ninja   # Windows (PowerShell)
```

<b>Ninja</b>, `make`'in yaptığı işi daha hızlı yapan küçük bir araçtır. CMake'e "Makefile yerine Ninja dosyası üret" diyeceğiz; Windows ve Linux'ta aynı komut çalışsın diye.

Proje şablonu [`code/02_build_system/template/`](../code/02_build_system/template/) klasöründe; CMake için iki dosya var.

<b>1. Toolchain dosyası</b> ([`cmake/arm-none-eabi.cmake`](../code/02_build_system/template/cmake/arm-none-eabi.cmake)). CMake varsayılan olarak bilgisayarın kendi derleyicisini kullanır. Bu dosya ona "bu proje işletim sistemsiz ARM için" der:

```cmake
set(CMAKE_SYSTEM_NAME      Generic)     # işletim sistemi yok (bare-metal)
set(CMAKE_SYSTEM_PROCESSOR arm)

set(CMAKE_C_COMPILER arm-none-eabi-gcc)
set(CMAKE_OBJCOPY    arm-none-eabi-objcopy)
set(CMAKE_SIZE       arm-none-eabi-size)

# CMake derleyiciyi küçük bir test programıyla dener. Bizim startup ve linker
# dosyamız olmadan program bağlanamayacağı için denemeyi kütüphane olarak yaptır.
set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)
```

Bu dosya projeye değil <b>derleyiciye</b> aittir. Aynı derleyiciyi kullanan bütün projelerinde aynen kullanabilirsin.

<b>2. `CMakeLists.txt`</b> ([şablondaki dosya](../code/02_build_system/template/CMakeLists.txt)):

```cmake
cmake_minimum_required(VERSION 3.21)
project(blink C)

# ---- projeye göre değişenler -------------------------------------------------
add_executable(blink
    src/main.c
    src/led.c
    startup.c
)
target_include_directories(blink PRIVATE inc)
set(LDSCRIPT ${CMAKE_SOURCE_DIR}/linker.ld)

# ---- bayraklar (Makefile'daki CFLAGS ve LDFLAGS) --------------------------------
set(CPU -mcpu=cortex-m4 -mthumb)
target_compile_options(blink PRIVATE ${CPU} -O0 -g -Wall -Wextra -ffreestanding)
target_link_options(blink PRIVATE ${CPU} -nostdlib -T ${LDSCRIPT}
                    -Wl,-Map=${CMAKE_BINARY_DIR}/blink.map)

set_target_properties(blink PROPERTIES
    SUFFIX ".elf"                       # çıktı: blink.elf
    LINK_DEPENDS ${LDSCRIPT})           # linker.ld değişirse yeniden bağla

# ---- derlemeden sonra: .bin üret ve boyutu yaz ----------------------------------
add_custom_command(TARGET blink POST_BUILD
    COMMAND ${CMAKE_OBJCOPY} -O binary $<TARGET_FILE:blink> blink.bin
    COMMAND ${CMAKE_SIZE} $<TARGET_FILE:blink>)

# ---- cmake --build build --target flash ------------------------------------------
add_custom_target(flash
    COMMAND openocd -f board/stm32f4discovery.cfg
            -c "program $<TARGET_FILE:blink> verify reset exit"
    DEPENDS blink)
```

Her satırın Makefile'daki karşılığı:

| CMake | Makefile karşılığı |
|---|---|
| Toolchain dosyasındaki `CMAKE_C_COMPILER` | `CC = arm-none-eabi-gcc` |
| `add_executable(blink ...)` | `SRCS = ...` ve `blink.elf` kuralı |
| `target_include_directories(blink PRIVATE inc)` | `-Iinc` |
| `target_compile_options(...)` | `CFLAGS` |
| `target_link_options(...)` | `LDFLAGS` |
| `add_custom_command(... POST_BUILD ...)` | `.bin` kuralı ve `$(SIZE) $@` |
| `add_custom_target(flash ...)` | `flash:` hedefi |
| (CMake kendisi yapar) | `-MMD -MP`, `build/` klasörü, `clean` |

`$<TARGET_FILE:blink>` "blink hedefinin ürettiği dosyanın tam yolu" demektir. `PRIVATE`, bayrağın sadece bu hedefe ait olduğunu söyler; şimdilik hep `PRIVATE` yaz.

CMake iki aşamada çalışır. Önce <b>yapılandır</b> (bir kez), sonra <b>derle</b> (her değişiklikte):

![cmake -B build -G Ninja --toolchain ile yapılandırma, sonra cmake --build build ile dört adımlı derleme ve boyut çıktısı](../images/buildsys/04_cmake.png)

```bash
cd ~/Embedded_System/code/02_build_system/template
cmake -B build -G Ninja --toolchain cmake/arm-none-eabi.cmake
cmake --build build
cmake --build build --target flash
```

| Parça | Anlamı |
|---|---|
| `-B build` | Bütün çıktıları `build/` klasörüne yaz |
| `-G Ninja` | Makefile yerine Ninja dosyası üret |
| `--toolchain ...` | Toolchain dosyasını kullan |
| `cmake --build build` | `build/` içindeki derleme dosyasını çalıştır (Ninja'yı çağırır) |

Boyut çıktısı `make` ile aynı: 456 byte kod, 4 byte `.data`, 4 byte `.bss`. Aynı kaynaklar, aynı bayraklar.

> [!TIP]
> Toolchain dosyasını veya bayrakları değiştirdiğinde `build/` klasörünü silip yeniden yapılandır: `rm -rf build`. CMake ilk yapılandırmada bulduğu derleyiciyi önbelleğe alır (`build/CMakeCache.txt`).

Kitapta küçük örnekler Makefile ile, büyük projeler (FreeRTOS bölümleri gibi) CMake ile derlenecek. Şablonda ikisi de var; hangisini istersen kullan.

---

## 2.6 linker.ld: Neyi Nereye Koyacağını Söylemek

Linker'ın iki sorusu vardır: <b>Bellek nerede?</b> ve <b>Neyi nereye koyayım?</b> `linker.ld` bu ikisine cevap verir. Önce "ne" kısmına bakalım.

### Derleyicinin kutuları: section'lar

Derleyici ürettiği her şeyi, adı noktayla başlayan kutulara koyar. Bu kutulara <b>section</b> denir. Bir C programında dört temel section vardır:

```c
const uint32_t table[4] = {1, 2, 3, 4};   /* .rodata: değişmeyen veri          */
uint32_t delay_count = 500000;            /* .data  : ilk değeri olan global   */
uint32_t toggle_count;                    /* .bss   : ilk değeri olmayan global */

int main(void)                            /* .text  : kod                      */
{
    uint32_t i = 0;                       /* yerel değişken: stack'te           */
    ...
}
```

Mikrodenetleyicide iki tür bellek var: kalıcı ama yazılamayan <b>Flash</b> ve yazılabilen ama elektrik kesilince silinen <b>RAM</b>. Her section'ın gideceği yer bu iki özelliğe göre seçilir:

| Section | İçinde ne var? | Nerede yaşar? | Açılışta ne gerekir? |
|---|---|---|---|
| `.text` | Fonksiyonların makine kodu | Flash | Hiçbir şey |
| `.rodata` | `const` veriler, metin sabitleri | Flash | Hiçbir şey |
| `.data` | İlk değeri olan global ve `static` değişkenler | RAM | İlk değerler bir yerde saklanmalı ve RAM'e kopyalanmalı |
| `.bss` | İlk değeri olmayan (veya 0 olan) global ve `static` değişkenler | RAM | Sıfırlanmalı |
| stack | Yerel değişkenler, dönüş adresleri | RAM'in sonu | SP'ye bir başlangıç değeri verilmeli |

Can alıcı satır `.data`: `delay_count` RAM'de yaşamalı, çünkü program onu değiştirebilir. Ama RAM elektrik kesilince silinir. O zaman `500000` değeri kart açıldığında nereden gelecek? Cevap: Değer <b>Flash'ta saklanır</b> ve açılışta birinin onu RAM'e kopyalaması gerekir. Bu "biri" [2.7](#27-startupc-resetten-maine)'de yazacağımız startup kodudur. `.bss` için Flash'ta değer saklamaya gerek yok, hepsi 0; startup sadece o alanı sıfırlar.

### Belgeden oku: Flash ve RAM nerede?

Bellekler adres uzayının neresinde, ne kadar büyük? Datasheet'in bellek haritasına bakalım:

![DS8626 Figure 18'in alt kısmı: SRAM 0x2000 0000'dan başlayan 112 KB + 16 KB, Flash 0x0800 0000 – 0x080F FFFF, 0x0000 0000'da BOOT pinlerine göre Flash'ın görüntüsü](../images/buildsys/ds_memory_flash_sram.png)

<sub>Kaynak: DS8626 Rev 12, Figure 18 "STM32F40xxx memory map", s. 73</sub>

- ① <b>SRAM</b>: `0x2000 0000`'dan başlayan 112 KB ve hemen arkasındaki 16 KB. Bitişik oldukları için tek bir 128 KB'lık blok gibi kullanırız: `0x2000 0000` – `0x2001 FFFF`. (Ayrıca 64 KB'lık CCM RAM var, ama başka bir adreste; şimdilik kullanmıyoruz.)
- ② <b>Flash</b>: `0x0800 0000` – `0x080F FFFF`, yani `0x10 0000` byte = 1 MB.
- ③ `0x0000 0000`: BOOT pinlerine göre Flash'ın, sistem belleğinin veya SRAM'in <b>görüntüsü</b> (alias). Kartta BOOT0 = 0 olduğu için burada Flash görünür: `0x0000 0000`'ı okumak `0x0800 0000`'ı okumakla aynıdır. Reset'te işlemcinin neden doğrudan Flash'tan başladığını [2.7](#27-startupc-resetten-maine)'de bu satır açıklayacak.

### Adım 1 — MEMORY: Bellek nerede?

```ld
ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 1024K
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}
```

- `MEMORY` bloğu bellek bölgelerini adlandırır. `FLASH` ve `SRAM` bizim verdiğimiz isimler; `ORIGIN` başlangıç adresi, `LENGTH` boyut. İkisi de datasheet'ten.
- `(rx)`: okunur ve çalıştırılır; `(rwx)`: okunur, yazılır, çalıştırılır.
- `ENTRY(Reset_Handler)`: Programın giriş noktası. İşlemci için bir anlamı yoktur (o, vektör tablosuna bakar); ELF dosyasına yazılır ve GDB gibi araçlar programın nereden başladığını buradan öğrenir.

Bir program bu bölgelerden birine sığmazsa linker hata verir: "region 'FLASH' overflowed". Yani `LENGTH` değerleri programın kartın belleğine sığdığını derleme anında kontrol etmeni sağlar.

### Adım 2 — SECTIONS: vektör tablosu ve kod Flash'a

```ld
SECTIONS
{
    .isr_vector :                           /* vektör tablosu: Flash'ın en başı */
    {
        KEEP(*(.isr_vector))
    } > FLASH

    .text :                                 /* kod ve sabitler */
    {
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH
```

`SECTIONS` bloğu çıktı dosyasının section'larını sırayla tarif eder. Okuması:

- `.isr_vector : { ... } > FLASH`: "Çıktıda `.isr_vector` adlı bir section oluştur, içine şunları koy, onu `FLASH` bölgesine yerleştir." İlk yazılan section bölgenin başına konur: vektör tablosu `0x0800 0000`'a gider. İşlemci açılışta tam orayı okuyacak.
- `*(.isr_vector)`: "Bütün (`*`) nesne dosyalarındaki `.isr_vector` section'ları." `*(.text*)`: adı `.text` ile başlayan bütün section'lar.
- `KEEP(...)`: Linker'a kullanılmayan section'ları atma izni verilirse bile bunu atma. Vektör tablosunu koddan kimse çağırmaz; işlemci okur. `KEEP` olmadan linker onu "kullanılmıyor" diye silebilir.
- `. = ALIGN(4)`: Nokta (`.`), linker'ın "şu an neredeyim" sayacıdır. Bu satır sayacı 4'ün katına yuvarlar; bir sonraki section 4 byte'a hizalı başlar.

### Adım 3 — .data: RAM'de yaşar, Flash'ta saklanır

```ld
    .data :                                 /* ilk değerli global değişkenler */
    {
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > SRAM AT> FLASH
    _sidata = LOADADDR(.data);              /* ilk değerlerin Flash'taki adresi */
```

Önceki ikisinden farkı `> SRAM AT> FLASH`. Bu, `.data`'ya iki adres verir:

- `> SRAM`: Programın değişkeni <b>kullanırken</b> baktığı adres RAM'de. `delay_count`'u okuyan kod `0x2000 0000`'a gider. Bu adresin adı <b>VMA</b>'dır (Virtual Memory Address, çalışma adresi).
- `AT> FLASH`: İlk değerler karta yüklenirken Flash'a yazılır. Bu adresin adı <b>LMA</b>'dır (Load Memory Address, yükleme adresi).

Startup kodunun kopyalama yapabilmesi için üç adres bilmesi gerekir. Linker script bunları <b>sembol</b> olarak tanımlar:

| Sembol | Değeri |
|---|---|
| `_sdata` | `.data`'nın RAM'deki başı (o anki `.` değeri) |
| `_edata` | `.data`'nın RAM'deki sonu |
| `_sidata` | `.data`'nın Flash'taki kopyasının başı: `LOADADDR(.data)` |

### Adım 4 — .bss ve stack

```ld
    .bss :                                  /* ilk değersiz global değişkenler */
    {
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > SRAM
}
```

`.bss` sadece RAM'de yer kaplar; Flash'ta karşılığı yok, çünkü hepsinin değeri 0. `_sbss` ile `_ebss` arası açılışta sıfırlanacak. `COMMON`, bazı derleyicilerin ilk değersiz globaller için kullandığı eski bir section adıdır; eksik kalmasın diye ekliyoruz.

Son olarak stack. MEMORY bloğundan hemen sonra tanımlanır:

```ld
_estack = ORIGIN(SRAM) + LENGTH(SRAM);      /* stack'in tepesi: RAM'in sonu */
```

`0x2000 0000 + 128 KB` = `0x2002 0000`. Cortex-M'de stack yüksek adresten düşük adrese doğru büyür. Böylece stack RAM'in sonundan aşağı, değişkenler başından yukarı büyür; aradaki boşluk ikisinin payıdır.

Linker script'in tamamı: [`template/linker.ld`](../code/02_build_system/template/linker.ld).

### Doğrula: section'lar nereye yerleşti?

Şablonun `main.c`'sinde yukarıdaki `delay_count` (`.data`) ve `toggle_count` (`.bss`) değişkenleri var. Derleyip `objdump -h` ile section'lara, `nm` ile sembollere bakalım:

![objdump -h: .isr_vector 0x0800 0000'da, .text hemen arkasında, .data'nın VMA'sı 0x2000 0000 ama LMA'sı Flash'ta 0x0800 01c8, .bss sadece RAM'de; nm: _sidata, delay_count, toggle_count ve _estack adresleri](../images/buildsys/05_sections.png)

```bash
make
arm-none-eabi-objdump -h build/blink.elf
arm-none-eabi-nm -n build/blink.elf | grep -E '_s|_e|count'
```

- `.isr_vector` `0x0800 0000`'da, 64 byte (16 giriş × 4 byte). `.text` hemen arkasında.
- `.data`: <b>VMA</b> `0x2000 0000` (RAM), <b>LMA</b> `0x0800 01c8` (Flash, `.text`'in hemen arkası). `_sidata` da tam bu adres.
- `.bss`: Sadece `ALLOC` yazıyor, `CONTENTS` yok: dosyada ve Flash'ta yer kaplamaz.
- `delay_count` `0x2000 0000`'da, `toggle_count` `0x2000 0004`'te. `_estack` = `0x2002 0000`.

---

## 2.7 startup.c: Reset'ten main'e

Linker script her şeyi yerine koydu. Ama kart açıldığında RAM boştur (rastgele değerler), stack işaretçisinin değeri belirsizdir ve kimse `main`'i çağırmaz. `startup.c` bu boşluğu doldurur.

### Belgeden oku: işlemci açılışta ne yapar?

Cortex-M çekirdeği reset'ten çıkınca ne yapacağını <b>vektör tablosundan</b> okur:

![PM0214 Figure 11: vektör tablosu; 0x0000'da başlangıç SP değeri, 0x0004'te Reset vektörü, sonra NMI, HardFault ve diğer istisnalar; her vektörün en düşük biti 1 olmalı](../images/buildsys/pm_vector_table.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.3.4, Figure 11 "Vector table", s. 40</sub>

- ① Ofset `0x0000`: <b>Başlangıç SP değeri</b>. İşlemci bu kelimeyi okuyup stack işaretçisine (SP) yükler.
- ② Ofset `0x0004`: <b>Reset</b> vektörü. İşlemci bu adrese atlar; ilk çalışan kod budur.
- ③ Her vektörün en düşük biti 1 olmalı: "Bu adresteki kod Thumb kodudur." Fonksiyon adreslerini C'de yazınca derleyici ve linker bu biti kendileri koyar.

Tablonun geri kalanı NMI, HardFault ve kesmeler için atlanacak adresler. Bir kesme geldiğinde işlemci de aynı tabloya bakar. Tablonun yeri: reset'te `0x0000 0000`. Bellek haritasındaki ③ numaralı satırı hatırla: orada Flash görünüyor. Yani vektör tablosunu Flash'ın başına (`0x0800 0000`) koymamız yeterli; linker script'te bunu yaptık.

Reset'ten `main`'e kadar olan zincir:

```text
 1. Reset              İşlemci 0x0000 0000'daki kelimeyi SP'ye yükler   -> SP = _estack
 2.                    0x0000 0004'teki adrese atlar                     -> Reset_Handler
 3. Reset_Handler      .data'yı Flash'tan RAM'e kopyalar
 4.                    .bss'i sıfırlar
 5.                    main()'i çağırır
```

Startup kodu bu zincirin 3, 4 ve 5. adımlarını yapar; 1 ve 2'yi donanım, vektör tablosundaki değerlere bakarak yapar.

### Adım 1 — Vektör tablosu

```c
typedef void (*vector_t)(void);         /* "parametresiz, değer döndürmeyen fonksiyonun adresi" */

__attribute__((section(".isr_vector"), used))
const vector_t vector_table[16] = {
    (vector_t)&_estack,     /*  0: başlangıç SP değeri */
    Reset_Handler,          /*  1: Reset               */
    NMI_Handler,            /*  2: NMI                 */
    HardFault_Handler,      /*  3: HardFault           */
    ...
    SysTick_Handler,        /* 15: SysTick             */
};
```

Vektör tablosu bir <b>adres dizisidir</b>. C'de bir fonksiyonun adı onun adresidir; `Reset_Handler` yazınca dizinin o elemanına fonksiyonun adresi konur. `vector_t` bu dizinin eleman tipi; söz dizimi [Bölüm 7](07_pointers.md)'de (fonksiyon işaretçileri) açıklanacak, şimdilik "fonksiyon adresi" diye oku.

- `section(".isr_vector")`: Bu diziyi `.text` veya `.rodata` yerine `.isr_vector` section'ına koy. Linker script de bu section'ı Flash'ın başına koyuyordu. İki dosya bu isimle birbirine bağlanır.
- `used`: Diziyi koddan kimse kullanmıyor; derleyici "kullanılmıyor" diye atmasın.
- İlk eleman bir fonksiyon değil, `_estack` adresi. Tablonun tipi tutsun diye `(vector_t)` ile çevrilir.

Tabloda Cortex-M'nin ilk 16 girişi var. 16'dan sonrası STM32'nin çevre birimi kesmeleri (IRQ); onları kesmeler bölümünde ekleyeceğiz.

### Adım 2 — Reset_Handler

```c
extern uint32_t _estack;                /* RAM'in sonu: stack'in tepesi */
extern uint32_t _sidata;                /* .data'nın Flash'taki kopyasının başı */
extern uint32_t _sdata, _edata;         /* .data'nın RAM'deki başı ve sonu */
extern uint32_t _sbss, _ebss;           /* .bss'in RAM'deki başı ve sonu */

int main(void);

void Reset_Handler(void)
{
    uint32_t *src = &_sidata;
    uint32_t *dst = &_sdata;

    while (dst < &_edata) {             /* 1. .data: ilk değerleri Flash'tan RAM'e kopyala */
        *dst++ = *src++;
    }
    for (dst = &_sbss; dst < &_ebss; dst++) {   /* 2. .bss: sıfırla */
        *dst = 0;
    }
    main();                             /* 3. uygulamayı başlat */
    for (;;) {                          /* main dönerse burada kal */
    }
}
```

- `extern uint32_t _sdata;`: "`_sdata` başka bir yerde tanımlı." Burada başka yer linker script. Dikkat: Linker sembolü bir değişken değil, bir <b>adres etiketidir</b>. Değeri değil adresi anlamlıdır; bu yüzden hep `&_sdata` diye kullanılır.
- `uint32_t *src`: Bir adresi tutan değişken (işaretçi). `*src` o adresteki değer, `src++` bir sonraki 4 byte'lık kelime. Yani döngü Flash'tan RAM'e kelime kelime kopyalar. İşaretçiler [Bölüm 7](07_pointers.md)'nin konusu; buradaki iki döngü, ihtiyacın olan her şeyi gösteriyor.
- Linker script'te her section'ın sonunu `ALIGN(4)` ile 4'ün katına yuvarlamıştık. Döngüler 4'er byte ilerlediği için bu şart.
- `main` dönmemeli; dönerse gidecek bir yer yok. Sonsuz döngü işlemciyi güvenli bir yerde tutar.

Bu sırada C kodu henüz `.data` ve `.bss`'e güvenemez: Reset_Handler'ın kendisi sadece yerel değişkenler (stack) kullanır. SP'yi donanım zaten `_estack` ile kurmuştu; bu yüzden C fonksiyonu çağırmak ilk satırdan itibaren güvenlidir.

### Adım 3 — Varsayılan işleyiciler

Vektör tablosundaki her girişin bir fonksiyona işaret etmesi gerekir. Ama her projede NMI veya BusFault işleyicisi yazmak istemezsin. Çözüm:

```c
void Default_Handler(void)
{
    for (;;) {                          /* beklenmeyen istisna: burada dur, GDB ile bak */
    }
}

/* weak: uygulamada aynı adlı bir fonksiyon varsa o kullanılır, yoksa Default_Handler */
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));
...
void SysTick_Handler(void)    __attribute__((weak, alias("Default_Handler")));
```

- `alias("Default_Handler")`: `NMI_Handler` aslında `Default_Handler`'ın başka bir adıdır, ikisi aynı adreste.
- `weak` (zayıf): Uygulamanın kendi `SysTick_Handler` fonksiyonu varsa linker onu kullanır, bu zayıf tanımı yok sayar. Yani kesme işleyicisi yazmak için startup'a dokunmazsın; `main.c`'de doğru adla bir fonksiyon yazman yeter.

Beklenmeyen bir istisna olursa program `Default_Handler`'daki döngüde kalır. GDB ile durdurduğunda nerede olduğunu hemen görürsün.

Startup kodunun tamamı: [`template/startup.c`](../code/02_build_system/template/startup.c).

### Doğrula: startup işini yapıyor mu?

Şablonun [`main.c`](../code/02_build_system/template/src/main.c)'si startup'ı kendisi test eder:

```c
uint32_t delay_count = 500000;          /* .data */
uint32_t toggle_count;                  /* .bss  */

int main(void)
{
    led_init();

    if (delay_count != 500000u || toggle_count != 0u) {
        led_on(LED_RED);                /* startup .data/.bss'i hazırlamamış */
        for (;;) {
        }
    }

    for (;;) {
        led_toggle(LED_GREEN);
        toggle_count++;
        delay(delay_count);
    }
}
```

```bash
make flash
```

Yeşil LED yanıp sönüyorsa iki değişken de doğru başladı: `.data` kopyalandı, `.bss` sıfırlandı. Deneme olarak `startup.c`'deki `.data` döngüsünü yorum satırı yapıp tekrar yükle: `delay_count` RAM'de rastgele bir değerle başlar ve kırmızı LED yanar.

---

## 2.8 Kendi Projeni Kurmak

Bu bölümde yazdığımız her şey [`code/02_build_system/template/`](../code/02_build_system/template/) klasöründe bir proje şablonu olarak duruyor:

```text
template/
├── Makefile                 make ile derleme
├── CMakeLists.txt           cmake ile derleme
├── cmake/
│   └── arm-none-eabi.cmake  toolchain dosyası (projeden bağımsız)
├── linker.ld                bellek yerleşimi (yongaya göre)
├── startup.c                vektör tablosu ve Reset_Handler (yongaya göre)
├── inc/
│   └── led.h                başlık dosyaları
└── src/
    ├── main.c               uygulama
    └── led.c                modüller
```

Yeni bir proje başlatmak için:

1. Şablonu kopyala: `cp -r template ~/projelerim/yeni_proje`
2. `Makefile`'da `PROG`'u değiştir. CMake kullanıyorsan `CMakeLists.txt`'te `project(...)` ve `add_executable(...)`'daki adı değiştir.
3. Yeni bir `.c` dosyası eklediğinde onu `src/`'ye koy ve `SRCS`'e (CMake'te `add_executable`'a) ekle. Başlıklar `inc/`'e; `-Iinc` sayesinde `#include "dosya.h"` diye eklenir.
4. `make` (veya `cmake -B build -G Ninja --toolchain cmake/arm-none-eabi.cmake && cmake --build build`), sonra `make flash`.

Şablon STM32F407'ye göre yazıldı. Başka bir mikrodenetleyiciye geçerken neyin değiştiğini bilmek, bu dosyaları gerçekten anladığını gösterir:

| Ne değişir? | Nerede? | Bilgi nereden? |
|---|---|---|
| Flash ve RAM'in adresi ve boyutu | `linker.ld` → `MEMORY` | Datasheet, bellek haritası |
| Çekirdek (M0, M4, M7...) | `-mcpu=` (Makefile `CPU`, CMake `CPU`) | Datasheet, ilk sayfa |
| Çevre birimi kesmelerinin listesi | `startup.c` → vektör tablosu (16'dan sonrası) | Reference manual, vektör tablosu |
| Karta bağlanma | `flash` hedefindeki OpenOCD `-f` dosyası | OpenOCD'nin `board/` ve `target/` klasörleri |
| Register adresleri | `.c` dosyaları | Reference manual |

Toolchain dosyası, Makefile'ın kuralları ve startup'taki `Reset_Handler` aynı kalır: Bütün Cortex-M'ler aynı şekilde açılır.

---

## 2.9 Özet

- Bir gömülü proje dört tür dosyadan oluşur: kaynak kod, `startup.c`, `linker.ld` ve derleme tarifi (`Makefile` veya `CMakeLists.txt`).
- Her `.c` ayrı derlenir (`-c` → `.o`); linker `.o`'ları birleştirip adres verir (`.elf`); `objcopy` Flash'a yazılacak byte'ları çıkarır (`.bin`).
- `make`, kurallardaki hedef ve bağımlılıkların değiştirilme zamanlarını karşılaştırır, sadece eskimiş olanları yeniden üretir. Tarif satırı TAB ile başlar.
- Değişkenler, örüntü kuralı (`%.o: %.c`), otomatik değişkenler (`$@`, `$<`) ve `-MMD -MP` ile tek bir Makefile her projeye uyar.
- CMake derleme dosyalarını üretir; ARM için toolchain dosyası gerekir. `cmake -B build -G Ninja --toolchain ...` bir kez, `cmake --build build` her seferinde.
- Section'lar: `.text` ve `.rodata` Flash'ta; `.data` RAM'de yaşar ama ilk değerleri Flash'ta saklanır (`> SRAM AT> FLASH`); `.bss` RAM'de, sıfırlanır.
- Reset'te işlemci vektör tablosunun ilk kelimesini SP'ye yükler, ikincisine (Reset_Handler) atlar. Reset_Handler `.data`'yı kopyalar, `.bss`'i sıfırlar, `main`'i çağırır.

| Akılda kalsın | Değer |
|---|---|
| Flash | `0x0800 0000`, 1 MB (reset'te `0x0000 0000`'da da görünür) |
| SRAM | `0x2000 0000`, 128 KB (112 + 16) |
| `_estack` | `0x2002 0000`: RAM'in sonu, ilk SP |
| Vektör tablosu | Ofset 0: SP, ofset 4: Reset_Handler (+1 Thumb biti) |
| make kuralı | `hedef: bağımlılıklar` + TAB + tarif |
| Otomatik değişkenler | `$@` hedef, `$<` ilk bağımlılık, `$^` hepsi |

---

## 2.10 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| `Makefile:11: *** missing separator.  Stop.` | Tarif satırı TAB yerine boşlukla başlıyor | O satırın başındaki boşlukları silip TAB koy |
| Linker: "undefined reference to 'led_init'" | `led.c` derlenmedi veya bağlamaya verilmedi | `SRCS`'e (CMake'te `add_executable`'a) ekle |
| `.h`'yi değiştirdim ama `make` "Nothing to be done" diyor | Başlık bağımlılıkları yazılmamış | `-MMD -MP` ve `-include $(DEPS)` ekle; o ana kadar `make clean && make` |
| Linker: "region 'FLASH' overflowed" veya "region 'SRAM' overflowed" | Program veya değişkenler belleğe sığmıyor, ya da `MEMORY`'deki `LENGTH` yanlış | `arm-none-eabi-size` ile bak; `LENGTH`'i datasheet'le karşılaştır |
| CMake: "The C compiler ... is not able to compile a simple test program" | Toolchain dosyasında `CMAKE_TRY_COMPILE_TARGET_TYPE` yok | Satırı ekle, `build/`'i silip yeniden yapılandır |
| CMake Windows'ta Visual Studio veya `nmake` arıyor | `-G Ninja` verilmemiş | `rm -rf build`, sonra `-G Ninja` ile yapılandır |
| Global değişkenler saçma değerle başlıyor (şablonda kırmızı LED) | Startup `.data`'yı kopyalamıyor veya `.bss`'i sıfırlamıyor; ya da `_sidata` yanlış | Reset_Handler'daki iki döngüyü ve `_sidata = LOADADDR(.data)` satırını kontrol et |
| Program yüklendi ama hiç çalışmıyor | Vektör tablosu Flash'ın başında değil (`KEEP` eksik, section adı yanlış yazılmış) | `objdump -h`: `.isr_vector` `0x0800 0000`'da ve 64 byte mı? |

---

## 2.11 Mini Proje

### Gereksinim

Şablondan yeni bir proje kur: <b>button</b>. Kartın dört LED'inden biri yanıp sönsün; kullanıcı butonuna (B1) her basışta yanıp sönen LED bir sonrakine geçsin: yeşil → turuncu → kırmızı → mavi → yeşil. Proje hem `make` hem `cmake` ile derlensin.

### Tasarım

Kullanıcı butonu PA0'a bağlı; basılıyken pin 1 okunur (kartta pull-down direnci var, UM1472). Okumak için üç register yeter. Adresleri [Bölüm 1](01_introduction.md)'deki yöntemle RM0090'dan bulursun:

| Ne? | Register | Adres, bit |
|---|---|---|
| A portunun saatini aç | `RCC_AHB1ENR` | `0x4002 3830`, bit 0 (`GPIOAEN`) |
| PA0'ı giriş yap | `GPIOA_MODER` | `0x4002 0000`, bit 1:0 = `00` (zaten reset değeri) |
| PA0'ı oku | `GPIOA_IDR` | `0x4002 0000 + 0x10`, bit 0 |

Şablondan değişenler:

| Dosya | Değişiklik |
|---|---|
| `inc/button.h`, `src/button.c` | Yeni modül: `button_init()`, `button_pressed()` |
| `src/main.c` | Uygulama |
| `Makefile` | `PROG = button`, `SRCS`'e `src/button.c` |
| `CMakeLists.txt` | `project(button C)`, `add_executable(button ...)`'a `src/button.c` |

`linker.ld`, `startup.c` ve toolchain dosyası hiç değişmedi.

### Kod

Dosyalar: [`code/02_build_system/mini/`](../code/02_build_system/mini/).

[`button.c`](../code/02_build_system/mini/src/button.c):

```c
#include "button.h"

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOA_MODER   (*(volatile uint32_t *)0x40020000u)
#define GPIOA_IDR     (*(volatile uint32_t *)0x40020010u)

void button_init(void)
{
    RCC_AHB1ENR |= (1u << 0);           /* GPIOAEN = 1: A portunun saatini aç */
    GPIOA_MODER &= ~(3u << 0);          /* MODER0[1:0] = 00: giriş */
}

uint32_t button_pressed(void)
{
    return GPIOA_IDR & 1u;              /* IDR0: PA0'ın o anki seviyesi */
}
```

[`main.c`](../code/02_build_system/mini/src/main.c):

```c
static const uint32_t leds[4] = { LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE };   /* .rodata */

uint32_t current;                       /* .bss: yanıp sönen LED'in sırası, 0'dan başlar */
uint32_t ticks_per_toggle = 12;         /* .data: 12 x 20 ms ~ 250 ms'de bir tersle */

int main(void)
{
    uint32_t prev = 0;
    uint32_t ticks = 0;

    led_init();
    button_init();

    for (;;) {
        uint32_t now = button_pressed();

        if (now && !prev) {             /* basıldığı an: 0 -> 1 */
            led_off(leds[current]);
            current = (current + 1u) % 4u;
            ticks = 0;
        }
        prev = now;

        if (++ticks >= ticks_per_toggle) {
            led_toggle(leds[current]);
            ticks = 0;
        }
        delay(40000);                   /* ~20 ms (16 MHz HSI, -O0) */
    }
}
```

Buton her 20 ms'de bir okunur. "Basılı mı?" yerine "az önce 0'dı, şimdi 1 mi?" diye bakılır; böylece basılı tuttuğun sürece LED sürekli değişmez, her basış bir kez sayılır. 20 ms'lik aralık, butonun mekanik titreşimini (bounce) büyük ölçüde atlar; doğru debounce GPIO bölümünde.

### Test

```bash
cd ~/Embedded_System/code/02_build_system/mini
make
arm-none-eabi-nm -n build/button.elf | grep -E 'leds|current|ticks_per'
make flash
```

```text
08000248 t leds
20000000 D ticks_per_toggle
20000004 B current
```

Üç değişken üç farklı yerde: `const` tablo Flash'ta (`.rodata`, `.text`'in içinde), ilk değerli `ticks_per_toggle` RAM'in başında (`.data`, `D`), ilk değersiz `current` onun arkasında (`.bss`, `B`). Karta yükleyince yeşil LED yanıp söner; butona her basışta sıradaki LED'e geçer. Aynı projeyi CMake ile de derle: `cmake -B build -G Ninja --toolchain cmake/arm-none-eabi.cmake && cmake --build build`. Boyut aynı çıkmalı (600 byte kod, 4 + 4 byte RAM).

---

## 2.12 Teorik Değerlendirme Soruları

1. Derleme ile bağlama arasındaki fark nedir? Nesne dosyasında (`.o`) neden adresler kesin değildir?
2. `make` bir hedefi yeniden üretmesi gerektiğine nasıl karar verir? `touch led.h`'den sonra son Makefile hangi dosyaları derler, neden?
3. `$@`, `$<` ve `$^` neyi gösterir? `.PHONY` ne işe yarar?
4. CMake'te toolchain dosyası neden gerekir? `CMAKE_TRY_COMPILE_TARGET_TYPE` satırı olmasa ne olur?
5. `.data` ve `.bss` arasındaki fark nedir? `.bss` neden Flash'ta yer kaplamaz?
6. Linker script'te `> SRAM AT> FLASH` ne anlama gelir? `_sidata`, `_sdata`, `_edata` neyi gösterir?
7. Reset'ten `main`'e kadar hangi adımlar olur? Hangileri donanımın, hangileri startup kodunun işidir?

### Cevap Anahtarı

1. Derleme her `.c` dosyasını ayrı ayrı makine koduna çevirir. Bağlama bütün `.o`'ları birleştirir ve linker script'e göre her şeye adres verir. Bir `.c` derlenirken başka dosyalardaki fonksiyonların nerede olacağı ve kendi kodunun Flash'ın neresine konacağı bilinmez; bunlar bağlamada belli olur.
2. Hedef dosya yoksa veya bağımlılıklarından biri hedeften daha yeni değiştirilmişse tarifi çalıştırır. `touch led.h`'den sonra `main.o` ve `led.o` derlenir (ikisi `led.h`'yi ekler, bu bilgi `.d` dosyalarında). Ardından `blink.elf` yeniden bağlanır ve `.bin` yeniden üretilir; `startup.o`'ya dokunulmaz.
3. `$@` hedefin adı, `$<` ilk bağımlılık, `$^` bütün bağımlılıklar. `.PHONY`, listedeki hedeflerin dosya adı olmadığını söyler; aynı adlı bir dosya olsa bile tarif her seferinde çalışır.
4. CMake varsayılan olarak bilgisayarın derleyicisini kullanır; toolchain dosyası çapraz derleyiciyi ve hedef sistemi (işletim sistemsiz ARM) bildirir. `CMAKE_TRY_COMPILE_TARGET_TYPE` olmazsa CMake derleyiciyi denemek için küçük bir program bağlamaya çalışır; startup ve linker script olmadan bu başarısız olur ve yapılandırma "is not able to compile a simple test program" hatasıyla durur.
5. `.data` ilk değeri olan, `.bss` ilk değeri olmayan veya 0 olan global/`static` değişkenlerdir. İkisi de RAM'de yaşar. `.data`'nın ilk değerleri Flash'ta saklanıp açılışta kopyalanır. `.bss`'in hepsi 0 olduğu için saklanacak bir değer yoktur; startup sadece başını ve sonunu bilip arayı sıfırlar.
6. `.data`'nın çalışma adresi (VMA) RAM'de, yükleme adresi (LMA) Flash'tadır. `_sidata`: ilk değerlerin Flash'taki başı (`LOADADDR(.data)`); `_sdata` ve `_edata`: `.data`'nın RAM'deki başı ve sonu. Startup `_sidata`'dan başlayıp `_sdata`–`_edata` arasına kopyalar.
7. Donanım: vektör tablosunun ilk kelimesini SP'ye yükler, ikinci kelimedeki Reset_Handler'a atlar (tablo reset'te `0x0000 0000`'dadır; orada BOOT pinlerine göre Flash görünür). Startup: `.data`'yı kopyalar, `.bss`'i sıfırlar, `main`'i çağırır; `main` dönerse sonsuz döngüde kalır.

---

## 2.13 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/02_build_system/lab/`](../code/02_build_system/lab/).

<b>Lab 2.1 — Bozuk Makefile.</b> Aşağıdaki Makefile'da iki hata var ([`Makefile.broken`](../code/02_build_system/lab/Makefile.broken)). `steps/` klasörüne kopyalayıp `make -f Makefile.broken` ile çalıştır, hata mesajlarından hataları bul. (Not: `blink.elf` kuralının tarif satırı dört boşlukla başlıyor.)

```make
CC      = arm-none-eabi-gcc
CFLAGS  = -mcpu=cortex-m4 -mthumb -O0 -g -Wall -Wextra
LDFLAGS = -mcpu=cortex-m4 -mthumb -nostdlib -T linker.ld

OBJS = main.o startup.o

blink.elf: $(OBJS) linker.ld
    $(CC) $(LDFLAGS) $(OBJS) -o $@

%.o: %.c led.h
	$(CC) $(CFLAGS) -c $< -o $@
```

<b>Çözüm:</b>

![make -f Makefile.broken: önce 11. satırda missing separator; boşluklar TAB yapılınca linker main.o'dan led_init ve led_toggle'a undefined reference hatası veriyor](../images/buildsys/06_lab_broken.png)

1. "`missing separator`": 11. satır TAB yerine boşlukla başlıyor. `make` hata mesajında satır numarasını verir.
2. "undefined reference to 'led_init'": `OBJS`'te `led.o` yok. `main.c` `led_init`'i çağırıyor ama onu tanımlayan `led.c` hiç derlenmedi. Derleyici `main.c`'yi derlerken hata vermez (`led.h`'deki bildirim yeterli); hatayı fonksiyonun gövdesini arayan <b>linker</b> verir. Düzeltme: `OBJS = main.o led.o startup.o` ([`Makefile.fixed`](../code/02_build_system/lab/Makefile.fixed)).

<b>Lab 2.2 — Yeni hedefler.</b> `steps/Makefile`'a üç hedef ekle: `make size` section'ları adresleriyle listelesin, `make disasm` bütün programın assembly'sini `build/blink.lst`'ye yazsın, `make rebuild` önce temizleyip sonra derlesin.

<b>Çözüm</b> ([`Makefile.extra`](../code/02_build_system/lab/Makefile.extra)):

```make
OBJDUMP = arm-none-eabi-objdump

size: $(BUILD)/$(PROG).elf
	$(SIZE) -Ax $<

disasm: $(BUILD)/$(PROG).elf
	$(OBJDUMP) -d -S $< > $(BUILD)/$(PROG).lst

rebuild: clean all

.PHONY: all size disasm rebuild flash clean
```

`size` ve `disasm` `.elf`'e bağlı: Program güncel değilse önce derlenir. `rebuild`'in tarifi yok, sadece iki bağımlılığı var: `make` onları sırayla üretir. Üçü de `.PHONY`'ye eklenmeli. `objdump -S`, assembly'nin arasına C satırlarını da yazar (`-g` ile derlendiği için).

<b>Lab 2.3 — Başka bir yonga.</b> Şablonu STM32F411VE'ye (STM32F411E-DISCO kartı) taşıyacaksın. Bu yongada 512 KB Flash ve 128 KB SRAM var; ikisi de STM32F407 ile aynı adreslerden başlıyor, çekirdek yine Cortex-M4F. `linker.ld`'de ne değişir? Başka hangi dosyalara bakman gerekir?

<b>Çözüm</b> ([`stm32f411ve.ld`](../code/02_build_system/lab/stm32f411ve.ld)): Sadece `MEMORY` bloğundaki Flash boyutu değişir:

```ld
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 512K
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}
```

`SECTIONS` aynı kalır. Çekirdek aynı olduğu için `-mcpu=cortex-m4` ve `Reset_Handler` değişmez. Değişebilecek diğer yerler: vektör tablosunun 16'dan sonraki kesme listesi (F411'in çevre birimleri farklı; kendi reference manual'ındaki vektör tablosundan), OpenOCD'nin kart dosyası ve kullanılan register adresleri ([2.8](#28-kendi-projeni-kurmak)'deki tablo).

<b>Lab 2.4 — Stack payı.</b> Global değişkenler RAM'i doldurursa stack'e yer kalmaz ve program çalışırken bozulur. Linker script'e öyle bir kontrol ekle ki `.bss`'in sonu ile RAM'in sonu arasında 4 KB'tan az yer kalırsa bağlama hata versin. [`big_array.c`](../code/02_build_system/lab/big_array.c)'deki 125 KB'lık dizi ile dene.

<b>Çözüm</b> ([`linker_stack.ld`](../code/02_build_system/lab/linker_stack.ld)): `SECTIONS`'ın sonuna bir `ASSERT` ekle:

```ld
STACK_MIN = 4K;                             /* stack için en az bu kadar yer kalmalı */
...
    ASSERT(_ebss + STACK_MIN <= _estack, "RAM yetmiyor: stack icin 4 KB kalmadi")
```

![big_array.c ile bağlama: linker ASSERT mesajı "RAM yetmiyor: stack icin 4 KB kalmadi" ile duruyor](../images/buildsys/07_lab_stack.png)

```bash
cd ~/Embedded_System/code/02_build_system/template
arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -nostdlib -Iinc -T ../lab/linker_stack.ld \
    src/main.c src/led.c startup.c ../lab/big_array.c -o big.elf
```

`.bss` 125 KB + 8 byte; 128 KB'lık RAM'de stack'e 3 KB'tan az kalıyor ve bağlama duruyor. Program karta hiç yüklenmeden hata yakalandı. Bu kontrolün olmadığı bir projede aynı program derlenir, ama ilk derin fonksiyon çağrısında stack `.bss`'in üstüne yazar.

---

## 2.14 Mülakat Soruları ve Cevapları

<b>S1. Bir mikrodenetleyici reset'ten çıkınca `main`'e kadar neler olur?</b>

<b>İdeal cevap:</b> Cortex-M'de işlemci vektör tablosunun ilk kelimesini SP'ye yükler, ikinci kelimesindeki adrese (Reset_Handler) atlar. Vektör tablosu reset'te `0x0000 0000`'dadır; STM32'de BOOT pinleri bu adreste Flash'ın mı, sistem belleğinin mi, SRAM'in mi görüneceğini seçer. Reset_Handler C ortamını hazırlar: `.data`'nın ilk değerlerini Flash'tan RAM'e kopyalar, `.bss`'i sıfırlar; gerekiyorsa saat ve FPU gibi sistem ayarlarını yapar, sonra `main`'i çağırır. `main` dönerse sonsuz döngüde kalır.

<b>Sık yapılan hata:</b> "İşlemci `main`'den başlar" demek ya da `.data` kopyalama ve `.bss` sıfırlamayı unutmak. Global değişkenlerin ilk değerini kimin verdiğini bilmemek, startup kodunu hiç incelememiş olmanın işaretidir.

<b>Mülakatçı neyi ölçüyor?</b> HAL ve IDE'nin arkasında ne olduğunu bilip bilmediğini.

---

<b>S2. `.data` ile `.bss` arasındaki fark nedir? `.bss` neden Flash'ta yer kaplamaz?</b>

<b>İdeal cevap:</b> `.data` ilk değeri sıfırdan farklı, `.bss` ilk değeri olmayan veya 0 olan global ve `static` değişkenleri tutar. İkisi de RAM'de yaşar. `.data`'nın ilk değerleri Flash'ta saklanmak zorundadır, çünkü RAM elektrik kesilince silinir; startup onları kopyalar. `.bss`'in bütün değerleri 0 olduğu için saklanacak bir şey yoktur; startup'ın sadece başını ve sonunu bilip arayı sıfırlaması yeter. Bu yüzden `uint8_t buf[10000];` Flash'ta yer kaplamaz, `uint8_t buf[10000] = {1};` ise 10 000 byte kaplar.

<b>Sık yapılan hata:</b> `= 0` ile başlatılan bir değişkenin `.data`'ya gittiğini sanmak; GCC onu `.bss`'e koyar.

---

<b>S3. Linker script'te VMA ve LMA ne demektir? Hangi section'da farklıdırlar?</b>

<b>İdeal cevap:</b> VMA, programın çalışırken bir nesneye eriştiği adrestir; LMA, o nesnenin içeriğinin karta yüklendiği adrestir. Çoğu section'da ikisi aynıdır (`.text` Flash'ta hem yüklenir hem çalışır). `.data`'da farklıdır: VMA RAM'de, LMA Flash'tadır (`> SRAM AT> FLASH`). Startup, `LOADADDR(.data)` ile alınan LMA'dan VMA'ya kopyalar. Aynı mekanizma RAM'den çalışacak fonksiyonlar için de kullanılır: Kod Flash'ta saklanır, açılışta RAM'e kopyalanıp oradan çalışır.

---

<b>S4. `make` neyin yeniden derlenmesi gerektiğine nasıl karar verir? Bir başlık dosyasını değiştirince neden bazen hiçbir şey derlenmez?</b>

<b>İdeal cevap:</b> Her kuraldaki hedefin değiştirilme zamanını bağımlılıklarınınkiyle karşılaştırır; hedef yoksa veya bir bağımlılık daha yeniyse tarifi çalıştırır, zinciri bağımlılıklardan başlayarak çözer. Başlık değişince hiçbir şey derlenmiyorsa başlıklar bağımlılık olarak yazılmamıştır. Doğru çözüm başlıkları elle yazmak değil, derleyiciye `-MMD -MP` ile `.d` bağımlılık dosyaları ürettirip Makefile'a `-include` ile eklemektir. CMake bunu kendiliğinden yapar.

<b>Mülakatçı neyi ölçüyor?</b> Build sistemini bir kara kutu olarak mı yoksa anlayarak mı kullandığını. "Her seferinde `make clean` yapıyorum" cevabı büyük projelerde dakikalar kaybettirir.

---

<b>S5. Neden çapraz derleme (cross-compile) yapılır? CMake'e ARM için derlemesini nasıl söylersin?</b>

<b>İdeal cevap:</b> Mikrodenetleyicide derleyici çalıştıracak işletim sistemi, bellek ve hız yoktur; kod bilgisayarda, hedef işlemcinin komut setine göre derlenir. `arm-none-eabi` adı hedefi söyler: ARM, üretici yok, işletim sistemi yok, gömülü ABI. CMake'te bir toolchain dosyası yazılır: `CMAKE_SYSTEM_NAME Generic` (işletim sistemi yok), `CMAKE_C_COMPILER arm-none-eabi-gcc` ve derleyici testinin bağlama yapmaması için `CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY`. Dosya yapılandırmada `--toolchain` (veya `-DCMAKE_TOOLCHAIN_FILE=`) ile verilir. Mimari bayrakları (`-mcpu`, `-mthumb`) proje veya toolchain dosyasında tanımlanır.

---

## 2.15 Kaynakça

<b>Belgeler</b>

- STMicroelectronics, <i>DS8626: STM32F405xx/STM32F407xx Datasheet</i>, Rev 12. Bölüm 5, Figure 18 (bellek haritası).
- STMicroelectronics, <i>PM0214: STM32 Cortex-M4 MCUs and MPUs Programming Manual</i>, Rev 10. Bölüm 2.3.4 (vektör tablosu), 2.1.2 (stack).
- GNU, [<i>GNU make Manual</i>](https://www.gnu.org/software/make/manual/make.html): 2 (Makefile'a giriş), 4 (kurallar), 10.5 (örüntü kuralları), 10.5.3 (otomatik değişkenler).
- GNU, [<i>LD Manual</i>](https://sourceware.org/binutils/docs/ld/Scripts.html), Bölüm 3 "Linker Scripts": `MEMORY`, `SECTIONS`, `AT>`, `KEEP`, `LOADADDR`, `ASSERT`.
- GCC belgeleri: [Preprocessor Options](https://gcc.gnu.org/onlinedocs/gcc/Preprocessor-Options.html) (`-MMD`, `-MP`), [Common Function Attributes](https://gcc.gnu.org/onlinedocs/gcc/Common-Function-Attributes.html) (`weak`, `alias`, `section`, `used`).
- Kitware, [<i>cmake-toolchains(7)</i>](https://cmake.org/cmake/help/latest/manual/cmake-toolchains.7.html) (çapraz derleme) ve [<i>CMake Tutorial</i>](https://cmake.org/cmake/help/latest/guide/tutorial/index.html).

<b>Kitaplar ve makaleler</b>

- Interrupt (Memfault), ["From Zero to main(): Bare metal C"](https://interrupt.memfault.com/blog/zero-to-main-1) ve ["How to write linker scripts for firmware"](https://interrupt.memfault.com/blog/how-to-write-linker-scripts-for-firmware).
- Robert Mecklenburg, <i>Managing Projects with GNU Make</i>, 3. baskı, O'Reilly. Bölüm 1–2 (kurallar, değişkenler).
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı, Newnes, 2014. Reset dizisi, vektör tablosu ve GCC ile proje kurma bölümleri.

---

[← Bölüm 1: Gömülü Sistemlere Giriş ve Geliştirme Ortamı](01_introduction.md) · [İçindekiler](README.md) · [Bölüm 3: Datasheet ve Reference Manual Okumak →](03_reading_datasheets.md)
