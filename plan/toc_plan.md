# Embedded System — İçindekiler Planı

<b>ARM Cortex-M4 ve STM32F407 ile Register Seviyesinde Gömülü Yazılım</b>

> [!NOTE]
> Bu belge kitabın planıdır. Bölümler yazıldıkça başlıklar ve sıralama küçük değişiklikler gösterebilir. Her bölüm bitince kontrol için ayrı bir PDF verilecek; bütün bölümler tamamlanınca kitap tek parça `Embedded_System.pdf` olarak derlenecek.

---

## Kitabın Amacı ve Okuru

Kitap iki işi birlikte yapar:

1. <b>Sıfırdan öğretir.</b> C'nin gömülü sistemlerde kullanılan kısmından başlar; mimariye, derleme sürecine, açılış koduna ve en sonunda her çevre birimi için register seviyesinde (HAL'siz) sürücü yazmaya kadar gider.
2. <b>Mülakata hazırlar.</b> Savunma sanayii, otomotiv ve tüketici elektroniği firmalarının gömülü yazılım mülakatlarında sorulan teorik sorulara ve canlı kodlama (live-coding / whiteboard) sorularına bölüm bölüm hazırlar.

Okur: C'yi az bilen ya da hiç bilmeyen, ama gömülü yazılımcı olmak isteyen biri. Bir bölümü bitiren okur, o konudaki bir mülakat sorusunu hem cevaplayabilmeli hem de kodunu tahtaya yazabilmeli.

## Donanım ve Belgeler

| | |
|---|---|
| <b>Kart</b> | STM32F4DISCOVERY (sipariş kodu STM32F407G-DISC1, kart MB997) |
| <b>MCU</b> | STM32F407VGT6: Arm Cortex-M4F, 168 MHz, 1 MB Flash, 192 KB SRAM (112 + 16 + 64 KB CCM) |
| <b>Kart üzerinde</b> | ST-LINK/V2-A programlayıcı/debugger, 4 kullanıcı LED'i (PD12–PD15), kullanıcı butonu (PA0), 3 eksenli ivmeölçer (SPI1), ses DAC'ı (I2C1 + I2S), 8 MHz kristal |
| <b>Ek donanım</b> | USB-TTL dönüştürücü (3.3 V), lojik analizör (8 kanal, 24 MHz yeter), MPU6050 modülü, 2 adet CAN alıcı-verici modülü (SN65HVD230), breadboard, LED, buton, potansiyometre, SG90 servo |
| <b>Araçlar</b> | Arm GNU Toolchain (`arm-none-eabi-gcc`), OpenOCD, GDB, Make, CMake, Ninja, VS Code |

Kitapta alıntılanacak resmî belgeler (her alıntının altında belge adı, sürümü, şekil/tablo numarası ve sayfası yazılır):

| Belge | Ne için? |
|---|---|
| <b>RM0090</b> Reference Manual | Bütün çevre birimlerinin register'ları ve çalışma şekli. Kitabın ana kaynağı. |
| <b>DS8626</b> Datasheet | Pin tabloları, alternate function tablosu, elektriksel karakteristikler, bellek haritası, blok şeması |
| <b>PM0214</b> Programming Manual | Cortex-M4 çekirdeği: register'lar, komut seti, NVIC, SysTick, SCB, MPU, FPU |
| <b>Arm DUI 0553</b> Cortex-M4 Generic User Guide | Arm'ın kendi çekirdek belgesi (PM0214 ile karşılaştırmalı okuma) |
| <b>UM1472</b> User Manual + <b>MB997</b> şematiği | Kartta hangi pine ne bağlı; LED, buton, sensör devreleri |
| <b>ES0182</b> Errata Sheet | Silikon hataları ve geçici çözümleri (I2C, DMA, ADC errata'ları) |
| <b>AN4013</b>, <b>AN4031</b>, <b>AN2606</b>, <b>AN4488</b> | Zamanlayıcılar, DMA, sistem bootloader'ı ve donanım tasarımı uygulama notları |
| Sensör datasheet'leri | LIS3DSH / IIS2DLPC (SPI), MPU6050 (I2C), SN65HVD230 (CAN) |

---

## Her Bölümün Yapısı

Bütün bölümler aynı iskeleti izler. Böylece okur bir bölümü bitirdiğinde neyi bildiğini ve neyi kodlayabildiğini sınayabilir.

| Kısım | İçerik |
|---|---|
| <b>Bu bölümde / Ön koşul</b> | Öğrenme hedefleri ve önce okunması gereken bölümler |
| <b>N.1 … N.k Konu anlatımı</b> | Kavram → belge (RM/DS alıntısı) → register → kod → deneme |
| <b>Özet</b> | Bölümün tek sayfalık tekrarı, "akılda kalsın" tablosu |
| <b>Karşılaşılabilecek Problemler</b> | Belirti / Sebep / Çözüm tablosu |
| <b>Mini Proje</b> | Konuyu pekiştiren, kartta çalışan küçük bir proje: gereksinim → tasarım → kod → test |
| <b>Teorik Değerlendirme Soruları</b> | Kavram ve register mantığını sınayan sorular; cevap anahtarı bölüm sonunda |
| <b>Uygulamalı Lab ve Kodlama Soruları</b> | Bit maskeleme, hatalı kodu düzeltme, eksik sürücüyü tamamlama; çözümler `code/NN_.../lab/` altında |
| <b>Mülakat Soruları ve Cevapları</b> | Teorik ve canlı kodlama soruları; ideal cevap, sık yapılan hata, mülakatçının asıl ölçtüğü şey |
| <b>Kaynakça</b> | RM/DS bölümleri, Arm belgeleri, standartlar (MISRA C, BARR-C), kitaplar, bloglar |

Çevre birimi bölümlerinde her konu aynı dört adımla işlenir; kitabın imzası bu akıştır:

| Adım | Ne yapılır? |
|---|---|
| <b>1. Belgeden oku</b> | RM0090'dan blok şeması, register tablosu ve bit açıklaması alıntılanır; önemli alanlar kırmızı çerçeve ve numaralarla işaretlenip tek tek açıklanır. |
| <b>2. Hesapla</b> | Baud rate, prescaler, PLL, bit timing gibi değerler formülle ve sayısal örnekle hesaplanır. |
| <b>3. Kodla</b> | Register seviyesinde sürücü yazılır, her satırın hangi register bitine karşılık geldiği gösterilir. |
| <b>4. Doğrula</b> | GDB ile register okunur, lojik analizörle sinyal ölçülür, sonuç hesaplanan değerle karşılaştırılır. |

Kitap boyunca tek bir sürücü kütüphanesi büyür: `code/drivers/` altında kendi `stm32f407xx.h` başlığımız ve `gpio`, `rcc`, `exti`, `systick`, `tim`, `adc`, `uart`, `spi`, `i2c`, `can`, `dma` sürücüleri. Her bölüm bu kütüphaneye bir parça ekler; son bölümlerde aynı sürücüler FreeRTOS altında thread-safe hale getirilir.

---

## Önsöz

- Kitap kimin için, nasıl okunur; bölüm yapısı ve kutuların (NOTE, TIP, WARNING...) anlamı
- Donanım ve yazılım listesi, belge kütüphanesi (yukarıdaki tablo)
- Gösterim kuralları: `0x` onaltılık, `0b` ikilik, bit aralığı gösterimi (`[7:4]`), register erişim tipleri (`rw`, `r`, `w`, `rc_w1`, `rc_w0`, `rs`, `t`)
- <b>Kitabın haritası</b> ve <b>mülakat yol haritası</b>: hangi mülakat konusu hangi bölümde

---

## Kısım I — Başlarken

### Bölüm 1 — Gömülü Sistemlere Giriş ve Geliştirme Ortamı

- 1.1 Gömülü sistem nedir? Otomotiv ECU'su, füze güdüm kartı, akıllı saat: ortak noktaları ve kısıtları (bellek, güç, gerçek zaman, güvenilirlik)
- 1.2 Mikrodenetleyici (MCU), mikroişlemci (MPU) ve SoC; bare-metal, RTOS ve gömülü Linux yelpazesi
- 1.3 Arm ve Cortex-M ailesi (M0/M0+/M3/M4/M7/M33/M55): hangisi nerede kullanılır?
- 1.4 STM32 ailesi ve parça numarasını çözmek: `STM32F407VGT6` harf harf (DS8626 "Ordering information" alıntısı)
- 1.5 STM32F4DISCOVERY kartını tanımak: blok şeması, LED'ler, buton, ST-LINK, kart revizyonları (UM1472 alıntıları)
- 1.6 Geliştirme ortamı: Arm GNU Toolchain, OpenOCD, GDB, Make, VS Code (Linux ve Windows kurulumu)
- 1.7 İlk program: HAL kullanmadan, üç register ile LED yakıp söndürmek
- 1.8 Derle, yükle, çalıştır: `make`, `openocd ... program`, kartta yanıp sönen LED
- 1.9 Bu 40 satırlık programın içinde neler var? (Her satırın kitapta açıklandığı bölümün haritası)
- <b>Mini proje:</b> Dört LED ile dönen ışık (LED chaser)
- <b>Mülakat:</b> MCU ile MPU farkı; bare-metal ne zaman, RTOS ne zaman, Linux ne zaman seçilir; Harvard ve von Neumann

### Bölüm 2 — Proje Dosyaları: make, CMake, Linker Script ve Startup

- 2.1 Bir proje hangi dosyalardan oluşur? Derleme, bağlama, `objcopy` akışı
- 2.2 Elle derlemek: `-c`, `-o`, `-T`, `-nostdlib`
- 2.3 make ve ilk Makefile: hedef, bağımlılık, tarif (TAB); değiştirilme zamanıyla karar
- 2.4 Makefile'ı büyütmek: değişkenler, örüntü kuralı, `$@ $< $^`, `build/` klasörü, `-MMD -MP`, `flash`/`clean`, `.PHONY`
- 2.5 CMake: toolchain dosyası, `CMakeLists.txt`, Ninja; Makefile karşılıkları
- 2.6 `linker.ld`: section'lar (`.text`, `.rodata`, `.data`, `.bss`), DS8626 bellek haritası, `MEMORY`, `SECTIONS`, `KEEP`, `> SRAM AT> FLASH` (VMA/LMA), linker sembolleri, `_estack`
- 2.7 `startup.c`: PM0214 vektör tablosu, reset zinciri, `Reset_Handler` (`.data` kopyala, `.bss` sıfırla, `main`), `weak`/`alias` varsayılan işleyiciler
- 2.8 Kendi projeni kurmak: proje şablonu; başka yongaya taşırken neler değişir
- <b>Mini proje:</b> Şablondan butonla LED değiştiren "button" projesi (make + CMake)
- <b>Mülakat:</b> Reset'ten `main`'e; `.data`/`.bss`; VMA/LMA; make'in karar mekanizması; çapraz derleme ve toolchain dosyası

### Bölüm 3 — Datasheet ve Reference Manual Okumak

- 3.1 Belge ailesi: Datasheet, Reference Manual, Programming Manual, Errata, Application Note, User Manual, şematik: hangisinde ne aranır?
- 3.2 Datasheet'in anatomisi: özellik listesi, blok şeması, pin çıkışı (LQFP100), pin tanım tablosu, alternate function tablosu
- 3.3 Elektriksel karakteristikler: mutlak maksimum değerler, çalışma koşulları, I/O karakteristikleri, 5 V toleranslı pinler (FT)
- 3.4 Reference Manual'ın anatomisi: bir çevre birimi bölümünün yapısı (giriş → özellikler → işlevsel tanım → kesmeler → register'lar)
- 3.5 Register açıklaması okumak: adres ofseti, reset değeri, bit alanı çizelgesi, erişim tipleri, "Reserved, must be kept at reset value"
- 3.6 Register haritası tabloları ve taban adresi + ofset hesabı
- 3.7 Uygulamalı iz sürme: "LD4 yeşil LED'ini yakmak için neyi okumalıyım?" UM1472 → şematik → DS8626 → RM0090 bellek haritası → RCC → GPIO
- 3.8 Programming Manual (PM0214) ile çekirdek çevre birimleri: NVIC, SysTick, SCB
- 3.9 Errata okumak: ES0182'den gerçek bir örnek ve geçici çözümü
- 3.10 Şematik okumak: LED, buton ve kristal devreleri (MB997 alıntıları)
- 3.11 Belgede kaybolmamak için çalışma düzeni: yer imleri, arama, revizyon takibi
- <b>Mini proje:</b> Kartın "kimlik kartı": DBGMCU_IDCODE, flash boyutu ve 96 bitlik benzersiz ID'yi belgeden bulup GDB ile oku
- <b>Mülakat:</b> "Hiç görmediğin bir sensörü sürmen istense nereden başlarsın?"; reset değeri neden önemlidir; `rc_w1` bit nasıl temizlenir

---

## Kısım II — Gömülü Sistemler için C

### Bölüm 4 — Veri Tipleri, Sayı Sistemleri ve Bellekte Gösterim

- 4.1 C'yi önce bilgisayarda denemek
- 4.2 Bit, byte, onaltılık; register değerini hane hane okumak
- 4.3 Sarma: işaretsiz sayılar
- 4.4 İkiye tümleyen; işaretli taşmanın tanımsız olması
- 4.5 Tip boyutları (Cortex-M4 ve bilgisayar), `char`'ın işareti, `stdint.h`, `u` soneki
- 4.6 Tamsayı terfisi ve işaretli/işaretsiz karışımı: yedi tuzak
- 4.7 Endianness, `load_be32`
- 4.8 Sensör verisini birleştirmek, işaret genişletme, önce çarp sonra böl
- 4.9 `float`: tam gösterilemeyen sayılar, FPU sadece `float`
- <b>Mini proje:</b> Bellek dökümü (hex dump) fonksiyonu ve endianness dedektörü
- <b>Mülakat:</b> "Sistemin little-endian mı big-endian mı olduğunu bulan kod yaz"; `char`'ın işaretli olup olmadığı; `sizeof` soruları

### Bölüm 5 — Bit Düzeyinde İşlemler

- 5.1 Operatörler: `&`, `|`, `^`, `~`, `<<`, `>>`; mantıksal operatörlerle (`&&`, `||`, `!`) farkı
- 5.2 Maske kavramı ve dört temel işlem: SET, CLEAR, TOGGLE, CHECK
- 5.3 Çok bitli alanlar: alanı temizle, sonra yaz (read-modify-write); `MODER` gibi 2 bitlik alanlar
- 5.4 Bit işlemi makroları ve inline fonksiyonları: `BIT(n)`, `FIELD_PREP`, `FIELD_GET` tarzı yardımcılar
- 5.5 Kaydırma tuzakları: `1 << 31` tanımsız davranışı, işaretli sağa kaydırma, tip genişliğinden fazla kaydırma
- 5.6 Read-modify-write'ın atomik olmaması ve donanım çözümleri: `BSRR`, bit-banding
- 5.7 Klasik bit bulmacaları: bit sayma (popcount), 2'nin kuvveti mi, en düşük 1 biti bulma, bitleri ters çevirme, nibble takası, XOR ile takas
- <b>Mini proje:</b> Register değerini alan alan çözen "register decoder" komut satırı aracı
- <b>Lab:</b> Hatalı maskeleme kodlarını düzelt; verilen register açıklamasından maske makroları yaz
- <b>Mülakat:</b> Canlı kodlama: `count_set_bits`, `reverse_bits`, `is_power_of_two`; "n. biti değiştirmeden diğerlerini temizle"

### Bölüm 6 — `volatile`, `const`, `static`, `extern`: Anahtar Kelimeler ve Bellek

- 6.1 Bir değişken bellekte nerede yaşar? `.text`, `.rodata`, `.data`, `.bss`, stack, heap (Flash ve RAM karşılıkları)
- 6.2 `volatile`: derleyici optimizasyonu, gerçek `-O2` assembly çıktısıyla `volatile`'lı ve `volatile`'sız karşılaştırma
- 6.3 `volatile`'ın üç kullanım yeri: donanım register'ı, ISR ile paylaşılan değişken, çoklu görev; `volatile`'ın çözmediği şey (atomiklik)
- 6.4 `const`: Flash'a yerleşen veri, `const` işaretçi türleri, `const volatile` (salt okunur durum register'ı)
- 6.5 `static`: dosya kapsamı (iç bağlantı), fonksiyon içinde kalıcı değişken, `static` fonksiyonlar
- 6.6 `extern` ve bağlantı (linkage): birden fazla kaynak dosyada değişken paylaşmak, header'da tanım yapmamak
- 6.7 Kapsam (scope), ömür (lifetime) ve bağlantı (linkage) tablosu
- 6.8 Kısaca: `register`, `restrict`, `inline`, `_Atomic`
- <b>Mini proje:</b> Butona basılma sayısını ISR'da sayan, ana döngüde gösteren program; önce `volatile`'sız (çalışmaz), sonra `volatile`'lı
- <b>Mülakat:</b> "`volatile` ne zaman kullanılır?"; "`const volatile` mümkün mü?"; "`static` değişken nerede saklanır?"; `volatile` işaretçi türlerini okumak (`volatile int *p` ile `int * volatile p`)

### Bölüm 7 — İşaretçiler ve Fonksiyon İşaretçileri

- 7.1 Adres, işaretçi, `*` ve `&`; işaretçinin boyutu
- 7.2 İşaretçi aritmetiği: tip boyutuna göre ilerleme, diziler ve işaretçilerin ilişkisi
- 7.3 Dizgiler (string) ve `char *`; kendi `strlen`, `strcpy`, `memcpy`, `memset` uygulamalarımız
- 7.4 `const` ile işaretçi: dört kombinasyon ve sağdan sola okuma kuralı
- 7.5 İşaretçinin işaretçisi, işaretçi dizileri, çok boyutlu diziler
- 7.6 `void *` ve genel (generic) fonksiyonlar
- 7.7 Bir tamsayıyı adrese çevirmek: register'a işaretçiyle erişim (`*(volatile uint32_t *)0x40020C14`)
- 7.8 Fonksiyon işaretçileri: söz dizimi, `typedef`, callback'ler, atlama tabloları (jump table), durum makinesi
- 7.9 Tehlikeli işaretçiler: NULL, sarkan (dangling), başıboş (wild) işaretçi, hizasız erişim
- <b>Mini proje:</b> Fonksiyon işaretçisi tablosuyla komut yorumlayıcı ("led on", "led off", "blink 3")
- <b>Mülakat:</b> Canlı kodlama: `memcpy` (çakışan bölgeler için `memmove`), bağlı liste ters çevirme; `int (*fp[4])(int)` gibi bildirimleri okumak; "Adres 0x20000000'e 0xAA55 yaz"

### Bölüm 8 — Struct, Union, Bit-field ve Register Haritalama

- 8.1 Yapılar (struct) ve `typedef`
- 8.2 Hizalama (alignment) ve dolgu (padding): `sizeof` neden beklenenden büyük çıkar; `offsetof`
- 8.3 Paketleme (`__attribute__((packed))`) ve Cortex-M4'te hizasız erişimin bedeli
- 8.4 Birlikler (union): aynı belleğe farklı bakış, protokol paketleri, tip dönüştürme (type punning)
- 8.5 Bit-field'lar ve register haritalamada neden tehlikeli olduğu (sıra, genişlik ve erişim derleyiciye bağlı)
- 8.6 Struct overlay ile register haritalama: `GPIO_TypeDef`, `__IO`, ayrılmış (reserved) alanlar
- 8.7 Kendi `stm32f407xx.h` başlığımızı yazmak: GPIO ve RCC register yapıları, taban adresleri, `_Static_assert` ile ofset doğrulama
- 8.8 CMSIS aygıt başlığıyla karşılaştırma
- <b>Mini proje:</b> Sensör paketi ayrıştırıcı (union + struct) ve struct overlay'li LED sürücüsü
- <b>Mülakat:</b> "Bu struct'ın `sizeof`'u kaç?" (5–6 klasik örnek); "Bit-field'ı register için kullanır mısın?"; struct'ı ağ üzerinden göndermenin tehlikeleri

### Bölüm 9 — Bellek Yönetimi: Stack, Heap ve Statik Bellek

- 9.1 Bir programın bellek düzeni ve Cortex-M'deki karşılığı
- 9.2 Stack: fonksiyon çağrısı, stack frame, yerel değişkenler, özyineleme (recursion) maliyeti
- 9.3 Stack taşması (stack overflow): belirtileri, stack boyutunu ölçmek (stack painting / watermark)
- 9.4 Heap: `malloc`/`free` nasıl çalışır, parçalanma (fragmentation), bellek sızıntısı (memory leak)
- 9.5 Gömülü sistemde neden dinamik bellekten kaçınılır? (MISRA C, güvenlik kritik standartlar)
- 9.6 Alternatifler: statik ayırma, sabit boyutlu blok havuzu (memory pool), arena ayırıcı
- 9.7 "Segmentation fault" MCU'da neye karşılık gelir? Geçersiz adres, HardFault ve MPU
- <b>Mini proje:</b> Sabit boyutlu blok havuzu (memory pool) ayırıcısı ve birim testleri
- <b>Mülakat:</b> Stack ve heap farkı; "Bir fonksiyondan yerel dizinin adresini döndürmek"; canlı kodlama: basit `malloc`/`free` ya da memory pool

### Bölüm 10 — Önişlemci, Makrolar ve Inline Fonksiyonlar

- 10.1 Önişlemcinin işi: `#include`, `#define`, `gcc -E` ile çıktıyı görmek
- 10.2 Nesne ve fonksiyon benzeri makrolar; parantez tuzakları, yan etkili argümanlar (`SQUARE(i++)`)
- 10.3 Çok satırlı makrolarda `do { } while (0)`
- 10.4 `#` ve `##` operatörleri; X-macro tekniği (hata kodu tabloları, register listeleri)
- 10.5 Koşullu derleme: `#if`, `#ifdef`, debug/release, kart seçimi; include guard ve `#pragma once`
- 10.6 `static inline` fonksiyonlar ve makrolarla karşılaştırma
- 10.7 `_Static_assert`, `__FILE__`/`__LINE__` ile `assert`
- 10.8 GCC öznitelikleri: `weak`, `section`, `aligned`, `packed`, `used`, `naked`, `always_inline`
- <b>Mini proje:</b> X-macro ile hata kodu ve log sistemi
- <b>Mülakat:</b> "`#define MIN(a,b)` yaz ve hatalarını söyle"; makro mu inline mı; "Bir yıldaki saniye sayısını makroyla yaz" (taşma tuzağı)

---

## Kısım III — Mimari, Derleme ve Açılış

### Bölüm 11 — ARM Cortex-M4 Mimarisi

- 11.1 Cortex-M4'ün blok şeması: çekirdek, NVIC, MPU, FPU, debug birimleri, bus arayüzleri
- 11.2 Çekirdek register'ları: R0–R12, SP (R13), LR (R14), PC (R15)
- 11.3 Özel register'lar: xPSR (APSR, IPSR, EPSR), PRIMASK, FAULTMASK, BASEPRI, CONTROL
- 11.4 İki stack işaretçisi: MSP ve PSP; ne zaman hangisi kullanılır?
- 11.5 Çalışma modları ve yetki seviyeleri: Thread/Handler, privileged/unprivileged
- 11.6 İstisna girişinde stack çerçevesi (stacking), 8 byte hizalama, EXC_RETURN değerleri
- 11.7 Thumb-2 komut setine kısa bakış: `LDR`, `STR`, `MOV`, `ADD`, `B`, `BL`, `BX LR`, `PUSH`, `POP`
- 11.8 AAPCS çağrı kuralı: parametreler R0–R3'te, dönüş R0'da, korunan register'lar
- 11.9 FPU ve tembel stacking (lazy stacking)
- <b>Mini proje:</b> Inline assembly ile CONTROL ve xPSR'ı okuyup yazdıran program; MSP'den PSP'ye geçiş
- <b>Mülakat:</b> MSP/PSP farkı; istisna girişinde donanımın stack'e ne koyduğu; "LR'de 0xFFFFFFF9 görürsen ne anlarsın?"

### Bölüm 12 — Derleme Süreci ve Bellek Haritası

- 12.1 Dört aşama: önişleme (`-E`), derleme (`-S`), assembly (`-c`), bağlama; cross-compiler ve `arm-none-eabi` adı
- 12.2 Nesne dosyası ve ELF: section'lar, semboller, relocation (`readelf`, `objdump`, `nm`); `size` çıktısı
- 12.3 ELF, BIN, HEX: karta ne yüklenir? `objcopy`
- 12.4 GCC bayrakları: optimizasyon seviyeleri (`-O0`, `-Og`, `-O2`, `-Os`), uyarılar (`-Wshadow`, `-Wconversion`, `-Wdouble-promotion`), mimari (`-mfpu`, `-mfloat-abi`), `-ffunction-sections` + `--gc-sections`, `nano.specs`; debug ve release yapılandırması
- 12.5 Cortex-M'nin 4 GB'lık adres uzayı ve STM32F407 bellek haritası (Flash, SRAM1/SRAM2, CCM, sistem belleği, OTP)
- 12.6 Bus matrisi: I-Code, D-Code, System bus, DMA'lar; AHB1/AHB2/AHB3, APB1/APB2 ve köprüler; çevre birimi taban adresleri
- 12.7 Memory-mapped I/O ve bit-banding
- <b>Mini proje:</b> İki kaynak dosyalı projeyi adım adım derleyip her ara dosyayı incelemek; `-O0` ve `-Os` ile boyut karşılaştırması
- <b>Mülakat:</b> `-O0`'da çalışıp `-O2`'de bozulan kod; memory-mapped ve port-mapped I/O; bit-band adres hesabı; AHB ile APB farkı

### Bölüm 13 — Linker Script ve Startup: İleri Konular

- 13.1 Map dosyasını okumak; `--gc-sections` neyi attı?
- 13.2 Özel yerleşimler: RAM'de çalışan fonksiyon, CCM'ye veri, `.noinit`, heap ve stack bölgeleri
- 13.3 Açılış: BOOT pinleri, sistem bootloader'ı, VTOR ile vektör tablosunu taşımak
- 13.4 Bütün IRQ'larıyla vektör tablosu (RM0090 vektör tablosu), `SystemInit`, FPU'yu açmak (CPACR)
- 13.5 Assembly startup (`startup.s`) ile karşılaştırma
- 13.6 newlib-nano, `__libc_init_array`, syscalls (`_sbrk`, `_write`); GDB ile reset'ten `main`'e yürümek
- <b>Mini proje:</b> `.noinit` sayaçla "kaç kez reset oldum?"; RAM'den çalışan fonksiyon
- <b>Mülakat:</b> `const` dizi nereye yerleşir; `main`'den dönülürse ne olur; vektör tablosu taşınabilir mi?

---

## Kısım IV — Temel Çevre Birimleri (Register Seviyesinde Sürücüler)

### Bölüm 14 — RCC: Saat Ağacı ve Çevre Birimi Saatleri

- 14.1 Saat neden gerekli? Saat ağacının (clock tree) okunması (RM0090 Figure 21 alıntısı)
- 14.2 Saat kaynakları: HSI (16 MHz RC), HSE (8 MHz kristal), LSI, LSE
- 14.3 PLL: M, N, P, Q bölücüleri, VCO aralığı, 168 MHz ve USB için 48 MHz hesabı
- 14.4 AHB, APB1, APB2 ön bölücüleri; zamanlayıcı saatinin ×2 kuralı
- 14.5 Flash bekleme durumları (latency) ve gerilim aralığı tablosu
- 14.6 Adım adım 168 MHz'e çıkmak: HSE'yi aç → PLL'i ayarla → Flash latency → saat kaynağını değiştir
- 14.7 Çevre birimi saatini açmak/kapatmak ve çevre birimini resetlemek (`AHB1ENR`, `AHB1RSTR`...)
- 14.8 MCO pini ile saati osiloskop/lojik analizörle ölçmek
- 14.9 Clock Security System (CSS) ve HSE arızası
- <b>Mini proje:</b> Saat yapılandırma sürücüsü + LED yanıp sönme hızıyla saat değişimini gözlemlemek
- <b>Mülakat:</b> "Çevre birimi neden çalışmıyor?" (saat açılmamış); PLL hesabı; Flash latency neden gerekir; güç tüketimi ile saat ilişkisi

### Bölüm 15 — GPIO Sürücüsü

- 15.1 Bir GPIO pininin iç yapısı (RM0090 I/O port bit yapısı alıntısı)
- 15.2 Register'lar: MODER, OTYPER, OSPEEDR, PUPDR, IDR, ODR, BSRR, LCKR, AFRL/AFRH
- 15.3 Push-pull ve open-drain; pull-up/pull-down; hız ayarı ve EMI
- 15.4 ODR ile BSRR farkı: atomik set/reset
- 15.5 Alternate function: DS8626 AF tablosundan pin seçmek
- 15.6 Sürücü tasarımı: `gpio_init()`, `gpio_write()`, `gpio_read()`, `gpio_toggle()` API'si ve yapılandırma struct'ı
- 15.7 Buton okumak ve yazılımsal debounce
- 15.8 Elektriksel sınırlar: pin başına akım, LED direnci hesabı, 5 V toleransı
- <b>Mini proje:</b> Butonla LED modları arasında geçiş yapan durum makinesi
- <b>Mülakat:</b> Open-drain ne zaman kullanılır (I2C, seviye çevirme); "Bir pini atomik olarak nasıl değiştirirsin?"; debounce algoritması yaz (canlı kodlama)

### Bölüm 16 — İstisnalar, Kesmeler ve NVIC

- 16.1 Polling ve kesme (interrupt) karşılaştırması
- 16.2 Cortex-M istisna modeli: Reset, NMI, HardFault, MemManage, BusFault, UsageFault, SVCall, PendSV, SysTick, IRQ'lar
- 16.3 NVIC register'ları: ISER, ICER, ISPR, ICPR, IABR, IPR (PM0214 alıntıları)
- 16.4 Öncelik: STM32F4'te 4 bit, PRIGROUP, preemption ve subpriority
- 16.5 Pending ve active durumları; bir kesmenin yaşam döngüsü
- 16.6 Tail-chaining, late arrival, kesme gecikmesi (latency)
- 16.7 Kesmeleri maskelemek: PRIMASK, BASEPRI, FAULTMASK; kritik bölge (critical section)
- 16.8 İyi ISR yazmak: kısa tut, bayrak temizle, paylaşılan veride atomiklik
- <b>Mini proje:</b> İki farklı öncelikli kesmeyle iç içe geçme (nesting) deneyi ve GDB ile active bitlerini izlemek
- <b>Mülakat:</b> "ISR içinde `printf` neden kullanılmaz?"; ISR'dan değer döndürülebilir mi; öncelik tersine dönmesi (priority inversion) kavramına giriş; "Kesme gecikmesini nasıl ölçersin?"

### Bölüm 17 — EXTI: Harici Kesmeler

- 17.1 EXTI denetleyicisi: 23 hat, olay (event) ve kesme farkı
- 17.2 SYSCFG_EXTICR ile pin seçimi (her hatta tek port)
- 17.3 IMR, EMR, RTSR, FTSR, SWIER, PR register'ları; PR bitinin `rc_w1` ile temizlenmesi
- 17.4 EXTI0–4, EXTI9_5 ve EXTI15_10 kesme vektörleri
- 17.5 Kesmeyle buton okuma ve kesme içinde debounce
- <b>Mini proje:</b> Kesme tabanlı buton ile LED sayacı ve basılı tutma algılama
- <b>Mülakat:</b> "PA0 ve PB0'ı aynı anda EXTI ile kullanabilir miyim?"; pending bitini temizlemezsen ne olur?

### Bölüm 18 — SysTick ile Zaman Tabanı

- 18.1 SysTick zamanlayıcısı: CTRL, LOAD, VAL, CALIB register'ları
- 18.2 Yeniden yükleme değeri hesabı: 1 ms tick
- 18.3 Bloklayan `delay_ms()` ve sorunları
- 18.4 `millis()` ile bloklamayan zamanlama, sayaç taşmasına dayanıklı karşılaştırma
- 18.5 Basit bir işbirlikçi (cooperative) görev zamanlayıcısı
- <b>Mini proje:</b> Farklı periyotlarda çalışan üç görevli süper döngü
- <b>Mülakat:</b> "`if (now - start >= timeout)` neden taşmaya dayanıklıdır?"; SysTick ile genel amaçlı timer farkı

### Bölüm 19 — Zamanlayıcılar (TIM): Sayma ve Periyodik Kesme

- 19.1 STM32F407'nin zamanlayıcıları: basic, general-purpose, advanced (RM0090 karşılaştırma tablosu)
- 19.2 Zaman tabanı birimi: PSC, ARR, CNT; güncelleme olayı (update event)
- 19.3 Frekans hesabı: `f = f_TIM / ((PSC + 1) × (ARR + 1))`
- 19.4 Gölge register'lar (preload) ve ARPE, UG, URS bitleri
- 19.5 Sayma yönleri: yukarı, aşağı, merkez hizalı
- 19.6 Periyodik kesme sürücüsü ve tek darbe (one-pulse) modu
- <b>Mini proje:</b> TIM6 ile tam 1 Hz LED, lojik analizörle doğrulama
- <b>Mülakat:</b> Canlı hesap: "84 MHz saatle 1 kHz kesme için PSC/ARR?"; preload neden var?

### Bölüm 20 — PWM Üretimi ve Input Capture

- 20.1 Capture/compare kanalları ve CCR register'ları
- 20.2 PWM mod 1 ve mod 2, kenar ve merkez hizalı PWM, görev oranı (duty cycle) hesabı
- 20.3 LED parlaklığı ve SG90 servo kontrolü
- 20.4 Input capture: frekans ve darbe genişliği ölçmek, PWM input modu
- 20.5 Gelişmiş zamanlayıcı (TIM1): tamamlayıcı çıkışlar, ölü zaman (dead-time), MOE biti
- 20.6 Encoder arayüzü modu (kısaca)
- <b>Mini proje:</b> Bir zamanlayıcının ürettiği PWM'i diğer zamanlayıcıyla ölçen "kendi kendini test eden" frekansmetre
- <b>Mülakat:</b> PWM çözünürlüğü ile frekansı arasındaki ödünleşim; motor sürmede ölü zaman neden gerekir?

### Bölüm 21 — ADC ile Analog Okuma

- 21.1 SAR ADC'nin çalışma prensibi, çözünürlük, referans gerilimi, örnekleme süresi
- 21.2 STM32F407 ADC'si: kanallar, regular ve injected gruplar, tek/sürekli/tarama modları
- 21.3 Örnekleme süresi ve dönüşüm süresi hesabı
- 21.4 Polling ile tek kanal okuma; potansiyometre
- 21.5 Dahili sıcaklık sensörü ve VREFINT ile kalibrasyon
- 21.6 Zamanlayıcı tetiklemeli örnekleme
- 21.7 Veri hizalaması (RM0090 Figure 48) ve sabit noktalı aritmetik (Q15, Q16.16, doyma); basit dijital filtre (Bölüm 4'ten taşındı)
- <b>Mini proje:</b> Potansiyometre ile LED parlaklığı (ADC → PWM)
- <b>Mülakat:</b> Nyquist; ADC hatasının kaynakları; "12 bitlik ADC'de 1 LSB kaç mV?"

---

## Kısım V — Seri Haberleşme Protokolleri (Register Seviyesinde)

### Bölüm 22 — UART: Temeller ve Polling Sürücüsü

- 22.1 Seri ve paralel, senkron ve asenkron, simplex/half/full-duplex
- 22.2 UART çerçevesi: start, veri, parite, stop bitleri; TTL, RS-232, RS-485 seviyeleri
- 22.3 USART blok şeması ve register'ları: SR, DR, BRR, CR1, CR2, CR3
- 22.4 Baud rate üreteci: USARTDIV, mantissa/fraction, OVER8; hata yüzdesi hesabı
- 22.5 Polling ile gönderme ve alma: TXE, TC, RXNE bayrakları
- 22.6 `printf`'i UART'a yönlendirmek (`_write`)
- 22.7 Hata bayrakları: ORE, FE, NE, PE
- 22.8 Lojik analizörle çerçeveyi çözmek
- <b>Mini proje:</b> Seri terminalden LED kontrolü
- <b>Mülakat:</b> Baud rate hesabı (canlı); TXE ile TC farkı; "Alıcı ile verici baud rate'i %5 farklıysa ne olur?"

### Bölüm 23 — UART Kesmeleri ve Ring Buffer

- 23.1 Kesme tabanlı alma ve gönderme: RXNEIE, TXEIE
- 23.2 Dairesel tampon (circular / ring buffer): baş/kuyruk indeksleri, dolu/boş ayrımı, 2'nin kuvveti boyut
- 23.3 Tek üretici-tek tüketici için kilitsiz (lock-free) tampon ve `volatile`
- 23.4 Satır tabanlı komut ayrıştırma
- 23.5 Overrun'ı önlemek ve hata yönetimi
- <b>Mini proje:</b> Komut satırı arayüzü (CLI): `help`, `led`, `adc`, `reg read/write`
- <b>Mülakat:</b> Canlı kodlama klasiği: ring buffer'ı tahtaya yaz; ISR ile ana döngü arasında veri paylaşımı

### Bölüm 24 — SPI

- 24.1 SPI hattı: SCLK, MOSI, MISO, NSS; master/slave, tam çift yönlü veri değişimi
- 24.2 CPOL ve CPHA: dört mod ve zamanlama diyagramları (RM0090 alıntısı)
- 24.3 SPI register'ları: CR1, CR2, SR, DR; BR ön bölücüsü
- 24.4 NSS yönetimi: yazılım (SSM/SSI) ve donanım
- 24.5 Gönder-al sırası, TXE/RXNE/BSY bayrakları ve doğru kapatma sırası
- 24.6 Kart üzerindeki ivmeölçerle konuşmak: datasheet'ten okuma/yazma protokolünü çıkarmak, WHO_AM_I ile çip tespiti (kart revizyonuna göre LIS3DSH veya IIS2DLPC)
- 24.7 İvme verisini okumak: OUT_X_L/H, ikiye tümleyen, hassasiyet (mg/digit) datasheet alıntılarıyla (Bölüm 4'ten taşındı); eğim göstergesi
- 24.8 Half-duplex (bidirectional) mod
- <b>Mini proje:</b> Kartı eğdikçe ilgili yöndeki LED'in yandığı "su terazisi"
- <b>Mülakat:</b> SPI ile I2C karşılaştırması; CPOL/CPHA soruları; "Birden fazla slave nasıl bağlanır? Daisy chain?"

### Bölüm 25 — I2C

- 25.1 I2C hattı: open-drain, pull-up direnci hesabı, adresleme (7/10 bit)
- 25.2 START, STOP, ACK/NACK, repeated START, clock stretching, arbitrasyon
- 25.3 STM32F4 I2C çevre birimi: CR1, CR2, OAR1, DR, SR1, SR2, CCR, TRISE
- 25.4 CCR ve TRISE hesabı (standart 100 kHz, hızlı 400 kHz)
- 25.5 Master gönderme ve alma olay sırası (EV5, EV6, EV8...); 1, 2 ve N byte okuma özel durumları
- 25.6 Register okuma/yazma protokolü: "register adresini yaz → repeated START → oku"
- 25.7 MPU6050 sürücüsü; I2C bus tarayıcı
- 25.8 Takılan hattı kurtarmak (bus recovery) ve ES0182 I2C errata'ları
- <b>Mini proje:</b> I2C bus tarayıcı + MPU6050 ile eğim ölçer
- <b>Mülakat:</b> Neden open-drain? Pull-up değeri neye göre seçilir? Clock stretching nedir? "SDA low'da takıldı, ne yaparsın?"

### Bölüm 26 — CAN-Bus Protokolü

- 26.1 CAN'in doğuşu ve kullanım alanları (otomotiv, savunma, endüstri)
- 26.2 Fiziksel katman: diferansiyel sinyalleşme, CAN_H/CAN_L, 120 Ω sonlandırma, alıcı-verici
- 26.3 Dominant ve recessive bitler, kablolu-VE (wired-AND)
- 26.4 Çerçeve yapıları: veri, uzak (remote), hata, aşırı yük; standart (11 bit) ve genişletilmiş (29 bit) ID
- 26.5 Bit arbitrasyonu: düşük ID neden kazanır?
- 26.6 Bit stuffing, CRC, ACK alanı
- 26.7 Bit zamanlaması: time quantum, SYNC/PROP/PHASE1/PHASE2, örnekleme noktası
- 26.8 Hata yönetimi: TEC/REC sayaçları, error active/passive, bus-off
- 26.9 CAN FD'ye kısa bakış
- <b>Mülakat:</b> Arbitrasyon nasıl çalışır? Neden 120 Ω? Bus-off'tan nasıl çıkılır? CAN ile RS-485 karşılaştırması

### Bölüm 27 — bxCAN Sürücüsü

- 27.1 bxCAN blok şeması: gönderme posta kutuları (mailbox), alma FIFO'ları, filtre bankaları
- 27.2 Çalışma modları: init, normal, sleep; loopback ve silent modlar
- 27.3 BTR register'ı ve bit zamanlaması hesabı (500 kbit/s örneği)
- 27.4 Filtreler: ID/maske modu ve liste modu, 16/32 bit ölçek, FIFO ataması
- 27.5 Mesaj göndermek: TIxR, TDTxR, TDLxR/TDHxR
- 27.6 Mesaj almak: RF0R, RIxR; kesmeyle alma
- 27.7 Önce loopback ile tek kartta, sonra iki düğümle (iki kart veya kart + USB-CAN adaptörü)
- 27.8 Hata durumlarını izlemek: ESR register'ı
- <b>Mini proje:</b> İki düğümlü CAN ağı: butona basınca diğer düğümün LED'i yanar; periyodik "heartbeat" mesajı
- <b>Mülakat:</b> Filtre ayarı canlı soru: "Sadece 0x100–0x10F ID'lerini kabul et"; posta kutusu önceliği

---

## Kısım VI — İleri Düzey Konular

### Bölüm 28 — DMA

- 28.1 DMA neden var? CPU yükünü ölçmek
- 28.2 STM32F4 DMA mimarisi: DMA1/DMA2, 8 stream, 8 kanal, istek eşleme tablosu (RM0090 alıntısı)
- 28.3 Register'lar: SxCR, SxNDTR, SxPAR, SxM0AR, SxFCR; LISR/HISR bayrakları
- 28.4 Bellekten belleğe (M2M) kopyalama ve `memcpy` ile hız karşılaştırması
- 28.5 Çevre biriminden belleğe: ADC tarama + DMA
- 28.6 Bellekten çevre birimine: UART TX DMA
- 28.7 Dairesel mod (circular), yarım/tam transfer kesmeleri, çift tampon (double buffer)
- 28.8 UART RX DMA + IDLE hattı algılama ile değişken uzunluklu paket alma
- 28.9 FIFO, burst ve CCM RAM kısıtı
- <b>Mini proje:</b> DMA ile sürekli ADC örnekleme + UART'a blok halinde aktarma (veri kaydedici)
- <b>Mülakat:</b> DMA ile cache tutarlılığı (Cortex-M7'ye bakış); "DMA transferi bitmeden tamponu değiştirirsen?"; ping-pong buffer

### Bölüm 29 — Fault'lar, Watchdog ve Güvenilir Yazılım

- 29.1 Fault türleri: HardFault, MemManage, BusFault, UsageFault; ne zaman hangisi oluşur?
- 29.2 Fault durum register'ları: CFSR (MMFSR, BFSR, UFSR), HFSR, MMFAR, BFAR
- 29.3 Fault handler yazmak: stack çerçevesinden PC ve LR'yi bulmak, hatalı satıra ulaşmak
- 29.4 Fault'ları bilerek tetiklemek: sıfıra bölme, hizasız erişim, geçersiz adres, stack taşması
- 29.5 Bağımsız watchdog (IWDG) ve pencere watchdog'u (WWDG)
- 29.6 Reset sebebini bulmak (RCC_CSR) ve kaydetmek
- 29.7 Brown-out reset (BOR), assert stratejisi, savunmacı programlama
- <b>Mini proje:</b> Fault anında register'ları `.noinit` alana yazıp reset sonrası UART'tan rapor eden "kara kutu"
- <b>Mülakat:</b> "Sahada cihaz kilitleniyor, nasıl debug edersin?"; watchdog'u nerede beslersin (ve nerede beslemezsin); HardFault analizi

### Bölüm 30 — Düşük Güç Modları

- 30.1 Güç tüketiminin bileşenleri: dinamik ve statik güç, saat ve gerilim etkisi
- 30.2 Sleep, Stop ve Standby modları (RM0090 PWR alıntısı)
- 30.3 WFI ve WFE, SLEEPONEXIT
- 30.4 Uyandırma kaynakları: EXTI, RTC, WKUP pini
- 30.5 Stop'tan sonra saatleri yeniden kurmak
- 30.6 JP1 jumper'ı ile akım ölçmek
- <b>Mini proje:</b> Butonla uyanan, ölçüm yapıp tekrar uyuyan düşük güçlü sensör düğümü
- <b>Mülakat:</b> Pil ömrü hesabı; "Uyku modunda neden hâlâ yüksek akım çekiyorum?" (açık pinler, saatler)

### Bölüm 31 — RTOS Kavramları ve Bağlam Değiştirme

- 31.1 Süper döngünün sınırları; gerçek zamanlı sistem, katı ve yumuşak gerçek zaman
- 31.2 Görev (task), zamanlayıcı (scheduler), öncelik tabanlı kesintili (preemptive) zamanlama
- 31.3 Görev kontrol bloğu (TCB) ve her görevin kendi stack'i
- 31.4 Cortex-M'de bağlam değiştirme: SysTick, PendSV, SVC ve PSP
- 31.5 Kendi mini zamanlayıcımızı yazmak (round-robin, 3 görev)
- <b>Mini proje:</b> 150 satırlık preemptive zamanlayıcı
- <b>Mülakat:</b> Bağlam değiştirme adım adım; PendSV neden en düşük öncelikte? Görev ile kesme farkı

### Bölüm 32 — FreeRTOS Entegrasyonu

- 32.1 FreeRTOS'u kendi bare-metal projemize eklemek (HAL olmadan): kaynak dosyalar, port, `FreeRTOSConfig.h`
- 32.2 Görevler: oluşturma, öncelikler, durumlar, `vTaskDelay` ve `vTaskDelayUntil`
- 32.3 Stack boyutlandırma ve taşma kontrolü (`uxTaskGetStackHighWaterMark`)
- 32.4 Kuyruklar (queue), semaforlar (binary/counting), mutex'ler
- 32.5 Öncelik tersine dönmesi (priority inversion) ve öncelik kalıtımı
- 32.6 Kesme öncelikleri ve `configMAX_SYSCALL_INTERRUPT_PRIORITY`; `FromISR` API'leri
- 32.7 Heap şemaları (heap_1 ... heap_5) ve statik ayırma
- <b>Mini proje:</b> Sensör okuma, işleme ve UART'a yazma görevlerinden oluşan boru hattı (pipeline)
- <b>Mülakat:</b> Mutex ile binary semafor farkı; Mars Pathfinder öyküsü; deadlock ve önleme

### Bölüm 33 — Thread-Safe Sürücü Tasarımı ve Yazılım Mimarisi

- 33.1 Yeniden girilebilirlik (reentrancy) ve thread-safety
- 33.2 Paylaşılan bus'ı korumak: mutex'li I2C/SPI sürücüsü
- 33.3 Kesme ertelemek (deferred interrupt processing): ISR → semafor/bildirim → görev
- 33.4 DMA + semafor ile bloklamayan UART sürücüsü
- 33.5 Katmanlı mimari: donanım soyutlama katmanı (HAL), BSP, sürücü, uygulama
- 33.6 Arayüz tasarımı: opak tutamaçlar (handle), hata kodları, zaman aşımları
- 33.7 Olay güdümlü (event-driven) tasarım ve durum makineleri
- <b>Mini proje:</b> Bölüm 22–28 sürücülerinin RTOS uyumlu sürümleri ile çok sensörlü veri toplayıcı
- <b>Mülakat:</b> "Thread-safe bir sürücü tasarla" (tasarım sorusu); reentrant fonksiyon örnekleri

---

## Kısım VII — Profesyonel Geliştirme ve Mülakat

### Bölüm 34 — Kod Kalitesi: MISRA C, Statik Analiz ve Birim Test

- 34.1 Kodlama standartları: MISRA C:2023 ve BARR-C:2018'den seçme kurallar
- 34.2 Statik analiz: `cppcheck`, `clang-tidy`, GCC `-fanalyzer`
- 34.3 Donanımdan bağımsız test: sürücüleri host PC'de test etmek, register'ları taklit etmek (mock)
- 34.4 Unity ile birim test ve TDD
- 34.5 Sürekli entegrasyon (CI): her commit'te derleme, analiz ve test
- <b>Mülakat:</b> "Gömülü kodu donanım olmadan nasıl test edersin?"; MISRA'nın yasakladığı yapılar ve gerekçeleri

### Bölüm 35 — GDB ve OpenOCD ile Hata Ayıklama

- 35.1 Debug altyapısı: SWD, ST-LINK, OpenOCD, GDB sunucusu
- 35.2 Temel GDB: breakpoint, step/next, finish, backtrace, değişken ve register görüntüleme
- 35.3 Bellek ve çevre birimi register'larını incelemek (`x/`), SVD dosyası ile register görünümü
- 35.4 Watchpoint: bir değişkeni kimin bozduğunu bulmak
- 35.5 VS Code + Cortex-Debug ile grafik hata ayıklama
- 35.6 ITM/SWO ile printf ve semihosting
- 35.7 HardFault'u GDB ile çözmek
- 35.8 Lojik analizörle protokol hata ayıklama
- <b>Mülakat:</b> "Hiç seri port ve debugger yokken nasıl debug edersin?" (LED, GPIO toggle + osiloskop); Heisenbug örnekleri

### Bölüm 36 — Mülakata Hazırlık: Soru Bankası ve Canlı Kodlama

- 36.1 Gömülü yazılım mülakatının aşamaları: ön eleme, teknik, canlı kodlama, sistem tasarımı, davranışsal
- 36.2 Canlı kodlamada düşünme ve konuşma şekli: varsayımları sormak, kenar durumları, test etmek
- 36.3 C ve bit işlemleri: 25 soru ve çözümü
- 36.4 Mimari, kesme ve bellek: 25 soru
- 36.5 Protokoller (UART, SPI, I2C, CAN): 20 soru
- 36.6 RTOS ve eşzamanlılık: 15 soru
- 36.7 Canlı kodlama kalıpları: ring buffer, debounce, durum makinesi, `memcpy`, `atoi`, endianness çevirme, bağlı liste, CRC hesaplama, sabit noktalı filtre
- 36.8 Sistem tasarımı soruları: "Bir veri kaydedici tasarla", "Bir motor kontrol kartının yazılım mimarisi"
- 36.9 Sektöre göre beklentiler: savunma (DO-178C, güvenilirlik), otomotiv (AUTOSAR, ISO 26262, CAN), tüketici elektroniği (düşük güç, maliyet)

---

## Ekler

- <b>Ek A — STM32F407 Hızlı Başvuru:</b> Taban adresleri, sık kullanılan register'lar, kart pin haritası
- <b>Ek B — Terimler Sözlüğü:</b> Türkçe–İngilizce gömülü sistem terimleri
- <b>Ek C — Okuma Listesi:</b> Kitaplar, bloglar ve standartlar

---

## Yazım Tarzında Örnek Alınan Kitaplar

| Kitap | Örnek alınan özelliği |
|---|---|
| Joseph Yiu — <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i> | Mimari ve istisna modelinin şekillerle, adım adım anlatımı |
| Carmine Noviello — <i>Mastering STM32</i> | STM32'ye özgü pratik ayrıntılar, saat ağacı ve çevre birimi anlatımı |
| Israel Gbati — <i>Bare-Metal Embedded C Programming</i> | Datasheet → register → kod akışı, HAL kullanmadan sürücü yazmak |
| Yifeng Zhu — <i>Embedded Systems with ARM Cortex-M Microcontrollers in Assembly Language and C</i> | Her bölüm sonunda alıştırmalar, C ile assembly'nin yan yana gösterilmesi |
| Elecia White — <i>Making Embedded Systems</i> | Yazılım mimarisi, tasarım kalıpları ve mülakat bakış açısı |
| Jacob Beningo — <i>Embedded Software Design</i> | Modern geliştirme süreci: test, CI, katmanlı mimari |
| Michael Barr — <i>Embedded C Coding Standard (BARR-C:2018)</i> | Kod yazım kuralları ve hata önleyici alışkanlıklar |
| Peter van der Linden — <i>Expert C Programming</i> | C'nin tuzakları ve mülakat soruları |

Bloglar ve çevrim içi kaynaklar: Embedded Artistry, Interrupt (Memfault), Barr Group makaleleri, Beningo Embedded Group, Arm Developer belgeleri, ST Community.
