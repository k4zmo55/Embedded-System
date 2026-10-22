# Önsöz

Bu kitap, gömülü yazılıma (embedded software) sıfırdan başlamak isteyen biri için yazıldı. Bir <b>{{board.name}}</b> kartı ve üzerindeki <b>{{board.mcu}}</b> mikrodenetleyicisiyle, hazır kütüphane (HAL) kullanmadan, doğrudan register'lara yazarak çalışacaksın. Her adımda <b>neyi neden yaptığını</b> ve bunu <b>hangi belgenin hangi sayfasından öğrendiğini</b> göreceksin.

Kitabın iki hedefi var:

1. <b>Öğretmek.</b> C'nin gömülü sistemlerde kullanılan kısmından başlayıp Cortex-M mimarisine, derleme sürecine, açılış koduna ve her çevre birimi (GPIO, kesme, zamanlayıcı, UART, SPI, I2C, CAN, DMA) için kendi sürücünü yazmaya kadar gitmek.
2. <b>Mülakata hazırlamak.</b> Savunma sanayii, otomotiv ve tüketici elektroniği firmalarının gömülü yazılım mülakatlarında sorulan teorik sorulara ve canlı kodlama (live-coding) sorularına bölüm bölüm hazırlanmak. Bu hedefin nasıl işlendiği aşağıda, [Mülakata Hazırlık](#mülakata-hazırlık-bu-kitap-nasıl-yardım-eder) başlığında ayrıntılı olarak anlatılıyor.

---

## Bu Kitap Kimin İçin?

- C'yi az bilen ya da hiç bilmeyen, gömülü yazılımcı olmak isteyen öğrenciler ve yeni mezunlar
- Arduino veya STM32 HAL ile proje yapmış, ama "arka planda ne oluyor?" sorusunun cevabını arayanlar
- Gömülü yazılım mülakatına hazırlanan, bildiklerini sistemli bir şekilde tekrar etmek isteyenler

Bilgisayar kullanmayı, dosya ve klasörlerle çalışmayı bildiğin varsayılıyor. Elektronik bilgisi gerekmiyor; gereken kadarı (LED, direnç, buton, pull-up) yeri gelince anlatılıyor.

---

## Bir Gömülü Yazılım Nelerden Oluşur?

Bir masaüstü programı yazarken işletim sistemi, derleyici ve kütüphaneler senin yerine birçok işi yapar. Bare-metal (işletim sistemsiz) bir mikrodenetleyicide ise programın ilk komutundan donanımın son bitine kadar her şey senin sorumluluğundadır:

```
            ┌───────────────────────────────────────────────────────────┐
  YAZILIM   │ 5. Uygulama: durum makineleri, görevler, protokoller      │  Kısım VI, VII
            │ 4. Sürücüler: GPIO, kesme, timer, UART, SPI, I2C, CAN, DMA│  Kısım IV, V
            │ 3. Açılış: vektör tablosu, startup kodu, linker script    │  Kısım III
            │ 2. Dil: gömülü C (bit işlemleri, volatile, işaretçiler)   │  Kısım II
            └───────────────────────────────────────────────────────────┘
                           │  arm-none-eabi-gcc ile derlenir, ST-LINK ile yüklenir
                           ▼
            ┌───────────────────────────────────────────────────────────┐
  DONANIM   │ 1. Mikrodenetleyici: Cortex-M4 çekirdeği + Flash + SRAM   │  Kısım I, III
            │    + çevre birimleri (her biri bir grup register)         │
            └───────────────────────────────────────────────────────────┘
```

Kitap bu katmanları aşağıdan yukarıya kurar. Her katman bir öncekinin üzerine oturur; bu yüzden ilk okumada bölümleri sırayla izlemen önerilir.

---

## Kitabın Haritası

| Kısım | Bölüm | Ne yapacaksın? |
|---|---|---|
| <b>I — Başlarken</b> | [1. Gömülü Sistemlere Giriş ve Geliştirme Ortamı](01_introduction.md) | Kartı tanı, araçları kur, HAL'siz ilk programını yükle |
| | [2. Proje Dosyaları: make, CMake, Linker Script ve Startup](02_build_system.md) | Makefile ve CMakeLists.txt yaz, `linker.ld` ve `startup.c`'yi sıfırdan kur |
| | [3. Datasheet ve Reference Manual Okumak](03_reading_datasheets.md) | Datasheet, reference manual, errata ve şematikte aradığını bul |
| <b>II — Gömülü Sistemler için C</b> | [4. Veri Tipleri, Sayı Sistemleri ve Bellekte Gösterim](04_data_types.md) | İkilik/onaltılık sistem, `stdint.h`, taşma, endianness |
| | [5. Bit Düzeyinde İşlemler](05_bitwise_operations.md) | SET, CLEAR, TOGGLE, CHECK; register alanlarını güvenle değiştir |
| | [6. `volatile`, `const`, `static`, `extern`](06_keywords.md) | Değişkenlerin bellekte nerede yaşadığını ve derleyicinin onlara ne yaptığını gör |
| | [7. İşaretçiler ve Fonksiyon İşaretçileri](07_pointers.md) | Adreslerle çalış, callback ve atlama tabloları yaz |
| | [8. Struct, Union, Bit-field ve Register Haritalama](08_structs.md) | Padding'i hesapla, kendi `stm32f407xx.h` başlığını yaz |
| | [9. Bellek Yönetimi: Stack, Heap ve Statik Bellek](09_memory.md) | Stack taşmasını ölç, memory pool yaz |
| | [10. Önişlemci, Makrolar ve Inline Fonksiyonlar](10_preprocessor.md) | Güvenli makrolar, X-macro, GCC öznitelikleri |
| <b>III — Mimari, Derleme ve Açılış</b> | [11. ARM Cortex-M4 Mimarisi](11_cortex_m4.md) | Register'lar, MSP/PSP, modlar, istisna stack çerçevesi |
| | [12. Derleme Süreci ve Bellek Haritası](12_build_process.md) | `-E`, `-S`, `-c`, link; ELF, `objcopy`, GCC bayrakları; adres uzayı, bus matrisi |
| | [13. Linker Script ve Startup: İleri Konular](13_linker_startup.md) | Map dosyası, CCM ve `.noinit`, bütün kesmeleriyle vektör tablosu, C kütüphanesi |
| <b>IV — Temel Çevre Birimleri</b> | [14. RCC: Saat Ağacı ve Çevre Birimi Saatleri](14_rcc.md) | HSE + PLL ile 168 MHz, Flash bekleme durumları |
| | [15. GPIO Sürücüsü ve Sürücü Tasarımı](15_gpio.md) | Struct tabanlı genel sürücüler (RCC, GPIO), buton ve debounce |
| | [16. İstisnalar, Kesmeler ve NVIC](16_nvic.md) | Öncelikler, pending/active, kritik bölge |
| | [17. EXTI: Harici Kesmeler](17_exti.md) | Kesmeyle buton okuma |
| | [18. SysTick ile Zaman Tabanı](18_systick.md) | `delay_ms`, `millis`, bloklamayan zamanlama |
| | 19. Zamanlayıcılar (TIM): Sayma ve Periyodik Kesme | PSC/ARR hesabı, periyodik kesme |
| | 20. PWM Üretimi ve Input Capture | LED parlaklığı, servo, frekans ölçümü |
| | 21. ADC ile Analog Okuma | Potansiyometre, dahili sıcaklık sensörü |
| <b>V — Seri Haberleşme</b> | 22. UART: Temeller ve Polling Sürücüsü | Baud rate hesabı, `printf` yönlendirme |
| | 23. UART Kesmeleri ve Ring Buffer | Kesmeli alma, komut satırı arayüzü |
| | 24. SPI | Kart üzerindeki ivmeölçerle konuş |
| | 25. I2C | Olay sırası, MPU6050 sürücüsü, bus kurtarma |
| | 26. CAN-Bus Protokolü | Çerçeve yapısı, arbitrasyon, bit zamanlaması |
| | 27. bxCAN Sürücüsü | Filtreler, posta kutuları, iki düğümlü ağ |
| <b>VI — İleri Konular</b> | 28. DMA | CPU'suz veri taşıma, dairesel tampon, UART+DMA |
| | 29. Fault'lar, Watchdog ve Güvenilir Yazılım | HardFault analizi, IWDG/WWDG |
| | 30. Düşük Güç Modları | Sleep, Stop, Standby; akım ölçümü |
| | 31. RTOS Kavramları ve Bağlam Değiştirme | Kendi mini zamanlayıcını yaz |
| | 32. FreeRTOS Entegrasyonu | Görevler, kuyruklar, mutex'ler |
| | 33. Thread-Safe Sürücü Tasarımı ve Yazılım Mimarisi | Sürücüleri RTOS'a uyarla, katmanlı mimari |
| <b>VII — Profesyonel Geliştirme ve Mülakat</b> | 34. Kod Kalitesi: MISRA C, Statik Analiz ve Birim Test | Donanımsız test, statik analiz |
| | 35. GDB ve OpenOCD ile Hata Ayıklama | Breakpoint, watchpoint, register inceleme |
| | 36. Mülakata Hazırlık: Soru Bankası ve Canlı Kodlama | Bütün konuların tekrarı ve canlı kodlama kalıpları |

<b>Okuma sırası:</b> Bölümler birbirinin üzerine kurulu. İlk kez okuyorsan sırayla git. Her bölümün başındaki <b>"Ön koşul"</b> satırı, o bölümden önce hangilerini bilmen gerektiğini söyler.

---

## Her Bölümün Yapısı

Bütün bölümler aynı iskeleti izler:

| Kısım | İçerik |
|---|---|
| <b>Bu bölümde / Ön koşul</b> | Bölümün sonunda neleri yapabileceğin, önce okuman gerekenler |
| <b>Konu anlatımı</b> | Kavram → belgeden alıntı → register → kod → deneme |
| <b>Özet</b> | Bölümün tek bakışta tekrarı |
| <b>Karşılaşılabilecek Problemler</b> | Sık görülen hatalar: belirti, sebep, çözüm |
| <b>Mini Proje</b> | Konuyu pekiştiren, kartta çalışan küçük bir proje |
| <b>Teorik Değerlendirme Soruları</b> | Kavramları sınayan sorular ve cevap anahtarı |
| <b>Uygulamalı Lab ve Kodlama Soruları</b> | Kod yazma, hata bulma ve tamamlama alıştırmaları; çözümler `code/` altında |
| <b>Mülakat Soruları ve Cevapları</b> | Gerçek mülakatlarda sorulan teorik ve canlı kodlama soruları, ideal cevaplarıyla |
| <b>Kaynakça</b> | Belgeler, standartlar, kitaplar ve bloglar |

Çevre birimi bölümlerinde her konu aynı dört adımla işlenir:

| Adım | Ne yapılır? |
|---|---|
| <b>1. Belgeden oku</b> | Reference manual'dan blok şeması, register tablosu ve bit açıklaması alıntılanır; önemli yerler işaretlenip tek tek açıklanır. |
| <b>2. Hesapla</b> | Baud rate, prescaler, PLL gibi değerler formülle ve sayısal örnekle hesaplanır. |
| <b>3. Kodla</b> | Register seviyesinde sürücü yazılır; her satırın hangi bite karşılık geldiği gösterilir. |
| <b>4. Doğrula</b> | GDB ile register okunur, lojik analizörle sinyal ölçülür, sonuç hesapla karşılaştırılır. |

---

## Mülakata Hazırlık: Bu Kitap Nasıl Yardım Eder?

Gömülü yazılım mülakatları genel yazılım mülakatlarından farklıdır. Algoritma bulmacalarından çok, <b>donanımı anlayıp anlamadığın</b>, C'nin karanlık köşelerini bilip bilmediğin ve bir sorunu sistemli olarak çözüp çözemediğin ölçülür. Bu kitap konuları öğretirken aynı zamanda bu ölçümlere hazırlar.

### Bir gömülü yazılım mülakatı nasıl geçer?

Firmadan firmaya değişse de çoğu süreç şu aşamalardan oluşur:

| Aşama | Ne olur? | Kitapta karşılığı |
|---|---|---|
| <b>Ön eleme / yazılı test</b> | C çıktı tahmini, `sizeof`, bit işlemi, `volatile` gibi kısa sorular; bazen çevrim içi kodlama testi | Kısım II bölümlerinin teorik soruları ve mülakat soruları |
| <b>Teknik görüşme</b> | Kesmeler, bellek, protokoller, mimari üzerine sözlü sorular; "şunu nasıl yaparsın?" | Her bölümün "Mülakat Soruları ve Cevapları" kısmı |
| <b>Canlı kodlama (whiteboard)</b> | Tahtada veya paylaşılan bir editörde 15–30 dakikalık kod yazma: ring buffer, bit sayma, sürücü fonksiyonu, durum makinesi | Her bölümdeki "(Canlı kodlama)" etiketli sorular, lab soruları, Bölüm 36 |
| <b>Sistem tasarımı</b> | "Bir veri kaydedici / motor kontrol kartı yazılımı tasarla": katmanlar, görevler, kesmeler, bellek bütçesi | Bölüm 33 ve 36 |
| <b>Pratik / lab görevi</b> | Bazı firmalar bir kart verip "şu sensörü oku" der veya hatalı bir kodu düzelttirir | Mini projeler ve "hata bul" lab soruları |
| <b>Proje ve davranışsal görüşme</b> | Yaptığın projeleri anlatman, karşılaştığın bir hatayı nasıl çözdüğün | Mini projeler anlatılabilir birer proje olarak tasarlandı |

### Sektörlere göre beklentiler

| Sektör | Öne çıkan konular |
|---|---|
| <b>Savunma ve havacılık</b> | Güvenilirlik ve öngörülebilirlik, dinamik bellekten kaçınma, MISRA C, watchdog ve fault yönetimi, belgelere uygun geliştirme (DO-178C bakış açısı), RS-422/485, CAN, gerçek zaman analizi |
| <b>Otomotiv</b> | CAN ve CAN FD, AUTOSAR kavramları, ISO 26262 fonksiyonel güvenlik bakışı, MISRA C, düşük seviye sürücüler, bootloader ve güncelleme |
| <b>Tüketici elektroniği ve IoT</b> | Düşük güç modları, maliyet ve bellek optimizasyonu, I2C/SPI sensörler, RTOS, kablosuz modüller, hızlı ürün geliştirme |

Hangi sektöre başvurursan başvur ortak çekirdek aynıdır: bit işlemleri, `volatile`, işaretçiler, kesmeler, bellek düzeni, temel protokoller ve RTOS kavramları.

### Kitaptaki mülakat soruları nasıl yazıldı?

Her bölümün sonundaki <b>"Mülakat Soruları ve Cevapları"</b> kısmında sorular gerçek mülakatlarda sorulduğu biçimde verilir. Her sorunun altında üç parça bulunur:

| Parça | Ne işe yarar? |
|---|---|
| <b>İdeal cevap</b> | Mülakatçının duymak istediği eksiksiz ama kısa cevap. Canlı kodlama sorularında çalışan kod ve kodu yazarken söylenecekler. |
| <b>Sık yapılan hata</b> | Adayların bu soruda en çok düştüğü tuzak. Çoğu zaman eleyen şey bilgi eksikliği değil, bu tuzaktır. |
| <b>Mülakatçı neyi ölçüyor?</b> | Sorunun arkasındaki asıl beceri: ezber mi, kavrayış mı, mühendislik kararı mı? |

Örneğin [Bölüm 1](01_introduction.md)'deki canlı kodlama sorusunda bir LED'i register seviyesinde yakman istenir. İdeal cevap sadece kodu değil, "önce saati açıyorum, çünkü..." diye başlayan açıklamayı da içerir; sık yapılan hata olarak çevre birimi saatini açmayı unutmak gösterilir.

### Canlı kodlamaya nasıl çalışmalısın?

Canlı kodlamada doğru kod kadar <b>nasıl düşündüğün</b> de puanlanır. Kitap boyunca şu alışkanlıkları kazanman hedefleniyor:

1. <b>Soruyu netleştir.</b> Kodlamaya başlamadan varsayımları sor: "Tampon boyutu 2'nin kuvveti olabilir mi?", "Bu fonksiyon kesme içinden de çağrılacak mı?"
2. <b>Yüksek sesle düşün.</b> Ne yaptığını ve neden yaptığını anlat; sessizce yazılan doğru kod, anlatılarak yazılan küçük hatalı koddan daha az puan alabilir.
3. <b>Önce basit ve doğru, sonra hızlı.</b> Çalışan bir çözüm kur, sonra optimize et.
4. <b>Kenar durumlarını say.</b> Boş tampon, dolu tampon, taşma, NULL işaretçi, eşzamanlı erişim.
5. <b>Kendi kodunu test et.</b> Küçük bir örnekle kodu elle yürüt.

Bu adımları pekiştirmek için lab sorularını önce çözümüne bakmadan, kâğıt üzerinde ve süre tutarak çözmen önerilir.

### Mülakata kısa sürede hazırlanıyorsan

Kitabı baştan sona okumaya vaktin yoksa şu sırayı izle:

| Süre | Ne çalış? |
|---|---|
| 1. hafta | [Bölüm 4](04_data_types.md)–10: gömülü C. Bütün mülakat sorularını kâğıtta çöz. |
| 2. hafta | [Bölüm 2](02_build_system.md), 11, 13, 16 ve 17: proje dosyaları, mimari, açılış ve kesmeler. "Reset'ten `main`'e" sorusunu ezbere değil anlayarak anlatabil. |
| 3. hafta | [Bölüm 15](15_gpio.md), 19 ve 22–25: GPIO, zamanlayıcı, UART (ring buffer!), SPI, I2C. Hesap sorularını tekrar et. |
| 4. hafta | Bölüm 28–33 ve 36: DMA, fault, RTOS ve soru bankası. Canlı kodlama kalıplarını süre tutarak yaz. |

### Konulara göre mülakat yol haritası

Sık sorulan konuların kitaptaki yeri:

| Mülakat konusu | Bölümler |
|---|---|
| Bit işlemleri, maskeler, bit bulmacaları | 5, 36 |
| `volatile`, `const`, `static`, `extern` | 6 |
| İşaretçiler, fonksiyon işaretçileri, `memcpy`/`memmove` | 7 |
| `sizeof`, padding, struct ve union soruları | 8 |
| Stack/heap, bellek sızıntısı, `malloc` gömülüde | 9 |
| Makro tuzakları | 10 |
| Derleme, bağlama, `.data`/`.bss`, VMA/LMA, Makefile | 2, 12 |
| Reset'ten `main`'e kadar neler olur? | 2, 11, 13 |
| Kesmeler, öncelikler, ISR kuralları, kritik bölge | 11, 16, 17 |
| Zamanlayıcı ve baud rate hesapları | 19, 20, 22 |
| Ring buffer (canlı kodlama klasiği) | 23 |
| SPI / I2C / UART / CAN karşılaştırmaları | 22–27 |
| DMA, HardFault, watchdog | 28, 29 |
| RTOS: mutex/semafor, öncelik tersine dönmesi, bağlam değiştirme | 31–33 |
| Debug ve test yaklaşımı | 34, 35 |

---

## Gerekenler

| Donanım | Neden? |
|---|---|
| <b>{{board.name}}</b> ({{board.order_code}}) | Kitabın kartı. Üzerinde programlayıcı/debugger (ST-LINK) olduğu için ayrıca bir şey gerekmez. |
| USB Type-A – Mini-B kablo | Karta güç vermek ve ST-LINK ile programlamak için |
| USB-TTL seri dönüştürücü (<b>3.3 V</b>) | UART bölümleri (Bölüm 22–23) ve sonrasında `printf` çıktısı için |
| Lojik analizör (8 kanal, 24 MHz; ucuz klonlar yeterli) | UART, SPI, I2C, CAN ve PWM sinyallerini görmek için |
| Breadboard, jumper kablolar, LED'ler, 330 Ω–10 kΩ dirençler, buton, 10 kΩ potansiyometre | GPIO, EXTI ve ADC deneyleri |
| MPU6050 modülü (GY-521) | I2C bölümü (Bölüm 25) |
| 2 adet CAN alıcı-verici modülü (SN65HVD230, 3.3 V) | İki düğümlü CAN ağı (Bölüm 27) |
| SG90 servo motor | PWM bölümü (Bölüm 20) |

| Yazılım | Not |
|---|---|
| <b>Arm GNU Toolchain</b> ({{tools.gcc_version}}) | `arm-none-eabi-gcc`, `gdb`, `objdump`, `size`... Kurulum: [1.6](01_introduction.md#16-geliştirme-ortamını-kurmak) |
| <b>OpenOCD</b> ({{tools.openocd_version}}) | Karta program yüklemek ve GDB ile bağlanmak için |
| <b>GNU Make</b>, <b>CMake</b> ve <b>Ninja</b> | Derleme. Kurulum ve kullanımı: [Bölüm 2](02_build_system.md) |
| <b>VS Code</b> (isteğe bağlı: Cortex-Debug eklentisi) | Kod yazmak ve grafik arayüzle hata ayıklamak için |
| PulseView (sigrok) | Lojik analizör yazılımı |

Kitaptaki komutlar <b>Ubuntu</b> üzerinde verilir. Windows'ta aynı araçlar çalışır; farklı olan kurulum adımları [1.6](01_introduction.md#16-geliştirme-ortamını-kurmak)'da ayrıca anlatılır.

---

## Belge Kütüphanesi

Gömülü yazılımcının asıl ders kitabı üreticinin belgeleridir. Bu kitap boyunca aşağıdaki belgelerden bol bol alıntı yapılır; her alıntının altında belgenin adı, sürümü ve sayfası yazar. Hepsini [st.com](https://www.st.com) ve [developer.arm.com](https://developer.arm.com) adreslerinden ücretsiz indirebilirsin; kendi bilgisayarında bir klasörde toplaman önerilir.

| Belge | Ne anlatır? |
|---|---|
| <b>{{docs.rm}}</b> Reference Manual ({{docs.rm_rev}}) | Bütün çevre birimlerinin çalışma şekli ve register'ları. Kitabın ana kaynağı. |
| <b>{{docs.ds}}</b> Datasheet ({{docs.ds_rev}}) | Pin tabloları, alternate function tablosu, elektriksel karakteristikler, bellek haritası |
| <b>{{docs.pm}}</b> Programming Manual ({{docs.pm_rev}}) | Cortex-M4 çekirdeği: register'lar, komut seti, NVIC, SysTick, SCB |
| <b>Arm DUI 0553</b> Cortex-M4 Devices Generic User Guide | Arm'ın çekirdek belgesi |
| <b>{{docs.um}}</b> User Manual ({{docs.um_rev}}) ve <b>{{board.pcb}}</b> şematiği | Kartta hangi pine ne bağlı |
| <b>{{docs.es}}</b> Errata Sheet ({{docs.es_rev}}) | Bilinen silikon hataları ve geçici çözümleri |
| AN4013, AN4031, AN2606, AN4488 | Zamanlayıcılar, DMA, sistem bootloader'ı, donanım tasarımı uygulama notları |

Belgelerin nasıl okunacağı [Bölüm 1](01_introduction.md)'de ilk kez, [Bölüm 3](03_reading_datasheets.md)'te ayrıntılı olarak anlatılır.

---

## Bu Kitaptaki Sürümler

| Ne? | Değer |
|---|---|
| Kart / MCU | {{board.name}} ({{board.order_code}}, {{board.pcb}}) / {{board.mcu}} |
| Çekirdek, en yüksek saat | {{board.core}}, {{board.max_clock}} |
| Arm GNU Toolchain | {{tools.gcc_version}} |
| OpenOCD | {{tools.openocd_version}} |
| Reference manual / datasheet | {{docs.rm}} {{docs.rm_rev}} / {{docs.ds}} {{docs.ds_rev}} |

---

## Yazım Kuralları

<b>Sayılar:</b> `0x` ile başlayan sayılar onaltılık (`0x1F` = 31), `0b` ile başlayanlar ikiliktir (`0b0101` = 5). Belgelerdeki gibi uzun onaltılık sayılar okunabilsin diye dörderli gruplanabilir: `0x4002 0C00` = `0x40020C00`.

<b>Bit gösterimi:</b> Bitler sağdan, 0'dan başlayarak numaralanır. `[25:24]` "bit 25 ile bit 24 arası" demektir. `MODER12[1:0]` MODER register'ının 12. pine ait 2 bitlik alanıdır.

<b>Register erişim tipleri</b> ({{docs.rm}}, Bölüm 1.1). Register tablolarında her bitin altında yazan kısaltmalar:

| Kısaltma | Anlamı |
|---|---|
| `rw` | Okunur ve yazılır |
| `r` | Sadece okunur |
| `w` | Sadece yazılır; okununca reset değeri döner |
| `rc_w1` | Okunur; <b>1 yazılarak</b> temizlenir, 0 yazmanın etkisi yok |
| `rc_w0` | Okunur; <b>0 yazılarak</b> temizlenir, 1 yazmanın etkisi yok |
| `rc_r` | Okununca kendiliğinden temizlenir |
| `rs` | Okunur ve 1 yazılarak kurulur (set); 0 yazmanın etkisi yok |
| `rt_w` | Okunur; 0 ya da 1 yazmak bir olay tetikler, bitin değeri değişmez |
| `t` | 1 yazılarak terslenir (toggle); 0 yazmanın etkisi yok |
| `Res.` | Ayrılmış (reserved); reset değerinde bırakılmalı |

<b>Komut satırları:</b> Bir komutun nerede çalıştırılacağını başındaki işaretten anlarsın.

| Görünüm | Nerede? |
|---|---|
| `mehmet@ubuntu:~$ komut` veya kod bloğunda `bash` | Bilgisayardaki (host) Ubuntu terminali |
| `(gdb) komut` | `arm-none-eabi-gdb` komut satırı |

<b>Ekran görüntüleri:</b> Koyu renkli terminal görüntüleri adımları göstermek için hazırlanmıştır. Derleme çıktıları (`make`, `size`, `objdump`, `nm`) kitaptaki kodun gerçek çıktısıdır; kartla konuşan araçların (OpenOCD, GDB, seri terminal) çıktıları <b>temsilidir</b>. Senin bilgisayarında tarih, sürüm ve hız değerleri farklı görünebilir.

<b>Belge alıntıları:</b> Üretici belgelerinden alınan görseller olduğu gibi kullanılır, sadece üzerine işaret eklenir:

| İşaret | Anlamı |
|---|---|
| Kırmızı çerçeve | Metinde açıklanan alan |
| Kırmızı daire içinde numara (①, ②, ③) | Metinde aynı numarayla sırayla açıklanır |
| Sarı fosforlu kalem | Bizim kartımız ve ayarımız için geçerli seçenek |

<b>Kutular:</b>

> [!NOTE]
> Ek bilgi, arka plan.

> [!TIP]
> İşini kolaylaştıracak bir yol.

> [!IMPORTANT]
> Atlarsan adımın çalışmayacağı bilgi.

> [!WARNING]
> Dikkat etmezsen zaman kaybettirecek veya bir şeyi bozacak durum.

> [!CAUTION]
> Kartına veya bağladığın donanıma zarar verebilecek durum.

---

## Kaynak Kodlar

Kitaptaki bütün kodlar deponun `code/` klasöründe, bölüm numarasıyla başlayan klasörlerdedir (ör. `code/01_introduction/blink/`). Her klasörde bir `Makefile` vardır; `make` derler, `make flash` karta yükler. Lab sorularının çözümleri her bölümün `lab/` alt klasöründedir.

---

## Kaynaklar

- [STM32F4DISCOVERY ürün sayfası](https://www.st.com/en/evaluation-tools/stm32f4discovery.html): {{docs.um}}, şematik
- [STM32F407VG ürün sayfası](https://www.st.com/en/microcontrollers-microprocessors/stm32f407vg.html): {{docs.ds}}, {{docs.rm}}, {{docs.pm}}, {{docs.es}}, uygulama notları
- [Arm Cortex-M4 belgeleri](https://developer.arm.com/Processors/Cortex-M4)
- [Arm GNU Toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads)
- [OpenOCD kullanım kılavuzu](https://openocd.org/doc/html/index.html)
