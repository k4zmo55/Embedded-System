# Embedded System

**ARM Cortex-M4 ve STM32F407 ile Register Seviyesinde Gömülü Yazılım**

## <a name="icindekiler"></a>İçindekiler

- [Önsöz](#c0-önsöz)

**Kısım I — Başlarken**

- [Bölüm 1 — Gömülü Sistemlere Giriş ve Geliştirme Ortamı](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)
- [Bölüm 2 — Proje Dosyaları: make, CMake, Linker Script ve Startup](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup)
- [Bölüm 3 — Datasheet ve Reference Manual Okumak](#c3-bölüm-3--datasheet-ve-reference-manual-okumak)

**Kısım II — Gömülü Sistemler için C**

- [Bölüm 4 — Veri Tipleri, Sayı Sistemleri ve Bellekte Gösterim](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)
- [Bölüm 5 — Bit Düzeyinde İşlemler](#c5-bölüm-5--bit-düzeyinde-i̇şlemler)
- [Bölüm 6 — `volatile`, `const`, `static`, `extern`: Anahtar Kelimeler ve Bellek](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)
- [Bölüm 7 — İşaretçiler ve Fonksiyon İşaretçileri](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri)
- [Bölüm 8 — Struct, Union, Bit-field ve Register Haritalama](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)
- [Bölüm 9 — Bellek Yönetimi: Stack, Heap ve Statik Bellek](#c9-bölüm-9--bellek-yönetimi-stack-heap-ve-statik-bellek)
- [Bölüm 10 — Önişlemci, Makrolar ve Inline Fonksiyonlar](#c10-bölüm-10--önişlemci-makrolar-ve-inline-fonksiyonlar)

**Kısım III — Mimari, Derleme ve Açılış**

- [Bölüm 11 — ARM Cortex-M4 Mimarisi](#c11-bölüm-11--arm-cortex-m4-mimarisi)

<div class="page-break"></div>

# <a name="c0-önsöz"></a>Önsöz

Bu kitap, gömülü yazılıma (embedded software) sıfırdan başlamak isteyen biri için yazıldı. Bir <b>STM32F4DISCOVERY</b> kartı ve üzerindeki <b>STM32F407VGT6</b> mikrodenetleyicisiyle, hazır kütüphane (HAL) kullanmadan, doğrudan register'lara yazarak çalışacaksın. Her adımda <b>neyi neden yaptığını</b> ve bunu <b>hangi belgenin hangi sayfasından öğrendiğini</b> göreceksin.

Kitabın iki hedefi var:

1. <b>Öğretmek.</b> C'nin gömülü sistemlerde kullanılan kısmından başlayıp Cortex-M mimarisine, derleme sürecine, açılış koduna ve her çevre birimi (GPIO, kesme, zamanlayıcı, UART, SPI, I2C, CAN, DMA) için kendi sürücünü yazmaya kadar gitmek.
2. <b>Mülakata hazırlamak.</b> Savunma sanayii, otomotiv ve tüketici elektroniği firmalarının gömülü yazılım mülakatlarında sorulan teorik sorulara ve canlı kodlama (live-coding) sorularına bölüm bölüm hazırlanmak. Bu hedefin nasıl işlendiği aşağıda, [Mülakata Hazırlık](#c0-mülakata-hazırlık-bu-kitap-nasıl-yardım-eder) başlığında ayrıntılı olarak anlatılıyor.

---

## <a name="c0-bu-kitap-kimin-i̇çin"></a>Bu Kitap Kimin İçin?

- C'yi az bilen ya da hiç bilmeyen, gömülü yazılımcı olmak isteyen öğrenciler ve yeni mezunlar
- Arduino veya STM32 HAL ile proje yapmış, ama "arka planda ne oluyor?" sorusunun cevabını arayanlar
- Gömülü yazılım mülakatına hazırlanan, bildiklerini sistemli bir şekilde tekrar etmek isteyenler

Bilgisayar kullanmayı, dosya ve klasörlerle çalışmayı bildiğin varsayılıyor. Elektronik bilgisi gerekmiyor; gereken kadarı (LED, direnç, buton, pull-up) yeri gelince anlatılıyor.

---

## <a name="c0-bir-gömülü-yazılım-nelerden-oluşur"></a>Bir Gömülü Yazılım Nelerden Oluşur?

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

## <a name="c0-kitabın-haritası"></a>Kitabın Haritası

| Kısım | Bölüm | Ne yapacaksın? |
|---|---|---|
| <b>I — Başlarken</b> | [1. Gömülü Sistemlere Giriş ve Geliştirme Ortamı](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı) | Kartı tanı, araçları kur, HAL'siz ilk programını yükle |
| | [2. Proje Dosyaları: make, CMake, Linker Script ve Startup](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup) | Makefile ve CMakeLists.txt yaz, `linker.ld` ve `startup.c`'yi sıfırdan kur |
| | [3. Datasheet ve Reference Manual Okumak](#c3-bölüm-3--datasheet-ve-reference-manual-okumak) | Datasheet, reference manual, errata ve şematikte aradığını bul |
| <b>II — Gömülü Sistemler için C</b> | [4. Veri Tipleri, Sayı Sistemleri ve Bellekte Gösterim](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim) | İkilik/onaltılık sistem, `stdint.h`, taşma, endianness |
| | [5. Bit Düzeyinde İşlemler](#c5-bölüm-5--bit-düzeyinde-i̇şlemler) | SET, CLEAR, TOGGLE, CHECK; register alanlarını güvenle değiştir |
| | [6. `volatile`, `const`, `static`, `extern`](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek) | Değişkenlerin bellekte nerede yaşadığını ve derleyicinin onlara ne yaptığını gör |
| | [7. İşaretçiler ve Fonksiyon İşaretçileri](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri) | Adreslerle çalış, callback ve atlama tabloları yaz |
| | [8. Struct, Union, Bit-field ve Register Haritalama](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama) | Padding'i hesapla, kendi `stm32f407xx.h` başlığını yaz |
| | [9. Bellek Yönetimi: Stack, Heap ve Statik Bellek](#c9-bölüm-9--bellek-yönetimi-stack-heap-ve-statik-bellek) | Stack taşmasını ölç, memory pool yaz |
| | [10. Önişlemci, Makrolar ve Inline Fonksiyonlar](#c10-bölüm-10--önişlemci-makrolar-ve-inline-fonksiyonlar) | Güvenli makrolar, X-macro, GCC öznitelikleri |
| <b>III — Mimari, Derleme ve Açılış</b> | [11. ARM Cortex-M4 Mimarisi](#c11-bölüm-11--arm-cortex-m4-mimarisi) | Register'lar, MSP/PSP, modlar, istisna stack çerçevesi |
| | 12. Derleme Süreci ve Bellek Haritası | `-E`, `-S`, `-c`, link; ELF, `objcopy`, GCC bayrakları; adres uzayı, bus matrisi |
| | 13. Linker Script ve Startup: İleri Konular | Map dosyası, CCM ve `.noinit`, bütün kesmeleriyle vektör tablosu, C kütüphanesi |
| <b>IV — Temel Çevre Birimleri</b> | 14. RCC: Saat Ağacı ve Çevre Birimi Saatleri | HSE + PLL ile 168 MHz, Flash bekleme durumları |
| | 15. GPIO Sürücüsü | İlk sürücü API'n, buton ve debounce |
| | 16. İstisnalar, Kesmeler ve NVIC | Öncelikler, pending/active, kritik bölge |
| | 17. EXTI: Harici Kesmeler | Kesmeyle buton okuma |
| | 18. SysTick ile Zaman Tabanı | `delay_ms`, `millis`, bloklamayan zamanlama |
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

## <a name="c0-her-bölümün-yapısı"></a>Her Bölümün Yapısı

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

## <a name="c0-mülakata-hazırlık-bu-kitap-nasıl-yardım-eder"></a>Mülakata Hazırlık: Bu Kitap Nasıl Yardım Eder?

Gömülü yazılım mülakatları genel yazılım mülakatlarından farklıdır. Algoritma bulmacalarından çok, <b>donanımı anlayıp anlamadığın</b>, C'nin karanlık köşelerini bilip bilmediğin ve bir sorunu sistemli olarak çözüp çözemediğin ölçülür. Bu kitap konuları öğretirken aynı zamanda bu ölçümlere hazırlar.

### <a name="c0-bir-gömülü-yazılım-mülakatı-nasıl-geçer"></a>Bir gömülü yazılım mülakatı nasıl geçer?

Firmadan firmaya değişse de çoğu süreç şu aşamalardan oluşur:

| Aşama | Ne olur? | Kitapta karşılığı |
|---|---|---|
| <b>Ön eleme / yazılı test</b> | C çıktı tahmini, `sizeof`, bit işlemi, `volatile` gibi kısa sorular; bazen çevrim içi kodlama testi | Kısım II bölümlerinin teorik soruları ve mülakat soruları |
| <b>Teknik görüşme</b> | Kesmeler, bellek, protokoller, mimari üzerine sözlü sorular; "şunu nasıl yaparsın?" | Her bölümün "Mülakat Soruları ve Cevapları" kısmı |
| <b>Canlı kodlama (whiteboard)</b> | Tahtada veya paylaşılan bir editörde 15–30 dakikalık kod yazma: ring buffer, bit sayma, sürücü fonksiyonu, durum makinesi | Her bölümdeki "(Canlı kodlama)" etiketli sorular, lab soruları, Bölüm 36 |
| <b>Sistem tasarımı</b> | "Bir veri kaydedici / motor kontrol kartı yazılımı tasarla": katmanlar, görevler, kesmeler, bellek bütçesi | Bölüm 33 ve 36 |
| <b>Pratik / lab görevi</b> | Bazı firmalar bir kart verip "şu sensörü oku" der veya hatalı bir kodu düzelttirir | Mini projeler ve "hata bul" lab soruları |
| <b>Proje ve davranışsal görüşme</b> | Yaptığın projeleri anlatman, karşılaştığın bir hatayı nasıl çözdüğün | Mini projeler anlatılabilir birer proje olarak tasarlandı |

### <a name="c0-sektörlere-göre-beklentiler"></a>Sektörlere göre beklentiler

| Sektör | Öne çıkan konular |
|---|---|
| <b>Savunma ve havacılık</b> | Güvenilirlik ve öngörülebilirlik, dinamik bellekten kaçınma, MISRA C, watchdog ve fault yönetimi, belgelere uygun geliştirme (DO-178C bakış açısı), RS-422/485, CAN, gerçek zaman analizi |
| <b>Otomotiv</b> | CAN ve CAN FD, AUTOSAR kavramları, ISO 26262 fonksiyonel güvenlik bakışı, MISRA C, düşük seviye sürücüler, bootloader ve güncelleme |
| <b>Tüketici elektroniği ve IoT</b> | Düşük güç modları, maliyet ve bellek optimizasyonu, I2C/SPI sensörler, RTOS, kablosuz modüller, hızlı ürün geliştirme |

Hangi sektöre başvurursan başvur ortak çekirdek aynıdır: bit işlemleri, `volatile`, işaretçiler, kesmeler, bellek düzeni, temel protokoller ve RTOS kavramları.

### <a name="c0-kitaptaki-mülakat-soruları-nasıl-yazıldı"></a>Kitaptaki mülakat soruları nasıl yazıldı?

Her bölümün sonundaki <b>"Mülakat Soruları ve Cevapları"</b> kısmında sorular gerçek mülakatlarda sorulduğu biçimde verilir. Her sorunun altında üç parça bulunur:

| Parça | Ne işe yarar? |
|---|---|
| <b>İdeal cevap</b> | Mülakatçının duymak istediği eksiksiz ama kısa cevap. Canlı kodlama sorularında çalışan kod ve kodu yazarken söylenecekler. |
| <b>Sık yapılan hata</b> | Adayların bu soruda en çok düştüğü tuzak. Çoğu zaman eleyen şey bilgi eksikliği değil, bu tuzaktır. |
| <b>Mülakatçı neyi ölçüyor?</b> | Sorunun arkasındaki asıl beceri: ezber mi, kavrayış mı, mühendislik kararı mı? |

Örneğin [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'deki canlı kodlama sorusunda bir LED'i register seviyesinde yakman istenir. İdeal cevap sadece kodu değil, "önce saati açıyorum, çünkü..." diye başlayan açıklamayı da içerir; sık yapılan hata olarak çevre birimi saatini açmayı unutmak gösterilir.

### <a name="c0-canlı-kodlamaya-nasıl-çalışmalısın"></a>Canlı kodlamaya nasıl çalışmalısın?

Canlı kodlamada doğru kod kadar <b>nasıl düşündüğün</b> de puanlanır. Kitap boyunca şu alışkanlıkları kazanman hedefleniyor:

1. <b>Soruyu netleştir.</b> Kodlamaya başlamadan varsayımları sor: "Tampon boyutu 2'nin kuvveti olabilir mi?", "Bu fonksiyon kesme içinden de çağrılacak mı?"
2. <b>Yüksek sesle düşün.</b> Ne yaptığını ve neden yaptığını anlat; sessizce yazılan doğru kod, anlatılarak yazılan küçük hatalı koddan daha az puan alabilir.
3. <b>Önce basit ve doğru, sonra hızlı.</b> Çalışan bir çözüm kur, sonra optimize et.
4. <b>Kenar durumlarını say.</b> Boş tampon, dolu tampon, taşma, NULL işaretçi, eşzamanlı erişim.
5. <b>Kendi kodunu test et.</b> Küçük bir örnekle kodu elle yürüt.

Bu adımları pekiştirmek için lab sorularını önce çözümüne bakmadan, kâğıt üzerinde ve süre tutarak çözmen önerilir.

### <a name="c0-mülakata-kısa-sürede-hazırlanıyorsan"></a>Mülakata kısa sürede hazırlanıyorsan

Kitabı baştan sona okumaya vaktin yoksa şu sırayı izle:

| Süre | Ne çalış? |
|---|---|
| 1. hafta | [Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)–10: gömülü C. Bütün mülakat sorularını kâğıtta çöz. |
| 2. hafta | [Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup), 11, 13, 16 ve 17: proje dosyaları, mimari, açılış ve kesmeler. "Reset'ten `main`'e" sorusunu ezbere değil anlayarak anlatabil. |
| 3. hafta | Bölüm 15, 19 ve 22–25: GPIO, zamanlayıcı, UART (ring buffer!), SPI, I2C. Hesap sorularını tekrar et. |
| 4. hafta | Bölüm 28–33 ve 36: DMA, fault, RTOS ve soru bankası. Canlı kodlama kalıplarını süre tutarak yaz. |

### <a name="c0-konulara-göre-mülakat-yol-haritası"></a>Konulara göre mülakat yol haritası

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

## <a name="c0-gerekenler"></a>Gerekenler

| Donanım | Neden? |
|---|---|
| <b>STM32F4DISCOVERY</b> (STM32F407G-DISC1) | Kitabın kartı. Üzerinde programlayıcı/debugger (ST-LINK) olduğu için ayrıca bir şey gerekmez. |
| USB Type-A – Mini-B kablo | Karta güç vermek ve ST-LINK ile programlamak için |
| USB-TTL seri dönüştürücü (<b>3.3 V</b>) | UART bölümleri (Bölüm 22–23) ve sonrasında `printf` çıktısı için |
| Lojik analizör (8 kanal, 24 MHz; ucuz klonlar yeterli) | UART, SPI, I2C, CAN ve PWM sinyallerini görmek için |
| Breadboard, jumper kablolar, LED'ler, 330 Ω–10 kΩ dirençler, buton, 10 kΩ potansiyometre | GPIO, EXTI ve ADC deneyleri |
| MPU6050 modülü (GY-521) | I2C bölümü (Bölüm 25) |
| 2 adet CAN alıcı-verici modülü (SN65HVD230, 3.3 V) | İki düğümlü CAN ağı (Bölüm 27) |
| SG90 servo motor | PWM bölümü (Bölüm 20) |

| Yazılım | Not |
|---|---|
| <b>Arm GNU Toolchain</b> (14.2.Rel1) | `arm-none-eabi-gcc`, `gdb`, `objdump`, `size`... Kurulum: [1.6](#c1-16-geliştirme-ortamını-kurmak) |
| <b>OpenOCD</b> (0.12.0) | Karta program yüklemek ve GDB ile bağlanmak için |
| <b>GNU Make</b>, <b>CMake</b> ve <b>Ninja</b> | Derleme. Kurulum ve kullanımı: [Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup) |
| <b>VS Code</b> (isteğe bağlı: Cortex-Debug eklentisi) | Kod yazmak ve grafik arayüzle hata ayıklamak için |
| PulseView (sigrok) | Lojik analizör yazılımı |

Kitaptaki komutlar <b>Ubuntu</b> üzerinde verilir. Windows'ta aynı araçlar çalışır; farklı olan kurulum adımları [1.6](#c1-16-geliştirme-ortamını-kurmak)'da ayrıca anlatılır.

---

## <a name="c0-belge-kütüphanesi"></a>Belge Kütüphanesi

Gömülü yazılımcının asıl ders kitabı üreticinin belgeleridir. Bu kitap boyunca aşağıdaki belgelerden bol bol alıntı yapılır; her alıntının altında belgenin adı, sürümü ve sayfası yazar. Hepsini [st.com](https://www.st.com) ve [developer.arm.com](https://developer.arm.com) adreslerinden ücretsiz indirebilirsin; kendi bilgisayarında bir klasörde toplaman önerilir.

| Belge | Ne anlatır? |
|---|---|
| <b>RM0090</b> Reference Manual (Rev 22) | Bütün çevre birimlerinin çalışma şekli ve register'ları. Kitabın ana kaynağı. |
| <b>DS8626</b> Datasheet (Rev 12) | Pin tabloları, alternate function tablosu, elektriksel karakteristikler, bellek haritası |
| <b>PM0214</b> Programming Manual (Rev 10) | Cortex-M4 çekirdeği: register'lar, komut seti, NVIC, SysTick, SCB |
| <b>Arm DUI 0553</b> Cortex-M4 Devices Generic User Guide | Arm'ın çekirdek belgesi |
| <b>UM1472</b> User Manual (Rev 9) ve <b>MB997</b> şematiği | Kartta hangi pine ne bağlı |
| <b>ES0182</b> Errata Sheet (Rev 19) | Bilinen silikon hataları ve geçici çözümleri |
| AN4013, AN4031, AN2606, AN4488 | Zamanlayıcılar, DMA, sistem bootloader'ı, donanım tasarımı uygulama notları |

Belgelerin nasıl okunacağı [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'de ilk kez, [Bölüm 3](#c3-bölüm-3--datasheet-ve-reference-manual-okumak)'te ayrıntılı olarak anlatılır.

---

## <a name="c0-bu-kitaptaki-sürümler"></a>Bu Kitaptaki Sürümler

| Ne? | Değer |
|---|---|
| Kart / MCU | STM32F4DISCOVERY (STM32F407G-DISC1, MB997) / STM32F407VGT6 |
| Çekirdek, en yüksek saat | Arm Cortex-M4F, 168 MHz |
| Arm GNU Toolchain | 14.2.Rel1 |
| OpenOCD | 0.12.0 |
| Reference manual / datasheet | RM0090 Rev 22 / DS8626 Rev 12 |

---

## <a name="c0-yazım-kuralları"></a>Yazım Kuralları

<b>Sayılar:</b> `0x` ile başlayan sayılar onaltılık (`0x1F` = 31), `0b` ile başlayanlar ikiliktir (`0b0101` = 5). Belgelerdeki gibi uzun onaltılık sayılar okunabilsin diye dörderli gruplanabilir: `0x4002 0C00` = `0x40020C00`.

<b>Bit gösterimi:</b> Bitler sağdan, 0'dan başlayarak numaralanır. `[25:24]` "bit 25 ile bit 24 arası" demektir. `MODER12[1:0]` MODER register'ının 12. pine ait 2 bitlik alanıdır.

<b>Register erişim tipleri</b> (RM0090, Bölüm 1.1). Register tablolarında her bitin altında yazan kısaltmalar:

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

## <a name="c0-kaynak-kodlar"></a>Kaynak Kodlar

Kitaptaki bütün kodlar deponun `code/` klasöründe, bölüm numarasıyla başlayan klasörlerdedir (ör. `code/01_introduction/blink/`). Her klasörde bir `Makefile` vardır; `make` derler, `make flash` karta yükler. Lab sorularının çözümleri her bölümün `lab/` alt klasöründedir.

---

## <a name="c0-kaynaklar"></a>Kaynaklar

- [STM32F4DISCOVERY ürün sayfası](https://www.st.com/en/evaluation-tools/stm32f4discovery.html): UM1472, şematik
- [STM32F407VG ürün sayfası](https://www.st.com/en/microcontrollers-microprocessors/stm32f407vg.html): DS8626, RM0090, PM0214, ES0182, uygulama notları
- [Arm Cortex-M4 belgeleri](https://developer.arm.com/Processors/Cortex-M4)
- [Arm GNU Toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads)
- [OpenOCD kullanım kılavuzu](https://openocd.org/doc/html/index.html)


<div class="page-break"></div>

<div class="part-title">Kısım I<br>Başlarken</div>

<div class="page-break"></div>

# <a name="c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı"></a>Bölüm 1 — Gömülü Sistemlere Giriş ve Geliştirme Ortamı

> <b>Bu bölümde:</b>
> - Gömülü sistemin ne olduğunu, masaüstü bilgisayardan farklarını ve gerçek zaman kavramını öğreneceksin.
> - Mikrodenetleyici (MCU) ile mikroişlemciyi (MPU), bare-metal, RTOS ve gömülü Linux yaklaşımlarını karşılaştıracaksın.
> - Arm Cortex-M ailesini ve `STM32F407VGT6` parça numarasının her harfini datasheet'ten çözeceksin.
> - STM32F4DISCOVERY kartını kullanıcı kılavuzu ve şematik üzerinden tanıyacaksın.
> - Derleyiciyi, OpenOCD'yi ve GDB'yi kurup HAL kullanmadan, üç register'a yazarak ilk programını karta yükleyeceksin.
>
> <b>Ön koşul:</b> Yok. C bilmen gerekmiyor; bu bölümdeki kodu şimdilik bir tarif gibi izleyeceksin. Her satır ilerideki bölümlerde ayrıntılı olarak açıklanıyor ([1.9](#c1-19-bu-programda-neler-var)).

---

## <a name="c1-11-gömülü-sistem-nedir"></a>1.1 Gömülü Sistem Nedir?

<b>Gömülü sistem</b> (embedded system), daha büyük bir cihazın içine yerleştirilmiş, belirli bir işi yapmak için tasarlanmış bilgisayar sistemidir. Kullanıcı çoğu zaman içinde bir bilgisayar olduğunu fark etmez bile: çamaşır makinesi programı seçer, araç fren sistemi tekerleğin kilitlenmesini önler, telsiz sesi şifreler.

| Sektör | Örnek | Gömülü yazılımın işi |
|---|---|---|
| Otomotiv | ABS beyni (ECU), motor kontrol ünitesi | Tekerlek hız sensörlerini okumak, milisaniyeler içinde fren basıncını ayarlamak, CAN hattından diğer ECU'larla konuşmak |
| Savunma ve havacılık | Güdüm kartı, telsiz, uçuş kontrol bilgisayarı | Sensör verisini işlemek, aktüatörleri sürmek; arızada güvenli duruma geçmek |
| Tüketici elektroniği | Akıllı saat, kulaklık, kumanda | Pil ömrünü uzatmak için çoğu zaman uyumak, olay olunca uyanmak |
| Endüstri | PLC, motor sürücü, akıllı sayaç | Yıllarca kesintisiz çalışmak, endüstriyel protokollerle haberleşmek |
| Medikal | İnsülin pompası, hasta monitörü | Doğru dozu doğru zamanda vermek; hata ihtimalini en aza indirmek |

### <a name="c1-masaüstü-bilgisayardan-farkı"></a>Masaüstü bilgisayardan farkı

| | Masaüstü bilgisayar | Gömülü sistem |
|---|---|---|
| Görev | Genel amaçlı: her programı çalıştırır | Tek bir iş veya birkaç ilgili iş |
| Bellek | GB'larca RAM, TB'larca disk | KB'larca RAM ve Flash (bu kitabın kartında 192 KB RAM, 1 MB Flash) |
| İşletim sistemi | Windows, Linux, macOS | Çoğunlukla yok (bare-metal) veya küçük bir RTOS |
| Zaman | "Ne kadar hızlı o kadar iyi" | "Doğru zamanda" çalışmak zorunda: geç kalan cevap yanlış cevaptır |
| Güç | Prizden beslenir | Çoğu zaman pille; mikroamper seviyesinde tüketim önemli |
| Hata | Program çöker, yeniden açarsın | Cihaz sahada; çökmek kaza, geri çağırma veya can kaybı demek olabilir |
| Donanımla ilişki | Sürücüleri işletim sistemi yazar | Sürücüyü sen yazarsın: register'lara doğrudan erişirsin |

### <a name="c1-gerçek-zaman-real-time"></a>Gerçek zaman (real-time)

Gerçek zamanlı bir sistemde bir işin <b>doğru sonucu doğru zamanda</b> üretmesi gerekir. Burada "hızlı" değil, "zamanında" kelimesi önemlidir.

| Tür | Tanım | Örnek |
|---|---|---|
| <b>Katı (hard) gerçek zaman</b> | Zaman sınırını bir kez bile kaçırmak sistem hatasıdır | Hava yastığı: çarpışmadan sonraki ~15–30 ms içinde açılmazsa işe yaramaz |
| <b>Yumuşak (soft) gerçek zaman</b> | Ara sıra gecikme kabul edilebilir, sadece kalite düşer | Video oynatma: bir kare geç gelirse görüntü takılır ama sistem çalışmaya devam eder |

> [!NOTE]
> "Gerçek zamanlı" demek "çok hızlı" demek değildir. 1 saniyede bir ölçüm yapıp bunu hiç geciktirmeyen bir sistem gerçek zamanlıdır; ortalaması 1 µs olan ama ara sıra 100 ms takılan bir sistem değildir. Bu kavram Bölüm 31'de RTOS ile birlikte tekrar ele alınacak.

---

## <a name="c1-12-mikrodenetleyici-mikroişlemci-ve-soc"></a>1.2 Mikrodenetleyici, Mikroişlemci ve SoC

Gömülü sistemin kalbi bir işlemcidir; ama bu işlemci çok farklı biçimlerde gelebilir.

<b>Mikroişlemci (MPU, microprocessor unit):</b> Sadece işlem birimini (CPU) içerir. Çalışması için dışarıdan RAM, depolama (eMMC, SD kart) ve çoğu zaman bir güç yönetim entegresi gerekir. Genellikle bir MMU (bellek yönetim birimi) bulunur, bu yüzden Linux gibi tam bir işletim sistemi çalıştırabilir.

<b>Mikrodenetleyici (MCU, microcontroller unit):</b> İşlemciyi, programın durduğu Flash belleği, RAM'i ve çevre birimlerini (GPIO, zamanlayıcı, UART, ADC...) tek bir yonga üzerinde toplar. Güç ver, kristal bağla, çalışsın. MMU yoktur; program genellikle doğrudan Flash'tan çalışır.

<b>SoC (system on chip):</b> İşlemci çekirdek(ler)ini, grafik birimini, bellek denetleyicisini ve birçok çevre birimini tek yongada toplayan karmaşık bir yapıdır. Günlük kullanımda "Linux çalıştıran güçlü yonga" anlamında kullanılır (ör. BeagleBone Black'teki AM3358, Raspberry Pi'deki BCM2711).

```
 Mikrodenetleyici (STM32F407)              Mikroişlemci / SoC (ör. AM3358)
 ┌────────────────────────────────┐        ┌───────────────────────┐
 │ Cortex-M4 │ 1 MB Flash         │        │ Cortex-A8 + MMU       │
 │ 168 MHz   │ 192 KB SRAM        │        │ 1 GHz                 │
 │───────────┴────────────────────│        │ çevre birimleri       │
 │ GPIO  TIM  UART  SPI  I2C  CAN │        └──────┬───────┬────────┘
 │ ADC   DAC  DMA   USB  RTC ...  │               │       │
 └────────────────────────────────┘          ┌────┴──┐ ┌──┴────────┐
   tek yonga: güç + kristal yeter            │ DDR3  │ │ eMMC / SD │
                                             │ RAM   │ │ depolama  │
                                             └───────┘ └───────────┘
```

| | MCU (STM32F407) | MPU / SoC (AM3358) |
|---|---|---|
| Çekirdek, saat | Cortex-M4, 168 MHz | Cortex-A8, 1 GHz |
| RAM | 192 KB, yonganın içinde | 512 MB DDR3, dışarıda |
| Program belleği | 1 MB Flash, yonganın içinde | Dışarıda (eMMC, SD kart) |
| Açılış süresi | Mikrosaniyeler – milisaniyeler | Saniyeler (Linux) |
| Tüketim | mA seviyesi, uykuda µA | Yüzlerce mA |
| Tipik yazılım | Bare-metal veya RTOS | Gömülü Linux |
| Zamanlama | Kesmeye cevap süresi birkaç düzine saat çevrimi, öngörülebilir | İşletim sistemine bağlı, daha az öngörülebilir |

### <a name="c1-yazılım-tarafı-bare-metal-rtos-gömülü-linux"></a>Yazılım tarafı: bare-metal, RTOS, gömülü Linux

Donanım seçimi yazılım yaklaşımını da belirler:

| Yaklaşım | Nasıl çalışır? | Ne zaman seçilir? |
|---|---|---|
| <b>Bare-metal</b> | İşletim sistemi yok. `main` içinde sonsuz bir döngü (süper döngü) ve kesmeler. | Basit, tek işli, maliyet ve güç kısıtlı sistemler; en düşük gecikme gereken yerler |
| <b>RTOS</b> (FreeRTOS, Zephyr, ThreadX) | Küçük bir çekirdek görevleri önceliğe göre çalıştırır; zamanlama öngörülebilir. | Birden fazla zamanlama gereksinimi olan, karmaşıklaşan MCU yazılımları |
| <b>Gömülü Linux</b> | Tam işletim sistemi: dosya sistemi, ağ yığını, süreçler, sürücüler. | Ağ, ekran, dosya sistemi, büyük yazılım yığını gereken; saniyelik açılışın sorun olmadığı sistemler |

Bu kitap bare-metal ile başlar, Bölüm 31–33'te RTOS'a geçer. İkisinin temeli aynıdır: register'ları, kesmeleri ve belleği anlamak.

---

## <a name="c1-13-arm-ve-cortex-m-ailesi"></a>1.3 Arm ve Cortex-M Ailesi

<b>Arm</b> yonga üretmez; işlemci çekirdeği tasarlar ve bu tasarımı (IP) lisanslar. ST, NXP, TI, Microchip, Nordic gibi firmalar bu çekirdeği alır, yanına kendi belleklerini ve çevre birimlerini ekleyip yonga üretir. Bu yüzden bütün STM32'lerin çekirdeği Arm'ın, çevre birimleri ST'nindir. Bu ayrım belgelere de yansır: çekirdeği <b>Arm'ın ve ST'nin programming manual'ı</b>, çevre birimlerini <b>ST'nin reference manual'ı</b> anlatır.

Arm çekirdeklerinin üç profili vardır:

| Profil | Hedef | Örnek |
|---|---|---|
| <b>Cortex-A</b> (Application) | Linux/Android çalıştıran yüksek performanslı sistemler; MMU var | Telefonlar, Raspberry Pi, BeagleBone |
| <b>Cortex-R</b> (Real-time) | Yüksek güvenilirlik ve katı gerçek zaman | Disk denetleyicileri, otomotiv güvenlik ECU'ları |
| <b>Cortex-M</b> (Microcontroller) | Düşük maliyet, düşük güç, hızlı ve öngörülebilir kesme cevabı | STM32, nRF52, LPC, SAM |

Cortex-M ailesinin üyeleri:

| Çekirdek | Mimari | Öne çıkan özellik | STM32 örneği |
|---|---|---|---|
| Cortex-M0 | Armv6-M | En küçük, en ucuz; donanım bölme yok | STM32F0 |
| Cortex-M0+ | Armv6-M | En düşük güç tüketimi, 2 aşamalı pipeline | STM32G0, STM32L0 |
| Cortex-M3 | Armv7-M | Donanım bölme, zengin komut seti, bit-banding | STM32F1, STM32F2 |
| <b>Cortex-M4</b> | <b>Armv7E-M</b> | <b>M3 + DSP komutları + isteğe bağlı tek hassasiyetli FPU</b> | <b>STM32F4</b>, STM32F3, STM32G4, STM32L4 |
| Cortex-M7 | Armv7E-M | 6 aşamalı süperskalar pipeline, önbellek (cache), çift hassasiyetli FPU | STM32F7, STM32H7 |
| Cortex-M23 | Armv8-M Baseline | M0+ benzeri + TrustZone güvenlik | — |
| Cortex-M33 | Armv8-M Mainline | M4 benzeri + TrustZone | STM32L5, STM32U5, STM32H5 |
| Cortex-M55 / M85 | Armv8.1-M | Helium vektör uzantısı (makine öğrenmesi, DSP) | STM32N6 (M55) |

Kitabın kartındaki çekirdek <b>Cortex-M4F</b>'tir: "F" FPU'nun (kayan nokta birimi) var olduğunu gösterir. Cortex-M4'te öğrendiklerin (register'lar, NVIC, SysTick, istisna modeli) küçük farklarla bütün Cortex-M ailesinde geçerlidir.

> [!TIP]
> Mülakatlarda "Cortex-M0, M3, M4 ve M7 arasındaki fark nedir?" sık sorulur. Kısa cevap: M0/M0+ en basit ve en düşük güçlü; M3 donanım bölme ve daha zengin komut seti getirir; M4, M3'e DSP komutları ve FPU ekler; M7 ise önbellek ve süperskalar pipeline ile performansı artırır ([1.15](#c1-115-mülakat-soruları-ve-cevapları)).

---

## <a name="c1-14-stm32-parça-numarasını-çözmek"></a>1.4 STM32 Parça Numarasını Çözmek

Bir mikrodenetleyicinin adı rastgele değildir; her harf bir özelliği anlatır. Bunun karşılığı datasheet'in sonundaki <b>"Ordering information"</b> bölümündedir. Aşağıdaki alıntıda bizim yongamız `STM32F407VGT6`'nın seçenekleri sarıyla işaretli:

![DS8626 Ordering information: STM32F407VGT6 parça numarasının alanları](../images/intro/ds8626_ordering.png)

<sub>Kaynak: DS8626 Rev 12, Bölüm 8 "Ordering information", s. 186</sub>

| Harf(ler) | Alan | Bizim yongamız |
|---|---|---|
| `STM32` | Aile | Arm tabanlı 32 bit mikrodenetleyici |
| `F` | Ürün tipi | Genel amaçlı (general-purpose). L = düşük güç, H = yüksek performans, G = ana akım... |
| `407` | Alt aile | 405'in özelliklerine ek olarak Ethernet ve kamera arayüzü |
| `V` | Pin sayısı | 100 pin |
| `G` | Flash boyutu | 1024 KB |
| `T` | Paket | LQFP (kenarlarından bacak çıkan kare paket) |
| `6` | Sıcaklık aralığı | –40 … +85 °C (endüstriyel) |

> [!NOTE]
> Aynı reference manual (`RM0090`) STM32F405/415/407/417/427/437/429/439 yongalarının hepsini anlatır. Bir çevre biriminin senin yongada olup olmadığını <b>datasheet</b> söyler. Örneğin `RM0090` Ethernet'i anlatır ama STM32F405'te Ethernet yoktur. Bu yüzden ikisini birlikte okursun; ayrıntısı [Bölüm 3](#c3-bölüm-3--datasheet-ve-reference-manual-okumak)'te.

---

## <a name="c1-15-stm32f4discovery-kartını-tanımak"></a>1.5 STM32F4DISCOVERY Kartını Tanımak

### <a name="c1-kartın-parçaları"></a>Kartın parçaları

Kartın resmî adı <b>STM32F4DISCOVERY</b>, sipariş kodu <b>STM32F407G-DISC1</b>, baskı devre kodu <b>MB997</b>'dir. Kartın her şeyi <b>UM1472</b> kullanıcı kılavuzunda anlatılır.

![STM32F4DISCOVERY kartının fotoğrafı](../images/intro/um1472_board_photo.png)

<sub>Kaynak: UM1472 Rev 9, Figure 1, s. 1</sub>

Kartta iki ayrı mikrodenetleyici var: Üst kısımdaki küçük yonga, <b>ST-LINK/V2-A</b> programlayıcı ve debugger'dır. USB kablosunu taktığın yer orasıdır; bilgisayarından gelen komutları SWD (Serial Wire Debug) protokolüne çevirip asıl yongaya iletir. Ortadaki büyük yonga ise bizim programımızın çalışacağı <b>STM32F407VGT6</b>'dur.

![STM32F4DISCOVERY üstten yerleşim: kullanıcı LED'leri LD3–LD6 ve kullanıcı butonu B1 işaretli](../images/intro/um1472_top_layout.png)

<sub>Kaynak: UM1472 Rev 9, Figure 3 "STM32F4DISCOVERY top layout", s. 13</sub>

Kitapta en çok kullanacağın parçalar (kılavuzun 7.5 ve 7.6 bölümlerinden):

| Parça | Bağlı olduğu pin | Not |
|---|---|---|
| LD3 turuncu LED | PD13 | Kullanıcı LED'i |
| <b>LD4 yeşil LED</b> | <b>PD12</b> | <b>İlk programımızın LED'i</b> |
| LD5 kırmızı LED | PD14 | Kullanıcı LED'i |
| LD6 mavi LED | PD15 | Kullanıcı LED'i |
| B1 kullanıcı butonu (USER) | PA0 | Basılıyken 1 okunur ([1.14](#c1-114-uygulamalı-lab-ve-kodlama-soruları)'teki Lab 1.4) |
| B2 reset butonu | NRST | Yongayı resetler |
| LD1 (COM), LD2 (PWR) | ST-LINK'e bağlı | Programlama sırasında LD1 kırmızı-yeşil yanıp söner |
| 3 eksenli ivmeölçer | SPI1 (PA5, PA6, PA7), CS = PE3 | Bölüm 24'te |
| Ses DAC'ı | I2C1 (PB6, PB9) + I2S3 | Bölüm 25'te kimliğini okuyacağız |
| X2 kristali | PH0, PH1 | 8 MHz HSE saat kaynağı (Bölüm 14) |
| P1, P2 başlıkları | Bütün pinler | Breadboard'a bağlantı için |

### <a name="c1-blok-şeması"></a>Blok şeması

Kartın blok şeması, parçaların birbirine nasıl bağlandığını özetler:

![STM32F4DISCOVERY donanım blok şeması](../images/intro/um1472_block_diagram.png)

<sub>Kaynak: UM1472 Rev 9, Figure 2 "Hardware block diagram", s. 12</sub>

Mini USB → ST-LINK/V2-A → SWD → STM32F407VGT6 yolu, programı yüklediğimiz yoldur. Micro-USB (CN5) ise STM32F407'nin kendi USB OTG çevre birimine bağlıdır; programlama için kullanılmaz.

### <a name="c1-ledler-şematikten-okumak"></a>LED'ler: şematikten okumak

Kılavuz "LD4 yeşil LED, PD12'ye bağlı" der. Peki pini 1 yapınca mı yanar, 0 yapınca mı? Bunun cevabı <b>şematiktedir</b>:

![MB997 şematiği: PD12–PD15 pinlerinden dirençler üzerinden LED'lere ve toprağa giden devre; LD4 satırı işaretli](../images/intro/mb997_leds.png)

<sub>Kaynak: MB997 E-01 şematiği (STM32F407G-DISC1), sayfa 4 "Peripherals"</sub>

PD12 pini önce bir dirençten (R40, 510 Ω), sonra LED'in anodundan (1) geçip katottan (2) toprağa (GND) gider. Yani pin <b>1 (3 V)</b> olunca LED'den akım geçer ve LED yanar; pin 0 olunca söner. Bu bağlantıya <b>aktif yüksek</b> (active-high) denir. Direnç, LED'den geçen akımı sınırlar; yoksa pin ve LED zarar görebilir.

### <a name="c1-kart-revizyonları"></a>Kart revizyonları

Aynı kart yıllar içinde birkaç kez güncellendi. Kılavuzun "Board revision history" tablosuna göre önemli değişiklikler:

| Revizyon | Değişiklik | Kitaba etkisi |
|---|---|---|
| B-01, B-02 | İlk sürümler; ivmeölçer LIS302DL | — |
| C-01 | İvmeölçer LIS3DSH oldu | SPI bölümü |
| D-01 | Ad STM32F407G-DISC1 oldu; programlayıcı ST-LINK/V2-A | — |
| E-01 | Mikrofon değişti | — |
| G-01 | İvmeölçer <b>IIS2DLPC</b>, ses çipi <b>WM8904</b> oldu | SPI ve I2C bölümlerinde çip kimliğine göre davranacağız |

Kartının revizyonunu, kartın altındaki etikette veya baskı devrenin üzerindeki "MB997x" yazısında görebilirsin. Bu tablo sana önemli bir ders verir: <b>Aynı adı taşıyan iki kart farklı parçalar içerebilir. Kod yazmadan önce elindeki kartın belgesini kontrol et.</b>

---

## <a name="c1-16-geliştirme-ortamını-kurmak"></a>1.6 Geliştirme Ortamını Kurmak

Bilgisayarında (host) çalışıp karttaki ARM işlemci için kod üreten araçlara ihtiyacın var. Buna <b>cross-compile</b> (çapraz derleme) denir: derleyici x86 bilgisayarda çalışır, ürettiği kod ARM'da çalışır.

| Araç | Görevi |
|---|---|
| <b>Arm GNU Toolchain</b> | `arm-none-eabi-gcc` (derleyici), `as` (assembler), `ld` (linker), `objcopy`, `objdump`, `size`, `nm`, `gdb` |
| <b>OpenOCD</b> | ST-LINK'i kullanarak programı Flash'a yazar; GDB'nin karta bağlanmasını sağlar |
| <b>GNU Make</b> | Derleme adımlarını `Makefile`'dan okuyup çalıştırır |
| <b>VS Code</b> (isteğe bağlı) | Kod düzenleyici; Cortex-Debug eklentisiyle grafik hata ayıklama |

`arm-none-eabi` adının anlamı: hedef mimari <b>arm</b>, üretici yok (<b>none</b>), işletim sistemi yok ve Arm'ın gömülü ikili arayüzü (<b>EABI</b>, Embedded Application Binary Interface) kullanılıyor. Yani "işletim sistemsiz ARM için" derleyici. Gömülü Linux'ta kullanılan `arm-linux-gnueabihf-gcc` ise Linux için kod üretir; ikisi birbirinin yerine kullanılamaz.

### <a name="c1-adım-1--arm-gnu-toolchain"></a>Adım 1 — Arm GNU Toolchain

Ubuntu'nun paket deposundaki `gcc-arm-none-eabi` genellikle birkaç sürüm geriden gelir. Arm'ın resmî paketini kurmak daha iyidir:

```bash
cd ~/Downloads
wget https://developer.arm.com/-/media/Files/downloads/gnu/14.2.rel1/binrel/arm-gnu-toolchain-14.2.rel1-x86_64-arm-none-eabi.tar.xz
sudo tar -xf arm-gnu-toolchain-14.2.rel1-x86_64-arm-none-eabi.tar.xz -C /opt
echo 'export PATH=/opt/arm-gnu-toolchain-14.2.rel1-x86_64-arm-none-eabi/bin:$PATH' >> ~/.bashrc
source ~/.bashrc
```

### <a name="c1-adım-2--openocd-ve-make"></a>Adım 2 — OpenOCD ve Make

```bash
sudo apt update
sudo apt install openocd make
```

OpenOCD paketi, ST-LINK'e root olmadan erişebilmen için bir udev kuralı da kurar. Kurulumdan sonra kartı USB'den çıkarıp tekrar tak.

### <a name="c1-adım-3--kurulumu-doğrulamak"></a>Adım 3 — Kurulumu doğrulamak

![arm-none-eabi-gcc, gdb ve openocd sürümlerinin kontrolü](../images/intro/01_tool_versions.png)

```bash
arm-none-eabi-gcc --version
arm-none-eabi-gdb --version | head -1
openocd --version
```

Üç komut da sürüm bilgisi yazıyorsa ortam hazır.

### <a name="c1-windowsta-kurulum"></a>Windows'ta kurulum

> [!NOTE]
> Windows'ta da aynı araçlar çalışır:
> - <b>Arm GNU Toolchain:</b> [Arm'ın indirme sayfasından](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads) `arm-gnu-toolchain-14.2.rel1-mingw-w64-x86_64-arm-none-eabi.exe` kurulum dosyası. Kurulumun sonunda <b>"Add path to environment variable"</b> seçeneğini işaretle.
> - <b>OpenOCD:</b> PowerShell'de `winget install xpack-dev-tools.openocd-xpack`
> - <b>Make:</b> `winget install ezwinports.make`
> - <b>ST-LINK USB sürücüsü:</b> ST'nin sitesinden STSW-LINK009 paketi. Kurulumdan sonra Aygıt Yöneticisi'nde "STMicroelectronics STLink dongle" görünmelidir.
>
> Komutlar PowerShell'de veya Git Bash'te Ubuntu'dakiyle aynı şekilde çalışır.

---

## <a name="c1-17-i̇lk-program-üç-register-ile-led-yakmak"></a>1.7 İlk Program: Üç Register ile LED Yakmak

Bir mikrodenetleyicide "LED'i yak" diye bir fonksiyon yoktur. Yonganın içinde, her biri belirli bir adreste duran 32 bitlik <b>register</b>'lar vardır; bunlara doğru değerleri yazarak donanımı yönetirsin. Yeşil LED'i (PD12) yakıp söndürmek için üç şey yapmak gerekiyor:

| Adım | Ne? | Hangi register? |
|---|---|---|
| 1 | D portunun saatini aç. STM32'de enerji tasarrufu için bütün çevre birimleri <b>saatsiz</b> (kapalı) başlar. | `RCC_AHB1ENR`, bit 3 (`GPIODEN`) |
| 2 | PD12 pinini <b>çıkış</b> yap. Reset sonrası pinler giriştir. | `GPIOD_MODER`, bit 25:24 (`MODER12`) |
| 3 | Pinin değerini sürekli tersle (1 → 0 → 1...), arada bekle. | `GPIOD_ODR`, bit 12 |

### <a name="c1-adresler-nereden-geliyor"></a>Adresler nereden geliyor?

Bu kitabın en önemli alışkanlığı şudur: <b>Her sayının belgede bir kaynağı vardır.</b> Kodu yazmadan önce adresleri reference manual'dan bulalım. Burada sadece yolu göreceksin; nasıl aranacağını [Bölüm 3](#c3-bölüm-3--datasheet-ve-reference-manual-okumak) adım adım anlatıyor.

<b>Taban adresleri.</b> Reference manual'ın "Memory and bus architecture" bölümündeki Table 1, her çevre biriminin adres aralığını verir:

![RM0090 Table 1: RCC ve GPIOD'nin adres aralıkları ve AHB1 bus'ı işaretli](../images/intro/rm0090_boundary.png)

<sub>Kaynak: RM0090 Rev 22, Table 1 "STM32F4xx register boundary addresses", s. 65</sub>

- ① RCC (Reset and Clock Control) `0x4002 3800`'den başlar.
- ② GPIOD `0x4002 0C00`'den başlar.
- ③ İkisi de <b>AHB1</b> bus'ına bağlıdır. Bu yüzden GPIOD'nin saatini açan bit `RCC_AHB1ENR`'dedir.

<b>Saat açma register'ı.</b> RCC bölümünde `RCC_AHB1ENR`'yi bulalım:

![RM0090 RCC_AHB1ENR: adres ofseti, reset değeri ve GPIODEN biti işaretli](../images/intro/rm0090_ahb1enr.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.10 "RCC AHB1 peripheral clock enable register (RCC_AHB1ENR)", s. 243</sub>

- ① <b>Address offset: 0x30</b>. Register'ın adresi = RCC'nin taban adresi + ofset = `0x4002 3800 + 0x30` = <b>`0x4002 3830`</b>.
- ② <b>Reset value: 0x0010 0000</b>. Açılışta sadece bit 20 (`CCMDATARAMEN`) 1'dir; `GPIODEN` dahil bütün GPIO saatleri kapalıdır.
- ③ <b>GPIODEN</b> bit 3'tedir ve altında `rw` yazar: okunup yazılabilir. Bu biti 1 yaparsak D portunun saati açılır.

<b>Pin modu register'ı.</b> GPIO bölümünde `GPIOx_MODER`:

![RM0090 GPIOx_MODER: adres ofseti, MODER12 alanı ve 01 = çıkış modu işaretli](../images/intro/rm0090_moder.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.4.1 "GPIO port mode register (GPIOx_MODER)", s. 283</sub>

- ① Ofset `0x00`: register portun taban adresindedir, yani `GPIOD_MODER` = <b>`0x4002 0C00`</b>.
- ② Her pin 2 bit yer kaplar. PD12'nin alanı `MODER12[1:0]`, yani <b>bit 25:24</b>. Genel kural: pin `y`'nin alanı bit `2y+1 : 2y`.
- ③ `01` değeri pini <b>genel amaçlı çıkış</b> yapar. Reset değeri `00` (giriş) olduğu için bu alana `01` yazacağız.

Aynı yöntemle çıkış veri register'ı `GPIOx_ODR`'nin ofsetinin `0x14` olduğunu bulursun (RM0090 8.4.6). Yani `GPIOD_ODR` = `0x4002 0C00 + 0x14` = <b>`0x4002 0C14`</b>; bit 12'si PD12'nin çıkış değeridir.

### <a name="c1-proje-dosyaları"></a>Proje dosyaları

Bölümün kodu: [`code/01_introduction/blink/`](../code/01_introduction/blink/). Dört dosyadan oluşur. Şimdilik `main.c` dışındakileri hazır al; her birini sıfırdan nasıl yazacağını [Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup) anlatıyor.

```
blink/
├── main.c       programın kendisi: saat aç, pini çıkış yap, tersle
├── startup.c    kart açılınca ilk çalışan kod ve vektör tablosu
├── linker.ld    kodun Flash'ta, stack'in RAM'de nereye konacağı
└── Makefile     derleme ve yükleme komutları
```

<b>`main.c`:</b>

```c
#include <stdint.h>

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14u)

#define LED_GREEN     12u              /* LD4 yeşil LED, PD12'ye bağlı (UM1472) */

static void delay(volatile uint32_t count)
{
    while (count--) {
        /* bekle: volatile, derleyicinin döngüyü silmesini engeller */
    }
}

int main(void)
{
    RCC_AHB1ENR |= (1u << 3);                      /* GPIODEN = 1: D portunun saatini aç */

    GPIOD_MODER &= ~(3u << (LED_GREEN * 2));       /* MODER12[1:0] = 00 (temizle) */
    GPIOD_MODER |=  (1u << (LED_GREEN * 2));       /* MODER12[1:0] = 01: genel amaçlı çıkış */

    for (;;) {
        GPIOD_ODR ^= (1u << LED_GREEN);            /* ODR12'yi tersle: LED yan/sön */
        delay(500000);
    }
}
```

Şimdilik satırları şöyle oku:

- `#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830u)`: "`RCC_AHB1ENR` dediğim yer, `0x40023830` adresindeki 32 bitlik değerdir." Bu satırdan sonra register'ı bir değişken gibi okuyup yazabilirsin. Neden böyle yazıldığı [Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri) (işaretçiler) ve [Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)'da (`volatile`) açıklanıyor.
- `|= (1u << 3)`: "Bit 3'ü 1 yap, diğer bitlere dokunma." `1u << 3` sayısı `0b1000`'dir.
- `&= ~(3u << 24)`: "Bit 25 ve 24'ü 0 yap, diğerlerine dokunma." İki adımlı bu temizle-yaz kalıbının adı <b>read-modify-write</b>'tır.
- `^= (1u << 12)`: "Bit 12'yi tersle." 1 ise 0, 0 ise 1 olur.
- `delay()`: İşlemciyi boş bir döngüde döndürerek bekletir. Kaba bir yöntemdir; doğrusunu Bölüm 18'de SysTick ile yapacağız.

Bit işlemleri [Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler)'in konusu. Şimdilik "belgede bit 3 diyorsa koddaki `1u << 3` ona karşılık gelir" demen yeterli.

<b>`startup.c`:</b> İşlemci reset'ten çıkınca `main`'i bilmez. Flash'ın en başındaki <b>vektör tablosuna</b> bakar: ilk 4 byte stack'in başlangıç adresi, sonraki 4 byte ilk çalışacak fonksiyonun (`Reset_Handler`) adresidir.

```c
#include <stdint.h>

extern uint32_t _estack;               /* linker.ld'de tanımlı: RAM'in sonu */
int main(void);

void Reset_Handler(void)
{
    main();
    for (;;) {
        /* main'den dönülürse burada kal */
    }
}

typedef void (*vector_t)(void);

__attribute__((section(".isr_vector"), used))
const vector_t vector_table[] = {
    (vector_t)&_estack,                /* 0: başlangıç SP değeri */
    Reset_Handler,                     /* 1: reset vektörü */
};
```

<b>`linker.ld`:</b> Linker'a belleğin nerede olduğunu ve neyi nereye koyacağını söyler:

```ld
ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 1024K
    SRAM  (rwx) : ORIGIN = 0x20000000, LENGTH = 128K
}

_estack = ORIGIN(SRAM) + LENGTH(SRAM);    /* stack RAM'in sonundan aşağı büyür */

SECTIONS
{
    .isr_vector : { KEEP(*(.isr_vector)) } > FLASH
    .text       : { *(.text*) *(.rodata*) } > FLASH
}
```

Vektör tablosu (`.isr_vector`) Flash'ın en başına (`0x0800 0000`), ardından kod (`.text`) yerleşir. `_estack`, 128 KB'lık ana SRAM'in bittiği adrestir: `0x2000 0000 + 0x2 0000` = `0x2002 0000`.

> [!WARNING]
> Bu en küçük startup kodu, global değişkenlerin ilk değerlerini RAM'e kopyalamaz ve sıfırlanması gerekenleri sıfırlamaz (`.data` ve `.bss`). Bu yüzden bu bölümdeki programlarda <b>global değişken kullanma</b>; sadece fonksiyon içindeki (yerel) değişkenleri ve `const` dizileri kullan. Eksiksiz startup kodunu [Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup)'de yazacağız.

<b>`Makefile`:</b>

```make
PROG    = blink
SRCS    = main.c startup.c

CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size

CFLAGS  = -mcpu=cortex-m4 -mthumb -O0 -g -Wall -Wextra -ffreestanding
LDFLAGS = -nostdlib -T linker.ld -Wl,-Map=$(PROG).map

all: $(PROG).bin

$(PROG).elf: $(SRCS) linker.ld
	$(CC) $(CFLAGS) $(LDFLAGS) $(SRCS) -o $@
	$(SIZE) $@

$(PROG).bin: $(PROG).elf
	$(OBJCOPY) -O binary $< $@

flash: $(PROG).elf
	openocd -f board/stm32f4discovery.cfg -c "program $(PROG).elf verify reset exit"
```

| Bayrak | Anlamı |
|---|---|
| `-mcpu=cortex-m4 -mthumb` | Cortex-M4 için, Thumb komut setinde kod üret (Cortex-M sadece Thumb çalıştırır) |
| `-O0 -g` | Optimizasyon yok, hata ayıklama bilgisi ekle (GDB'de satır satır izlemek için) |
| `-Wall -Wextra` | Uyarıların çoğunu aç |
| `-ffreestanding` | Standart C kütüphanesi ve işletim sistemi yok; `main` özel muamele görmez |
| `-nostdlib` | Standart kütüphaneyi ve hazır startup dosyalarını bağlama; her şey bizim |
| `-T linker.ld` | Bizim linker script'imizi kullan |
| `-Wl,-Map=blink.map` | Neyin nereye yerleştiğini gösteren map dosyasını üret (Bölüm 13) |

---

## <a name="c1-18-derle-yükle-çalıştır"></a>1.8 Derle, Yükle, Çalıştır

### <a name="c1-adım-1--derlemek"></a>Adım 1 — Derlemek

![make ile blink programının derlenmesi ve boyutu](../images/intro/02_make.png)

```bash
cd ~/Embedded_System/code/01_introduction/blink
make
```

`size` çıktısı programın 132 byte olduğunu söylüyor: `text` sütunu Flash'a yazılacak kod ve sabitler, `data` ve `bss` RAM'de yer kaplayan değişkenlerdir. Bizim programımızda global değişken olmadığı için ikisi de 0. (Karşılaştırma için: HAL ile üretilen boş bir STM32CubeIDE projesi birkaç KB tutar.)

### <a name="c1-adım-2--karta-yüklemek"></a>Adım 2 — Karta yüklemek

Kartı Mini-USB kablosuyla bilgisayara bağla. LD2 (PWR) kırmızı yanmalı.

![make flash ile programın OpenOCD üzerinden karta yüklenmesi](../images/intro/03_flash.png)

```bash
make flash
```

Bu komut OpenOCD'yi çalıştırır. OpenOCD:

1. `board/stm32f4discovery.cfg` dosyasından kartın ST-LINK üzerinden SWD ile bağlandığını öğrenir.
2. Yongayı durdurur (`halted due to debug-request`). Durduğu anda `pc` (program sayacı) `Reset_Handler`'ın adresini, `msp` (stack işaretçisi) `_estack`'in değerini gösterir: bunlar vektör tablosundan okunan değerlerdir.
3. Yonganın kimliğini okur (`device id = 0x101F6413`: STM32F40x/41x ailesi; ayrıntısı [Bölüm 3](#c3-bölüm-3--datasheet-ve-reference-manual-okumak)'te) ve programı Flash'a yazar.
4. Yazılanı geri okuyup karşılaştırır (`Verified OK`) ve yongayı resetler.

Reset'ten sonra <b>yeşil LED yanıp sönmeye başlar.</b>

> [!NOTE]
> LED yaklaşık 0,25 saniyede bir durum değiştirir. Hesap kabaca şöyle: reset sonrası işlemci 16 MHz HSI saatiyle çalışır; `delay` döngüsünün her turu yaklaşık 8 saat çevrimi sürer; 500 000 × 8 / 16 000 000 ≈ 0,25 s. Bu sadece bir tahmindir: optimizasyon seviyesini değiştirirsen süre de değişir. Kesin zamanlama Bölüm 18'in konusu.

### <a name="c1-adım-3--binarynin-içine-bakmak"></a>Adım 3 — Binary'nin içine bakmak

Karta yazılan `blink.bin` dosyasının ilk 16 byte'ına bakalım:

![blink.bin'in ilk 16 byte'ı: vektör tablosundaki SP ve Reset_Handler adresleri](../images/intro/04_vector_table.png)

```bash
xxd -l 16 blink.bin
arm-none-eabi-nm -n blink.elf
```

- İlk 4 byte `00 00 02 20`. Cortex-M <b>little-endian</b>'dır: en düşük anlamlı byte önce gelir. Ters çevirince `0x2002 0000` = `_estack`. İşlemci açılınca stack işaretçisine (SP) bu değeri yükler.
- Sonraki 4 byte `79 00 00 08` → `0x0800 0079`. `nm` çıktısında `Reset_Handler` `0x0800 0078`'de. Aradaki 1 fark bir hata değildir: adresin en düşük biti, fonksiyonun <b>Thumb</b> komut setinde olduğunu işlemciye söyler. Cortex-M sadece Thumb çalıştırdığı için bu bit her zaman 1 olmalıdır ([Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup) ve [Bölüm 11](#c11-bölüm-11--arm-cortex-m4-mimarisi)).

### <a name="c1-cden-makine-koduna"></a>C'den makine koduna

`main`'in ilk satırı olan `RCC_AHB1ENR |= (1u << 3);` işlemcide hangi komutlara dönüştü?

![objdump çıktısı: RCC_AHB1ENR |= (1 << 3) satırının oku-değiştir-yaz komutları](../images/intro/05_objdump_main.png)

```bash
arm-none-eabi-objdump -d blink.elf | grep -A7 '<main>:'
```

Tek satırlık C kodu üç adımlı bir işlemdir: register'ı <b>oku</b> (`ldr`), bit 3'ü <b>değiştir</b> (`orr #8`), sonucu geri <b>yaz</b> (`str`). Bu read-modify-write dizisinin arasına bir kesme girerse ne olacağı, [Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler) ve 18'de önemli bir mülakat konusu olarak karşına çıkacak.

---

## <a name="c1-19-bu-programda-neler-var"></a>1.9 Bu Programda Neler Var?

40 satırlık bu program, kitabın neredeyse bütün temel konularına dokunuyor. Hangi satırın hangi bölümde ayrıntılandığı:

| Programdaki yer | Konu | Bölüm |
|---|---|---|
| `Makefile`, `linker.ld`, `startup.c`, vektör tablosu | Proje dosyaları: make, CMake, linker script, startup | [2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup) |
| Adresleri ve bit numaralarını bulmak | Datasheet ve reference manual okumak | [3](#c3-bölüm-3--datasheet-ve-reference-manual-okumak) |
| `uint32_t`, `0x40023830u` | Veri tipleri, onaltılık sayılar | [4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim) |
| <code>&#124;=</code>, `&= ~`, `^=`, `<<` | Bit işlemleri | [5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler) |
| `volatile` | Derleyici optimizasyonu ve donanım register'ları | [6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek) |
| `*(volatile uint32_t *)0x...` | İşaretçiyle adrese erişim | [7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri) |
| `#define` | Önişlemci ve makrolar | [10](#c10-bölüm-10--önişlemci-makrolar-ve-inline-fonksiyonlar) |
| `-mthumb`, Thumb biti, `ldr`/`orr`/`str` | Cortex-M4 mimarisi ve komut seti | [11](#c11-bölüm-11--arm-cortex-m4-mimarisi) |
| `-c`, `objcopy`, `size`, `nm`, `objdump`; `0x0800 0000`, `0x4002 xxxx` | Derleme süreci ve bellek haritası | 12 |
| `RCC_AHB1ENR`, 16 MHz HSI | Saat ağacı | 14 |
| `GPIOD_MODER`, `GPIOD_ODR` | GPIO | 15 |
| `delay()` | SysTick ve zamanlayıcılar | 18, 19 |
| `make flash`, OpenOCD | Hata ayıklama altyapısı | 35 |

---

## <a name="c1-110-özet"></a>1.10 Özet

- Gömülü sistem, büyük bir cihazın içinde belirli bir işi yapan bilgisayardır; kısıtlı bellek, güç ve <b>zamanında</b> cevap verme zorunluluğu onu masaüstünden ayırır.
- MCU işlemciyi, Flash'ı, RAM'i ve çevre birimlerini tek yongada toplar; MPU dışarıdan RAM ve depolama ister, genellikle Linux çalıştırır.
- Arm çekirdeği tasarlar, ST yongayı üretir. Çekirdeği programming manual, çevre birimlerini reference manual anlatır.
- `STM32F407VGT6`: STM32 ailesi, genel amaçlı, 407 alt ailesi, 100 pin, 1 MB Flash, LQFP, –40…85 °C.
- Kartta ST-LINK/V2-A programlayıcı, 4 kullanıcı LED'i (PD12–PD15, aktif yüksek), kullanıcı butonu (PA0) var. Kart revizyonuna göre sensörler değişebilir.
- Bir çevre birimini kullanmak için: <b>saatini aç → yapılandır → kullan</b>. Adresler = taban adresi + ofset; ikisi de reference manual'da.
- `arm-none-eabi-gcc` ile derlenen program `make flash` ile OpenOCD üzerinden yüklenir. Binary'nin ilk iki kelimesi başlangıç SP'si ve `Reset_Handler` adresidir (+1 Thumb biti).

| Akılda kalsın | Değer |
|---|---|
| Flash başlangıcı | `0x0800 0000` |
| SRAM başlangıcı | `0x2000 0000` |
| `RCC_AHB1ENR` | `0x4002 3830`, `GPIODEN` = bit 3 |
| `GPIOD_MODER` | `0x4002 0C00`, pin y → bit `2y+1:2y`, `01` = çıkış |
| `GPIOD_ODR` | `0x4002 0C14`, pin y → bit y |
| Reset sonrası saat | HSI, 16 MHz |

---

## <a name="c1-111-karşılaşılabilecek-problemler"></a>1.11 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| `arm-none-eabi-gcc: command not found` | Toolchain `PATH`'te değil | `~/.bashrc`'deki `export PATH=...` satırını kontrol et, `source ~/.bashrc` çalıştır |
| `arm-none-eabi-gdb: error while loading shared libraries: libncursesw.so.5` | Arm'ın GDB'si eski bir ncurses kütüphanesi istiyor | `sudo apt install libncursesw5` (yeni Ubuntu'larda paket yoksa `gdb-multiarch` kullan) |
| `Error: open failed` / `LIBUSB_ERROR_ACCESS` | ST-LINK'e erişim izni yok | Kartı çıkarıp tak; olmazsa `sudo udevadm control --reload-rules`. Windows'ta ST-LINK sürücüsünü kur. |
| `Error: init mode failed (unable to connect to the target)` | Yonga uyku modunda, SWD pinleri başka işe ayarlanmış veya kablo sorunlu | Reset (B2) butonuna basılı tutarken komutu çalıştır, buton bırak; başka bir USB kablosu dene |
| Program yüklendi ama LED yanmıyor | GPIOD'nin saati açılmamış veya yanlış MODER alanına yazılmış | <code>RCC_AHB1ENR &#124;= (1u &lt;&lt; 3)</code> satırını ve `LED_GREEN * 2` kaydırmasını kontrol et ([Lab 1.3](#c1-114-uygulamalı-lab-ve-kodlama-soruları)) |
| LED sürekli yanık veya sönük kalıyor | `delay` döngüsü optimizasyonla silinmiş (`volatile` unutulmuş) | `delay`'in parametresinin `volatile` olduğundan emin ol; `-O0` ile derle |
| Global bir değişkenin değeri saçma | En küçük startup `.data`'yı kopyalamıyor, `.bss`'i sıfırlamıyor | Bu bölümde global değişken kullanma; [Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup)'deki proje şablonunu kullan |

---

## <a name="c1-112-mini-proje"></a>1.12 Mini Proje

### <a name="c1-gereksinim"></a>Gereksinim

Kartın dört kullanıcı LED'i bir çember üzerinde durur. Işığın bu çember üzerinde saat yönünde dönmesini sağla: her an sadece bir LED yanık olsun, yaklaşık 150 ms sonra bir sonrakine geçsin.

### <a name="c1-tasarım"></a>Tasarım

LED'lerin kart üzerindeki yerleri (UM1472 Figure 3) ve pinleri:

```
              LD3 turuncu (PD13)
                     ●
  LD4 yeşil (PD12) ●   ● LD5 kırmızı (PD14)
                     ●
              LD6 mavi (PD15)
```

Saat yönündeki sıra: PD12 → PD13 → PD14 → PD15. Dört pinin hepsini çıkış yapmak için `MODER15`…`MODER12` alanlarına, yani bit 31:24'e `01 01 01 01` yazmak gerekiyor:

| Alan | MODER15 | MODER14 | MODER13 | MODER12 |
|---|---|---|---|---|
| Bitler | 31:30 | 29:28 | 27:26 | 25:24 |
| Değer | 01 | 01 | 01 | 01 |

Bit 31:24 = `0101 0101` = `0x55` → register'da `0x5500 0000`. Temizleme maskesi: bit 31:24'ün hepsi 1 = `0xFF00 0000`.

Her adımda dört LED bitini söndürüp sıradakini yakmak için:
`ODR = (ODR & ~LED_MASK) | (1 << pin)`. `LED_MASK` = bit 15:12 = `0xF << 12` = `0xF000`. Bu şekilde D portunun diğer pinlerine dokunulmaz.

### <a name="c1-kod"></a>Kod

Bölümün kodu: [`code/01_introduction/chaser/main.c`](../code/01_introduction/chaser/main.c).

```c
#define LED_MASK      (0xFu << 12)     /* ODR bit 15:12 = PD15..PD12 */
#define STEP_DELAY    300000u

static const uint32_t led_order[] = { 12u, 13u, 14u, 15u };   /* saat yönü */

int main(void)
{
    RCC_AHB1ENR |= (1u << 3);              /* GPIODEN: D portunun saati */

    /* MODER15..MODER12 = bit 31:24. Hepsini temizle, sonra her birine 01 yaz. */
    GPIOD_MODER &= ~0xFF000000u;
    GPIOD_MODER |=  0x55000000u;           /* 0b01010101 << 24 */

    for (;;) {
        for (uint32_t i = 0; i < 4u; i++) {
            /* Sadece LED bitlerini değiştir: önce dördünü söndür, sıradakini yak */
            GPIOD_ODR = (GPIOD_ODR & ~LED_MASK) | (1u << led_order[i]);
            delay(STEP_DELAY);
        }
    }
}
```

`led_order` dizisi `const` olduğu için RAM'e değil Flash'a yerleşir (linker script'teki `.rodata`); bu yüzden en küçük startup koduyla da çalışır.

### <a name="c1-test"></a>Test

```bash
cd ~/Embedded_System/code/01_introduction/chaser
make flash
```

Işık yeşil → turuncu → kırmızı → mavi sırasıyla dönmeli. `STEP_DELAY`'i yarıya indirip hızın iki katına çıktığını gözle. <b>Genişletme:</b> Yönü her tam turda tersine çevir.

---

## <a name="c1-113-teorik-değerlendirme-soruları"></a>1.13 Teorik Değerlendirme Soruları

1. Gömülü sistemi genel amaçlı bilgisayardan ayıran dört özelliği yaz.
2. Katı (hard) ve yumuşak (soft) gerçek zamana birer örnek ver. Ortalama cevap süresi 1 µs olan ama ara sıra 50 ms takılan bir sistem katı gerçek zamanlı olabilir mi?
3. MCU ile MPU arasındaki üç farkı yaz. Bir MCU'da neden genellikle MMU bulunmaz?
4. `STM32F407VGT6` ile `STM32F405RGT6` arasındaki farklar nelerdir? (İpucu: [1.4](#c1-14-stm32-parça-numarasını-çözmek)'teki tablo.)
5. Cortex-M4'ü Cortex-M3'ten ayıran iki özellik nedir? Kartımızdaki çekirdeğin adındaki "F" ne anlama gelir?
6. Bir çevre biriminin register adresi nasıl hesaplanır? `GPIOD_ODR`'nin adresini hesapla.
7. `RCC_AHB1ENR`'nin reset değeri `0x0010 0000` ise açılışta GPIOD'nin saati açık mıdır? Neden?
8. PD9'un `MODER` alanı hangi bitlerdedir? Bu pini çıkış yapmak için o alana ne yazmalısın?
9. `arm-none-eabi` önekindeki her parça ne anlama gelir?
10. Vektör tablosunun ilk iki girişi nedir? `Reset_Handler`'ın adresi `0x0800 0078` iken tabloda neden `0x0800 0079` yazar?
11. Kartın şematiğine göre LD4 aktif yüksek mi aktif düşük müdür? Bunu nereden anlarsın?

### <a name="c1-cevap-anahtarı"></a>Cevap Anahtarı

1. Belirli bir işe adanmıştır; bellek, işlem gücü ve güç kısıtlıdır; zaman kısıtlarına uymak zorundadır (gerçek zaman); yüksek güvenilirlik beklenir ve donanıma doğrudan erişir (sürücüyü programcı yazar).
2. Katı: hava yastığı, ABS, uçuş kontrolü. Yumuşak: video oynatma, kullanıcı arayüzü. Hayır: katı gerçek zamanda önemli olan ortalama değil <b>en kötü durum</b> (worst case) süresidir; 50 ms'lik takılma sınırı aşıyorsa sistem katı gerçek zamanlı değildir.
3. MCU'da Flash, RAM ve çevre birimleri yonganın içindedir, MPU'da RAM ve depolama dışarıdadır; MCU düşük saat ve güçte çalışır, MPU yüksek; MCU genellikle bare-metal/RTOS, MPU Linux çalıştırır. MMU, sanal bellek ve süreç izolasyonu için gerekir; MCU yazılımı tek bir adres uzayında çalıştığı ve MMU maliyet, güç ve gecikme getirdiği için bulunmaz (yerine isteğe bağlı MPU vardır).
4. `407` Ethernet ve kamera arayüzü içerir, `405` içermez. `V` 100 pin, `R` 64 pin. Flash (`G` = 1 MB), paket (`T` = LQFP) ve sıcaklık (`6`) aynı.
5. DSP komutları (SIMD, tek çevrimde çarp-topla) ve isteğe bağlı tek hassasiyetli FPU. "F", FPU'nun bulunduğunu gösterir.
6. Adres = çevre biriminin taban adresi + register'ın ofseti. `GPIOD_ODR` = `0x4002 0C00 + 0x14` = `0x4002 0C14`.
7. Hayır. `0x0010 0000` sadece bit 20'nin 1 olduğunu gösterir; `GPIODEN` bit 3'tür ve 0'dır.
8. Pin 9 → bit `2×9+1 : 2×9` = bit 19:18. Önce alanı temizleyip `01` yazmalısın: `MODER &= ~(3u << 18); MODER |= (1u << 18);`.
9. `arm`: hedef mimari; `none`: üretici/işletim sistemi yok; `eabi`: Arm'ın Embedded Application Binary Interface'i. İşletim sistemsiz ARM hedefi için derleyici.
10. İlk giriş başlangıç stack işaretçisi (MSP), ikincisi reset vektörü (`Reset_Handler`'ın adresi). En düşük bit 1 (Thumb biti) işlemciye fonksiyonun Thumb kodu olduğunu söyler; Cortex-M sadece Thumb çalıştırdığı için bu bit 1 olmak zorundadır.
11. Aktif yüksek. Şematikte PD12 → direnç → LED anodu → LED katodu → GND yolu var; pin 1 olunca LED'den akım geçer.

---

## <a name="c1-114-uygulamalı-lab-ve-kodlama-soruları"></a>1.14 Uygulamalı Lab ve Kodlama Soruları

Çözümler: [`code/01_introduction/lab/`](../code/01_introduction/lab/). Hepsi `blink`'in `startup.c` ve `linker.ld` dosyalarını kullanır; `make` hepsini derler, `make flash P=lab1_red` birini yükler.

<b>Lab 1.1 — Kırmızı LED.</b> `blink` programını, yeşil yerine kırmızı LED'i (LD5) yakıp söndürecek şekilde değiştir. Hangi iki sayı değişti? (Çözüm: `lab1_red.c`)

<b>Lab 1.2 — Dönüşümlü iki LED.</b> Yeşil ve kırmızı LED, biri yanarken diğeri sönük olacak şekilde dönüşümlü yansın. Bunu tek bir `^=` işlemiyle yapmanın yolunu bul. (Çözüm: `lab2_alternate.c`)

<b>Lab 1.3 — Hata bul.</b> Aşağıdaki program turuncu LED'i yakıp söndürmek için yazıldı ama kartta hiçbir LED yanmıyor. Üç hatayı bul.

```c
#define LED_ORANGE    13u

int main(void)
{
    GPIOD_MODER = (1u << LED_ORANGE);

    for (;;) {
        GPIOD_ODR ^= (1u << LED_ORANGE);
        delay(500000);
    }
}
```

<b>Çözüm:</b>

1. GPIOD'nin saati açılmamış. Saati kapalı bir çevre biriminin register'larına yazılanlar etkisiz kalır.
2. `MODER`'de her pin 2 bit kaplar: PD13'ün alanı bit 27:26'dır. `1u << 13` yanlış alana (PD6'nın alanının üst bitine) yazar. Doğrusu `1u << (13 * 2)`.
3. `=` ile yazmak D portundaki diğer 15 pinin modunu da sıfırlar. Bu örnekte tesadüfen zararsız (D portunun reset değeri zaten 0), ama aynı hatayı A portunda yaparsan `PA13`/`PA14`'ün alternate function modu silinir; bunlar SWD pinleri olduğu için <b>debugger'ın karta bağlantısı kopar</b>. Her zaman read-modify-write kullan.

Düzeltilmiş hali: `lab3_fixed.c`.


<b>Lab 1.4 — Butonla LED.</b> Kullanıcı butonu (B1) basılıyken mavi LED (LD6) yansın, bırakılınca sönsün. Gerekenleri belgelerden kendin bul:

- Buton hangi pine bağlı? Basılıyken pin 1 mi okunur, 0 mı? (UM1472 7.6 ve şematik sayfa 4)
- A portunun taban adresi nedir? (RM0090 Table 1)
- Bir pinin <b>giriş</b> değerini hangi register verir, ofseti nedir? (RM0090 8.4.5 `GPIOx_IDR`)
- A portunun saati `RCC_AHB1ENR`'nin hangi bitinde?
- PA0'ı giriş yapmak için bir şey yapman gerekiyor mu? (`GPIOA_MODER`'in reset değerine bak.)

![MB997 şematiği: kullanıcı butonu B1, PA0 ve 220 kΩ aşağı çekme direnci](../images/intro/mb997_button.png)

<sub>Kaynak: MB997 E-01 şematiği (STM32F407G-DISC1), sayfa 4 "Peripherals"</sub>

<b>Çözüm:</b>

Buton basılınca PA0'ı VDD'ye bağlar; bırakılınca R39 (220 kΩ) pini toprağa çeker. Yani basılıyken <b>1</b> okunur. A portu `0x4002 0000`'da, `GPIOx_IDR` ofseti `0x10` → `GPIOA_IDR` = `0x4002 0010`. `GPIOAEN` = bit 0. `GPIOA_MODER`'in reset değeri `0xA800 0000`: `MODER0` = `00` (giriş), dokunmaya gerek yok.

```c
#define GPIOA_IDR     (*(volatile uint32_t *)0x40020010u)

RCC_AHB1ENR |= (1u << 0) | (1u << 3);          /* GPIOAEN ve GPIODEN */
GPIOD_MODER &= ~(3u << (15 * 2));
GPIOD_MODER |=  (1u << (15 * 2));              /* PD15 çıkış */

for (;;) {
    if (GPIOA_IDR & (1u << 0)) {               /* IDR0 = 1: basılı */
        GPIOD_ODR |= (1u << 15);
    } else {
        GPIOD_ODR &= ~(1u << 15);
    }
}
```

Tam kod: `lab4_button.c`.


<b>Lab 1.5 — Bellek kullanımı.</b> `blink` ve `chaser` programlarını derle, `arm-none-eabi-size` çıktılarını karşılaştır. `chaser` neden daha büyük? `led_order` dizisi hangi sütunda sayıldı? (`const` olmasaydı ne değişirdi?)

<b>Çözüm:</b>

`chaser` 184 byte, `blink` 132 byte: iç içe döngü, maske işlemi ve 16 byte'lık `led_order` dizisi fazladan yer tutar. `const` dizi `.rodata`'ya gider ve linker script onu `.text` ile birlikte Flash'a koyduğu için `text` sütununda sayılır. `const` olmasaydı dizi `.data`'ya giderdi: ilk değerleri Flash'ta saklanır, çalışırken RAM'e kopyalanması gerekirdi; en küçük startup bunu yapmadığı için dizi RAM'de rastgele değerlerle dururdu.


---

## <a name="c1-115-mülakat-soruları-ve-cevapları"></a>1.15 Mülakat Soruları ve Cevapları

<b>S1. Gömülü sistem nedir? Genel amaçlı bir bilgisayardan farkı nedir?</b>

<b>İdeal cevap:</b> Daha büyük bir sistemin parçası olarak belirli bir işi yapan, kaynakları (bellek, işlem gücü, enerji) kısıtlı, çoğunlukla gerçek zaman gereksinimi olan bilgisayar sistemidir. Genel amaçlı bilgisayar kullanıcının istediği programları çalıştırır; gömülü sistem tasarlandığı işi yapar. Gömülü sistemde donanıma doğrudan erişilir, güvenilirlik ve öngörülebilirlik performanstan daha önemlidir, hatanın sonucu fiziksel dünyada ortaya çıkar.

<b>Sık yapılan hata:</b> "Küçük bilgisayar" demekle yetinmek. Mülakatçı kısıtları (bellek, güç, zaman) ve gerçek zaman kavramını duymak ister.

---

<b>S2. Mikrodenetleyici ile mikroişlemci arasındaki fark nedir? Bir projede hangisini seçeceğine nasıl karar verirsin?</b>

<b>İdeal cevap:</b> MCU; CPU, Flash, RAM ve çevre birimlerini tek yongada toplar, düşük güçlü ve ucuzdur, açılışı anlıktır, zamanlaması öngörülebilirdir. MPU sadece işlemciyi içerir, dışarıdan RAM ve depolama ister, MMU sayesinde Linux gibi işletim sistemleri çalıştırır. Seçim gereksinime bağlıdır: ağ yığını, dosya sistemi, ekran arayüzü, yüksek işlem gücü gerekiyorsa MPU + Linux; düşük güç, düşük maliyet, katı zamanlama, anlık açılış gerekiyorsa MCU. Birçok üründe ikisi birlikte kullanılır: Linux çalıştıran MPU kullanıcı arayüzünü ve ağı yönetir, MCU motor kontrolü gibi zaman kritik işleri yapar.

<b>Mülakatçı neyi ölçüyor?</b> Teknik bilgiyi bir mühendislik kararına çevirebilmeni. "Duruma göre değişir" deyip kriterleri sıralamak iyi bir cevaptır.

---

<b>S3. Bare-metal, RTOS ve gömülü Linux arasında nasıl seçim yaparsın?</b>

<b>İdeal cevap:</b>
- <b>Bare-metal (süper döngü + kesmeler):</b> Tek veya birkaç basit iş, en düşük gecikme, en küçük bellek. Yazılım büyüdükçe zamanlama ilişkileri yönetilemez hale gelir.
- <b>RTOS:</b> Farklı periyotlarda ve önceliklerde çalışması gereken birçok iş varsa. Öngörülebilir zamanlama, görevler arası iletişim (kuyruk, semafor) sağlar; bedeli birkaç KB bellek ve bağlam değiştirme süresidir.
- <b>Gömülü Linux:</b> Ağ, dosya sistemi, USB yığınları, grafik arayüz, hazır yazılım ekosistemi gerekiyorsa. Saniyelerce süren açılış, yüksek güç ve daha az öngörülebilir zamanlama kabul edilir.

<b>Sık yapılan hata:</b> RTOS'u "daha hızlı" sanmak. RTOS bir işi daha hızlı yapmaz; işlerin <b>zamanında</b> yapılmasını yönetilebilir kılar.

---

<b>S4. Harvard ve von Neumann mimarisi nedir? Cortex-M4 hangisidir?</b>

<b>İdeal cevap:</b> Von Neumann mimarisinde komutlar ve veri aynı bus üzerinden taşınır; aynı anda komut çekip veri okuyamazsın. Harvard mimarisinde komut ve veri için ayrı bus'lar vardır; ikisi paralel yapılabilir. Cortex-M3/M4 <b>Harvard bus mimarisine</b> sahiptir (komut için I-Code, veri için D-Code ve System bus), ama adres uzayı tektir: kod ve veri aynı 4 GB'lık haritada durur. Bu yüzden "değiştirilmiş (modified) Harvard" denir. Cortex-M0/M0+ ise von Neumann'dır (tek bus).

<b>Mülakatçı neyi ölçüyor?</b> Mimari terimleri ezberden değil, pratik sonucuyla (paralel komut ve veri erişimi) bilip bilmediğini.

---

<b>S5. Katı ve yumuşak gerçek zaman arasındaki fark nedir? Gerçek zamanlı sistem "hızlı sistem" midir?</b>

<b>İdeal cevap:</b> Katı gerçek zamanda zaman sınırının bir kez bile aşılması sistem hatasıdır (hava yastığı, fren). Yumuşak gerçek zamanda aşım kaliteyi düşürür ama sistem çalışmaya devam eder (video, ses akışı). Gerçek zamanlı olmak hızlı olmak değil, <b>öngörülebilir</b> olmaktır: önemli olan ortalama değil en kötü durum cevap süresidir (WCET, worst-case execution time).

---

<b>S6. Cortex-M0, M3, M4 ve M7 arasındaki farkları anlat.</b>

<b>İdeal cevap:</b> M0/M0+ (Armv6-M): en küçük komut seti, donanım bölme yok, en düşük güç ve maliyet. M3 (Armv7-M): Thumb-2 komut setinin tamamı, donanım bölme, bit-banding, daha gelişmiş kesme yönetimi. M4 (Armv7E-M): M3 + DSP komutları (SIMD, MAC) + isteğe bağlı tek hassasiyetli FPU; sinyal işleme ve motor kontrolü için. M7: 6 aşamalı süperskalar pipeline, komut ve veri önbelleği, TCM bellek, isteğe bağlı çift hassasiyetli FPU; en yüksek performans, ama önbellek yüzünden DMA ile çalışırken önbellek tutarlılığına dikkat etmek gerekir.

<b>Sık yapılan hata:</b> M7'nin önbelleğinin getirdiği DMA tutarlılık sorununu (Bölüm 28) bilmemek. Bunu eklemek seni öne çıkarır.

---

<b>S7. (Canlı kodlama) Elinde şu bilgiler var: GPIOD saati `RCC_AHB1ENR`'nin (adres `0x4002 3830`) bit 3'ünde. `GPIOD_MODER` `0x4002 0C00`'de, `GPIOD_ODR` `0x4002 0C14`'te. PD12'yi çıkış yapıp 1'e çeken kodu yaz. HAL kullanma.</b>

<b>İdeal cevap:</b>

```c
#include <stdint.h>

#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define GPIOD_MODER   (*(volatile uint32_t *)0x40020C00u)
#define GPIOD_ODR     (*(volatile uint32_t *)0x40020C14u)

void led_on(void)
{
    RCC_AHB1ENR |= (1u << 3);              /* 1. saat */
    GPIOD_MODER &= ~(3u << 24);            /* 2. MODER12 = 00 */
    GPIOD_MODER |=  (1u << 24);            /*    MODER12 = 01 (çıkış) */
    GPIOD_ODR   |=  (1u << 12);            /* 3. PD12 = 1 */
}
```

Konuşarak yaz: "Önce saati açıyorum, çünkü STM32'de çevre birimleri saatsiz başlar. MODER'de her pin 2 bit kaplar, PD12'nin alanı bit 25:24; önce temizliyorum ki önceki değer ne olursa olsun sonuç `01` olsun. Register'lara `volatile` ile erişiyorum ki derleyici bu yazmaları optimize edip silmesin."

<b>Sık yapılan hatalar:</b>
- Saati açmayı unutmak (en sık hata; mülakatçı özellikle bunu bekler).
- `MODER`'de pin başına 2 bit olduğunu unutup `1u << 12` yazmak.
- `=` ile yazıp diğer pinlerin ayarlarını silmek.
- `volatile`'ı unutmak.
- `1 << 31` gibi işaretli kaydırma (tanımsız davranış; `1u` kullan, [Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler)).

<b>Ek puan:</b> "ODR yerine BSRR kullanırsam yazma atomik olur, kesme araya girse bile başka pinleri bozmam" demek (Bölüm 15).

---

<b>S8. Kart açıldığında ilk çalışan kod nedir?</b>

<b>İdeal cevap (kısa):</b> Cortex-M reset'ten çıkınca vektör tablosunun ilk kelimesini MSP'ye, ikinci kelimesini PC'ye yükler; yani ilk çalışan kod <b>reset handler</b>'dır, `main` değil. Reset handler `.data`'yı Flash'tan RAM'e kopyalar, `.bss`'i sıfırlar, saat gibi sistem ayarlarını yapar (`SystemInit`), C kütüphanesini başlatır ve `main`'i çağırır. (STM32'de vektör tablosunun hangi bellekte aranacağını BOOT0/BOOT1 pinleri belirler.) Uzun cevap [Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup)'de.

<b>Sık yapılan hata:</b> "`main` çalışır" demek.

---

<b>S9. Cross-compile nedir, neden gereklidir?</b>

<b>İdeal cevap:</b> Bir mimaride (x86 PC) çalışan derleyiciyle başka bir mimari (ARM) için kod üretmektir. Gerekir, çünkü hedef sistem derleyiciyi çalıştıracak kaynaklara (bellek, depolama, işletim sistemi) sahip değildir ve geliştirme bilgisayarında derlemek çok daha hızlıdır. Araç zincirinin önekinden hedef anlaşılır: `arm-none-eabi-` işletim sistemsiz ARM, `arm-linux-gnueabihf-` Linux çalışan ARM (donanım FPU'lu) içindir.

---

<b>S10. Neden HAL kullanmadan register seviyesinde kod yazmayı öğrenmeliyiz? Gerçek projede HAL kullanır mısın?</b>

<b>İdeal cevap:</b> Register seviyesini bilmek, HAL'in ne yaptığını anlamayı, HAL'deki hataları ve performans sorunlarını teşhis etmeyi, HAL'in desteklemediği özellikleri kullanmayı ve başka bir üreticinin yongasına hızlıca geçmeyi sağlar. Gerçek projede karar duruma bağlıdır: HAL geliştirme süresini kısaltır ve taşınabilirlik sağlar; ama boyut, hız veya sertifikasyon (ör. savunma, otomotiv) gereksinimleri varsa register seviyesi veya LL (low-layer) sürücüler tercih edilir. Çoğu projede ikisi birlikte kullanılır: genel işler HAL ile, kritik yollar register seviyesinde.

<b>Mülakatçı neyi ölçüyor?</b> Dogmatik olmadığını, araç seçimini gereksinime göre yaptığını.

---

## <a name="c1-116-kaynakça"></a>1.16 Kaynakça

<b>Üretici belgeleri</b>

- STMicroelectronics, <i>UM1472: Discovery kit with STM32F407VG MCU</i>, Rev 9. Bölüm 6 (Quick start), 7.1 (Hardware layout), 7.5–7.6 (LED'ler ve butonlar), 8.3 (Board revision history).
- STMicroelectronics, <i>DS8626: STM32F405xx/STM32F407xx Datasheet</i>, Rev 12. Bölüm 2 (Description), Bölüm 8 (Ordering information).
- STMicroelectronics, <i>RM0090: STM32F405/415, STM32F407/417, STM32F427/437 and STM32F429/439 Reference Manual</i>, Rev 22. Bölüm 1.1 (register kısaltmaları), 2.3 (Table 1, bellek haritası), 7.3.10 (`RCC_AHB1ENR`), 8.4 (GPIO register'ları).
- STMicroelectronics, <i>MB997 (STM32F407G-DISC1) şematiği</i>, revizyon E-01.
- Arm, <i>Cortex-M4 Devices Generic User Guide</i> (DUI 0553).
- Arm, [Arm GNU Toolchain](https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads) indirme ve sürüm notları.
- [OpenOCD User's Guide](https://openocd.org/doc/html/index.html): `program` komutu, `board/stm32f4discovery.cfg`.

<b>Kitaplar</b>

- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı, Newnes, 2014. Bölüm 1–2: Cortex-M ailesine giriş.
- Elecia White, <i>Making Embedded Systems</i>, 2. baskı, O'Reilly, 2024. Bölüm 1: gömülü sistemlere giriş.
- Carmine Noviello, <i>Mastering STM32</i>, 2. baskı, Leanpub, 2022. Bölüm 1–2: STM32 ailesi ve araçlar.
- Israel Gbati, <i>Bare-Metal Embedded C Programming</i>, Packt, 2024. Bölüm 1–2: register seviyesinde ilk program.

<b>Çevrim içi</b>

- [Embedded Artistry](https://embeddedartistry.com/): gömülü yazılım makaleleri ve terimler sözlüğü
- [Interrupt (Memfault) blogu](https://interrupt.memfault.com/): "Zero to main()" yazı dizisi (Bölüm 13 ile birlikte okunmalı)
- [Arm Developer: Cortex-M karşılaştırma tablosu](https://developer.arm.com/Processors)


<div class="page-break"></div>

# <a name="c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup"></a>Bölüm 2 — Proje Dosyaları: make, CMake, Linker Script ve Startup

> <b>Bu bölümde:</b>
> - Bir gömülü projenin hangi dosyalardan oluştuğunu ve her birinin ne işe yaradığını öğreneceksin.
> - `make`'in ne olduğunu öğrenecek, bir Makefile'ı en basit hâlinden gerçek projede kullanılacak hâline kadar adım adım yazacaksın.
> - Aynı projeyi CMake ile derleyeceksin.
> - `linker.ld` ile kodu Flash'a, değişkenleri RAM'e yerleştirecek; `startup.c` ile reset'ten `main`'e kadar olanları kendin yazacaksın.
> - Bölümün sonunda her yeni projede kopyalayıp kullanacağın bir proje şablonun olacak.
>
> <b>Ön koşul:</b> [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı) — blink programını derleyip karta yüklemiş olmak.

---

## <a name="c2-21-bir-proje-hangi-dosyalardan-oluşur"></a>2.1 Bir Proje Hangi Dosyalardan Oluşur?

[Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'deki blink projesi dört dosyadan oluşuyordu. Bilgisayarda çalışan bir C programında bunlardan sadece `main.c` olur; diğerlerini derleyici ve işletim sistemi senin yerine halleder. Mikrodenetleyicide işletim sistemi yok, bu yüzden hepsini sen yazarsın:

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

## <a name="c2-22-elle-derlemek"></a>2.2 Elle Derlemek

Bu bölümün ilk örneği [`code/02_build_system/steps/`](../code/02_build_system/steps/) klasöründe. Bölüm 1'deki blink'in LED işlerini ayrı bir dosyaya (`led.c`, `led.h`) taşıdık; böylece birden fazla kaynak dosya var. `startup.c` ve `linker.ld`'yi şimdilik hazır al, [2.6](#c2-26-linkerld-neyi-nereye-koyacağını-söylemek) ve [2.7](#c2-27-startupc-resetten-maine)'de satır satır yazacağız.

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

## <a name="c2-23-make-ve-i̇lk-makefile"></a>2.3 make ve İlk Makefile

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

## <a name="c2-24-makefileı-büyütmek"></a>2.4 Makefile'ı Büyütmek

`Makefile.1` çalışıyor ama aynı derleme komutu üç kez tekrar ediyor. Yeni bir `.c` dosyası eklemek yeni bir kural yazmak demek. Üç adımda düzeltelim.

### <a name="c2-adım-1--değişkenler"></a>Adım 1 — Değişkenler

`İSİM = değer` ile değişken tanımlanır, `$(İSİM)` ile kullanılır. Tekrar eden her şeyi bir kez yazarız:

```make
CC      = arm-none-eabi-gcc
CFLAGS  = -mcpu=cortex-m4 -mthumb -O0 -g -Wall -Wextra
LDFLAGS = -mcpu=cortex-m4 -mthumb -nostdlib -T linker.ld

OBJS = main.o led.o startup.o
```

Artık optimizasyon seviyesini değiştirmek için tek bir satırı düzeltmek yeter. `CC`, `CFLAGS`, `LDFLAGS` adları gelenekseldir; başka Makefile'larda da aynı adları görürsün.

### <a name="c2-adım-2--örüntü-kuralı-ve-otomatik-değişkenler"></a>Adım 2 — Örüntü kuralı ve otomatik değişkenler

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

### <a name="c2-adım-3--gerçek-projeye-hazır-makefile"></a>Adım 3 — Gerçek projeye hazır Makefile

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

`-mcpu`, `-O` seviyeleri ve diğer bayraklar Bölüm 12'de ayrıntılı ele alınacak. Şimdilik bu Makefile'ı her projede kullanabilirsin.

---

## <a name="c2-25-aynı-projeyi-cmake-ile-derlemek"></a>2.5 Aynı Projeyi CMake ile Derlemek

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

## <a name="c2-26-linkerld-neyi-nereye-koyacağını-söylemek"></a>2.6 linker.ld: Neyi Nereye Koyacağını Söylemek

Linker'ın iki sorusu vardır: <b>Bellek nerede?</b> ve <b>Neyi nereye koyayım?</b> `linker.ld` bu ikisine cevap verir. Önce "ne" kısmına bakalım.

### <a name="c2-derleyicinin-kutuları-sectionlar"></a>Derleyicinin kutuları: section'lar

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

Can alıcı satır `.data`: `delay_count` RAM'de yaşamalı, çünkü program onu değiştirebilir. Ama RAM elektrik kesilince silinir. O zaman `500000` değeri kart açıldığında nereden gelecek? Cevap: Değer <b>Flash'ta saklanır</b> ve açılışta birinin onu RAM'e kopyalaması gerekir. Bu "biri" [2.7](#c2-27-startupc-resetten-maine)'de yazacağımız startup kodudur. `.bss` için Flash'ta değer saklamaya gerek yok, hepsi 0; startup sadece o alanı sıfırlar.

### <a name="c2-belgeden-oku-flash-ve-ram-nerede"></a>Belgeden oku: Flash ve RAM nerede?

Bellekler adres uzayının neresinde, ne kadar büyük? Datasheet'in bellek haritasına bakalım:

![DS8626 Figure 18'in alt kısmı: SRAM 0x2000 0000'dan başlayan 112 KB + 16 KB, Flash 0x0800 0000 – 0x080F FFFF, 0x0000 0000'da BOOT pinlerine göre Flash'ın görüntüsü](../images/buildsys/ds_memory_flash_sram.png)

<sub>Kaynak: DS8626 Rev 12, Figure 18 "STM32F40xxx memory map", s. 73</sub>

- ① <b>SRAM</b>: `0x2000 0000`'dan başlayan 112 KB ve hemen arkasındaki 16 KB. Bitişik oldukları için tek bir 128 KB'lık blok gibi kullanırız: `0x2000 0000` – `0x2001 FFFF`. (Ayrıca 64 KB'lık CCM RAM var, ama başka bir adreste; şimdilik kullanmıyoruz.)
- ② <b>Flash</b>: `0x0800 0000` – `0x080F FFFF`, yani `0x10 0000` byte = 1 MB.
- ③ `0x0000 0000`: BOOT pinlerine göre Flash'ın, sistem belleğinin veya SRAM'in <b>görüntüsü</b> (alias). Kartta BOOT0 = 0 olduğu için burada Flash görünür: `0x0000 0000`'ı okumak `0x0800 0000`'ı okumakla aynıdır. Reset'te işlemcinin neden doğrudan Flash'tan başladığını [2.7](#c2-27-startupc-resetten-maine)'de bu satır açıklayacak.

### <a name="c2-adım-1--memory-bellek-nerede"></a>Adım 1 — MEMORY: Bellek nerede?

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

### <a name="c2-adım-2--sections-vektör-tablosu-ve-kod-flasha"></a>Adım 2 — SECTIONS: vektör tablosu ve kod Flash'a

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

### <a name="c2-adım-3--data-ramde-yaşar-flashta-saklanır"></a>Adım 3 — .data: RAM'de yaşar, Flash'ta saklanır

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

### <a name="c2-adım-4--bss-ve-stack"></a>Adım 4 — .bss ve stack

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

### <a name="c2-doğrula-sectionlar-nereye-yerleşti"></a>Doğrula: section'lar nereye yerleşti?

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

## <a name="c2-27-startupc-resetten-maine"></a>2.7 startup.c: Reset'ten main'e

Linker script her şeyi yerine koydu. Ama kart açıldığında RAM boştur (rastgele değerler), stack işaretçisinin değeri belirsizdir ve kimse `main`'i çağırmaz. `startup.c` bu boşluğu doldurur.

### <a name="c2-belgeden-oku-işlemci-açılışta-ne-yapar"></a>Belgeden oku: işlemci açılışta ne yapar?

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

### <a name="c2-adım-1--vektör-tablosu"></a>Adım 1 — Vektör tablosu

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

Vektör tablosu bir <b>adres dizisidir</b>. C'de bir fonksiyonun adı onun adresidir; `Reset_Handler` yazınca dizinin o elemanına fonksiyonun adresi konur. `vector_t` bu dizinin eleman tipi; söz dizimi [Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri)'de (fonksiyon işaretçileri) açıklanacak, şimdilik "fonksiyon adresi" diye oku.

- `section(".isr_vector")`: Bu diziyi `.text` veya `.rodata` yerine `.isr_vector` section'ına koy. Linker script de bu section'ı Flash'ın başına koyuyordu. İki dosya bu isimle birbirine bağlanır.
- `used`: Diziyi koddan kimse kullanmıyor; derleyici "kullanılmıyor" diye atmasın.
- İlk eleman bir fonksiyon değil, `_estack` adresi. Tablonun tipi tutsun diye `(vector_t)` ile çevrilir.

Tabloda Cortex-M'nin ilk 16 girişi var. 16'dan sonrası STM32'nin çevre birimi kesmeleri (IRQ); onları kesmeler bölümünde ekleyeceğiz.

### <a name="c2-adım-2--reset_handler"></a>Adım 2 — Reset_Handler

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
- `uint32_t *src`: Bir adresi tutan değişken (işaretçi). `*src` o adresteki değer, `src++` bir sonraki 4 byte'lık kelime. Yani döngü Flash'tan RAM'e kelime kelime kopyalar. İşaretçiler [Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri)'nin konusu; buradaki iki döngü, ihtiyacın olan her şeyi gösteriyor.
- Linker script'te her section'ın sonunu `ALIGN(4)` ile 4'ün katına yuvarlamıştık. Döngüler 4'er byte ilerlediği için bu şart.
- `main` dönmemeli; dönerse gidecek bir yer yok. Sonsuz döngü işlemciyi güvenli bir yerde tutar.

Bu sırada C kodu henüz `.data` ve `.bss`'e güvenemez: Reset_Handler'ın kendisi sadece yerel değişkenler (stack) kullanır. SP'yi donanım zaten `_estack` ile kurmuştu; bu yüzden C fonksiyonu çağırmak ilk satırdan itibaren güvenlidir.

### <a name="c2-adım-3--varsayılan-işleyiciler"></a>Adım 3 — Varsayılan işleyiciler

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

### <a name="c2-doğrula-startup-işini-yapıyor-mu"></a>Doğrula: startup işini yapıyor mu?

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

## <a name="c2-28-kendi-projeni-kurmak"></a>2.8 Kendi Projeni Kurmak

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

## <a name="c2-29-özet"></a>2.9 Özet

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

## <a name="c2-210-karşılaşılabilecek-problemler"></a>2.10 Karşılaşılabilecek Problemler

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

## <a name="c2-211-mini-proje"></a>2.11 Mini Proje

### <a name="c2-gereksinim"></a>Gereksinim

Şablondan yeni bir proje kur: <b>button</b>. Kartın dört LED'inden biri yanıp sönsün; kullanıcı butonuna (B1) her basışta yanıp sönen LED bir sonrakine geçsin: yeşil → turuncu → kırmızı → mavi → yeşil. Proje hem `make` hem `cmake` ile derlensin.

### <a name="c2-tasarım"></a>Tasarım

Kullanıcı butonu PA0'a bağlı; basılıyken pin 1 okunur (kartta pull-down direnci var, UM1472). Okumak için üç register yeter. Adresleri [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'deki yöntemle RM0090'dan bulursun:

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

### <a name="c2-kod"></a>Kod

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

### <a name="c2-test"></a>Test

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

## <a name="c2-212-teorik-değerlendirme-soruları"></a>2.12 Teorik Değerlendirme Soruları

1. Derleme ile bağlama arasındaki fark nedir? Nesne dosyasında (`.o`) neden adresler kesin değildir?
2. `make` bir hedefi yeniden üretmesi gerektiğine nasıl karar verir? `touch led.h`'den sonra son Makefile hangi dosyaları derler, neden?
3. `$@`, `$<` ve `$^` neyi gösterir? `.PHONY` ne işe yarar?
4. CMake'te toolchain dosyası neden gerekir? `CMAKE_TRY_COMPILE_TARGET_TYPE` satırı olmasa ne olur?
5. `.data` ve `.bss` arasındaki fark nedir? `.bss` neden Flash'ta yer kaplamaz?
6. Linker script'te `> SRAM AT> FLASH` ne anlama gelir? `_sidata`, `_sdata`, `_edata` neyi gösterir?
7. Reset'ten `main`'e kadar hangi adımlar olur? Hangileri donanımın, hangileri startup kodunun işidir?

### <a name="c2-cevap-anahtarı"></a>Cevap Anahtarı

1. Derleme her `.c` dosyasını ayrı ayrı makine koduna çevirir. Bağlama bütün `.o`'ları birleştirir ve linker script'e göre her şeye adres verir. Bir `.c` derlenirken başka dosyalardaki fonksiyonların nerede olacağı ve kendi kodunun Flash'ın neresine konacağı bilinmez; bunlar bağlamada belli olur.
2. Hedef dosya yoksa veya bağımlılıklarından biri hedeften daha yeni değiştirilmişse tarifi çalıştırır. `touch led.h`'den sonra `main.o` ve `led.o` derlenir (ikisi `led.h`'yi ekler, bu bilgi `.d` dosyalarında). Ardından `blink.elf` yeniden bağlanır ve `.bin` yeniden üretilir; `startup.o`'ya dokunulmaz.
3. `$@` hedefin adı, `$<` ilk bağımlılık, `$^` bütün bağımlılıklar. `.PHONY`, listedeki hedeflerin dosya adı olmadığını söyler; aynı adlı bir dosya olsa bile tarif her seferinde çalışır.
4. CMake varsayılan olarak bilgisayarın derleyicisini kullanır; toolchain dosyası çapraz derleyiciyi ve hedef sistemi (işletim sistemsiz ARM) bildirir. `CMAKE_TRY_COMPILE_TARGET_TYPE` olmazsa CMake derleyiciyi denemek için küçük bir program bağlamaya çalışır; startup ve linker script olmadan bu başarısız olur ve yapılandırma "is not able to compile a simple test program" hatasıyla durur.
5. `.data` ilk değeri olan, `.bss` ilk değeri olmayan veya 0 olan global/`static` değişkenlerdir. İkisi de RAM'de yaşar. `.data`'nın ilk değerleri Flash'ta saklanıp açılışta kopyalanır. `.bss`'in hepsi 0 olduğu için saklanacak bir değer yoktur; startup sadece başını ve sonunu bilip arayı sıfırlar.
6. `.data`'nın çalışma adresi (VMA) RAM'de, yükleme adresi (LMA) Flash'tadır. `_sidata`: ilk değerlerin Flash'taki başı (`LOADADDR(.data)`); `_sdata` ve `_edata`: `.data`'nın RAM'deki başı ve sonu. Startup `_sidata`'dan başlayıp `_sdata`–`_edata` arasına kopyalar.
7. Donanım: vektör tablosunun ilk kelimesini SP'ye yükler, ikinci kelimedeki Reset_Handler'a atlar (tablo reset'te `0x0000 0000`'dadır; orada BOOT pinlerine göre Flash görünür). Startup: `.data`'yı kopyalar, `.bss`'i sıfırlar, `main`'i çağırır; `main` dönerse sonsuz döngüde kalır.

---

## <a name="c2-213-uygulamalı-lab-ve-kodlama-soruları"></a>2.13 Uygulamalı Lab ve Kodlama Soruları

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

`SECTIONS` aynı kalır. Çekirdek aynı olduğu için `-mcpu=cortex-m4` ve `Reset_Handler` değişmez. Değişebilecek diğer yerler: vektör tablosunun 16'dan sonraki kesme listesi (F411'in çevre birimleri farklı; kendi reference manual'ındaki vektör tablosundan), OpenOCD'nin kart dosyası ve kullanılan register adresleri ([2.8](#c2-28-kendi-projeni-kurmak)'deki tablo).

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

## <a name="c2-214-mülakat-soruları-ve-cevapları"></a>2.14 Mülakat Soruları ve Cevapları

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

## <a name="c2-215-kaynakça"></a>2.15 Kaynakça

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


<div class="page-break"></div>

# <a name="c3-bölüm-3--datasheet-ve-reference-manual-okumak"></a>Bölüm 3 — Datasheet ve Reference Manual Okumak

> <b>Bu bölümde:</b>
> - Datasheet, reference manual, programming manual, errata, application note, user manual ve şematiğin hangi soruya cevap verdiğini öğreneceksin.
> - Datasheet'te blok şemasını, pin tablosunu, alternate function tablosunu ve elektriksel karakteristikleri okuyacaksın.
> - Reference manual'da bir register açıklamasının her parçasını (ofset, reset değeri, erişim tipi, bit açıklaması) çözeceksin; `rc_w1` ve `rc_w0` bitlerinin tuzaklarını göreceksin.
> - Bir errata maddesini okuyup [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'deki koda uygulayacaksın.
> - Kartın şematiğinde LED, buton ve kristal devrelerini bulacaksın.
> - "USART2'yi PA2/PA3 üzerinden kullanmak için neyi okumalıyım?" sorusunu belgeden belgeye adım adım cevaplayacaksın.
>
> <b>Ön koşul:</b> [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı) — kartın parçaları ve üç register'la LED yakan ilk program.

---

## <a name="c3-31-belge-ailesi-hangi-soru-hangi-belgede"></a>3.1 Belge Ailesi: Hangi Soru Hangi Belgede?

Bir mikrodenetleyiciyle çalışırken tek bir "kılavuz" yoktur. Bilgi, her biri farklı bir soruya cevap veren birkaç belgeye dağılmıştır. İyi bir gömülü yazılımcıyı ayıran şey her şeyi ezbere bilmesi değil, <b>aradığını hangi belgede bulacağını bilmesidir</b>.

| Belge | Kim yazar? | Neyi anlatır? | Bizim kartta |
|---|---|---|---|
| <b>Datasheet (DS)</b> | ST | Bu yongada <b>ne var</b>: özellik listesi, blok şeması, pin çıkışı, pin ve alternate function tabloları, bellek haritası, <b>elektriksel karakteristikler</b>, paket ölçüleri | DS8626, 206 sayfa |
| <b>Reference Manual (RM)</b> | ST | Çevre birimleri <b>nasıl çalışır</b>: her çevre biriminin işleyişi ve bütün register'ları. Bir yonga ailesinin hepsi için ortaktır. | RM0090, 1741 sayfa |
| <b>Programming Manual (PM)</b> | ST (Arm'ın belgesinden) | <b>Çekirdek</b>: Cortex-M4 register'ları, komut seti, istisna modeli, NVIC, SysTick, SCB, MPU, FPU | PM0214 |
| <b>Errata Sheet (ES)</b> | ST | Yongada bilinen <b>hatalar</b> ve geçici çözümleri, silikon revizyonuna göre | ES0182 |
| <b>Application Note (AN)</b> | ST | Bir konunun <b>nasıl yapılacağı</b>: örnekler, tasarım önerileri | AN4013 (timer), AN4031 (DMA), AN2606 (bootloader)... |
| <b>User Manual (UM)</b> ve <b>şematik</b> | ST | <b>Kartta</b> hangi pine ne bağlı, jumper'lar, lehim köprüleri | UM1472, MB997 şematiği |

Pratikte sorularını şöyle eşleştirebilirsin:

```
 "PD12 yonganın kaçıncı bacağı? PA2'nin alternate function'ları ne?"  → Datasheet
 "Bu pin 5 V'a dayanır mı? Bir pinden kaç mA çekebilirim?"            → Datasheet (elektriksel)
 "USART nasıl çalışır? Baud rate register'ına ne yazmalıyım?"         → Reference Manual
 "NVIC'te önceliği nasıl ayarlarım? SysTick register'ları nerede?"    → Programming Manual
 "Belgede yazdığı gibi yaptım ama çalışmıyor!"                        → Errata
 "DMA'yı ADC ile en verimli nasıl kullanırım?"                        → Application Note
 "Karttaki LED hangi pinde? Pin 1'de mi yanıyor 0'da mı?"             → User Manual + şematik
```

<b>Datasheet ile reference manual arasındaki en önemli fark:</b> Datasheet tek bir ürüne (STM32F405/407) özeldir ve "bu yongada ne var?" sorusunu cevaplar. Reference manual ise bütün bir aileyi (F405/415/407/417/427/437/429/439) anlatır ve "çevre birimi nasıl çalışır?" sorusunu cevaplar. Bu yüzden reference manual'da senin yongada <b>olmayan</b> çevre birimleri ve özellikler de bulunur. Bir şeyi kullanmadan önce datasheet'ten yongada var olduğunu doğrula.

> [!TIP]
> Her belgenin ilk sayfasında belge kodu ve revizyonu (ör. RM0090 Rev 22), son sayfasında <b>"Revision history"</b> tablosu bulunur. Bir forumda veya eski bir kitapta okuduğun bilgi belgeyle çelişiyorsa önce revizyonları karşılaştır: ST belgelerini düzenli olarak günceller.

---

## <a name="c3-32-datasheetin-anatomisi"></a>3.2 Datasheet'in Anatomisi

DS8626'nın bölümleri bütün ST datasheet'lerinde aynı sıradadır:

| Bölüm | İçerik | Ne zaman açarsın? |
|---|---|---|
| 1–2 Introduction, Description | Ailenin özeti, özellik karşılaştırma tablosu | Yonga seçerken |
| 3 Functional overview | Blok şeması, her çevre biriminin bir paragraflık tanıtımı | Yongayı ilk tanırken |
| 4 Pinouts and pin description | Pin çıkışları, pin tanım tablosu, alternate function tablosu | Devre tasarlarken, pin seçerken |
| 5 Memory mapping | Bellek haritası, çevre birimi adresleri | Adres ararken |
| 6 Electrical characteristics | Mutlak maksimum değerler, çalışma koşulları, akım tüketimi, I/O, ADC, saat karakteristikleri | Donanım tasarlarken, bir şey "garip" davranınca |
| 7 Package information | Paket ölçüleri, lehim izi | PCB tasarlarken |
| 8 Ordering information | Parça numarasının çözümü | Sipariş verirken ([1.4](#c1-14-stm32-parça-numarasını-çözmek)) |

### <a name="c3-kapak-sayfası"></a>Kapak sayfası

Datasheet'in ilk sayfası yonganın özgeçmişidir. Bir yongayı seçmeden önce ilk okunacak yer burasıdır:

![DS8626 kapak sayfası: Features listesinde 168 MHz, 1 MB Flash ve 192+4 KB SRAM vurgulu](../images/datasheet/ds_features.png)

<sub>Kaynak: DS8626 Rev 12, s. 1</sub>

İşaretli satırlar [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'de kullandığımız temel bilgileri doğrular: en yüksek saat 168 MHz, 1 MB Flash ve 192 + 4 KB SRAM (192 KB'ın 64 KB'ı CCM, ayrıca 4 KB yedek SRAM). Sayfanın sağında üretilen paketler, aşağısında sayılarıyla çevre birimleri listelenir.

### <a name="c3-blok-şeması"></a>Blok şeması

Blok şeması yonganın haritasıdır. Bir çevre biriminin hangi bus'a bağlı olduğunu, bu yüzden hangi saatle çalıştığını ve hangi `RCC_xxxENR` register'ıyla açıldığını buradan görürsün:

![DS8626 Figure 5 blok şeması: Cortex-M4 çekirdeği, AHB1 168 MHz, APB2 84 MHz, APB1 42 MHz, GPIO PORT D ve USART2 işaretli](../images/datasheet/ds_block_diagram_full.png)

<sub>Kaynak: DS8626 Rev 12, Figure 5 "STM32F40xxx block diagram", s. 20</sub>

- ① <b>Cortex-M4 çekirdeği</b> (168 MHz, FPU, MPU, NVIC, debug birimleri). Sağındaki dikey blok, çekirdeği ve DMA'ları belleklere ve çevre birimlerine bağlayan <b>bus matrisidir</b> (Bölüm 12).
- ② <b>AHB1, 168 MHz</b>: Hızlı çevre birimlerinin bus'ı. GPIO portları, DMA'lar ve RCC buradadır.
- ③ <b>APB2, en çok 84 MHz</b>: Daha yavaş bir çevre birimi bus'ı; USART1/6, SPI1, ADC'ler, TIM1/8/9/10/11, SYSCFG, EXTI.
- ④ <b>APB1, en çok 42 MHz</b>: En yavaş bus; USART2/3, UART4/5, I2C'ler, SPI2/3, CAN'ler, TIM2–7/12–14.
- ⑤ <b>GPIO PORT D</b> AHB1'e bağlıdır; saati `RCC_AHB1ENR`'den açılır. ([Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'de yaptığımız buydu.)
- ⑥ <b>USART2</b> APB1'e bağlıdır; saati `RCC_APB1ENR`'den açılır ve baud rate hesabında 42 MHz'lik (en çok) APB1 saati kullanılır.

> [!NOTE]
> "Bu çevre birimi hangi bus'ta?" sorusu her sürücünün ilk sorusudur: saat açma register'ını, çevre biriminin giriş saatini (ve dolayısıyla baud rate, SPI hızı, timer frekansı hesaplarını) belirler. Aynı bilgi reference manual'daki Table 1'in "Bus" sütununda da vardır ([1.7](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'deki ③ işareti).

### <a name="c3-pin-çıkışı"></a>Pin çıkışı

Pin çıkışı (pinout), yonganın hangi fiziksel bacağının hangi işlevi taşıdığını gösterir:

![DS8626 Figure 13 LQFP100 pin çıkışı: pin 59 PD12 ve pin 23 PA0 işaretli](../images/datasheet/ds_pinout.png)

<sub>Kaynak: DS8626 Rev 12, Figure 13 "STM32F40xxx LQFP100 pinout", s. 44</sub>

① PD12 yonganın <b>59.</b> bacağı, ② PA0 ise <b>23.</b> bacağıdır. "Pin numarası" (fiziksel bacak, 1–100) ile "port pini" (PD12: D portunun 12. biti) farklı şeylerdir. Kodda her zaman port pinini kullanırsın; pin numarası PCB tasarımında ve şematikte işine yarar. Aynı yonganın 64 pinli paketinde (LQFP64) PD12 hiç yoktur; bu yüzden datasheet her paket için ayrı bir sütun tutar.

### <a name="c3-pin-tanım-tablosu"></a>Pin tanım tablosu

Pin çıkışındaki her bacağın ayrıntısı "pin and ball definitions" tablosundadır. Tabloyu okumadan önce kısaltmalarına bakalım:

![DS8626 Table 6: pin tablosu kısaltmaları; FT = 5 V toleranslı I/O ve reset sonrası pinlerin floating giriş olduğu işaretli](../images/datasheet/ds_legend.png)

<sub>Kaynak: DS8626 Rev 12, Table 6 "Legend/abbreviations used in the pinout table", s. 48</sub>

- ① <b>FT</b>: 5 V toleranslı giriş/çıkış. <b>TTa</b>: 3,3 V toleranslı, ADC'ye doğrudan bağlı pin (5 V'a dayanmaz). <b>S</b>: besleme pini.
- ② Aksi belirtilmedikçe <b>bütün pinler reset sırasında ve sonrasında floating (boşta) giriştir.</b> Bu yüzden [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'de PD12'yi çıkış yapmak zorundaydık.

Şimdi tablodan iki satırı okuyalım. Önce LED'imizin pini PD12:

![DS8626 Table 7: tablo başlığı ve PD12 satırı; LQFP100 sütununda 59, pin tipi I/O ve FT işaretli](../images/datasheet/ds_pin_pd12.png)

<sub>Kaynak: DS8626 Rev 12, Table 7 "STM32F40xxx pin and ball definitions", s. 55</sub>

| Sütun | PD12 için | Anlamı |
|---|---|---|
| Pin number (LQFP100) | 59 | Fiziksel bacak |
| Pin name | PD12 | Reset sonrası işlevi de PD12 (köşeli parantez yok) |
| Pin type | I/O | Giriş/çıkış pini |
| I/O structure | FT | 5 V toleranslı |
| Alternate functions | FSMC_A17, TIM4_CH1, USART3_RTS, EVENTOUT | `GPIOx_AFR` ile seçilen işlevler |
| Additional functions | — | Doğrudan çevre biriminin kendi register'ıyla seçilen işlevler (ADC girişi, uyandırma...) |

Sonra seri haberleşmede kullanacağımız PA2:

![DS8626 Table 7: tablo başlığı ve PA0, PA1, PA2 satırları; PA2 satırı ve USART2_TX işaretli](../images/datasheet/ds_pin_pa2.png)

<sub>Kaynak: DS8626 Rev 12, Table 7 "STM32F40xxx pin and ball definitions", s. 51</sub>

PA2'nin alternate function'ları arasında <b>USART2_TX</b> var. Ama hangi "AF numarası" ile seçildiğini bu tablo söylemez; onun için alternate function tablosuna geçeriz. Aynı sayfadaki PA0 satırında pin adının `PA0/WKUP (PA0)` olarak yazıldığına dikkat et: parantez içindeki ad reset sonrası işlevdir; WKUP ise ek işlev (Standby'dan uyandırma pini, Bölüm 30).

### <a name="c3-alternate-function-tablosu"></a>Alternate function tablosu

Bir pin aynı anda tek bir işlev taşıyabilir. Pinin hangi çevre birimine bağlanacağını `GPIOx_AFRL`/`GPIOx_AFRH` register'larına yazdığın 4 bitlik <b>AF numarası</b> (AF0–AF15) seçer. Numaraların anlamı datasheet'teki "Alternate function mapping" tablosundadır:

![DS8626 Table 9 alternate function tablosu: AF7 sütunu ve PA2 satırı işaretli, USART2_TX ve USART2_RX vurgulu](../images/datasheet/ds_af_table.png)

<sub>Kaynak: DS8626 Rev 12, Table 9 "Alternate function mapping", s. 64 (yatay sayfa; AF0–AF9 sütunları)</sub>

- ① <b>AF7</b> sütunu USART1/2/3'e ayrılmıştır.
- ② PA2 satırı AF7 sütunuyla <b>USART2_TX</b>'te kesişir; bir alt satırda PA3 → USART2_RX.

Yani PA2'yi USART2'nin TX pini yapmak için: `MODER2 = 10` (alternate function) ve `AFRL2 = 7`. Aynı tablodan PA5 → AF5 → SPI1_SCK (kart üzerindeki ivmeölçerin saati, Bölüm 24) ve PB6 → AF4 → I2C1_SCL (Bölüm 25) gibi eşleşmeleri de bulacaksın.

> [!TIP]
> Alternate function tablosu ilk bakışta korkutucudur: 16 sütun, 140 satır. Okumanın kısa yolu: <b>önce sütunu bul</b> (hangi çevre birimi?), sonra o sütunda aşağı inerek çevre biriminin sinyalini taşıyan pinleri listele. Böylece "USART2_TX hangi pinlere çıkabilir?" sorusunun cevabını (PA2, PD5) tek sütundan okursun.

---

## <a name="c3-33-elektriksel-karakteristikler"></a>3.3 Elektriksel Karakteristikler

Yazılımcılar bu bölümü çoğu zaman atlar, ama mülakatlarda ve sahada en pahalı hatalar buradan çıkar: 5 V'luk bir sensörü yanlış pine bağlamak, bir pinden fazla akım çekmek, saati sınırın üstüne çıkarmak.

Datasheet'teki değerler üç gruptadır:

| Grup | Anlamı | Aşılırsa |
|---|---|---|
| <b>Absolute maximum ratings</b> (mutlak maksimum) | Yonganın <b>hasar görmeden</b> dayanabileceği sınırlar | Kalıcı hasar. Bu değerlerde <b>çalışma garanti edilmez</b>, sadece hayatta kalma garanti edilir. |
| <b>Operating conditions</b> (çalışma koşulları) | Yonganın belgelendiği gibi <b>çalıştığı</b> aralık | Tanımsız davranış: bazen çalışır, bazen çalışmaz |
| <b>Characteristics</b> (min/typ/max) | Belirtilen çalışma koşullarında ölçülen değerler | — |

### <a name="c3-mutlak-maksimum-değerler"></a>Mutlak maksimum değerler

![DS8626 Table 11 gerilim karakteristikleri: 5 V toleranslı pinde VDD+4, diğer pinlerde 4,0 V sınırı işaretli](../images/datasheet/ds_abs_max.png)

<sub>Kaynak: DS8626 Rev 12, Bölüm 6.2, Table 11 "Voltage characteristics", s. 80</sub>

- ① FT (5 V toleranslı) bir pine en çok <b>V<sub>DD</sub> + 4 V</b> uygulanabilir. Kartımızda V<sub>DD</sub> ≈ 3 V olduğu için bu yaklaşık 7 V eder; 5 V'luk bir lojik sinyal güvenle bağlanabilir.
- ② FT olmayan pinlere (TTa gibi) en çok <b>4,0 V</b> uygulanabilir. 5 V bağlarsan pin hasar görebilir.

![DS8626 Table 12 akım karakteristikleri: toplam VDD akımı 240 mA ve pin başına 25 mA işaretli](../images/datasheet/ds_current.png)

<sub>Kaynak: DS8626 Rev 12, Table 12 "Current characteristics", s. 81</sub>

- ① Bütün V<sub>DD</sub> pinlerinden çekilebilecek toplam akım <b>240 mA</b>. Yonganın kendi tüketimi de buna dahildir.
- ② Tek bir pinin verebileceği (source) veya çekebileceği (sink) akım <b>25 mA</b>. Bu bir "hasar sınırı"dır, çalışma değeri değil.

### <a name="c3-çalışma-koşulları"></a>Çalışma koşulları

![DS8626 Table 14 genel çalışma koşulları: AHB 168 MHz, APB1 42 MHz, APB2 84 MHz ve VDD 1,8–3,6 V işaretli](../images/datasheet/ds_operating.png)

<sub>Kaynak: DS8626 Rev 12, Bölüm 6.3.1, Table 14 "General operating conditions", s. 81</sub>

- ① AHB saati (HCLK) en çok <b>168 MHz</b>, ama sadece `PWR_CR` register'ındaki VOS biti 1 iken; 0 iken sınır 144 MHz. 168 MHz'e çıkmak için saatten önce gerilim ölçeğini ayarlamak gerekir (Bölüm 14).
- ② APB1 en çok <b>42 MHz</b>, ③ APB2 en çok <b>84 MHz</b>. 168 MHz'lik sistem saatini APB1'e 4'e, APB2'ye 2'ye bölerek vermek zorundasın.
- ④ Besleme gerilimi V<sub>DD</sub> <b>1,8 – 3,6 V</b>.

### <a name="c3-io-karakteristikleri"></a>I/O karakteristikleri

Bir giriş pini hangi gerilimi 0, hangisini 1 olarak okur?

![DS8626 Table 48 I/O statik karakteristikleri: VIL ve VIH satırları işaretli](../images/datasheet/ds_io_static.png)

<sub>Kaynak: DS8626 Rev 12, Bölüm 6.3.16, Table 48 "I/O static characteristics", s. 116</sub>

- ① V<sub>IL</sub>: Bir girişin kesin <b>0</b> okunması için gerilim en çok <b>0,3 × V<sub>DD</sub></b> olmalı (3 V'ta 0,9 V).
- ② V<sub>IH</sub>: Kesin <b>1</b> okunması için en az <b>0,7 × V<sub>DD</sub></b> (3 V'ta 2,1 V).
- Arada kalan bölge (0,9 V – 2,1 V) tanımsızdır: pin 0 da okuyabilir 1 de. Floating (boşta) bir pin genellikle bu bölgede gezinir; bu yüzden kullanılmayan girişler pull-up veya pull-down ile sabitlenmelidir.

> [!NOTE]
> İkinci işaretli satırın parametre adında da "input <b>low</b> level voltage" yazıyor; oysa bu satır V<sub>IH</sub>'tir (input <b>high</b>). Bu, belgedeki bir yazım hatasıdır. Üretici belgeleri de hata içerebilir: bir satır anlamsız görünüyorsa sembol sütununa ve tablonun bütününe bak, gerekirse belgenin daha yeni revizyonunu kontrol et.

Bir çıkış pini ne kadar akım verebilir?

![DS8626 Output driving current paragrafı: GPIO'ların ±8 mA verebileceği vurgulu](../images/datasheet/ds_output_current.png)

<sub>Kaynak: DS8626 Rev 12, Bölüm 6.3.16 "Output driving current", s. 118</sub>

Bir GPIO, çıkış gerilim seviyelerini (V<sub>OL</sub>/V<sub>OH</sub>) koruyarak <b>±8 mA</b> verebilir; ±20 mA'e kadar çıkılabilir ama bu durumda çıkış gerilimi belirgin şekilde düşer. Mutlak maksimum 25 mA ile karıştırma: 25 mA "yanmaz" demektir, "doğru çalışır" demek değildir. Daha fazla akım gereken yükleri (röle, motor, güçlü LED) bir transistör veya sürücü entegresiyle sür.

<b>Örnek:</b> Kartımızdaki yeşil LED (LD4) 510 Ω dirençle PD12'ye bağlı ([Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)). Yeşil bir LED'in iletim gerilimi yaklaşık 2,1 V ise akım ≈ (3,0 − 2,1) / 510 ≈ <b>1,8 mA</b>. Pin sınırının çok altında.

### <a name="c3-5-v-toleransı-ft-ve-tta"></a>5 V toleransı: FT ve TTa

Her pin 5 V'a dayanmaz. Pin tablosundaki "I/O structure" sütununa bak:

![DS8626 Table 7: PA4 ve PA5 satırları; I/O yapısı TTa işaretli](../images/datasheet/ds_pin_pa4_tta.png)

<sub>Kaynak: DS8626 Rev 12, Table 7 "STM32F40xxx pin and ball definitions", s. 52</sub>

PA4 ve PA5 <b>TTa</b>'dır: DAC çıkışlarına ve ADC'ye doğrudan bağlı oldukları için 5 V toleransları yoktur. 5 V çıkış veren bir sensörü bu pinlere bağlarsan mutlak maksimum değeri (4,0 V) aşarsın. Ayrıca FT pinler de <b>analog modda</b> 5 V toleranslı değildir (Table 7'nin 5 numaralı notu).

---

## <a name="c3-34-reference-manualın-anatomisi"></a>3.4 Reference Manual'ın Anatomisi

RM0090'ın her çevre birimi bölümü aynı iskeleti izler. GPIO bölümünü örnek alalım:

| Alt bölüm | RM0090'da (GPIO) | Ne bulursun? |
|---|---|---|
| Introduction | 8.1 | Çevre biriminin bir paragraflık tanımı |
| Main features | 8.2 | Özellik listesi |
| Functional description | 8.3 | Nasıl çalıştığı: şekiller, modlar, adım adım işlem sıraları. <b>En önemli kısım.</b> |
| Interrupts | (varsa) | Hangi olay hangi kesmeyi üretir, hangi bayrakla |
| Registers | 8.4.1 – 8.4.10 | Her register'ın bit bit açıklaması |
| Register map | 8.4.11 | Bütün register'ların ofset ve reset değerleri tek tabloda |

> [!IMPORTANT]
> Register bölümüne doğrudan atlamak cazip gelir, ama <b>"Functional description"</b> bölümünü okumadan yazılan sürücüler çoğu zaman çalışmaz. Register açıklaması bir bitin <b>ne olduğunu</b> söyler; işlevsel tanım ise bitlerin <b>hangi sırayla</b> yazılması gerektiğini söyler (ör. "önce çevre birimini kapat, sonra ayarla, sonra aç").

### <a name="c3-i̇şlevsel-tanımdaki-şekiller"></a>İşlevsel tanımdaki şekiller

Functional description bölümünün şekilleri, register'ların donanımda neye karşılık geldiğini gösterir:

![RM0090 Figure 25: 5 V toleranslı bir GPIO pininin iç yapısı](../images/datasheet/rm_gpio_structure.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.3, Figure 25 "Basic structure of a 5 V-tolerant I/O port bit", s. 270</sub>

Şekli sağdan sola, pinden içeriye doğru oku:

- <b>I/O pin</b>: Yonganın bacağı. Yanındaki iki <b>koruma diyotu</b> pini V<sub>DD_FT</sub> ve V<sub>SS</sub>'e karşı korur.
- <b>Pull up / Pull down</b>: Açılıp kapatılabilen (on/off) iç dirençler; `GPIOx_PUPDR` ile seçilir.
- <b>Input driver</b>: <b>TTL Schmitt trigger</b> pindeki gerilimi 0/1'e çevirir; sonuç <b>Input data register</b>'a (`GPIOx_IDR`) ve alternate function girişine gider.
- <b>Output driver</b>: <b>P-MOS</b> pini V<sub>DD</sub>'ye, <b>N-MOS</b> V<sub>SS</sub>'e çeker. İkisi birlikte çalışırsa <b>push-pull</b>, sadece N-MOS çalışırsa <b>open-drain</b> çıkış elde edilir (`GPIOx_OTYPER`).
- <b>Output data register</b> (`GPIOx_ODR`) çıkış değerini tutar; <b>Bit set/reset registers</b> (`GPIOx_BSRR`) ODR'nin bitlerini tek tek kurar veya temizler.

Bu şekli bir kez anladığında `MODER`, `OTYPER`, `PUPDR`, `IDR`, `ODR`, `BSRR` register'larının her birinin hangi anahtarı kontrol ettiğini görürsün. Ayrıntısı Bölüm 15'te.

### <a name="c3-aynı-belgede-iki-rcc-bölümü"></a>Aynı belgede iki RCC bölümü

Reference manual birden fazla yonga ailesini anlattığı için bazen aynı çevre biriminin <b>iki ayrı bölümü</b> olur. RM0090'da RCC için iki bölüm var. Bir PDF okuyucuda `RCC_APB1ENR` diye aradığında ilk bulduğun yanlış olabilir:

![pdfgrep ile RM0090'da RCC_APB1ENR araması: sayfa 184 (6. bölüm) ve sayfa 246 (7. bölüm)](../images/datasheet/01_pdfgrep.png)

```bash
pdfgrep -n "RCC APB1 peripheral clock enable register" RM0090.pdf
```

![RM0090: 6. ve 7. bölümlerin sayfa başlıkları ve 7.3.13 RCC_APB1ENR register'ı; USART2EN biti işaretli](../images/datasheet/rm_two_rcc.png)

<sub>Kaynak: RM0090 Rev 22, s. 184 (Bölüm 6.3.13) ve s. 246 (Bölüm 7.3.13)</sub>

- ① Sayfa başlığı: "Reset and clock control for <b>STM32F42xxx and STM32F43xxx</b>". Bu bölüm bizim yongamız için <b>değil</b>.
- ② Sayfa başlığı: "Reset and clock control for <b>STM32F405xx/07xx and STM32F415xx/17xx</b>". Bizim bölümümüz bu.
- ③ `USART2EN` iki bölümde de bit 17'de, ama iki register birebir aynı değil: F42x/43x'te bit 30–31'de UART7/UART8 saatleri varken F405/407'de bu bitler ayrılmıştır (reserved).

> [!WARNING]
> Bir register'a bakarken her zaman <b>sayfa başlığını</b> kontrol et. Reference manual'larda bölüm başlıkları, register tablolarının altındaki notlar ve "(only on STM32F42xxx)" gibi ifadeler hangi yongaya ait olduğunu söyler.

---

## <a name="c3-35-register-açıklamasını-okumak"></a>3.5 Register Açıklamasını Okumak

Her register açıklaması aynı parçalardan oluşur. [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'de `RCC_AHB1ENR` ve `GPIOx_MODER` üzerinde kısaca gördük; şimdi parçaları tek tek adlandıralım:

| Parça | Örnek | Anlamı |
|---|---|---|
| Başlık | "8.4.7 GPIO port bit set/reset register (GPIOx_BSRR) (x = A..I/J/K)" | Register'ın adı ve hangi portlarda bulunduğu |
| Address offset | `0x18` | Çevre biriminin taban adresine eklenecek değer |
| Reset value | `0x0000 0000` | Reset sonrası değer. Bazı register'larda porta göre farklıdır (`GPIOA_MODER` = `0xA800 0000`). |
| Erişim notu | "word, half-word or byte access" | Hangi genişlikte okunup yazılabileceği. Bazı register'lar sadece 32 bit erişim kabul eder. |
| Bit diyagramı | 31…0 kutuları | Her alanın adı ve konumu, altında erişim tipi (`rw`, `w`, `rc_w1`...) |
| Bit açıklamaları | "Bits 31:16 BRy: Port x reset bit y" | Her alanın değerlerinin anlamı |

### <a name="c3-erişim-tipleri-uygulamada"></a>Erişim tipleri uygulamada

[Önsöz](#c0-önsöz)'deki tabloda erişim tiplerinin listesi var. Burada üç önemli türü gerçek register'larda görelim; her birinin <b>doğru yazma biçimi</b> farklıdır.

<b>`w` (sadece yazılır) — `GPIOx_BSRR`:</b>

![RM0090 GPIOx_BSRR: ofset 0x18, bütün bitler w ve BS önceliği notu işaretli](../images/datasheet/rm_bsrr.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.4.7 "GPIO port bit set/reset register (GPIOx_BSRR)", s. 286</sub>

- ① Ofset `0x18`: `GPIOD_BSRR` = `0x4002 0C18`.
- ② Bütün bitler `w`: okununca `0` döner. Bit 15:0 (BSy) 1 yazılan pinin ODR bitini <b>kurar</b>, bit 31:16 (BRy) <b>temizler</b>. 0 yazmanın hiçbir etkisi yoktur.
- ③ Aynı pin için hem BS hem BR yazılırsa BS kazanır.

0 yazmak etkisiz olduğu için okuma-değiştirme-yazmaya gerek kalmaz; tek bir yazma işlemi diğer pinlere dokunmadan istediğin pini değiştirir:

```c
#define GPIOD_BSRR   (*(volatile uint32_t *)0x40020C18u)

GPIOD_BSRR = (1u << 12);          /* PD12 = 1 (BS12)          */
GPIOD_BSRR = (1u << (12 + 16));   /* PD12 = 0 (BR12)          */
GPIOD_BSRR |= (1u << 12);         /* YANLIŞ değil ama anlamsız: okuma her zaman 0 döner */
```

Bölüm 1'deki `GPIOD_ODR ^= ...` satırı üç komutluk bir okuma-değiştirme-yazmaydı ([1.8](#c1-18-derle-yükle-çalıştır)); BSRR ile aynı iş tek bir yazmayla, yani <b>atomik</b> olarak yapılır. Arada bir kesme gelip aynı portun başka bir pinini değiştirse bile bozulma olmaz.

<b>`rc_w0` (0 yazılarak temizlenir) — `USART_SR`:</b>

![RM0090 USART_SR bit diyagramı: CTS, LBD, TC ve RXNE bitleri rc_w0](../images/datasheet/rm_usart_sr.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 30.6.1 "Status register (USART_SR)", s. 1002</sub>

`TC`, `RXNE`, `LBD`, `CTS` bayrakları donanım tarafından kurulur, yazılım tarafından <b>0 yazılarak</b> temizlenir; 1 yazmanın etkisi yoktur. `TXE`, `IDLE`, `ORE`... ise `r`'dir: yazılımla doğrudan temizlenemez, belirli bir okuma sırasıyla temizlenir (Bölüm 22). Sadece TC'yi temizlemek için:

```c
USART2_SR = ~(1u << 6);           /* DOĞRU: TC'ye 0, diğer rc_w0 bitlerine 1 (etkisiz) */
USART2_SR &= ~(1u << 6);          /* TEHLİKELİ: oku-değiştir-yaz */
```

İkinci satır neden tehlikeli? `&=` önce SR'yi okur. Okuma ile yazma arasında donanım `RXNE`'yi 1 yaparsa, okunan eski değerde RXNE = 0 olduğu için geri yazılan değerde de RXNE = 0 olur ve <b>yeni gelen bayrak silinir</b>. Bir byte kaybedersin. Bu hata nadiren ortaya çıktığı için bulması çok zordur.

<b>`rc_w1` (1 yazılarak temizlenir) — `EXTI_PR`:</b>

![RM0090 EXTI_PR: bütün PR bitleri rc_w1 ve "1 yazılarak temizlenir" cümlesi işaretli](../images/datasheet/rm_exti_pr.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 12.3.6 "Pending register (EXTI_PR)", s. 388</sub>

- ① Bütün bekleyen (pending) bitleri `rc_w1`'dir.
- ② "This bit is cleared by programming it to '1'": bir kesme hattının bekleyen bayrağını temizlemek için o bite <b>1</b> yazarsın.

```c
EXTI_PR = (1u << 0);              /* DOĞRU: sadece hat 0'ın bayrağını temizle */
EXTI_PR |= (1u << 0);             /* YANLIŞ: o an kurulu olan BÜTÜN bayrakları temizler */
```

`|=` önce register'ı okur; okunan değerde 1 olan bütün bitler (başka hatların bekleyen kesmeleri) geri yazılırken yine 1 olarak yazılır ve <b>hepsi temizlenir</b>. Başka hatlardan gelen kesmeler kaybolur. Bu, gömülü yazılım mülakatlarının klasik sorularından biridir ([3.17](#c3-317-mülakat-soruları-ve-cevapları)).

| Erişim tipi | Doğru kalıp | Kaçın |
|---|---|---|
| `rw` | <code>REG = (REG &amp; ~MASK) &#124; DEĞER</code> (okuma-değiştirme-yazma) | Diğer alanları silen düz `=` |
| `w` | `REG = BİT` | <code>REG &#124;= BİT</code> (anlamsız) |
| `rc_w1` | `REG = BİT` | <code>REG &#124;= BİT</code> (diğer bayrakları siler) |
| `rc_w0` | `REG = ~BİT` | `REG &= ~BİT` (yarış durumu) |
| `r` | Sadece oku | Yazmak (etkisiz veya belgede tanımsız) |
| `Res.` | Okuma-değiştirme-yazma ile korunur | Rastgele değer yazmak |

> [!NOTE]
> "Reserved, must be kept at reset value" ifadesi, ayrılmış bitlerin bugün bir işlevi olmasa da ileride (aynı ailenin başka bir yongasında) olabileceğini söyler. `rw` register'larda okuma-değiştirme-yazma kullanman bu bitleri korur. Düz `=` ile yazarken ayrılmış bitlere reset değerlerini (çoğunlukla 0) yazdığından emin ol.

---

## <a name="c3-36-register-haritası-ve-adres-hesabı"></a>3.6 Register Haritası ve Adres Hesabı

Her çevre birimi bölümünün sonunda bütün register'ları tek tabloda toplayan bir <b>register map</b> vardır. Reset değerlerini bit bit görmek için en iyi yer burasıdır:

![RM0090 Table 40 GPIO register haritası: GPIOA_MODER ve GPIOA/GPIOB MODER reset değerleri işaretli](../images/datasheet/rm_gpio_regmap.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.4.11, Table 40 "GPIO register map and reset values", s. 289</sub>

- ① A ve B portlarının `MODER`'i ayrı satırlarda verilmiş; çünkü reset değerleri diğer portlardan farklı.
- ② `GPIOA_MODER` reset değeri: bit 31:26 = `10 10 10` → PA15, PA14, PA13 <b>alternate function</b> modunda. Bunlar JTAG/SWD pinleridir (JTDI, SWCLK, SWDIO); debugger'ın karta bağlanabilmesi için reset'te hazır gelirler. Bu yüzden `GPIOA_MODER = 0;` gibi bir satır debugger bağlantısını koparır.
- ③ `GPIOB_MODER` reset değeri `0x0000 0280`: bit 9:8 = `10` (PB4, NJTRST) ve bit 7:6 = `10` (PB3, JTDO/SWO).

Adres hesabı her zaman aynıdır: <b>adres = çevre biriminin taban adresi + register ofseti</b>. Taban adresleri RM0090 Table 1'de ([Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)) ve datasheet'in "Memory mapping" bölümünde, ofsetler register açıklamalarında yazar.

| Register | Taban adresi | Ofset | Adres |
|---|---|---|---|
| `GPIOD_ODR` | GPIOD `0x4002 0C00` | `0x14` | `0x4002 0C14` |
| `GPIOD_BSRR` | GPIOD `0x4002 0C00` | `0x18` | `0x4002 0C18` |
| `GPIOA_IDR` | GPIOA `0x4002 0000` | `0x10` | `0x4002 0010` |
| `RCC_APB1ENR` | RCC `0x4002 3800` | `0x40` | `0x4002 3840` |
| `USART2_SR` | USART2 `0x4000 4400` | `0x00` | `0x4000 4400` |
| `EXTI_PR` | EXTI `0x4001 3C00` | `0x14` | `0x4001 3C14` |

---

## <a name="c3-37-uygulamalı-örnek-usart2yi-pa2pa3e-bağlamak"></a>3.7 Uygulamalı Örnek: USART2'yi PA2/PA3'e Bağlamak

Şimdi bütün belgeleri bir arada kullanalım. Görev: <b>Kartı bilgisayara seri porttan bağlamak için USART2'yi PA2 (TX) ve PA3 (RX) pinlerinde hazırla.</b> Bu, Bölüm 22'de yazacağımız UART sürücüsünün ilk adımı olacak.

### <a name="c3-adım-1--kart-hangi-pinler-nereye-bağlanacak"></a>Adım 1 — Kart: hangi pinler, nereye bağlanacak?

UM1472'un "ST-LINK/V2-A VCP configuration" bölümü (7.3.3), karttaki ST-LINK'in sanal seri portunun (VCP) STM32F407'ye <b>bağlı olmadığını</b> söyler ve iki çözüm önerir: bir USB-TTL dönüştürücüyü USART2'ye, yani <b>PA2 (P1 başlığı pin 14) ve PA3 (pin 13)</b>'e bağlamak, ya da ST-LINK'in VCP pinlerinden PA2/PA3'e kablo çekmek. Kitapta ilk yolu kullanacağız.

### <a name="c3-adım-2--datasheet-pinler-bu-işlevi-taşıyor-mu"></a>Adım 2 — Datasheet: pinler bu işlevi taşıyor mu?

Pin tablosunda PA2'nin alternate function'ları arasında USART2_TX, PA3'ünkiler arasında USART2_RX var; ikisi de FT ([3.2](#c3-32-datasheetin-anatomisi)). Alternate function tablosunda ikisi de <b>AF7</b>'de.

### <a name="c3-adım-3--reference-manual-usart2-nerede-saati-nereden-açılır"></a>Adım 3 — Reference manual: USART2 nerede, saati nereden açılır?

![RM0090 Table 1: USART2 adres aralığı 0x4000 4400 – 0x4000 47FF işaretli](../images/datasheet/rm0090_usart2_boundary.png)

<sub>Kaynak: RM0090 Rev 22, Table 1 "STM32F4xx register boundary addresses", s. 67</sub>

USART2 `0x4000 4400`'den başlar. "Bus" sütunundaki birleşik hücre birkaç satırı kapsar; aşağı indiğinde <b>APB1</b> yazdığını görürsün. Saati `RCC_APB1ENR`'nin <b>bit 17</b>'si `USART2EN` ile açılır ([3.4](#c3-34-reference-manualın-anatomisi)'teki ③). Pinlerin bulunduğu A portunun saati ise `RCC_AHB1ENR`'nin bit 0'ı `GPIOAEN`.

### <a name="c3-adım-4--reference-manual-pinleri-alternate-function-moduna-almak"></a>Adım 4 — Reference manual: pinleri alternate function moduna almak

- `GPIOA_MODER`: `MODER2` (bit 5:4) ve `MODER3` (bit 7:6) = `10` (alternate function).
- `GPIOA_AFRL` (ofset `0x20`): her pin 4 bit; `AFRL2` bit 11:8, `AFRL3` bit 15:12. İkisine de `7` (`0111`).

### <a name="c3-adım-5--errata-dikkat-edilecek-bir-şey-var-mı"></a>Adım 5 — Errata: dikkat edilecek bir şey var mı?

ES0182'de USART ile ilgili maddeleri ve saat açma gecikmesini ([3.9](#c3-39-errata-okumak)) kontrol et.

### <a name="c3-sonuç"></a>Sonuç

```c
#define RCC_AHB1ENR   (*(volatile uint32_t *)0x40023830u)
#define RCC_APB1ENR   (*(volatile uint32_t *)0x40023840u)
#define GPIOA_MODER   (*(volatile uint32_t *)0x40020000u)
#define GPIOA_AFRL    (*(volatile uint32_t *)0x40020020u)

RCC_AHB1ENR |= (1u << 0);                      /* GPIOAEN                     */
RCC_APB1ENR |= (1u << 17);                     /* USART2EN                    */
(void)RCC_APB1ENR;                             /* ES0182 2.2.13: saat gecikmesi */

GPIOA_MODER &= ~((3u << 4) | (3u << 6));       /* MODER2, MODER3 = 00         */
GPIOA_MODER |=  ((2u << 4) | (2u << 6));       /* MODER2, MODER3 = 10 (AF)    */
GPIOA_AFRL  &= ~((0xFu << 8) | (0xFu << 12));  /* AFRL2, AFRL3 = 0            */
GPIOA_AFRL  |=  ((7u << 8) | (7u << 12));      /* AFRL2, AFRL3 = 7 (USART2)   */
```

| Soru | Belge | Cevap |
|---|---|---|
| Hangi pinler? Kartta nereye çıkıyor? | UM1472 7.3.3 | PA2 (P1-14), PA3 (P1-13) |
| Pinler USART2 işlevini taşıyor mu? Hangi AF? | DS8626 Table 7 ve Table 9 | Evet, AF7 |
| 5 V'a dayanır mı? | DS8626 Table 7 | FT: evet |
| USART2 hangi adreste, hangi bus'ta? | RM0090 Table 1 | `0x4000 4400`, APB1 |
| Saati nereden açılır? | RM0090 7.3.13 | `RCC_APB1ENR` bit 17 |
| Pin modu ve AF nasıl seçilir? | RM0090 8.4.1, 8.4.9 | `MODER` = 10, `AFRL` = 7 |
| Bilinen bir hata var mı? | ES0182 | Saat açma gecikmesi: bir okuma ekle |

Bu tablo, kitap boyunca her yeni çevre birimine başlarken izleyeceğimiz yoldur.

---

## <a name="c3-38-programming-manual-çekirdek-çevre-birimleri"></a>3.8 Programming Manual: Çekirdek Çevre Birimleri

Reference manual'da NVIC, SysTick ve SCB (System Control Block) register'larını bulamazsın: bunlar ST'nin değil <b>Arm'ın</b> tasarımıdır ve bütün Cortex-M4 yongalarında aynı adreslerdedir. Onları PM0214 anlatır:

![PM0214 Table 37 çekirdek çevre birimleri: SysTick, NVIC ve SCB adres aralıkları işaretli](../images/datasheet/pm_core_peripherals.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.1, Table 37 "STM32 core peripheral register regions", s. 193</sub>

| Çekirdek çevre birimi | Adres | Kitapta |
|---|---|---|
| SysTick zamanlayıcısı | `0xE000 E010` | Bölüm 18 |
| NVIC (kesme denetleyicisi) | `0xE000 E100` | Bölüm 16 |
| SCB (sistem kontrol bloğu: VTOR, fault register'ları...) | `0xE000 ED00` | Bölüm 13, 16 ve 29 |
| MPU, FPU | `0xE000 ED90`, `0xE000 EF30` | [Bölüm 11](#c11-bölüm-11--arm-cortex-m4-mimarisi) ve 28 |

Bu adresler `0xE000 0000`'dan başlayan <b>Private Peripheral Bus (PPB)</b> bölgesindedir; bu bölge Cortex-M mimarisinin bir parçasıdır (Bölüm 12). Bir NXP veya Nordic yongasında da SysTick `0xE000 E010`'dadır. Arm'ın kendi belgesi olan <i>Cortex-M4 Devices Generic User Guide</i> (DUI 0553) aynı içeriği verir; PM0214 buna STM32'ye özgü ayrıntıları ekler (ör. STM32F4'te kesme önceliği için 4 bit kullanıldığı).

---

## <a name="c3-39-errata-okumak"></a>3.9 Errata Okumak

Hiçbir yonga hatasız değildir. Üretici, üretimden sonra bulunan hataları <b>errata sheet</b>'te yayımlar. Bir şey belgede yazdığı gibi çalışmıyorsa ilk bakılacak yer burasıdır.

Errata'nın başında bütün maddelerin özeti ve hangi silikon revizyonunu etkilediği yer alır:

![ES0182 Table 3 özet tablosu: 2.2.13 Delay after an RCC peripheral clock enabling satırı ve revizyon sütunları](../images/datasheet/es_summary.png)

<sub>Kaynak: ES0182 Rev 19, Table 3 "Summary of device limitations", s. 2</sub>

Sütunlar silikon revizyonlarıdır (Rev. A, Z, 1, 2, Y, 4, 5, 6). <b>A</b> "sınırlama var, geçici çözüm var", <b>N</b> "sınırlama var, geçici çözüm yok", <b>P</b> "kısmi geçici çözüm", <b>-</b> "bu revizyonda düzeltilmiş" demektir. Kartındaki yonganın revizyonunu yonganın üzerindeki yazıdan veya `DBGMCU_IDCODE` register'ından okursun ([3.14](#c3-314-mini-proje)).

İşaretli madde doğrudan [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'deki kodumuzu ilgilendiriyor:

![ES0182 2.2.13: RCC çevre birimi saati açıldıktan sonraki gecikme; geçici çözümler işaretli](../images/datasheet/es_rcc_delay.png)

<sub>Kaynak: ES0182 Rev 19, Bölüm 2.2.13 "Delay after an RCC peripheral clock enabling", s. 12</sub>

<b>Açıklama:</b> RCC'de bir çevre biriminin saatini açan bit yazıldıktan sonra, çevre biriminin gerçekten açılması biraz zaman alır: AHB çevre birimlerinde 2 AHB saat çevrimi, APB çevre birimlerinde 1 + (AHB/APB ön bölücüsü) çevrim. Bu sürede çevre biriminin register'larına yazılanlar kaybolabilir.

<b>Geçici çözüm</b> (üçünden biri):

1. `DSB` komutuyla işlemcinin pipeline'ını yazma tamamlanana kadar durdurmak,
2. Saat bitini yazdıktan sonra n tane `NOP` koymak,
3. Saati açtıktan hemen sonra aynı register'ı <b>bir kez okumak</b>.

[Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'deki programda `RCC_AHB1ENR` yazımı ile `GPIOD_MODER` yazımı arasında `-O0` derlemede birkaç komut vardı ([1.8](#c1-18-derle-yükle-çalıştır)'deki `objdump` çıktısı); bu yüzden sorun görülmedi. Ama `-O2` ile derlediğinde iki yazma art arda gelebilir. Bu kitaptaki sürücüler bundan sonra saat açtıktan sonra bir okuma yapacak:

```c
RCC_AHB1ENR |= (1u << 3);   /* GPIODEN */
(void)RCC_AHB1ENR;          /* ES0182 2.2.13: geri okuma, saat etkin olana kadar bekletir */
```

> [!TIP]
> Yeni bir çevre birimiyle çalışmaya başlarken errata'da o çevre biriminin adını ara. STM32F407 errata'sında I2C, SPI, USART, ADC ve DMA için önemli maddeler vardır; ilgili bölümlerde (Bölüm 22–28) tek tek ele alınacak.

---

## <a name="c3-310-şematik-okumak"></a>3.10 Şematik Okumak

Şematik, kartın elektriksel bağlantı haritasıdır. Gömülü yazılımcının bir şematikten çıkarması gerekenler: <b>hangi pin nereye bağlı, aktif yüksek mi düşük mü, pull-up/pull-down var mı, saat kaynağı ne?</b>

| Sembol / ifade | Anlamı |
|---|---|
| Zikzak çizgi (R40, 510) | Direnç: adı ve değeri |
| İki paralel çizgi (C14, 20pF) | Kondansatör |
| Üçgen + çizgi, ok işaretli (LD4) | LED: üçgenin ucu katot tarafıdır, akım üçgen yönünde akar |
| Kesik dikdörtgen (X2, 8MHz) | Kristal |
| Yatay çizgiler, aşağı doğru küçülen (GND) | Toprak |
| VDD, 3V, 5V etiketleri | Besleme hatları |
| Sarı kutulu ad (PD12) | <b>Net etiketi</b>: aynı adı taşıyan bütün noktalar, farklı sayfalarda bile olsa birbirine bağlıdır |
| SB13, SB14 | <b>Lehim köprüsü</b> (solder bridge): lehimle kapatılan veya açılan bağlantı |
| Kırmızı çarpı, "Not Fitted", "N/A" | Bu parça kartta takılı değil |

### <a name="c3-mikrodenetleyici-sayfası"></a>Mikrodenetleyici sayfası

![MB997 şematiği: STM32F407VGT6 sembolü; PD12 pini (bacak 59) ve net etiketi işaretli](../images/datasheet/mb997_mcu.png)

<sub>Kaynak: MB997 E-01 şematiği (STM32F407G-DISC1), sayfa 7 "MCU"</sub>

Yonganın sembolü bir kutudur; her bacak kutunun kenarında adı (PD12) ve numarasıyla (59) gösterilir. Bacaktan çıkan hat bir <b>net etiketine</b> (sarı kutu, PD12) bağlanır. [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'deki LED devresi sayfa 4'te aynı `PD12` etiketiyle başlıyordu: iki sayfadaki aynı adlı etiketler aynı tel demektir. Şematikte bir sinyali izlemek, bu etiketleri sayfadan sayfaya takip etmektir.

### <a name="c3-kristal-devresi"></a>Kristal devresi

![MB997 şematiği: 8 MHz X2 kristali, 20 pF yük kondansatörleri ve takılı olmayan SB13/SB14 lehim köprüleri](../images/datasheet/mb997_crystal.png)

<sub>Kaynak: MB997 E-01 şematiği (STM32F407G-DISC1), sayfa 7 "MCU"</sub>

- <b>X2, 8 MHz</b>: Yonganın dış yüksek hızlı saat kaynağı (HSE). PH0-OSC_IN ve PH1-OSC_OUT pinlerine bağlı.
- <b>C14, C15 (20 pF)</b>: Kristalin yük kondansatörleri; değerleri kristalin datasheet'ine ve STM32'nin osilatör karakteristiklerine göre seçilir (AN2867).
- <b>SB13, SB14</b> üzerindeki kırmızı çarpı: Bu lehim köprüleri açık; yani PH0/PH1 kristale ayrılmış, başlıklara çıkmıyor.
- <b>MCO</b> etiketi: Alternatif olarak ST-LINK'in ürettiği 8 MHz saatin buraya verilebileceğini gösterir (UM1472 7.11.1); varsayılan durumda takılı değil.

Bölüm 14'te 168 MHz'e çıkarken kullanacağımız 8 MHz'lik HSE'nin kaynağı bu kristaldir.

---

## <a name="c3-311-belgede-kaybolmamak-çalışma-düzeni"></a>3.11 Belgede Kaybolmamak: Çalışma Düzeni

### <a name="c3-yeni-bir-çevre-birimine-başlarken-okuma-sırası"></a>Yeni bir çevre birimine başlarken okuma sırası

1. <b>Datasheet, blok şeması:</b> Çevre birimi hangi bus'ta? Kaç tane var?
2. <b>Datasheet, pin ve AF tabloları:</b> Sinyalleri hangi pinlere çıkabiliyor, hangi AF ile? Kartta bu pinler boş mu?
3. <b>Reference manual, "Main features" ve "Functional description":</b> Nasıl çalışıyor, hangi sırayla ayarlanıyor?
4. <b>Reference manual, register'lar:</b> Her bitin anlamı ve erişim tipi.
5. <b>Errata:</b> O çevre birimiyle ilgili bilinen hatalar.
6. <b>Application note:</b> Varsa, önerilen kullanım ve örnek kod.
7. <b>Şematik:</b> Kartta pinlere başka bir şey bağlı mı (LED, sensör, pull-up)?

### <a name="c3-pratik-ipuçları"></a>Pratik ipuçları

- <b>Tam register adıyla ara:</b> `GPIOx_MODER`, `RCC_APB1ENR`. Kısa adlar (`MODER`) yüzlerce sonuç verir.
- <b>Yer imleri (bookmarks):</b> PDF okuyucunun yan panelindeki içindekiler ağacını açık tut; RM0090'da 1741 sayfa arasında gezinmenin en hızlı yolu budur.
- <b>Metin olarak ara:</b> Linux'ta `pdfgrep` (veya `pdftotext` + `grep`) ile bir ifadenin geçtiği bütün sayfaları bir anda listelersin ([3.4](#c3-34-reference-manualın-anatomisi)'teki görüntü).
- <b>Revizyonu not et:</b> Kodunda bir register'ın davranışına dayanıyorsan yorumuna belgenin adını, revizyonunu ve bölümünü yaz (`/* RM0090 Rev 22, 7.3.10 */`). Bu kitaptaki kodlar böyle yazıldı.
- <b>Kendi özetini çıkar:</b> Sık kullandığın register'ların adres, bit ve anlamlarını bir sayfalık bir tabloda topla. [Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)'de bu tabloyu bir C başlık dosyasına (`stm32f407xx.h`) çevireceğiz.

---

## <a name="c3-312-özet"></a>3.12 Özet

- Her sorunun bir belgesi vardır: <b>DS</b> "ne var, elektriksel olarak nasıl", <b>RM</b> "nasıl çalışır, register'lar", <b>PM</b> "çekirdek", <b>ES</b> "bilinen hatalar", <b>AN</b> "nasıl yapılır", <b>UM + şematik</b> "kartta ne nereye bağlı".
- Reference manual bir aileyi anlatır; özelliğin yongada olup olmadığını datasheet'ten doğrula. Aynı RM'de aynı çevre biriminin farklı yongalar için iki bölümü olabilir: sayfa başlığını kontrol et.
- Pin numarası (fiziksel bacak) ile port pini (PD12) farklıdır. Alternate function numarası datasheet'in AF tablosundadır.
- Mutlak maksimum değerler hasar sınırıdır, çalışma değeri değil. FT pinler 5 V'a dayanır, TTa pinler dayanmaz. Bir GPIO ±8 mA verir; toplam 240 mA.
- Register açıklaması: başlık, ofset, reset değeri, bit diyagramı, erişim tipi, bit açıklamaları. Adres = taban + ofset.
- `rc_w1` bitleri `REG = BİT` ile, `rc_w0` bitleri `REG = ~BİT` ile temizlenir; `|=` ve `&=` başka bayrakları silebilir.
- ES0182 2.2.13: saat açtıktan sonra register'ı bir kez geri oku.
- Şematikte net etiketleri sayfaları birbirine bağlar; "Not Fitted" parçalar kartta yoktur.

---

## <a name="c3-313-karşılaşılabilecek-problemler"></a>3.13 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Reference manual'daki bir biti yazıyorsun ama hiçbir şey olmuyor | Bit senin yongada yok (başka bir aile üyesine ait) veya yanlış bölüme bakıyorsun | Sayfa başlığını ve datasheet'teki özellik listesini kontrol et |
| Pin alternate function'a alındı ama sinyal çıkmıyor | AF numarası yanlış, `AFRL`/`AFRH` karıştırıldı (pin 0–7 AFRL, 8–15 AFRH) | Datasheet Table 9'dan AF'yi tekrar oku; pin 8 ve üstü için `AFRH` kullan |
| Kesmelerden biri ara sıra kayboluyor | `rc_w1` bayrak <code>&#124;=</code> ile temizleniyor | `EXTI_PR = (1u << n);` |
| UART ara sıra byte kaçırıyor | `rc_w0` bayrak `&=` ile temizleniyor | `SR = ~BAYRAK;` veya belgedeki okuma sırasını kullan |
| Kod `-O0`'da çalışıyor, `-O2`'de çevre biriminin ilk ayarı tutmuyor | Saat açma gecikmesi (ES0182 2.2.13) | Saat bitini yazdıktan sonra register'ı geri oku |
| Debugger karta bağlanamıyor | `GPIOA_MODER` veya `GPIOB_MODER`'e düz `=` ile yazılıp SWD pinleri bozuldu | Reset butonuna basılı tutarak bağlan (`connect_assert_srst`), kodu düzelt |
| 5 V'luk sensör bağlandıktan sonra pin artık çalışmıyor | Sensör FT olmayan (TTa) bir pine bağlanmış | Pin tablosunda I/O yapısını kontrol et; seviye dönüştürücü kullan |
| Belgede bir değer anlamsız görünüyor | Belgede yazım hatası veya eski revizyon | Belgenin en yeni revizyonunu indir, "Revision history"yi oku, ST Community'de ara |

---

## <a name="c3-314-mini-proje"></a>3.14 Mini Proje

### <a name="c3-gereksinim"></a>Gereksinim

Kartındaki yonganın "kimlik kartını" çıkar: <b>aygıt kimliği (DEV_ID), silikon revizyonu (REV_ID), Flash boyutu ve 96 bitlik benzersiz kimlik (UID)</b>. Değerleri önce hiç kod yazmadan GDB ile oku, sonra bunları okuyup LED'lerle rapor eden bir program yaz. Silikon revizyonunu errata'nın sütunlarıyla eşleştir.

### <a name="c3-belgeden-bul"></a>Belgeden bul

<b>Aygıt kimliği:</b> RM0090'ın "Debug support" bölümünde:

![RM0090 DBGMCU_IDCODE: adres 0xE004 2000, REV_ID ve DEV_ID alanları; Revision 5 ve 6 kodu ile 0x413 aygıt kimliği vurgulu](../images/datasheet/rm_idcode.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 38.6.1 "MCU device ID code", s. 1676–1677</sub>

`DBGMCU_IDCODE` `0xE004 2000` adresinde, sadece 32 bit okunabilir. Bit 11:0 `DEV_ID` (STM32F405/407 için `0x413`), bit 31:16 `REV_ID` (ör. `0x101F` = Revision 5 veya 6).

<b>Flash boyutu ve benzersiz kimlik:</b> "Device electronic signature" bölümünde:

![RM0090 Bölüm 39: benzersiz kimlik taban adresi 0x1FFF 7A10 ve Flash boyutu adresi 0x1FFF 7A22](../images/datasheet/rm_uid_flash.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 39.1 ve 39.2, s. 1701–1702</sub>

UID `0x1FFF 7A10`'dan başlayan 3 word (96 bit); Flash boyutu `0x1FFF 7A22`'de 16 bitlik bir değer, birimi KB (`0x0400` = 1024 KB). Bu değerler fabrikada yazılır, değiştirilemez. UID, USB seri numarası veya cihaza özel şifreleme anahtarı üretmek için kullanılır.

### <a name="c3-bölüm-a--kod-yazmadan-gdb-ile"></a>Bölüm A — Kod yazmadan, GDB ile

GDB, çalışan bir yongadaki herhangi bir adresi okuyabilir. `make debug` OpenOCD'yi arka planda başlatır ve GDB'yi karta bağlar:

![GDB ile DBGMCU_IDCODE, Flash boyutu ve UID'nin okunması, ardından programdaki info değişkeninin yazdırılması](../images/datasheet/02_gdb_chip_id.png)

```text
(gdb) x/wx 0xE0042000
(gdb) x/hx 0x1FFF7A22
(gdb) x/3wx 0x1FFF7A10
```

`x/wx` "bu adresteki 1 word'ü (w) onaltılık (x) göster" demektir; `h` yarım word (16 bit). Kendi kartındaki değerler farklı olacak: özellikle UID her yongada farklıdır. GDB'nin ayrıntıları Bölüm 35'te.

### <a name="c3-bölüm-b--kod"></a>Bölüm B — Kod

Bölümün kodu: [`code/03_reading_datasheets/chip_id/main.c`](../code/03_reading_datasheets/chip_id/main.c).

```c
#define DBGMCU_IDCODE  (*(volatile uint32_t *)0xE0042000u)
#define FLASH_SIZE_KB  (*(volatile uint16_t *)0x1FFF7A22u)   /* 16 bitlik alan */
#define UID_BASE       ((volatile uint32_t *)0x1FFF7A10u)

struct chip_info {
    uint32_t dev_id;       /* DEV_ID[11:0]  */
    uint32_t rev_id;       /* REV_ID[15:0]  */
    uint32_t flash_kb;     /* F_SIZE        */
    uint32_t uid[3];       /* UID[95:0]     */
};

int main(void)
{
    struct chip_info info;
    uint32_t idcode = DBGMCU_IDCODE;

    info.dev_id   = idcode & 0xFFFu;           /* bit 11:0  */
    info.rev_id   = idcode >> 16;              /* bit 31:16 */
    info.flash_kb = FLASH_SIZE_KB;
    for (uint32_t i = 0; i < 3u; i++) {
        info.uid[i] = UID_BASE[i];
    }

    RCC_AHB1ENR |= (1u << 3);                  /* GPIODEN */
    (void)RCC_AHB1ENR;                         /* ES0182 2.2.13 */
    GPIOD_MODER &= ~0xFF000000u;
    GPIOD_MODER |=  0x55000000u;               /* PD12..PD15 çıkış */

    if (info.dev_id == 0x413u) {
        GPIOD_ODR |= (1u << LED_GREEN);
    } else {
        GPIOD_ODR |= (1u << LED_RED);
    }
    if (info.flash_kb == 1024u) {
        GPIOD_ODR |= (1u << LED_ORANGE);
    }

    for (;;) {
        GPIOD_ODR ^= (1u << LED_BLUE);         /* kalp atışı */
        delay(800000);
    }
}
```

Dikkat edilecek noktalar:

- `FLASH_SIZE_KB` bir `uint16_t` işaretçisiyle okunuyor; çünkü belge bu alanı 16 bit olarak tanımlıyor. 32 bit okusaydın yanındaki 2 byte'ı da alırdın.
- `UID_BASE` bir dizi gibi kullanılıyor: `UID_BASE[1]` = `0x1FFF 7A14`. İşaretçi aritmetiği [Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri)'de.
- `info` yerel bir değişken; çünkü [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'in en küçük startup kodu global değişkenleri hazırlamıyor.
- Saat açıldıktan sonraki geri okuma, [3.9](#c3-39-errata-okumak)'daki errata maddesinin uygulamasıdır.

### <a name="c3-test"></a>Test

```bash
cd ~/Embedded_System/code/03_reading_datasheets/chip_id
make flash
```

Beklenen: <b>yeşil</b> (DEV_ID = 0x413) ve <b>turuncu</b> (1024 KB) LED yanık, <b>mavi</b> yanıp sönüyor. Ardından `make debug` ile `print/x info` komutunu çalıştır, kendi yonganın `rev_id` değerini RM0090'daki listeyle eşleştir ve ES0182 özet tablosunda senin revizyonun için hangi maddelerin geçerli olduğunu bul.

---

## <a name="c3-315-teorik-değerlendirme-soruları"></a>3.15 Teorik Değerlendirme Soruları

1. Datasheet ile reference manual arasındaki fark nedir? Bir çevre biriminin yongada olup olmadığını hangisinden öğrenirsin?
2. NVIC ve SysTick register'larını neden RM0090'da değil PM0214'da ararsın?
3. "Pin 59" ile "PD12" arasındaki fark nedir?
4. PA2'yi USART2_TX olarak kullanmak için `MODER2` ve `AFRL2` alanlarına ne yazmalısın? Bu bilgileri hangi tablolardan buldun?
5. Mutlak maksimum değerler ile çalışma koşulları arasındaki fark nedir? 25 mA'lik pin sınırı bir LED'i 25 mA ile sürebileceğin anlamına gelir mi?
6. V<sub>DD</sub> = 3,3 V iken bir girişin kesin 1 okunması için gereken en düşük gerilim nedir?
7. 5 V çıkışlı bir sensörü PA5'e bağlamak neden tehlikelidir? PA0'a bağlamak neden güvenlidir?
8. `GPIOA_MODER`'in reset değeri neden `0x0000 0000` değil de `0xA800 0000`'dır?
9. `rc_w1`, `rc_w0` ve `w` erişim tipleri için bir biti doğru şekilde temizleyen/kuran C satırlarını yaz.
10. `EXTI_PR |= (1u << 3);` satırı neden hatalıdır?
11. ES0182 2.2.13 hangi durumu anlatır? Üç geçici çözümünü say.
12. Şematikte "SB" ve "Not Fitted" ne anlama gelir?
13. `RCC_APB1ENR`'yi RM0090'da aradığında iki sonuç buluyorsun. Hangisinin senin yongana ait olduğunu nasıl anlarsın?

### <a name="c3-cevap-anahtarı"></a>Cevap Anahtarı

1. Datasheet tek bir ürünü (F405/407) anlatır: neler var, pinler, elektriksel değerler. Reference manual bir aileyi anlatır: çevre birimleri nasıl çalışır, register'lar. Var olup olmadığını <b>datasheet</b> söyler.
2. Çünkü bunlar Arm'ın tasarladığı çekirdek çevre birimleridir; bütün Cortex-M4'lerde aynıdır ve Arm tabanlı programming manual'da anlatılır.
3. Pin 59 LQFP100 paketindeki fiziksel bacak numarasıdır; PD12 ise D portunun 12. bitidir. Kod port pinini, PCB tasarımı bacak numarasını kullanır; başka pakette aynı port pini başka bacakta olabilir veya hiç olmayabilir.
4. `MODER2 = 10` (alternate function), `AFRL2 = 7`. Datasheet Table 7 (pinin USART2_TX taşıdığı) ve Table 9 (AF7 sütunu); register alanları RM 8.4.1 ve 8.4.9.
5. Mutlak maksimum, aşılınca kalıcı hasar oluşabilecek sınırdır; çalışma garantisi vermez. Çalışma koşulları yonganın belgelendiği gibi çalıştığı aralıktır. Hayır: çıkış seviyeleri ±8 mA için garanti edilir; daha büyük yükler transistörle sürülmelidir.
6. 0,7 × 3,3 = 2,31 V.
7. PA5 TTa'dır, en çok 4,0 V'a dayanır; 5 V mutlak maksimumu aşar. PA0 FT'dir, V<sub>DD</sub> + 4 V'a kadar dayanır (dijital giriş modunda).
8. PA13, PA14, PA15 JTAG/SWD pinleridir ve debugger'ın bağlanabilmesi için reset'te alternate function modunda gelirler (bit 31:26 = `10 10 10`).
9. `rc_w1`: `REG = (1u << n);` — `rc_w0`: `REG = ~(1u << n);` — `w` (BSRR): kurmak için `REG = (1u << n);`, temizlemek için `REG = (1u << (n + 16));`.
10. `|=` önce register'ı okur; o an kurulu olan bütün bekleyen bitler 1 olarak geri yazılır ve hepsi temizlenir. Diğer hatların kesmeleri kaybolur.
11. RCC'de saat biti yazıldıktan sonra çevre biriminin etkin olması 2 AHB çevrimi (APB'de 1 + ön bölücü) sürebilir; bu sürede yapılan yazmalar kaybolabilir. Çözümler: `DSB`, n tane `NOP`, aynı RCC register'ını bir kez okumak.
12. SB lehim köprüsüdür (solder bridge); lehimle kapatılan/açılan bağlantı. "Not Fitted" parçanın kartta takılı olmadığını gösterir.
13. Sayfa başlığına bakarak: "Reset and clock control for STM32F405xx/07xx and STM32F415xx/17xx" yazan 7. bölüm bizimkidir; 6. bölüm F42x/43x içindir.

---

## <a name="c3-316-uygulamalı-lab-ve-kodlama-soruları"></a>3.16 Uygulamalı Lab ve Kodlama Soruları

<b>Lab 2.1 — Adres hesabı.</b> RM0090 Table 1'i ve ilgili register açıklamalarını kullanarak şu register'ların adreslerini bul: `GPIOB_IDR`, `GPIOE_BSRR`, `GPIOC_AFRH`, `RCC_APB2ENR`, `USART2_BRR`, `SPI1_CR1`.

<b>Çözüm:</b>

| Register | Taban | Ofset | Adres |
|---|---|---|---|
| `GPIOB_IDR` | `0x4002 0400` | `0x10` | `0x4002 0410` |
| `GPIOE_BSRR` | `0x4002 1000` | `0x18` | `0x4002 1018` |
| `GPIOC_AFRH` | `0x4002 0800` | `0x24` | `0x4002 0824` |
| `RCC_APB2ENR` | `0x4002 3800` | `0x44` | `0x4002 3844` |
| `USART2_BRR` | `0x4000 4400` | `0x08` | `0x4000 4408` |
| `SPI1_CR1` | `0x4001 3000` | `0x00` | `0x4001 3000` |

<b>Lab 2.2 — Reset değerini çöz.</b> Register haritasına göre `GPIOA_PUPDR`'nin reset değeri `0x6400 0000`, `GPIOB_PUPDR`'ninki `0x0000 0100`, `GPIOB_OSPEEDR`'ninki `0x0000 00C0`. Her değerin hangi pinlerde ne anlama geldiğini yaz. (`PUPDR`: `00` yok, `01` pull-up, `10` pull-down.)

<b>Çözüm:</b> `0x6400 0000` → bit 31:30 = `01` (PA15 pull-up), 29:28 = `10` (PA14 pull-down), 27:26 = `01` (PA13 pull-up). Bunlar JTDI, SWCLK, SWDIO pinlerinin JTAG standardının beklediği seviyeleri. `0x0000 0100` → bit 9:8 = `01`: PB4 (NJTRST) pull-up. `0x0000 00C0` → bit 7:6 = `11`: PB3 (JTDO/SWO) en yüksek hızda.

<b>Lab 2.3 — I2C1 pinlerini hazırla.</b> Kartın ses çipi I2C1'e PB6 (SCL) ve PB9 (SDA) üzerinden bağlı (UM1472). Datasheet'ten AF numarasını, reference manual'dan gerekli register alanlarını bulup pinleri <b>open-drain alternate function</b> olarak ayarlayan kodu yaz. Hangi pin `AFRL`'de, hangisi `AFRH`'de?

<b>Çözüm:</b> Table 9: PB6 ve PB9 için I2C1 → <b>AF4</b>. PB6 `AFRL` (bit 27:24), PB9 `AFRH` (pin 9 → `AFRH1`, bit 7:4). I2C hattı open-drain olmalı (`OTYPER` bit = 1).

```c
#define GPIOB_MODER   (*(volatile uint32_t *)0x40020400u)
#define GPIOB_OTYPER  (*(volatile uint32_t *)0x40020404u)
#define GPIOB_AFRL    (*(volatile uint32_t *)0x40020420u)
#define GPIOB_AFRH    (*(volatile uint32_t *)0x40020424u)

RCC_AHB1ENR |= (1u << 1);                         /* GPIOBEN */
(void)RCC_AHB1ENR;
GPIOB_MODER  &= ~((3u << 12) | (3u << 18));       /* MODER6, MODER9 = 00 */
GPIOB_MODER  |=  ((2u << 12) | (2u << 18));       /*                = 10 (AF) */
GPIOB_OTYPER |=  (1u << 6) | (1u << 9);           /* open-drain */
GPIOB_AFRL   = (GPIOB_AFRL & ~(0xFu << 24)) | (4u << 24);   /* AFRL6 = 4 */
GPIOB_AFRH   = (GPIOB_AFRH & ~(0xFu << 4))  | (4u << 4);    /* AFRH1 (PB9) = 4 */
```

<b>Lab 2.4 — Hata bul.</b> Aşağıdaki kesme fonksiyonu iki EXTI hattını (0 ve 1) kontrol ediyor. Test sırasında iki buton neredeyse aynı anda basıldığında bazen biri algılanmıyor. Hatayı bul ve düzelt.

```c
void EXTI0_IRQHandler(void)
{
    if (EXTI_PR & (1u << 0)) {
        EXTI_PR |= (1u << 0);
        button0_count++;
    }
}
```

<b>Çözüm:</b> `EXTI_PR |= (1u << 0)` register'ı okuyup geri yazar. O an hat 1'in bayrağı da kuruluysa (`rc_w1`) o da 1 olarak geri yazılır ve <b>temizlenir</b>; hat 1'in kesmesi hiç çalışmaz. Doğrusu: `EXTI_PR = (1u << 0);`

<b>Lab 2.5 — Elektriksel karar.</b> Bir arkadaşın kartın 4 LED'ine ek olarak dört adet 20 mA'lik kırmızı LED'i doğrudan PE8–PE11 pinlerine bağlamak istiyor. Datasheet'e göre bu tasarımı değerlendir.

<b>Çözüm:</b> Pin başına mutlak maksimum 25 mA olduğu için tek tek pinler hasar görmez, ama GPIO'lar çıkış seviyelerini sadece ±8 mA'e kadar garanti eder; 20 mA'de V<sub>OH</sub> belirgin düşer (V<sub>DD</sub> − 1,3 V, Table 49). Dört LED toplam 80 mA eder; yonganın kendi tüketimiyle birlikte 240 mA sınırının altında ama gereksiz yere yakın. Doğru tasarım: LED akımını direnç seçerek 5–8 mA'e düşürmek ya da LED'leri transistörle sürmek.

<b>Lab 2.6 — Belgeden bul.</b> Sadece belgeleri kullanarak şu soruları cevapla ve her cevabın belge, bölüm ve sayfasını yaz:

1. Kart üzerindeki ivmeölçerin çip seçme (CS) pini hangi port pinine bağlı?
2. USART1_TX hangi pinlere çıkabilir?
3. STM32F407'nin kaç tane CAN çevre birimi var, hangi bus'tadırlar?
4. `GPIOx_LCKR` register'ına yazmak için özel bir sıra gerekiyor mu?

<b>Çözüm:</b> 1. PE3 (UM1472 7.9 ve şematik sayfa 4: `CS_I2C/SPI` → PE3). 2. PA9 ve PB6, AF7 (DS8626 Table 9). 3. İki (CAN1, CAN2), APB1'de (DS8626 blok şeması ve RM0090 Table 1). 4. Evet: LCKK bitiyle yazma-yazma-yazma-okuma-okuma sırası (RM0090 8.4.8). Bölüm 16'da kullanılacak.

---

## <a name="c3-317-mülakat-soruları-ve-cevapları"></a>3.17 Mülakat Soruları ve Cevapları

<b>S1. Daha önce hiç kullanmadığın bir mikrodenetleyici veya sensörü sürmen istense nereden başlarsın?</b>

<b>İdeal cevap:</b> Önce belgeleri toplarım: datasheet, reference manual, errata, varsa uygulama notları ve kartın şematiği. Datasheet'ten çevre biriminin hangi bus'ta olduğunu, pinlerini ve alternate function'larını, elektriksel sınırları (gerilim seviyeleri, 5 V toleransı) öğrenirim. Reference manual'da "functional description" bölümünü okuyup başlatma sırasını çıkarırım, sonra register'lara geçerim. Errata'da o çevre birimiyle ilgili maddelere bakarım. Sensör ise datasheet'inden haberleşme protokolünü, adresini, kimlik (WHO_AM_I) register'ını ve zamanlama gereksinimlerini çıkarırım; ilk adım olarak kimlik register'ını okuyup haberleşmenin çalıştığını doğrularım. Lojik analizörle hattı izleyerek her adımı doğrularım.

<b>Mülakatçı neyi ölçüyor?</b> Sistemli çalışıp çalışmadığını. "Örnek kod bulurum" diye başlayan cevaplar zayıftır; "belgeden başlar, en küçük doğrulanabilir adımla ilerlerim" güçlüdür.

---

<b>S2. Datasheet ile reference manual arasındaki fark nedir?</b>

<b>İdeal cevap:</b> Datasheet tek bir ürünü anlatır: özellikleri, pinleri, elektriksel karakteristikleri, paketleri. Reference manual bir yonga ailesinin çevre birimlerinin nasıl çalıştığını ve register'larını anlatır; bu yüzden yongada olmayan özellikleri de içerebilir. Ayrıca çekirdeğin kendi register'ları (NVIC, SysTick) ayrı bir programming manual'dadır.

<b>Sık yapılan hata:</b> İkisini aynı belge sanmak ya da elektriksel değerleri reference manual'da aramak.

---

<b>S3. Errata nedir? Bir örnek verebilir misin?</b>

<b>İdeal cevap:</b> Üreticinin, yongada üretimden sonra bulunan ve belgelerdeki davranıştan sapan hataları ve geçici çözümlerini listelediği belgedir; maddeler silikon revizyonuna göre işaretlenir. Örnek: STM32F407'de RCC'den bir çevre biriminin saati açıldıktan hemen sonra yapılan yazma kaybolabilir; çözüm saat register'ını bir kez geri okumak ya da `DSB` kullanmaktır. Bir başka bilinen örnek grubu STM32F4 I2C çevre biriminin durum makinesindeki zamanlama hatalarıdır.

<b>Mülakatçı neyi ölçüyor?</b> Errata okumayı alışkanlık edinip edinmediğini. Gerçek bir madde anlatabilmek deneyim göstergesidir.

---

<b>S4. (Canlı kodlama) Bir kesme bayrağı register'ında bayraklar `rc_w1` tipinde. Sadece bit 5'teki bayrağı temizleyen kodu yaz. `|=` kullanmak neden yanlış?</b>

<b>İdeal cevap:</b>

```c
INT_FLAGS = (1u << 5);   /* sadece bit 5'e 1 yazılır; 0 yazılan bitler etkilenmez */
```

`INT_FLAGS |= (1u << 5)` derleyicide oku-OR-yaz dizisine dönüşür. Okunan değerde kurulu olan diğer bayraklar da 1 olarak geri yazılır; `rc_w1` olduğu için onlar da temizlenir ve o olaylar kaybolur.

<b>Sık yapılan hata:</b> Her register'ı aynı kalıpla (`|=`, `&= ~`) yazmak. Erişim tipine göre kalıp değişir.

<b>Ek puan:</b> `rc_w0` için doğru kalıbın `REG = ~(1u << n)` olduğunu ve `&=`'nin yarış durumu yarattığını eklemek.

---

<b>S5. Mutlak maksimum değer ile çalışma koşulu arasındaki fark nedir?</b>

<b>İdeal cevap:</b> Mutlak maksimum, kalıcı hasar oluşmadan dayanılabilecek sınırdır; bu değerlerde çalışma ve parametreler garanti edilmez, uzun süre maruz kalmak güvenilirliği düşürür. Çalışma koşulları yonganın belgelendiği gibi çalıştığı aralıktır; tasarım bu aralıkta, mümkünse pay bırakarak yapılır. Örneğin bir GPIO'nun mutlak maksimum akımı 25 mA'dir ama çıkış seviyeleri ±8 mA için garanti edilir.

---

<b>S6. 5 V çıkış veren bir sensörü 3,3 V'luk bir STM32'ye nasıl bağlarsın?</b>

<b>İdeal cevap:</b> Önce datasheet'te pinin I/O yapısına bakarım. FT (5 V toleranslı) bir pinse ve pin dijital giriş olarak kullanılacaksa doğrudan bağlanabilir; ama analog modda veya TTa/TT pinlerde değil. Sensöre giden sinyaller için (STM32'den 5 V'luk sensöre) sensörün V<sub>IH</sub> eşiğine bakarım; 3,3 V yetmiyorsa seviye dönüştürücü kullanırım. Çift yönlü open-drain hatlarda (I2C) MOSFET'li seviye dönüştürücü kullanılır. Analog sinyal ise gerilim bölücüyle ADC aralığına indirilir.

<b>Sık yapılan hata:</b> "STM32 5 V toleranslıdır" diye genellemek. Sadece FT pinler, sadece dijital modda.

---

<b>S7. Bir GPIO pininden ne kadar akım çekebilirsin? 20 mA'lik bir LED'i doğrudan sürer misin?</b>

<b>İdeal cevap:</b> STM32F407'de pin başına mutlak maksimum ±25 mA, çıkış seviyesi garantili akım ±8 mA, bütün pinlerin toplamı yonganın kendi tüketimiyle birlikte 240 mA. 20 mA'lik bir LED'i doğrudan sürmem; ya akımı direnç seçerek 5–8 mA'e düşürürüm (çoğu LED için yeterli parlaklık) ya da transistörle sürerim. Ayrıca aynı anda yanan LED'lerin toplam akımını hesaplarım.

---

<b>S8. Bir register'ın reset değeri neden önemlidir? Bir örnek ver.</b>

<b>İdeal cevap:</b> Reset değeri, yazılım hiçbir şey yapmadan donanımın hangi durumda olduğunu söyler; hangi ayarları yapmam gerektiğini ve hangilerine dokunmamam gerektiğini belirler. Örnek: STM32F4'te `GPIOA_MODER`'in reset değeri `0xA800 0000`'dır; PA13/PA14 (SWD) alternate function modunda gelir. Bu register'a düz `=` ile 0 yazan bir kod debugger bağlantısını koparır. Bir başka örnek: çevre birimi saatleri reset'te kapalıdır; açmadan register'lara yazmak etkisizdir.

---

<b>S9. Register açıklamasında "Reserved, must be kept at reset value" ne demek? Kodda nasıl uyarsın?</b>

<b>İdeal cevap:</b> Bu bitlerin bugün bir işlevi yok ama aynı ailenin başka bir üyesinde veya ileride olabilir; değiştirilmemeleri gerekir. `rw` register'larda okuma-değiştirme-yazma ile sadece kendi alanımı değiştirerek bu bitleri korurum. Register'a düz `=` ile yazmam gerekiyorsa ayrılmış bitlere reset değerlerini yazarım.

---

<b>S10. (Canlı kodlama) Elinde şu bilgiler var: USART2 APB1'de, saat biti `RCC_APB1ENR` (`0x4002 3840`) bit 17. PA2 ve PA3 için AF7 gerekiyor. `GPIOA` `0x4002 0000`'da; `MODER` ofset `0x00`, `AFRL` ofset `0x20`. Pinleri USART2'ye bağlayan kodu yaz.</b>

<b>İdeal cevap:</b> [3.7](#c3-37-uygulamalı-örnek-usart2yi-pa2pa3e-bağlamak)'deki kod. Konuşurken: "GPIOA'nın saatini AHB1ENR bit 0'dan, USART2'yi APB1ENR bit 17'den açıyorum; errata yüzünden bir geri okuma yapıyorum. MODER'de her pin 2 bit, PA2'nin alanı bit 5:4, PA3'ünki 7:6, AF modu `10`. AFRL'de her pin 4 bit: PA2 bit 11:8, PA3 bit 15:12, değer 7. Her alanı önce temizleyip sonra yazıyorum."

<b>Sık yapılan hatalar:</b> GPIO portunun saatini unutmak (sadece USART saatini açmak), AFRL'de pin başına 4 bit olduğunu unutmak, pin 8 ve üstü için AFRH yerine AFRL kullanmak.

---

<b>S11. Reset sonrası kullanılmayan pinleri nasıl bırakırsın?</b>

<b>İdeal cevap:</b> Reset sonrası pinler floating giriştir. Floating girişin gerilimi tanımsız bölgede gezinebilir; giriş tamponunda ara akım çekilir ve gürültüye açık olur, bu da tüketimi artırır. Düşük güçlü tasarımlarda kullanılmayan pinler analog moda alınır (giriş tamponu kapanır) veya pull-up/pull-down ile sabitlenir. ST'nin AN4899 uygulama notu da analog modu önerir.

<b>Mülakatçı neyi ölçüyor?</b> Donanımla yazılım arasındaki ilişkiyi; düşük güç bilincini.

---

## <a name="c3-318-kaynakça"></a>3.18 Kaynakça

<b>Üretici belgeleri</b>

- STMicroelectronics, <i>DS8626: STM32F405xx/STM32F407xx Datasheet</i>, Rev 12. Figure 5 (blok şeması), Figure 13 (LQFP100), Table 6–7 (pin tanımları), Table 9 (alternate function), Bölüm 6 (elektriksel karakteristikler).
- STMicroelectronics, <i>RM0090: Reference Manual</i>, Rev 22. Bölüm 1.1 (kısaltmalar), 2.3 (Table 1), 7.3.13 (`RCC_APB1ENR`), 8.3–8.4 (GPIO), 12.3.6 (`EXTI_PR`), 30.6.1 (`USART_SR`), 38.6.1 (`DBGMCU_IDCODE`), 39 (elektronik imza).
- STMicroelectronics, <i>PM0214: STM32 Cortex-M4 MCUs and MPUs Programming Manual</i>, Rev 10. Bölüm 4.1.
- STMicroelectronics, <i>ES0182: STM32F405/407xx and STM32F415/417xx Device Errata</i>, Rev 19. Bölüm 2.2.2, 2.2.13.
- STMicroelectronics, <i>UM1472: Discovery kit with STM32F407VG MCU</i>, Rev 9. Bölüm 7.3.3, 7.11; <i>MB997 şematiği</i>, E-01.
- STMicroelectronics, <i>AN2867: Oscillator design guide for STM8AF/AL/S, STM32 MCUs and MPUs</i>.
- STMicroelectronics, <i>AN4899: STM32 GPIO configuration for hardware settings and low-power consumption</i>.
- Arm, <i>Cortex-M4 Devices Generic User Guide</i> (DUI 0553).

<b>Kitaplar ve makaleler</b>

- Elecia White, <i>Making Embedded Systems</i>, 2. baskı, O'Reilly, 2024. Bölüm 2–4: şematik ve datasheet okumak, donanımla çalışmak.
- Israel Gbati, <i>Bare-Metal Embedded C Programming</i>, Packt, 2024. Bölüm 2: "Constructing peripheral registers from the datasheet".
- Carmine Noviello, <i>Mastering STM32</i>, 2. baskı, Leanpub, 2022. Bölüm 1 ve 6 (GPIO).
- Embedded Artistry, ["How to Read a Datasheet"](https://embeddedartistry.com/) yazı dizisi.
- SparkFun Learn, ["How to Read a Datasheet"](https://learn.sparkfun.com/tutorials/how-to-read-a-datasheet) ve ["How to Read a Schematic"](https://learn.sparkfun.com/tutorials/how-to-read-a-schematic).

<b>Araçlar</b>

- [pdfgrep](https://pdfgrep.org/): PDF içinde komut satırından arama (`sudo apt install pdfgrep`).


<div class="page-break"></div>

<div class="part-title">Kısım II<br>Gömülü Sistemler için C</div>

<div class="page-break"></div>

# <a name="c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim"></a>Bölüm 4 — Veri Tipleri, Sayı Sistemleri ve Bellekte Gösterim

> <b>Bu bölümde:</b>
> - C programlarını önce bilgisayarında derleyip çalıştırarak denemeyi öğreneceksin.
> - İkilik, onaltılık ve onluk sayılar arasında hızlı dönüşüm yapacak, register değerlerini bit bit okuyacaksın.
> - İşaretsiz sayıların sarmasını (wrap-around), işaretli sayıların ikiye tümleyen gösterimini ve işaretli taşmanın neden <b>tanımsız davranış</b> olduğunu göreceksin.
> - C tiplerinin Cortex-M4'teki boyutlarını belgeden (AAPCS) ve derleyiciden öğrenecek, `char`'ın ARM'da işaretsiz olduğunu göreceksin.
> - `<stdint.h>` tiplerini, tamsayı terfisini ve olağan aritmetik dönüşümleri; mülakatlarda en çok sorulan tip tuzaklarını çözeceksin.
> - Endianness'ı, sensör ve ADC verisinin çözülmesini, `float` ile sabit noktalı sayıları öğreneceksin.
>
> <b>Ön koşul:</b> [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı) — ilk program ve register yazımı, [Bölüm 3](#c3-bölüm-3--datasheet-ve-reference-manual-okumak) — belgelerden alıntı okumak. C'yi hiç bilmiyorsan değişken, `if`, `for` ve fonksiyon kavramlarını bir giriş kaynağından (ör. K&R'nin ilk bölümü) bir akşamda gözden geçirmen yeterli.

---

## <a name="c4-41-cyi-önce-bilgisayarda-denemek"></a>4.1 C'yi Önce Bilgisayarda Denemek

Kısım II'nin konuları (tipler, bit işlemleri, işaretçiler, bellek) donanımdan bağımsızdır. Bunları her seferinde karta yüklemek yerine <b>bilgisayarında</b> derleyip çalıştırmak çok daha hızlıdır: sonucu `printf` ile anında görürsün. Kartta farklı davranan durumlar (tip boyutları, `char`'ın işareti, FPU) ise doğrudan ARM derleyicisinin çıktısından okunur.

Bilgisayarındaki derleyiciyi kur:

```bash
sudo apt install build-essential      # gcc, make, libc başlıkları
gcc --version
```

İlk program ve en sık kullanacağın `printf` biçimleri:

```c
#include <stdio.h>

int main(void)
{
    int sicaklik = -12;
    unsigned int sayac = 42;

    printf("sicaklik = %d\n", sicaklik);     /* %d : işaretli onluk          */
    printf("sayac    = %u\n", sayac);        /* %u : işaretsiz onluk         */
    printf("sayac    = 0x%X\n", sayac);      /* %X : onaltılık (büyük harf)  */
    printf("sayac    = 0x%08X\n", sayac);    /* %08X: 8 haneye sıfırla doldur */
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra merhaba.c -o merhaba
./merhaba
```

> [!IMPORTANT]
> Her zaman <b>`-Wall -Wextra`</b> ile derle ve uyarıları hata gibi ciddiye al. Bu bölümdeki tuzakların çoğunu derleyici zaten görür; uyarıyı okumayan programcı görmez.

Bölümün bütün kodları: [`code/04_data_types/`](../code/04_data_types/). `make` hepsini derler.

---

## <a name="c4-42-bit-byte-ve-sayı-sistemleri"></a>4.2 Bit, Byte ve Sayı Sistemleri

Bilgisayar her şeyi <b>bit</b> (0 veya 1) olarak tutar. Gömülü yazılımda en çok kullanılan gruplar:

| Ad | Bit | Cortex-M'de |
|---|---|---|
| bit | 1 | Bir register alanının en küçük birimi |
| nibble | 4 | Tek bir onaltılık hane |
| byte | 8 | Belleğin adreslenebilen en küçük birimi |
| halfword | 16 | `uint16_t` |
| <b>word</b> | <b>32</b> | Register genişliği, `uint32_t` |
| doubleword | 64 | `uint64_t` |

> [!NOTE]
> "Word" kelimesinin boyutu mimariye bağlıdır. Arm belgelerinde (ve RM0090'da) word <b>32 bit</b> demektir; x86 belgelerinde ise tarihsel olarak 16 bittir. Bir belgede "word" gördüğünde hangi mimarinin belgesi olduğuna bak.

### <a name="c4-üç-sayı-sistemi"></a>Üç sayı sistemi

Aynı sayının üç yazılışı:

| Onluk | İkilik | Onaltılık | C'de yazımı |
|---|---|---|---|
| 0 | `0000` | `0` | `0`, `0x0` |
| 5 | `0101` | `5` | `5`, `0x5`, `0b0101` |
| 10 | `1010` | `A` | `10`, `0xA` |
| 15 | `1111` | `F` | `15`, `0xF` |
| 255 | `1111 1111` | `FF` | `255`, `0xFF` |
| 4096 | `0001 0000 0000 0000` | `1000` | `4096`, `0x1000` |

<b>Onaltılık (hexadecimal)</b> gömülü yazılımın ana dilidir; çünkü her onaltılık hane tam olarak 4 bite (bir nibble'a) karşılık gelir. 32 bitlik bir register 8 onaltılık haneyle yazılır ve her hane doğrudan 4 biti gösterir. Bu tabloyu ezberlemen işini çok hızlandırır:

| Hane | Bitler | Hane | Bitler | Hane | Bitler | Hane | Bitler |
|---|---|---|---|---|---|---|---|
| `0` | `0000` | `4` | `0100` | `8` | `1000` | `C` | `1100` |
| `1` | `0001` | `5` | `0101` | `9` | `1001` | `D` | `1101` |
| `2` | `0010` | `6` | `0110` | `A` | `1010` | `E` | `1110` |
| `3` | `0011` | `7` | `0111` | `B` | `1011` | `F` | `1111` |

### <a name="c4-bir-register-değerini-okumak"></a>Bir register değerini okumak

[Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'in mini projesinde `GPIOD_MODER`'e `0x5500 0000` yazdık. Bunu bit bit açalım:

| Bitler | 31:30 | 29:28 | 27:26 | 25:24 | 23:0 |
|---|---|---|---|---|---|
| Alan | `MODER15` | `MODER14` | `MODER13` | `MODER12` | `MODER11` … `MODER0` |
| İkilik | `01` | `01` | `01` | `01` | hepsi `00` |
| Onaltılık hane | `5` (bit 31:28 = `0101`) | | `5` (bit 27:24 = `0101`) | | `00 0000` |

Dört pin de `01`, yani genel amaçlı çıkış.

`GPIOA_MODER`'in reset değeri `0xA800 0000` ([3.6](#c3-36-register-haritası-ve-adres-hesabı)): `A` = `1010`, `8` = `1000` → bit 31:26 = `10 10 10` → PA15, PA14, PA13 alternate function.

### <a name="c4-dönüşüm-yöntemleri"></a>Dönüşüm yöntemleri

<b>İkilikten onluğa:</b> Her 1 bitinin basamak değerini topla. `0b1011 0010` = 128 + 32 + 16 + 2 = <b>178</b>.

<b>Onluktan ikiliğe:</b> Sayıyı sırayla 2'ye böl, kalanları sondan başa yaz; ya da büyükten küçüğe 2'nin kuvvetlerini çıkar. 178 = 128 + 50 → 50 = 32 + 18 → 18 = 16 + 2 → bitler 7, 5, 4, 1 → `1011 0010`.

<b>İkilikle onaltılık arası:</b> Sağdan 4'erli grupla, her grubu tablodan oku. `1011 0010` = `B2`. Tersi de aynı: `0x3C` = `0011 1100`.

<b>Onaltılıktan onluğa:</b> `0xB2` = 11 × 16 + 2 = 178. Büyük sayılarda hesap makinesi kullan; mülakatta ise 2'nin kuvvetlerini bilmek yeter:

| 2<sup>n</sup> | Değer | Onaltılık | Akılda kalsın |
|---|---|---|---|
| 2<sup>8</sup> | 256 | `0x100` | 1 byte'ın değer sayısı |
| 2<sup>10</sup> | 1024 | `0x400` | 1 KB (Flash boyutu `0x0400` KB'tı, [3.14](#c3-314-mini-proje)) |
| 2<sup>12</sup> | 4096 | `0x1000` | 12 bitlik ADC'nin değer sayısı |
| 2<sup>16</sup> | 65 536 | `0x1 0000` | 16 bitlik zamanlayıcının sayma aralığı |
| 2<sup>20</sup> | 1 048 576 | `0x10 0000` | 1 MB |
| 2<sup>31</sup> | 2 147 483 648 | `0x8000 0000` | `INT32_MAX` + 1 |
| 2<sup>32</sup> | 4 294 967 296 | `0x1 0000 0000` | 32 bitin değer sayısı |

### <a name="c4-cde-sayı-yazımı-ve-sekizlik-tuzağı"></a>C'de sayı yazımı ve sekizlik tuzağı

```c
uint32_t a = 178;            /* onluk                              */
uint32_t b = 0xB2;           /* onaltılık                          */
uint32_t c = 0b10110010;     /* ikilik: GCC uzantısı, C23'te standart */
uint32_t d = 0262;           /* SEKİZLİK! 0 ile başlayan sayı = 178    */
uint32_t e = 010;            /* 8'dir, 10 değil                    */
```

0 ile başlayan bir sayı C'de <b>sekizlik</b> (octal) tabandır. Bir tabloyu hizalamak için `010`, `020` gibi yazan programcı 8 ve 16 elde eder. MISRA C bu yüzden sekizlik sabitleri yasaklar.

---

## <a name="c4-43-i̇şaretsiz-tamsayılar-ve-sarma"></a>4.3 İşaretsiz Tamsayılar ve Sarma

n bitlik işaretsiz (unsigned) bir tamsayı <b>0 … 2<sup>n</sup> − 1</b> aralığındadır: `uint8_t` 0…255, `uint16_t` 0…65 535, `uint32_t` 0…4 294 967 295.

Aralığın dışına çıkıldığında ne olur? C standardı işaretsiz aritmetiğin <b>hiçbir zaman taşmadığını</b>, sonucun 2<sup>n</sup>'e göre <b>modülo</b> alındığını söyler:

![C11 standardı 6.2.5p9: işaretsiz işlenenlerle yapılan bir hesap asla taşmaz, sonuç modülo alınır](../images/types/c11_unsigned_wrap.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.2.5 paragraf 9, s. 40</sub>

Yani `uint8_t` için 255 + 1 = 0, 0 − 1 = 255. Bu davranışa <b>sarma</b> (wrap-around) denir ve <b>tanımlıdır</b>: her derleyicide, her optimizasyon seviyesinde aynı sonucu verir.

```c
uint8_t  c = 255;  c++;        /* c = 0           */
uint32_t t = 0u - 1u;          /* t = 0xFFFFFFFF  */
```

Gömülü sistemde sarma sürekli karşına çıkar: 16 bitlik bir zamanlayıcı sayacı 65 535'ten 0'a döner, 32 bitlik milisaniye sayacı yaklaşık 49,7 günde bir başa döner. Bölüm 18'de sarmaya dayanıklı zaman karşılaştırmasının (`now - start >= timeout`) tam da bu modülo davranışı sayesinde çalıştığını göreceksin.

> [!WARNING]
> İşaretsiz çıkarma <b>asla negatif olmaz</b>: `now - start` (5 − 10), −5 değil 4 294 967 291'dir. `if (now - start < 0)` koşulu her zaman yanlıştır; derleyici `-Wextra` ile uyarır ([4.7](#c4-47-tamsayı-terfisi-ve-olağan-aritmetik-dönüşümler)).

---

## <a name="c4-44-negatif-sayılar-i̇kiye-tümleyen-gösterim"></a>4.4 Negatif Sayılar: İkiye Tümleyen Gösterim

Negatif sayıları bitlerle göstermenin birkaç yolu düşünülmüştür:

| Gösterim | −5 (8 bit) | Sorun |
|---|---|---|
| İşaret-büyüklük (sign-magnitude) | `1000 0101` | İki sıfır var (+0, −0); toplama devresi karmaşık |
| Bire tümleyen (ones' complement) | `1111 1010` | Yine iki sıfır |
| <b>İkiye tümleyen (two's complement)</b> | <b>`1111 1011`</b> | <b>Tek sıfır; toplama ve çıkarma işaretsizle aynı devre</b> |

Bütün modern işlemciler (Cortex-M dahil) <b>ikiye tümleyen</b> kullanır. C23 standardı da artık ikiye tümleyeni zorunlu kılar.

### <a name="c4-nasıl-hesaplanır"></a>Nasıl hesaplanır?

Bir sayının negatifini almak için: <b>bütün bitleri ters çevir, 1 ekle</b>. Yani `-x == ~x + 1`.

```
  +5 = 0000 0101
  ~5 = 1111 1010     (bitleri ters çevir)
 + 1 = 1111 1011     = −5
```

Tersi de aynı kuraldır: `1111 1011`'in bitlerini çevirip 1 eklersen `0000 0101` = 5 bulursun; demek ki sayı −5'tir.

<b>En üst bit (MSB) işaret bitidir:</b> 0 ise sayı sıfır veya pozitif, 1 ise negatiftir. n bitlik işaretli sayının aralığı <b>−2<sup>n−1</sup> … 2<sup>n−1</sup> − 1</b>'dir ve asimetriktir:

| Tip | En küçük | En büyük |
|---|---|---|
| `int8_t` | −128 (`0x80`) | 127 (`0x7F`) |
| `int16_t` | −32 768 (`0x8000`) | 32 767 (`0x7FFF`) |
| `int32_t` | −2 147 483 648 (`0x8000 0000`) | 2 147 483 647 (`0x7FFF FFFF`) |

Aynı bit deseni hangi tiple okunduğuna göre farklı bir sayıdır: `0xFF` `uint8_t` olarak 255, `int8_t` olarak −1'dir. Register'lar bitleri tutar; o bitlere anlamı <b>senin seçtiğin tip</b> verir.

### <a name="c4-i̇şaretli-taşma-tanımsız-davranıştır"></a>İşaretli taşma tanımsız davranıştır

İşaretsiz sayıların aksine, işaretli bir hesabın sonucu tipin aralığına sığmazsa C standardı hiçbir şey garanti etmez:

![C11 standardı 6.5p5: bir ifadenin sonucu tipinin aralığında değilse davranış tanımsızdır](../images/types/c11_signed_ub.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.5 paragraf 5, s. 76</sub>

<b>Tanımsız davranış</b> (undefined behavior, UB) "sonuç rastgele olur" demek değildir; "derleyici bu durumun <b>hiç olmayacağını varsayabilir</b>" demektir. Optimizasyon yapan derleyici bu varsayımı kullanır. Şu fonksiyona bakalım ([`overflow.c`](../code/04_data_types/overflow.c)):

```c
int will_grow(int x)
{
    int next = x + 1;              /* x = INT_MAX iken tanımsız davranış */
    return next > x;
}
```

Matematikte `x + 1 > x` her zaman doğrudur. `int`'te ise `x = INT_MAX` iken `x + 1` taşar. Aynı kodu iki optimizasyon seviyesiyle derleyelim:

![overflow programının -O0 ve -O2 ile derlenmiş iki sürümünün farklı sonuç vermesi](../images/types/03_overflow.png)

```bash
make overflow-O0 overflow-O2
./overflow-O0
./overflow-O2
```

`-O0`'da işlemci toplamayı gerçekten yapar, sonuç sarar (INT_MIN olur) ve karşılaştırma 0 verir. `-O2`'de derleyici "işaretli taşma olamaz, o halde `x + 1 > x` her zaman doğrudur" diye düşünür ve fonksiyonu <b>tek bir `return 1;`</b> yapar. Cortex-M4 için derlenen kod bunu açıkça gösterir:

![will_grow fonksiyonunun Cortex-M4 için -O2 ile derlenmiş hali: movs r0, #1](../images/types/04_overflow_arm.png)

```bash
make overflow_arm.lst
grep -A2 '<will_grow>:' overflow_arm.lst
```

> [!CAUTION]
> Tanımsız davranış içeren kod "bugün çalışıyor" olabilir; derleyici sürümü veya optimizasyon seviyesi değiştiğinde sessizce bozulur. Gömülü sistemde bu, sahadaki cihazın bir yazılım güncellemesinden sonra arızalanması demektir. Sarma istiyorsan <b>işaretsiz</b> tip kullan.

İşaretli taşmayı çalışırken yakalamanın yolu GCC ve Clang'in <b>UBSan</b> (Undefined Behavior Sanitizer) aracıdır. [4.7](#c4-47-tamsayı-terfisi-ve-olağan-aritmetik-dönüşümler)'de bir örneğini göreceksin.

---

## <a name="c4-45-cnin-tamsayı-tipleri-ve-boyutları"></a>4.5 C'nin Tamsayı Tipleri ve Boyutları

C standardı temel tiplerin boyutlarını <b>sabitlemez</b>, sadece en küçük aralıklarını belirler:

| Tip | Standardın garantisi | Cortex-M4 (AAPCS) | x86-64 Linux | x86-64 Windows |
|---|---|---|---|---|
| `char` | en az 8 bit | 8 bit, <b>işaretsiz</b> | 8 bit, işaretli | 8 bit, işaretli |
| `short` | en az 16 bit | 16 | 16 | 16 |
| `int` | en az 16 bit | 32 | 32 | 32 |
| `long` | en az 32 bit | <b>32</b> | <b>64</b> | 32 |
| `long long` | en az 64 bit | 64 | 64 | 64 |
| işaretçi | — | 32 | 64 | 64 |
| `float` / `double` | — | 32 / 64 | 32 / 64 | 32 / 64 |

Örneğin 16 bitlik MSP430 veya 8 bitlik AVR'de `int` 16 bittir. Aynı kod Cortex-M4'te 32 bitte çalışır. Bu yüzden "int 4 byte'tır" diye düşünen kod taşınabilir değildir.

### <a name="c4-belgeden-aapcs"></a>Belgeden: AAPCS

Bir mimaride C tiplerinin boyutlarını o mimarinin <b>ABI</b>'si (Application Binary Interface) belirler. Arm için bu belge <b>AAPCS</b>'tir (Procedure Call Standard for the Arm Architecture):

![AAPCS32 Bölüm 5.1: temel veri tiplerinin byte boyutları ve hizalamaları; işaretçi satırları işaretli](../images/types/aapcs_fundamental.png)

<sub>Kaynak: Arm IHI 0042 AAPCS32 (Procedure Call Standard for the Arm Architecture), 2024Q3, Bölüm 5.1 "Fundamental Data Types", s. 13</sub>

Tablo makine tiplerini verir: word 4 byte ve 4 byte hizalı, işaretçiler 4 byte. "Bit 0 of a code pointer indicates the target instruction set type (0 Arm, 1 Thumb)" notu, [1.8](#c1-18-derle-yükle-çalıştır)'de vektör tablosunda gördüğümüz <b>+1 Thumb bitinin</b> kaynağıdır. C tiplerinin bu makine tiplerine eşlenmesi ise belgenin 8. bölümündeki tablodadır:

![AAPCS32 Bölüm 8.1.1: C tiplerinin Arm makine tiplerine eşlenmesi; char satırı ve long satırları işaretli](../images/types/aapcs_c_types.png)

<sub>Kaynak: Arm IHI 0042 AAPCS32, 2024Q3, Bölüm 8.1.1 "Arithmetic Types", s. 30</sub>

İki önemli satır: <b>`char` işaretsiz bir byte'tır</b> (not sütunu: "LDRB is unsigned", yani byte'ı işaretsiz yükleyen komut kullanılır) ve <b>`long` bir word'dür</b> (4 byte).

### <a name="c4-derleyiciye-sormak"></a>Derleyiciye sormak

Belgeyi doğrulamanın en kesin yolu derleyiciye sormaktır. GCC, hedef için tanımladığı bütün makroları `-dM -E` ile listeler:

![arm-none-eabi-gcc'nin tanımladığı tip boyutu makroları: long 4 byte, char işaretsiz, int32_t long int](../images/types/01_arm_types.png)

```bash
echo | arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -dM -E - | grep -E "__SIZEOF_|__CHAR_UNSIGNED__|__INT32_TYPE__"
```

Bu yöntem kartı hiç bağlamadan, sadece derleyiciyle doğruluk kontrolü yapmanı sağlar. [Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)'de aynı amaçla `_Static_assert` kullanacağız.

### <a name="c4-charın-işareti"></a>`char`'ın işareti

C standardı düz `char`'ın işaretli mi işaretsiz mi olacağını derleyiciye bırakır:

![C11 standardı 6.2.5p15: char, signed char veya unsigned char ile aynı aralığa ve davranışa sahip olacak şekilde tanımlanır](../images/types/c11_char.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.2.5 paragraf 15, s. 41</sub>

x86'da `char` işaretli, ARM'da işaretsizdir. Bilgisayarda çalışıp kartta bozulan klasik bir kod:

```c
char c = 0xFF;
if (c == -1) {          /* x86'da doğru (c = -1), ARM'da yanlış (c = 255) */
    ...
}

char ch;
while ((ch = getchar()) != EOF) {   /* ARM'da sonsuz döngü: ch hiçbir zaman -1 olamaz */
    ...
}
```

<b>Kural:</b> Düz `char`'ı sadece <b>metin karakteri</b> için kullan. Sayı veya ham byte için her zaman `uint8_t` ya da `int8_t` yaz. (`getchar()` zaten `int` döndürür; dönüş değerini `int`'te tut.)

---

## <a name="c4-46--boyutu-belli-tipler"></a>4.6 `<stdint.h>`: Boyutu Belli Tipler

Gömülü yazılımda bir değişkenin boyutu çoğu zaman donanım tarafından belirlenir: 32 bitlik register, 16 bitlik sensör verisi, 8 bitlik UART karakteri. Bu yüzden C99'dan beri `<stdint.h>` başlığındaki tipler kullanılır:

| Tip ailesi | Örnek | Anlamı | Ne zaman? |
|---|---|---|---|
| Tam genişlik (exact-width) | `uint8_t`, `int16_t`, `uint32_t`, `int64_t` | Tam olarak n bit | Register'lar, protokol alanları, bellek düzeninin önemli olduğu her yer |
| En az (least) | `uint_least16_t` | En az n bit, en küçük tip | Tam genişliğin bulunmadığı egzotik mimariler |
| Hızlı (fast) | `uint_fast8_t` | En az n bit, en hızlı tip | Döngü sayaçları, yerel hesaplar |
| İşaretçi boyutunda | `uintptr_t`, `intptr_t` | Bir adresi tutabilecek tamsayı | Adresle aritmetik ([Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri)) |
| En büyük | `uintmax_t` | En geniş tamsayı | Nadiren |

Cortex-M4'te `uint_fast8_t` ve `uint_fast16_t` aslında 32 bittir ([4.5](#c4-45-cnin-tamsayı-tipleri-ve-boyutları)'teki derleyici çıktısı: `__INT_FAST8_TYPE__ int`). Çünkü 32 bitlik bir işlemci 8 bitlik değişkenle hesap yaparken sonucu her adımda 8 bite kırpmak için fazladan komut harcar. Sadece bir döngü sayacı için `uint8_t` yerine `uint32_t` (veya `uint_fast8_t`) kullanmak hem daha hızlı hem de [Lab 3.4](#c4-415-uygulamalı-lab-ve-kodlama-soruları)'teki tuzaktan uzak tutar.

<b>Diğer yararlı başlıklar ve tipler:</b>

- `<stdbool.h>`: `bool`, `true`, `false`. (C23'te anahtar kelime oldu.)
- `<stddef.h>`: `size_t` (nesne boyutu, `sizeof`'un tipi, işaretsiz), `ptrdiff_t`, `NULL`, `offsetof`.
- `<limits.h>`: `INT_MAX`, `CHAR_BIT`... ve `<stdint.h>` içinde `UINT32_MAX`, `INT16_MIN`...

### <a name="c4-int32_t-armda-long-inttir"></a>`int32_t` ARM'da `long int`'tir: `<inttypes.h>`

[4.5](#c4-45-cnin-tamsayı-tipleri-ve-boyutları)'teki derleyici çıktısında ilginç bir satır vardı: `__INT32_TYPE__ long int`. Arm GNU Toolchain'in C kütüphanesinde (newlib) `int32_t`, `int` değil `long` olarak tanımlıdır. İkisi de 32 bit olduğu için hesaplarda fark yoktur, ama `printf` biçimi farklıdır:

![arm-none-eabi-gcc'nin int32_t'yi %d ile yazdırırken verdiği -Wformat uyarısı](../images/types/02_stdint_warn.png)

```bash
make stdint_arm_warn
```

Bilgisayarda uyarısız derlenen `printf("%d", x)` kartta uyarı verir (ve 64 bitlik bir platformda `long` için yanlış sonuç da verebilir). Taşınabilir çözüm `<inttypes.h>`'deki biçim makrolarıdır ([`stdint_demo.c`](../code/04_data_types/stdint_demo.c)):

```c
#include <inttypes.h>

int32_t  temp = -40;
uint32_t tick = 4000000000u;
uint8_t  reg  = 0xA5;

printf("temp = %" PRId32 "\n", temp);    /* "%" "ld" "\n" gibi açılır     */
printf("tick = %" PRIu32 "\n", tick);
printf("reg  = 0x%02" PRIX8 "\n", reg);
```

### <a name="c4-sabitlerin-tipi-ve-sonekler"></a>Sabitlerin tipi ve sonekler

`1000` gibi bir sayı sabitinin tipi `int`'tir. Büyük hesapları baştan doğru tipte başlatmak için sonek kullan:

| Yazım | Tip (Cortex-M4) |
|---|---|
| `1000` | `int` |
| `1000u` | `unsigned int` |
| `1000ul` | `unsigned long` |
| `1000ull` | `unsigned long long` (64 bit) |
| `UINT32_C(1000)` | `uint32_t`'ye uygun sabit (`<stdint.h>`) |
| `UINT64_C(1000)` | `uint64_t`'ye uygun sabit |

Register maskelerinde `1u << 3` yazmamızın sebebi buydu: `1 << 31` işaretli `int`'te taşar (tanımsız), `1u << 31` ise tanımlıdır ([Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler)).

---

## <a name="c4-47-tamsayı-terfisi-ve-olağan-aritmetik-dönüşümler"></a>4.7 Tamsayı Terfisi ve Olağan Aritmetik Dönüşümler

Mülakatlarda en çok sorulan tip soruları bu bölümden çıkar. İki kural her şeyi açıklar.

### <a name="c4-kural-1--tamsayı-terfisi-integer-promotion"></a>Kural 1 — Tamsayı terfisi (integer promotion)

`int`'ten küçük tipler (`char`, `short`, `uint8_t`, `int16_t`, `bool`...) bir ifadede kullanılmadan önce <b>`int`'e</b> çevrilir:

![C11 standardı 6.3.1.1p2: int tüm değerleri gösterebiliyorsa değer int'e çevrilir; bunlara tamsayı terfisi denir](../images/types/c11_promotion.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.3.1.1 paragraf 2–3, s. 51</sub>

Yani iki `uint8_t`'yi topladığında toplama 8 bitte değil, 32 bitlik `int`'te yapılır. Sonuç `uint8_t`'ye ancak geri atandığında kırpılır. İşaretli kutudaki cümle de önemli: `char`'ın işaretli mi olduğu uygulamaya bağlı olduğu için terfi sonucu da platforma göre değişir ([4.5](#c4-45-cnin-tamsayı-tipleri-ve-boyutları)).

### <a name="c4-kural-2--olağan-aritmetik-dönüşümler-usual-arithmetic-conversions"></a>Kural 2 — Olağan aritmetik dönüşümler (usual arithmetic conversions)

İki işlenen farklı tipteyse (terfiden sonra) ortak bir tipe çevrilir. Tamsayılar için en tehlikeli adım işaretlidir:

![C11 standardı 6.3.1.8: işaretsiz işlenenin rütbesi büyük veya eşitse işaretli işlenen işaretsiz tipe çevrilir](../images/types/c11_usual_conv.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.3.1.8 paragraf 1, s. 53</sub>

İşaretli bir `int` ile işaretsiz bir `unsigned int` karşılaşırsa (ikisinin "rütbesi" eşittir), <b>işaretli olan işaretsize çevrilir</b>. −1 işaretsize çevrilince 4 294 967 295 olur.

### <a name="c4-yedi-tuzak"></a>Yedi tuzak

[`promotions.c`](../code/04_data_types/promotions.c) programı bu kuralların sonuçlarını gösterir. Çalıştırmadan önce her satırın sonucunu tahmin etmeye çalış:

![promotions programının çıktısı: yedi tip dönüşümü tuzağının sonuçları](../images/types/06_promotions.png)

```bash
make promotions
./promotions
```

| # | Kod | Sonuç | Neden? |
|---|---|---|---|
| 1 | `uint8_t a = 200, b = 100; uint8_t s = a + b;` | `a + b` = 300, `s` = 44, `a + b > 255` doğru | Toplama `int`'te yapılır; 300, `uint8_t`'ye atanırken 300 mod 256 = 44 olur |
| 2 | `uint8_t x = 0xF0; ~x == 0x0F` | <b>yanlış</b> | `x` önce `int`'e terfi eder (`0x0000 00F0`), `~` sonrası `0xFFFF FF0F` |
| 3 | `int i = -1; unsigned u = 1; i < u` | <b>yanlış</b> | `i` işaretsize çevrilir: 4 294 967 295 < 1 yanlış |
| 4 | `-1 < sizeof(int)` | <b>yanlış</b> | `sizeof` işaretsiz `size_t` döndürür; −1 dev bir sayıya dönüşür |
| 5 | `unsigned now = 5, start = 10; now - start < 0` | <b>her zaman yanlış</b> | İşaretsiz fark negatif olamaz |
| 6 | `unsigned six = 6; int m = -20; six + m > 6` | <b>doğru</b> ("> 6") | `m` işaretsize çevrilir: 6 + 4 294 967 276 = 4 294 967 282 |
| 7 | `uint16_t m = 0xFFFF; uint32_t p = m * m;` | Doğru görünür ama <b>tanımsız</b> | İki `uint16_t` `int`'e terfi eder; 65535 × 65535 `INT_MAX`'ı aşar |

### <a name="c4-derleyici-bunları-görüyor"></a>Derleyici bunları görüyor

`-Wall -Wextra` bu tuzakların çoğunu yakalar:

![promotions.c'nin -Wall -Wextra ile derlenmesi: -Wsign-compare ve -Wtype-limits uyarıları](../images/types/07_warnings.png)

```bash
make warnings
```

Sadece 7. tuzağı derleyici göremez: kod geçerlidir, taşma çalışma zamanında, değerlere bağlı olarak oluşur. Bunu UBSan yakalar:

![ub_mul programı: normal derlemede doğru görünen sonuç, UBSan ile derlemede tanımsız davranışta durma](../images/types/05_ub_san.png)

```bash
make ub_mul ub_mul-san
./ub_mul
./ub_mul-san
```

`-fsanitize=undefined` işaretli taşmaları, sıfıra bölmeleri, sınır dışı kaydırmaları çalışma sırasında kontrol eden kod ekler. `-fsanitize-undefined-trap-on-error` hatada ayrıntılı mesaj yerine işlemciyi durdurur; böylece çalışma zamanı kütüphanesi gerekmez ve aynı yöntem Cortex-M'de de kullanılabilir (hata bir HardFault'a dönüşür, Bölüm 29).

Doğru yazım, çarpmayı en baştan yeterince geniş işaretsiz tipte yapmaktır:

```c
uint32_t p = (uint32_t)m * m;      /* uint32_t * int -> uint32_t * uint32_t: tanımlı */
```

> [!TIP]
> Karışık tipli ifadelerde kural basit: <b>işlenenleri hesaplamadan önce açık dönüşümle (cast) hedef tipe getir</b> ve işaretli ile işaretsizi aynı ifadede karıştırma. MISRA C'nin "essential type" kuralları (Bölüm 34) tam olarak bu yaklaşımı zorunlu kılar.

---

## <a name="c4-48-endianness-byte-sırası"></a>4.8 Endianness: Byte Sırası

32 bitlik bir sayı belleğe 4 byte olarak yazılır. Peki hangi byte hangi adrese? İki yol var:

| | `0x12345678` belleğe | Kim kullanır? |
|---|---|---|
| <b>Little-endian</b> | adres+0: `78`, +1: `56`, +2: `34`, +3: `12` (en düşük anlamlı byte önce) | x86, Cortex-M (varsayılan), RISC-V |
| <b>Big-endian</b> | adres+0: `12`, +1: `34`, +2: `56`, +3: `78` (en yüksek anlamlı byte önce) | Ağ protokolleri (TCP/IP "network byte order"), bazı eski işlemciler, CAN'deki bazı protokoller |

### <a name="c4-belgeden-cortex-m4-little-endiandır"></a>Belgeden: Cortex-M4 little-endian'dır

![PM0214 Bölüm 2.1.5: işlemci bütün bellek erişimlerini little-endian olarak yönetir](../images/types/pm_data_types.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.1.5 "Data types", s. 26</sub>

![PM0214 Bölüm 2.2.6 Figure 10: little-endian örneği; A adresinde en düşük anlamlı byte B0](../images/types/pm_little_endian.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.2.6 "Memory endianness", Figure 10, s. 34</sub>

Şekil, register'daki B0 (bit 7:0) byte'ının A adresine, B3'ün (bit 31:24) A+3'e yazıldığını gösterir. [1.8](#c1-18-derle-yükle-çalıştır)'de `blink.bin`'in ilk byte'larını `00 00 02 20` görüp `0x2002 0000` diye okumamızın sebebi buydu.

### <a name="c4-bilgisayarda-görmek"></a>Bilgisayarda görmek

![endian programının çıktısı: 0x12345678'in byte'ları ve byte sırası çevirme fonksiyonları](../images/types/08_endian.png)

```bash
make endian
./endian
```

Program bir `uint32_t`'nin adresini `uint8_t` işaretçisine çevirip byte'ları tek tek okuyor ([`endian.c`](../code/04_data_types/endian.c)). x86 bilgisayar da little-endian olduğu için sonuç kartla aynıdır. Endianness'ı bulan fonksiyon:

```c
int is_little_endian(void)
{
    uint32_t one = 1;
    return *(const uint8_t *)&one == 1;    /* en düşük adresteki byte 1 mi? */
}
```

### <a name="c4-byte-sırasını-çevirmek"></a>Byte sırasını çevirmek

Big-endian bir kaynaktan (ağ paketi, bazı sensörler, bazı dosya formatları) gelen veriyi çevirmenin iki yolu var:

```c
/* 1) Bir değerin byte'larını ters çevirmek */
uint32_t swap32(uint32_t v)
{
    return ((v & 0x000000FFu) << 24) |
           ((v & 0x0000FF00u) << 8)  |
           ((v & 0x00FF0000u) >> 8)  |
           ((v & 0xFF000000u) >> 24);
}

/* 2) Byte dizisinden, işlemcinin endianness'ından bağımsız okumak (tercih edilen) */
uint32_t load_be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  |  (uint32_t)p[3];
}
```

İkinci yol daha iyidir: kod hem little hem big-endian işlemcide doğru çalışır ve "bu sayı şu an hangi sırada?" sorusunu ortadan kaldırır.

Cortex-M4'ün byte çevirmek için özel komutları var:

![PM0214 Bölüm 3.5.8: REV, REV16, REVSH ve RBIT komutları; REV ve endianness dönüşümü vurgulu](../images/types/pm_rev.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 3.5.8 "REV, REV16, REVSH, and RBIT", s. 92</sub>

GCC kalıbı tanır ve 4 satırlık C fonksiyonunu tek komuta çevirir:

![endian.c'nin Cortex-M4 için -O2 ile derlenmesi: swap32 tek REV, swap16 REV16, load_be32 LDR + REV](../images/types/09_endian_arm.png)

```bash
make endian_arm.lst
```

Yani taşınabilir C yazmak performanstan feda etmek anlamına gelmiyor. (Doğrudan komutu istersen GCC'nin `__builtin_bswap32()` fonksiyonu da aynı `REV`'e derlenir.)

> [!WARNING]
> Bir byte tamponunu doğrudan `uint32_t *`'a çevirip okumak (`*(uint32_t *)&buf[1]`) cazip gelir ama iki sorunu vardır: adres 4'ün katı değilse <b>hizasız erişim</b> olur (Cortex-M4'te bazı komutlarda fault, [Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)) ve C'nin <b>strict aliasing</b> kuralını çiğner ([Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri)). `load_be32` gibi byte byte okuyan fonksiyonlar veya `memcpy` kullan.

---

## <a name="c4-49-sensör-ve-adc-verisini-çözmek"></a>4.9 Sensör ve ADC Verisini Çözmek

Datasheet'ler veri formatını hep aynı birkaç kalıpla anlatır: kaç bit, işaretli mi, hangi byte önce, nasıl hizalı, birim başına kaç LSB. Kartın ivmeölçeri LIS3DSH'yi örnek alalım (Bölüm 24'te SPI ile okuyacağız).

![LIS3DSH: OUT_T sıcaklık register'ı (ikiye tümleyen) ve OUT_X_L/OUT_X_H register'ları](../images/types/lis3dsh_out_x.png)

<sub>Kaynak: LIS3DSH Datasheet DocID022405 Rev 3, Bölüm 7.1 s. 32 ve Bölüm 7.27 s. 43</sub>

- X ekseni 16 bittir; düşük byte `OUT_X_L`'de (adres `0x28`), yüksek byte `OUT_X_H`'de (`0x29`). Yani <b>little-endian</b> sırayla iki register.
- Değer ikiye tümleyendir (sıcaklık register'ı için açıkça yazılmış; ivme register'ları da aynı formattadır).

![LIS3DSH Table 3: ölçüm aralığı ve hassasiyet; ±2 g için 0,06 mg/digit işaretli](../images/types/lis3dsh_sensitivity.png)

<sub>Kaynak: LIS3DSH Datasheet DocID022405 Rev 3, Bölüm 2.1, Table 3 "Mechanical characteristics", s. 12</sub>

±2 g aralığında her LSB <b>0,06 mg</b>'dır. Ham değeri birleştirip birime çevirmek ([`sensor.c`](../code/04_data_types/sensor.c)):

```c
int16_t combine_le16(uint8_t lo, uint8_t hi)
{
    return (int16_t)(((uint16_t)hi << 8) | lo);
}

/* OUT_X_L = 0x30, OUT_X_H = 0xFF  ->  0xFF30 = -208  ->  -208 x 0,06 = -12,48 mg */
```

`(uint16_t)hi << 8` işaretsiz yapılır, sonra bütün 16 bit `int16_t`'ye çevrilerek ikiye tümleyen olarak yorumlanır. `hi`'yi işaretli bir tipte kaydırmak veya `int16_t`'ye çevirmeyi unutmak, negatif ivmeleri 65 000 civarında pozitif sayılar olarak okumana yol açar.

### <a name="c4-tam-olmayan-genişlikler-işaret-genişletme"></a>Tam olmayan genişlikler: işaret genişletme

Birçok sensör 10, 12, 14 veya 20 bitlik ikiye tümleyen veri üretir. 12 bitlik `0xFFF` değeri −1'dir, ama bir `uint32_t`'ye konunca 4095 olur. İşaret bitini (bit 11) üst bitlere kopyalamaya <b>işaret genişletme</b> (sign extension) denir:

```c
int32_t sign_extend12(uint32_t raw)
{
    raw &= 0xFFFu;
    return (raw & 0x800u) ? (int32_t)raw - 4096 : (int32_t)raw;
}
```

Genel N bitlik sürümü [Lab 3.3](#c4-415-uygulamalı-lab-ve-kodlama-soruları)'te.

### <a name="c4-adc-verisi"></a>ADC verisi

STM32F407'nin ADC'si 12 bitlik sonucu 16 bitlik register'a sağa veya sola hizalı yazar:

![RM0090 Figure 48: 12 bitlik verinin sağa hizalanması; injected grupta işaret uzatılmış, regular grupta üst 4 bit 0](../images/types/rm_adc_align.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 13.4 "Data alignment", Figure 48, s. 398</sub>

Regular grupta üst 4 bit sıfırdır ve değer 0…4095 arasındadır. Injected grupta ise bir ofset çıkarıldığı için sonuç negatif olabilir ve üst bitler işaret uzatılmıştır (SEXT). Gerilime çevirmek:

```c
uint32_t adc_to_mv(uint16_t raw)
{
    return ((uint32_t)raw * 3000u) / 4095u;    /* önce çarp, sonra böl */
}
```

Önce bölüp sonra çarparsan (`raw / 4095 * 3000`) tamsayı bölmesi her şeyi 0'a yuvarlar. Önce çarparken de ara sonucun taşmamasına dikkat et: 4095 × 3000 = 12 285 000, 32 bite rahatça sığar.

![sensor programının çıktısı: ham ivme değeri, işaret genişletme ve ADC dönüşümü](../images/types/11_sensor.png)

```bash
make sensor
./sensor
```

---

## <a name="c4-410-kayan-nokta-ve-sabit-nokta-sayılar"></a>4.10 Kayan Nokta ve Sabit Nokta Sayılar

### <a name="c4-float-bellekte-nasıl-durur"></a>`float` bellekte nasıl durur?

`float` 32 bitlik IEEE 754 tek hassasiyetli sayıdır: 1 işaret biti, 8 üs (exponent) biti, 23 kesir (mantissa) biti. Değer = (−1)<sup>işaret</sup> × 1.kesir × 2<sup>üs − 127</sup>.

```
 1.0f = 0x3F80 0000 = 0 | 0111 1111 | 000 0000 0000 0000 0000 0000
                      +   üs = 127    kesir = 0         → 1.0 × 2^0 = 1

 0.1f = 0x3DCC CCCD = 0 | 0111 1011 | 100 1100 1100 1100 1100 1101
                      +   üs = 123    kesir ≈ 0.6       → 1.6 × 2^-4 ≈ 0.1
```

0,1 ikilik sistemde tam olarak gösterilemez (onluk sistemde 1/3'ün gösterilemediği gibi); `0.1f` aslında 0,100000001490116...'dır. Bu yüzden:

- Kayan nokta sayıları `==` ile karşılaştırma; bir tolerans kullan: `fabsf(a - b) < 1e-6f`.
- Para, sayaç, zaman gibi kesin olması gereken değerleri `float`'ta tutma.

### <a name="c4-cortex-m4fnin-fpusu-sadece-float-bilir"></a>Cortex-M4F'nin FPU'su sadece `float` bilir

Kartımızdaki çekirdeğin FPU'su <b>tek hassasiyetlidir</b> (FPv4-SP). `double` işlemleri donanımda değil, C kütüphanesindeki yazılım fonksiyonlarıyla yapılır; yüzlerce kat yavaştır. Tuzak şu ki C'de `0.1` gibi bir sabit <b>`double`</b>'dır:

```c
float scale_slow(float x) { return x * 0.1;  }   /* 0.1 double: x double'a çevrilir */
float scale_fast(float x) { return x * 0.1f; }   /* 0.1f float: tek VMUL.F32        */
```

![fpu.c'nin Cortex-M4F için derlenmesi: scale_slow üç kütüphane çağrısı, scale_fast tek vmul.f32 komutu](../images/types/10_fpu_arm.png)

```bash
make fpu_arm.lst
```

`scale_slow`: `float`'ı `double`'a çevir (`__aeabi_f2d`), yazılımla çarp (`__aeabi_dmul`), tekrar `float`'a çevir (`__aeabi_d2f`). `scale_fast`: tek bir `vmul.f32`. Bir `f` harfi, bir ISR içinde mikrosaniyeler kazandırır.

> [!TIP]
> GCC'nin `-Wdouble-promotion` bayrağı, `float`'ın sessizce `double`'a terfi ettiği yerlerde uyarı verir. Cortex-M4F projelerinde açık tut (Bölüm 12). `printf("%f", x)` de `float`'ı `double`'a terfi ettirir; bu kaçınılmazdır.

### <a name="c4-sabit-nokta-fixed-point"></a>Sabit nokta (fixed-point)

FPU'su olmayan çekirdeklerde (Cortex-M0/M3) veya kesin, öngörülebilir zamanlama gereken DSP kodunda kesirli sayılar <b>sabit noktalı</b> tutulur: bir tamsayının belirli sayıda biti kesir kabul edilir.

| Format | Tip | Aralık | Çözünürlük |
|---|---|---|---|
| Q15 | `int16_t` | −1 … 0,99997 | 1/32768 ≈ 0,00003 |
| Q31 | `int32_t` | −1 … 0,9999999995 | 2<sup>−31</sup> |
| Q16.16 | `int32_t` | −32768 … 32767,99998 | 1/65536 ≈ 0,000015 |

Q16.16'da 1,5 = 1,5 × 65536 = 98304 olarak saklanır. Toplama sıradan tamsayı toplamasıdır; çarpmada ise ara sonuç 64 bit gerektirir:

```c
typedef int32_t q16_16_t;

q16_16_t q16_mul(q16_16_t a, q16_16_t b)
{
    return (q16_16_t)(((int64_t)a * b) >> 16);    /* Q32.32 -> Q16.16 */
}
```

`(int64_t)` dönüşümü olmasaydı çarpım 32 bitte taşardı. Cortex-M4 bu çarpımı tek bir `SMULL` (32 × 32 → 64 bit işaretli çarpma) komutuyla yapar: aynı listede `q16_mul` fonksiyonuna bak. Q15 aritmetiği ve doyma (saturation) [Lab 3.5](#c4-415-uygulamalı-lab-ve-kodlama-soruları)'te.

---

## <a name="c4-411-özet"></a>4.11 Özet

- Onaltılık her hane 4 bittir; register değerlerini nibble nibble oku. 0 ile başlayan sayı sekizliktir.
- İşaretsiz aritmetik 2<sup>n</sup>'e göre modülo sarar ve <b>tanımlıdır</b>; işaretli taşma <b>tanımsızdır</b> ve optimizasyon onu "olamaz" diye varsayar.
- İkiye tümleyen: `-x == ~x + 1`, MSB işaret biti, aralık asimetrik.
- Tip boyutları ABI'ye bağlıdır. Cortex-M4: `int` ve `long` 32 bit, işaretçi 32 bit, <b>`char` işaretsiz</b>. Doğrulama: AAPCS ve `arm-none-eabi-gcc -dM -E`.
- Boyutu önemli her yerde `<stdint.h>` tiplerini, `printf`'te `<inttypes.h>` makrolarını kullan; ARM'da `int32_t` = `long int`.
- `int`'ten küçük tipler ifadelerde `int`'e terfi eder; işaretli ile işaretsiz karşılaşınca işaretli olan işaretsize çevrilir. `-Wall -Wextra` ve UBSan bu hataları yakalar.
- Cortex-M4 little-endian'dır. Dış veriyi byte byte (`load_be32`) oku; derleyici bunu `REV`'e çevirir.
- Sensör verisi: byte'ları işaretsiz birleştir, sonra işaretli tipe çevir; tam olmayan genişlikleri işaret genişlet; önce çarp sonra böl.
- Cortex-M4F FPU'su sadece `float` içindir; sabitlere `f` ekle. Kesin ve hızlı kesirli hesap için sabit nokta.

| Akılda kalsın | |
|---|---|
| `uint8_t` 255 + 1 | 0 (tanımlı) |
| `INT_MAX + 1` | Tanımsız davranış |
| `~(uint8_t)0xF0` | `0xFFFF FF0F` (int) |
| `-1 < 1u` | Yanlış |
| ARM `sizeof(long)` | 4 |
| ARM `char` | İşaretsiz |
| `0x12345678` bellekte (Cortex-M) | `78 56 34 12` |
| `x * 0.1` (x float, M4F) | Yazılımla double çarpma |

---

## <a name="c4-412-karşılaşılabilecek-problemler"></a>4.12 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Bilgisayarda doğru çalışan karakter/byte kodu kartta yanlış sonuç veriyor | Düz `char` x86'da işaretli, ARM'da işaretsiz | Sayılar için `int8_t`/`uint8_t`; `getchar()` dönüşünü `int`'te tut |
| Döngü hiç bitmiyor | `uint8_t` sayaç 255'ten 0'a sarıyor, koşul hep doğru | Sayaç tipini sınırı tutacak genişlikte seç (`uint32_t`) |
| Zaman aşımı kontrolü hiç tetiklenmiyor | `if (now - start < 0)` işaretsiz farkta hep yanlış | `if (now - start >= timeout)` (Bölüm 18) |
| `-O0`'da çalışan kod `-O2`'de farklı sonuç veriyor | İşaretli taşma veya başka bir tanımsız davranış | `-Wall -Wextra`, UBSan; sarma gerekiyorsa işaretsiz tip |
| Negatif ivme 65 000 civarında pozitif sayı olarak okunuyor | İki byte birleştirildi ama `int16_t`'ye çevrilmedi | <code>(int16_t)((hi &lt;&lt; 8) &#124; lo)</code> biçiminde birleştir |
| ADC gerilimi hep 0 çıkıyor | `raw / 4095 * 3000`: önce bölme 0'a yuvarlıyor | Önce çarp, sonra böl; ara sonucu `uint32_t`'de tut |
| Basit bir `float` hesabı beklenenden çok yavaş | `double` sabit veya `double` fonksiyon (`sin` yerine `sinf`) | Sabitlere `f`, `-Wdouble-promotion`, `sinf/sqrtf` |
| `printf` ile `int32_t` yazdırırken ARM'da uyarı | newlib'de `int32_t` = `long int` | `PRId32` makrosu |
| Bir tablodaki `010` gibi sabit 8 olarak davranıyor | 0 ile başlayan sayı sekizlik | Baştaki sıfırları kaldır |

---

## <a name="c4-413-mini-proje"></a>4.13 Mini Proje

### <a name="c4-gereksinim"></a>Gereksinim

Belleğin herhangi bir bölgesini `xxd` biçiminde döken bir `hexdump()` fonksiyonu yaz ve onunla bir `uint32_t`'nin, negatif bir `int16_t`'nin, iki `float`'ın ve bir dizginin (string) bellekteki gösterimini incele. Program sistemin endianness'ını da yazsın. Bu fonksiyonu Bölüm 22'de UART üzerinden kartın belleğini dökmek için yeniden kullanacağız.

### <a name="c4-tasarım"></a>Tasarım

```text
 0000: 78 56 34 12 00 00 80 3f  xV4....?
 ^^^^  ^^^^^^^^^^^^^^^^^^^^^^^  ^^^^^^^^
 ofset 8 byte, onaltılık        ASCII (yazdırılamayanlar '.')
```

- Girdi `const void *data, size_t len`: herhangi bir tipin adresi verilebilsin (`void *` [Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri)'de).
- İçeride `const uint8_t *`'a çevir ve byte byte oku. Byte byte okumak her zaman güvenlidir: `uint8_t` (char tipleri) her nesneyi okumaya izinlidir.
- Son satır 8 byte'tan kısaysa onaltılık sütunu boşlukla doldur ki ASCII sütunu hizalı kalsın.

### <a name="c4-kod"></a>Kod

Bölümün kodu: [`code/04_data_types/hexdump/hexdump.c`](../code/04_data_types/hexdump/hexdump.c).

```c
void hexdump(const void *data, size_t len)
{
    const uint8_t *p = (const uint8_t *)data;

    for (size_t off = 0; off < len; off += 8) {
        printf("%04zx: ", off);
        for (size_t i = 0; i < 8; i++) {
            if (off + i < len) {
                printf("%02x ", p[off + i]);
            } else {
                printf("   ");                 /* son satırı hizala */
            }
        }
        printf(" ");
        for (size_t i = 0; i < 8 && off + i < len; i++) {
            uint8_t c = p[off + i];
            putchar((c >= 0x20 && c < 0x7F) ? c : '.');   /* yazdırılabilir ASCII */
        }
        putchar('\n');
    }
}
```

Bir `float`'ın bit desenini `uint32_t` olarak okumak için işaretçi dönüşümü (`*(uint32_t *)&f`) yerine `memcpy` kullanılıyor; bu, strict aliasing kuralını çiğnemeyen tanımlı yoldur ve derleyici onu tek bir yazmaç kopyasına çevirir:

```c
uint32_t bits;
memcpy(&bits, &tenth, sizeof bits);
```

### <a name="c4-test"></a>Test

![hexdump programının çıktısı: uint32_t, int16_t, float ve string'in bellekteki byte'ları](../images/types/12_hexdump.png)

```bash
cd ~/Embedded_System/code/04_data_types/hexdump
make run
```

Çıktıda kontrol et:

- `0x12345678` → `78 56 34 12`: little-endian.
- `int16_t -2` → `fe ff`: `0xFFFE`, ikiye tümleyen.
- `1.0f` → `00 00 80 3f` (`0x3F80 0000`), `0.1f` → `cd cc cc 3d` (`0x3DCC CCCD`): [4.10](#c4-410-kayan-nokta-ve-sabit-nokta-sayılar)'daki desenler.
- `"STM32F4"` 8 byte'tır: sondaki `00` dizginin bitiş işaretidir ([Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri)).

<b>Genişletme:</b> `hexdump()`'a bir başlangıç adresi parametresi ekle ve ofset yerine gerçek adresi yazdır (`0x2000 0000:` gibi). Bölüm 22'de kartın RAM'ini bu biçimde dökeceğiz.

---

## <a name="c4-414-teorik-değerlendirme-soruları"></a>4.14 Teorik Değerlendirme Soruları

1. `0x5A` sayısını ikilik ve onluk tabanda yaz. `0b1110 0011` onaltılık tabanda nedir?
2. `GPIOB_MODER`'in reset değeri `0x0000 0280`. Hangi pinler hangi modda?
3. 8 bitlik ikiye tümleyende −37'yi yaz. `0xC8` `int8_t` olarak hangi sayıdır?
4. İşaretsiz taşma ile işaretli taşma arasındaki fark nedir? Standart her biri için ne der?
5. Derleyici `if (x + 1 > x)` koşulunu (x `int`) neden her zaman doğru kabul edebilir?
6. Cortex-M4'te `sizeof(long)`, `sizeof(void *)` ve `sizeof(long long)` kaçtır? Bunu kartı bağlamadan nasıl doğrularsın?
7. Bir programda `char c = 200; if (c > 100)` koşulu x86'da ve ARM'da nasıl sonuçlanır?
8. `uint_fast8_t` Cortex-M4'te neden 32 bittir?
9. `uint8_t a = 0x0F; uint8_t b = ~a;` ve `if (~a == 0xF0)` ifadelerinin sonuçları nedir? Neden farklı?
10. `int a = -1; unsigned b = 0; if (a < b)` doğru mu, yanlış mı? Hangi kural?
11. Cortex-M4 little-endian'dır. `uint32_t x = 0xAABBCCDD;` belleğe hangi sırayla yazılır?
12. Bir sensör 14 bitlik ikiye tümleyen veri veriyor. Ham değer `0x3FFE` ise gerçek değer nedir?
13. Cortex-M4F'de `float y = x * 2.5;` satırı neden `x * 2.5f`'ten yavaş olabilir?
14. Q16.16 formatında 2,25 nasıl saklanır? İki Q16.16 sayıyı çarparken neden 64 bitlik ara sonuç gerekir?

### <a name="c4-cevap-anahtarı"></a>Cevap Anahtarı

1. `0x5A` = `0101 1010` = 90. `1110 0011` = `0xE3`.
2. `0x280` = `0010 1000 0000`: bit 9:8 = `10` (PB4 AF), bit 7:6 = `10` (PB3 AF); diğerleri giriş. PB3/PB4 JTAG pinleridir (JTDO/SWO, NJTRST).
3. 37 = `0010 0101` → ters `1101 1010` → +1 = `1101 1011` = `0xDB`. `0xC8` = `1100 1000` → ters `0011 0111` + 1 = `0011 1000` = 56 → −56.
4. İşaretsiz aritmetik 2<sup>n</sup>'e göre modülo sarar; standart bunu "asla taşmaz" diye tanımlar. İşaretli taşma tanımsız davranıştır (§6.5p5): standart hiçbir sonuç garanti etmez.
5. İşaretli taşma tanımsız olduğu için derleyici taşmanın hiç olmayacağını varsayabilir; bu varsayımla `x + 1 > x` matematiksel olarak hep doğrudur.
6. 4, 4, 8. `arm-none-eabi-gcc -dM -E` ile `__SIZEOF_LONG__` gibi makrolara bakarak veya kodda `_Static_assert(sizeof(long) == 4, "...")` ile.
7. 200 bir `char`'a atanıyor. x86'da `char` işaretli: c = −56, koşul yanlış. ARM'da işaretsiz: c = 200, koşul doğru.
8. 32 bitlik bir işlemcide 32 bitlik hesap en hızlısıdır; 8 bitlik değişkenle çalışmak her adımda sonucu kırpmak için ek komut gerektirir.
9. `b = ~a` → `~a` int'te `0xFFFF FFF0`, `uint8_t`'ye atanınca `0xF0`. `~a == 0xF0` ise int'te `0xFFFF FFF0 == 0xF0` karşılaştırılır: yanlış. Fark, ikinci ifadede sonucun 8 bite kırpılmamasıdır (tamsayı terfisi).
10. Yanlış. Olağan aritmetik dönüşümler: `int` ile `unsigned int` karşılaşınca `a` işaretsize çevrilir, −1 → 4 294 967 295 < 0 yanlış.
11. Adres+0: `DD`, +1: `CC`, +2: `BB`, +3: `AA`.
12. 14 bit, işaret biti bit 13: `0x3FFE` → işaret 1 → 0x3FFE − 2<sup>14</sup> = 16382 − 16384 = −2.
13. `2.5` `double` bir sabittir; x `double`'a çevrilir, çarpma yazılımla yapılır (M4F FPU'su sadece tek hassasiyetli). (2,5 gibi tam gösterilebilen sabitlerde GCC bazen bunu `float` çarpmasına indirgeyebilir; 0,1 gibi sabitlerde indirgeyemez.)
14. 2,25 × 65536 = 147456 = `0x0002 4000`. Q16.16 × Q16.16 = Q32.32 sonuç 64 bittir; 32 bitte çarpılırsa üst bitler kaybolur (ve işaretli taşma tanımsız olur).

---

## <a name="c4-415-uygulamalı-lab-ve-kodlama-soruları"></a>4.15 Uygulamalı Lab ve Kodlama Soruları

Çözümler: [`code/04_data_types/lab/`](../code/04_data_types/lab/). `make` hepsini derler, `make test` testli çözümleri çalıştırır.

<b>Lab 3.1 — Dönüşüm tablosu.</b> Hesap makinesi kullanmadan tabloyu doldur.

| Onluk | İkilik (8/16 bit) | Onaltılık | `int8_t`/`int16_t` olarak |
|---|---|---|---|
| 100 | ? | ? | ? |
| ? | `1000 0000` | ? | ? |
| ? | ? | `0xF6` | ? |
| 1000 | ? | ? | ? |
| ? | ? | `0x8001` | ? |

<b>Çözüm:</b>

| Onluk | İkilik | Onaltılık | İşaretli olarak |
|---|---|---|---|
| 100 | `0110 0100` | `0x64` | 100 |
| 128 | `1000 0000` | `0x80` | −128 |
| 246 | `1111 0110` | `0xF6` | −10 |
| 1000 | `0000 0011 1110 1000` | `0x03E8` | 1000 |
| 32769 | `1000 0000 0000 0001` | `0x8001` | −32767 |

<b>Lab 3.2 — Çıktıyı tahmin et.</b> [`predict.c`](../code/04_data_types/lab/predict.c) dosyasındaki 8 satırın çıktısını önce kâğıda yaz, sonra `make predict && ./predict` ile kontrol et.

```c
uint8_t  a = 0x80;   int8_t  b = (int8_t)a;       /* (1) b      */
uint16_t c = 40000;  int16_t d = (int16_t)c;      /* (2) d      */
uint8_t  e = 10, f = 20;                          /* (3) e - f  */
unsigned int g = 3;  int h = -5;                  /* (4) g + h > 0 ? */
/* (5) 7 / 2, -7 / 2, -7 % 2        (6) (int8_t)(0x7F + 1)
   (7) sizeof('A')                  (8) (uint8_t)300            */
```

<b>Çözüm:</b>

| # | Çıktı | Açıklama |
|---|---|---|
| 1 | −128 | `0x80` işaretli 8 bitte −128 (aralık dışı değeri işaretli tipe çevirmek "implementation-defined"dır; GCC ve Arm derleyicileri ikiye tümleyen sonucu verir) |
| 2 | −25536 | 40000 − 65536 |
| 3 | −10 | İkisi de `int`'e terfi eder; çıkarma `int`'te |
| 4 | evet | `h` işaretsize çevrilir: 3 + 4 294 967 291 = 4 294 967 294 > 0 |
| 5 | 3, −3, −1 | C99'dan beri bölme sıfıra doğru keser; kalan bölünenin işaretini alır |
| 6 | −128 | 128 (`int`) → `int8_t` |
| 7 | 4 | C'de karakter sabiti `int`'tir (C++'ta 1) |
| 8 | 44 | 300 mod 256 |

<b>Lab 3.3 — İşaret genişletme.</b> N bitlik (1 ≤ N ≤ 32) ikiye tümleyen bir değeri `int32_t`'ye genişleten `int32_t sign_extend(uint32_t value, unsigned bits)` fonksiyonunu ve iki byte'tan `int16_t` oluşturan `combine_le16()`'yı yaz. Değerin N bitin üstündeki bitleri çöp olabilir.

<b>Çözüm</b> ([`sign_extend.c`](../code/04_data_types/lab/sign_extend.c)):

```c
int32_t sign_extend(uint32_t value, unsigned bits)
{
    uint32_t mask = (bits == 32u) ? 0xFFFFFFFFu : ((1u << bits) - 1u);
    uint32_t sign = 1u << (bits - 1u);

    value &= mask;
    return (int32_t)((value ^ sign) - sign);
}
```

`(value ^ sign) - sign` hilesi: işaret biti 0 ise XOR onu 1 yapar, çıkarma geri alır (değer aynı). İşaret biti 1 ise XOR onu 0 yapar, çıkarma 2<sup>N−1</sup> çıkarır; sonuç işaretsizde sarar ve `int32_t`'ye çevrilince doğru negatif sayı olur. `bits == 32` özel durumu, `1u << 32`'nin tanımsız olmasındandır ([Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler)).

<b>Lab 3.4 — Hata bul.</b> [`bugs.c`](../code/04_data_types/lab/bugs.c)'deki üç fonksiyonun her biri yanlış sonuç veriyor. Derleyici uyarılarını ve çıktıyı oku, hataları bul.

```c
uint64_t month_in_ms(void)            /* (A) Beklenen: 2592000000 */
{
    uint64_t ms = 1000 * 60 * 60 * 24 * 30;
    return ms;
}

unsigned clear_buffer(uint8_t *buf)   /* (B) Beklenen: 300 */
{
    unsigned count = 0;
    for (uint8_t i = 0; i < 300 && count < 1000; i++) {
        buf[i] = 0;
        count++;
    }
    return count;
}

int16_t average(const int16_t *t, uint16_t n)   /* (C) {-10, -5, 3} için beklenen: -4 */
{
    uint32_t sum = 0;
    for (uint16_t i = 0; i < n; i++) {
        sum += t[i];
    }
    return sum / n;
}
```

![bugs.c'nin derlenmesi: -Woverflow ve -Wtype-limits uyarıları ve üç yanlış sonuç](../images/types/13_lab_bugs.png)

<b>Çözüm</b> ([`bugs_fixed.c`](../code/04_data_types/lab/bugs_fixed.c)):

- (A) Sağ taraf `int` aritmetiğiyle hesaplanır ve `INT_MAX`'ı aşar; sonucun `uint64_t`'ye atanması çarpmanın tipini <b>değiştirmez</b>. Taşan −1 702 967 296 değeri 64 bite işaret genişletilerek atanır: 18 446 744 072 006 584 320. Düzeltme: `UINT64_C(1000) * 60u * 60u * 24u * 30u`.
- (B) `uint8_t i` en fazla 255 olur, `i < 300` hep doğrudur; `i` 255'ten 0'a sarar ve tamponun başını tekrar tekrar yazar (`count < 1000` olmasa sonsuz döngü). Düzeltme: `uint16_t i` veya `uint32_t i`.
- (C) `sum` işaretsiz: −10 eklemek 2<sup>32</sup> − 10 eklemektir ve bölme de işaretsiz yapılır. Düzeltme: `int32_t sum` ve `return (int16_t)(sum / n);`.

<b>Lab 3.5 — Q15 aritmetiği.</b> Q15 formatında `float`'tan dönüşüm (yuvarlamalı ve doymalı), çarpma ve doymalı toplama fonksiyonlarını yaz. −1 × −1 sonucunun neden özel bir durum olduğunu açıkla.

<b>Çözüm</b> ([`q15.c`](../code/04_data_types/lab/q15.c)):

```c
q15_t q15_mul(q15_t a, q15_t b)
{
    int32_t p = ((int32_t)a * b) >> 15;    /* Q15 x Q15 = Q30 -> Q15 */
    if (p > INT16_MAX) {
        p = INT16_MAX;                     /* yalnızca -1 x -1 = +1 için */
    }
    return (q15_t)p;
}

q15_t q15_add(q15_t a, q15_t b)
{
    int32_t s = (int32_t)a + b;
    if (s > INT16_MAX)      s = INT16_MAX;
    else if (s < INT16_MIN) s = INT16_MIN;
    return (q15_t)s;
}
```

Q15'in aralığı −1 … +0,99997'dir; +1 gösterilemez. −1 × −1 = +1 olduğu için sonuç en büyük değere doyurulmalıdır. Doyma (saturation), taşmada sarmak yerine sınırda kalmaktır; sinyal işlemede sarma, tepeden dibe atlayan korkunç bir "tıklama" sesi veya kontrol çıkışı demektir. (Cortex-M4'ün `QADD`, `SSAT` gibi doymalı komutları vardır.)

---

## <a name="c4-416-mülakat-soruları-ve-cevapları"></a>4.16 Mülakat Soruları ve Cevapları

<b>S1. (Canlı kodlama) Çalıştığı sistemin little-endian mı big-endian mı olduğunu bulan bir fonksiyon yaz.</b>

<b>İdeal cevap:</b>

```c
#include <stdint.h>

int is_little_endian(void)
{
    uint32_t value = 1;
    return *(const uint8_t *)&value == 1;
}
```

Konuşarak: "1'i 32 bitlik bir değişkene koyuyorum. Little-endian'da en düşük anlamlı byte en düşük adrestedir, yani ilk byte 1 olur. Adresi `uint8_t` işaretçisine çevirip ilk byte'ı okuyorum; char tipleriyle herhangi bir nesneyi okumak tanımlı davranıştır." Alternatif: bir `union { uint32_t u; uint8_t b[4]; }` ile `b[0]`'a bakmak (C'de tanımlı, C++'ta değil).

<b>Ek puan:</b> Bunun çoğu zaman derleme zamanında bilindiğini söylemek: GCC'nin `__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__` makrosu. Gerçek kodda çalışma zamanı kontrolü yerine endianness'tan bağımsız `load_be32` gibi fonksiyonlar tercih edilir.

---

<b>S2. Aşağıdaki kod ne yazdırır? (Nigel Jones'un "0x10 soru" listesinden)</b>

```c
void foo(void)
{
    unsigned int a = 6;
    int b = -20;
    (a + b > 6) ? puts("> 6") : puts("<= 6");
}
```

<b>İdeal cevap:</b> `"> 6"` yazdırır. `a + b`'de olağan aritmetik dönüşümler gereği `b` işaretsize çevrilir: −20 → 4 294 967 276. Toplam 4 294 967 282'dir ve 6'dan büyüktür. İşaretli ile işaretsizi aynı ifadede karıştırmak bu yüzden tehlikelidir; `-Wsign-compare` uyarır.

<b>Mülakatçı neyi ölçüyor?</b> C'nin dönüşüm kurallarını bilip bilmediğini. Bu soruyu yanlış cevaplayanların çoğu "−14 küçüktür 6" diye düşünür.

---

<b>S3. Cortex-M4'te `sizeof(int)` kaçtır? Her platformda aynı mıdır?</b>

<b>İdeal cevap:</b> Cortex-M4'te 4 byte'tır, ama standart sadece `int`'in en az 16 bit olmasını garanti eder; 8/16 bitlik mikrodenetleyicilerde (AVR, MSP430) 2 byte'tır. `long` da Cortex-M'de 4, 64 bitlik Linux'ta 8 byte'tır. Boyutun önemli olduğu her yerde `<stdint.h>` tiplerini kullanırım ve varsayımlarımı `_Static_assert` ile derleme zamanında doğrularım.

<b>Sık yapılan hata:</b> "int her zaman 4 byte'tır" demek.

---

<b>S4. Düz `char` işaretli midir?</b>

<b>İdeal cevap:</b> Standart bunu derleyiciye bırakır. x86 derleyicilerinde genellikle işaretli, ARM'da (AAPCS) işaretsizdir. Bu yüzden bilgisayarda test edilen kod kartta farklı davranabilir: `char c = 0xFF; c == -1` x86'da doğru, ARM'da yanlış. Sayı ve byte için `int8_t`/`uint8_t` kullanırım; `char`'ı sadece metin için. GCC'de `-fsigned-char`/`-funsigned-char` bayrakları bu davranışı değiştirir.

---

<b>S5. İkiye tümleyen nedir? Neden kullanılır? `int8_t`'nin aralığı neden −128…127'dir?</b>

<b>İdeal cevap:</b> Negatif sayıyı, pozitifin bütün bitlerini ters çevirip 1 ekleyerek gösterme yöntemidir (`-x = ~x + 1`). Tek bir sıfır gösterimi vardır ve toplama/çıkarma işaretsiz sayılarla aynı donanım devresiyle yapılır; bu yüzden bütün modern işlemciler kullanır (C23 de zorunlu kılar). 8 bitte 256 desen vardır; sıfır pozitif tarafta yer aldığı için 128 negatif (−128…−1) ve 128 sıfır-veya-pozitif (0…127) değer olur. `-INT8_MIN` gösterilemez; `abs(INT_MIN)` de bu yüzden tanımsızdır.

---

<b>S6. İşaretsiz ve işaretli taşma arasındaki fark nedir? Pratikte neden önemlidir?</b>

<b>İdeal cevap:</b> İşaretsiz aritmetik standart gereği 2<sup>n</sup>'e göre modülo sarar; tanımlıdır ve zamanlayıcı sayaçlarında, sarmaya dayanıklı zaman karşılaştırmasında güvenle kullanılır. İşaretli taşma tanımsız davranıştır: derleyici taşmanın olmayacağını varsayarak kodu optimize eder. Örneğin `x + 1 > x` `-O2`'de sabit `1`'e dönüşür; döngü koşulları, sınır kontrolleri sessizce silinebilir. Sarma istiyorsam işaretsiz tip kullanırım; işaretli hesaplarda taşmayı önceden kontrol ederim (`if (a > INT_MAX - b)`) veya GCC'nin `__builtin_add_overflow` fonksiyonunu kullanırım; testlerde UBSan çalıştırırım.

---

<b>S7. `uint32_t` yerine neden `unsigned int` kullanmayalım? `uint_fast8_t` ne işe yarar?</b>

<b>İdeal cevap:</b> `unsigned int`'in boyutu platforma bağlıdır; register'lar, protokol alanları ve bellek düzeni için tam genişlikli tipler (`uint32_t`) gerekir, kod da taşınabilir olur. `uint_fast8_t` "en az 8 bit, bu platformda en hızlı olan" tiptir; Cortex-M'de 32 bittir. Yerel sayaçlarda ve hesaplarda performans için kullanılır; bellekte saklanan veya dışarıya gönderilen veride ise tam genişlikli tipler kullanılır.

---

<b>S8. (Canlı kodlama) 32 bitlik bir sayının byte sırasını ters çeviren fonksiyonu yaz. 16 bitlik sürümü de yaz.</b>

<b>İdeal cevap:</b>

```c
uint32_t swap32(uint32_t v)
{
    return ((v & 0x000000FFu) << 24) |
           ((v & 0x0000FF00u) << 8)  |
           ((v & 0x00FF0000u) >> 8)  |
           ((v & 0xFF000000u) >> 24);
}

uint16_t swap16(uint16_t v)
{
    return (uint16_t)((v << 8) | (v >> 8));
}
```

Konuşarak: "Her byte'ı maskeyle ayırıp yeni yerine kaydırıyorum. İşaretsiz tip kullanıyorum ki sağa kaydırmada işaret biti kopyalanmasın. Cortex-M'de GCC bunu tek bir `REV` komutuna çevirir; `__builtin_bswap32` de aynı sonucu verir."

<b>Sık yapılan hatalar:</b> İşaretli tip kullanmak (sağa kaydırmada işaret genişler), `swap16`'da `v << 8`'in `int`'e terfi ettiğini ve sonucun 16 bite kırpılması gerektiğini unutmak.

---

<b>S9. Aşağıdaki kodda ne yanlış?</b>

```c
uint8_t flags = 0x0F;
if (~flags == 0xF0) {
    disable_all();
}
```

<b>İdeal cevap:</b> `~flags` hesaplanmadan önce `flags` `int`'e terfi eder; sonuç `0xFFFF FFF0`'dır ve `0xF0`'a eşit değildir, koşul hiçbir zaman doğru olmaz. Düzeltme: `(uint8_t)~flags == 0xF0` ya da maskeleme: `(~flags & 0xFFu) == 0xF0`. Derleyici `-Wsign-compare` ile uyarır.

---

<b>S10. Cortex-M4F kullanan bir projede `double` kullanır mısın? Kesme içinde kayan nokta?</b>

<b>İdeal cevap:</b> Cortex-M4F'nin FPU'su sadece tek hassasiyetlidir; `double` işlemleri yazılım kütüphanesiyle, çok daha yavaş yapılır. Zaman kritik kodda `float` kullanır, sabitlere `f` sonekini ekler, `sinf`/`sqrtf` gibi `float` fonksiyonlarını seçer, `-Wdouble-promotion` ile istemeden olan terfileri yakalarım. Kesme içinde FPU kullanmak mümkündür ama istisna girişinde FPU register'larının da stack'e yazılması gerekir (lazy stacking ile gecikme ve stack kullanımı artar; [Bölüm 11](#c11-bölüm-11--arm-cortex-m4-mimarisi)). Kesin ve deterministik hesap gerekiyorsa veya FPU yoksa sabit noktalı aritmetik kullanırım.

---

<b>S11. `#define SECONDS_PER_YEAR (60 * 60 * 24 * 365)` ifadesinde bir sorun var mı? (Michael Barr / Nigel Jones klasiği)</b>

<b>İdeal cevap:</b> Değer 31 536 000'dir ve 32 bitlik `int`'e sığar, ama 16 bitlik `int`'li bir platformda taşar (tanımsız davranış). Taşınabilir yazım: `#define SECONDS_PER_YEAR (60UL * 60UL * 24UL * 365UL)`; `UL` ile hesap en az 32 bitlik `unsigned long`'da yapılır. Aynı tuzağın 32 bitte gerçekleşen hali: 30 günün milisaniyesi (`1000 * 60 * 60 * 24 * 30`) `INT_MAX`'ı aşar ([Lab 3.4](#c4-415-uygulamalı-lab-ve-kodlama-soruları)).

<b>Mülakatçı neyi ölçüyor?</b> Sabitlerin tipini ve önişlemcinin sadece metin değiştirdiğini bilmeni (makrolar [Bölüm 10](#c10-bölüm-10--önişlemci-makrolar-ve-inline-fonksiyonlar)'da).

---

<b>S12. Bir sensörden 12 bitlik ikiye tümleyen değer geliyor. `int32_t`'ye nasıl çevirirsin?</b>

<b>İdeal cevap:</b> Önce 12 biti maskelerim, sonra işaret biti (bit 11) 1 ise 4096 çıkarırım: `v = raw & 0xFFF; if (v & 0x800) v -= 4096;`. Genel çözüm `(v ^ sign) - sign`. Alternatif olarak değeri 32 bitlik alanın en üstüne kaydırıp işaretli sağa kaydırmak (`((int32_t)(raw << 20)) >> 20`) da kullanılır, ama negatif sayıyı sağa kaydırmak C'de "implementation-defined"dır (GCC'de aritmetik kaydırma); bu yüzden ilk yöntemi tercih ederim.

---

## <a name="c4-417-kaynakça"></a>4.17 Kaynakça

<b>Standartlar ve belgeler</b>

- ISO/IEC 9899:2011 (C11); ücretsiz son taslak <i>N1570</i> ([open-std.org](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf)). §6.2.5 (tipler), §6.3.1.1 (tamsayı terfisi), §6.3.1.3 (işaretli/işaretsiz dönüşüm), §6.3.1.8 (olağan aritmetik dönüşümler), §6.5 (ifadeler), §7.20 (`<stdint.h>`).
- ISO/IEC 9899:2024 (C23): ikiye tümleyen zorunluluğu, `0b` ikilik sabitler, `bool` anahtar kelimesi.
- Arm, <i>IHI 0042: Procedure Call Standard for the Arm Architecture (AAPCS32)</i>, 2024Q3. Bölüm 5.1 ve 8.1.
- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.1.5, 2.2.6, 3.5.8.
- STMicroelectronics, <i>LIS3DSH Datasheet</i>, DocID022405 Rev 3. Bölüm 2.1, 7.
- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 13.4 (ADC veri hizalaması).
- IEEE 754-2019, <i>Standard for Floating-Point Arithmetic</i>.
- MISRA C:2023, "essential type model" kuralları (Rule 10.x).

<b>Kitaplar ve makaleler</b>

- Brian W. Kernighan, Dennis M. Ritchie, <i>The C Programming Language</i>, 2. baskı, Prentice Hall, 1988. Bölüm 2: tipler, işleçler, ifadeler.
- Peter van der Linden, <i>Expert C Programming: Deep C Secrets</i>, Prentice Hall, 1994. Bölüm 1–2: dönüşüm tuzakları.
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions for Would-be Embedded Programmers"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/).
- Nigel Jones, ["Efficient C Code for 8-bit Microcontrollers"](https://barrgroup.com/) ve Barr Group'un tip seçimi yazıları.
- John Regehr, ["A Guide to Undefined Behavior in C and C++"](https://blog.regehr.org/archives/213) (3 bölüm).
- Embedded Artistry, ["Fixed-Point Math"](https://embeddedartistry.com/) ve ["Endianness"](https://embeddedartistry.com/) yazıları.
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı. Bölüm 13: kayan nokta işlemleri.

<b>Araçlar</b>

- GCC kılavuzu: [`-Wall`, `-Wextra`, `-Wsign-compare`, `-Wdouble-promotion`](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html), [`-fsanitize=undefined`](https://gcc.gnu.org/onlinedocs/gcc/Instrumentation-Options.html).


<div class="page-break"></div>

# <a name="c5-bölüm-5--bit-düzeyinde-i̇şlemler"></a>Bölüm 5 — Bit Düzeyinde İşlemler

> <b>Bu bölümde:</b>
> - C'nin altı bit işlecini (`&`, `|`, `^`, `~`, `<<`, `>>`) ve mantıksal işleçlerden farkını öğreneceksin.
> - Register'larda bir biti kurmak, temizlemek, terslemek ve okumak için dört temel kalıbı (SET, CLEAR, TOGGLE, CHECK) yazacaksın.
> - Çok bitli alanları (MODER, AFR, PLLCFGR) diğer bitlere dokunmadan değiştirecek, ayrılmış bitleri koruyacaksın.
> - CMSIS tarzı `_Pos`/`_Msk` adlandırmasıyla kendi bit yardımcı başlığını yazacak, bu kodun Cortex-M4'te hangi tek komutlara dönüştüğünü göreceksin.
> - Kaydırma işlemlerinin tanımsız davranışlarını ve oku-değiştir-yaz'ın atomik olmamasından doğan hatayı, çözümleriyle (BSRR, bit-banding) öğreneceksin.
> - Mülakatların klasik bit bulmacalarını çözeceksin.
>
> <b>Ön koşul:</b> [Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim) — ikilik/onaltılık sayılar, işaretsiz tipler ve tamsayı terfisi.

---

## <a name="c5-51-bit-i̇şleçleri"></a>5.1 Bit İşleçleri

C'de bit düzeyinde çalışan altı işleç vardır. Hepsi işlenenlerini önce terfi ettirir ([4.7](#c4-47-tamsayı-terfisi-ve-olağan-aritmetik-dönüşümler)); bu yüzden register işlerinde <b>her zaman işaretsiz tiplerle</b> çalışılır.

| İşleç | Adı | Kural | `a = 0b1100`, `b = 0b1010` |
|---|---|---|---|
| `a & b` | VE (AND) | İkisi de 1 ise 1 | `0b1000` |
| <code>a &#124; b</code> | VEYA (OR) | En az biri 1 ise 1 | `0b1110` |
| `a ^ b` | ÖZEL VEYA (XOR) | Farklıysa 1 | `0b0110` |
| `~a` | DEĞİL (NOT) | Her biti tersle | `0b...11110011` (32 bit) |
| `a << n` | Sola kaydırma | Bitleri n sola it, sağdan 0 gir | `a << 1` = `0b11000` |
| `a >> n` | Sağa kaydırma | Bitleri n sağa it | `a >> 2` = `0b0011` |

Her işlecin "bit bit" tablosu:

| a | b | `a & b` | <code>a &#124; b</code> | `a ^ b` |
|---|---|---|---|---|
| 0 | 0 | 0 | 0 | 0 |
| 0 | 1 | 0 | 1 | 1 |
| 1 | 0 | 0 | 1 | 1 |
| 1 | 1 | 1 | 1 | 0 |

Üç işlecin akılda kalan "kişilikleri" register işlerinin temelidir:

- `x & 0 = 0`, `x & 1 = x` → <b>AND, 0'larla temizler</b>, 1'lerle korur.
- <code>x &#124; 1 = 1</code>, <code>x &#124; 0 = x</code> → <b>OR, 1'lerle kurar</b>, 0'larla korur.
- `x ^ 1 = ~x`, `x ^ 0 = x` → <b>XOR, 1'lerle tersler</b>, 0'larla korur.

Sola 1 kaydırmak 2 ile çarpmak, sağa 1 kaydırmak (işaretsiz sayıda) 2'ye bölmektir: `x << 3` = x × 8, `x >> 4` = x / 16.

### <a name="c5-bit-işleçleri-ile-mantıksal-işleçler"></a>Bit işleçleri ile mantıksal işleçler

| | Bit işleci | Mantıksal işleç |
|---|---|---|
| İşleçler | `&`, <code>&#124;</code>, `~` | `&&`, <code>&#124;&#124;</code>, `!` |
| Ne yapar? | Her bit çiftine ayrı ayrı uygular | Değerin tamamını doğru (≠ 0) / yanlış (= 0) olarak yorumlar |
| Sonuç | Bit deseni | 0 veya 1 |
| Kısa devre | Hayır, iki taraf da hesaplanır | Evet: `a && f()`'de a yanlışsa `f()` çağrılmaz |
| `0x2` ile `0x1` | `0x2 & 0x1` = 0 | `0x2 && 0x1` = 1 |
| `0x2`'nin tersi | `~0x2` = `0xFFFF FFFD` | `!0x2` = 0 |

`&` yerine `&&` yazmak derleyicinin genellikle fark etmediği, ama programın mantığını tamamen değiştiren bir hatadır.

### <a name="c5-i̇şleç-önceliği-tuzağı"></a>İşleç önceliği tuzağı

Karşılaştırma işleçleri (`==`, `!=`, `<`...) bit işleçlerinden (`&`, `^`, <code>&#124;</code>) <b>daha önceliklidir</b>:

```c
if (reg & MASK == MASK)       /* aslında: reg & (MASK == MASK)  ->  reg & 1  */
if ((reg & MASK) == MASK)     /* doğru                                       */

x = a << 2 + 1;               /* aslında: a << (2 + 1)  ->  a << 3           */
x = (a << 2) + 1;             /* doğru                                       */
```

<b>Kural:</b> Bit işlemlerini her zaman parantezle. `-Wall` bu tür ifadelerde `-Wparentheses` uyarısı verir ([Lab 4.2](#c5-512-uygulamalı-lab-ve-kodlama-soruları)).

---

## <a name="c5-52-maske-ve-dört-temel-i̇şlem"></a>5.2 Maske ve Dört Temel İşlem

<b>Maske</b> (mask), üzerinde işlem yapılacak bitlerin 1, diğerlerinin 0 olduğu bir sayıdır. Tek bir bit için maske `1u << n`'dir:

| Bit | Maske | Onaltılık |
|---|---|---|
| 0 | `1u << 0` | `0x0000 0001` |
| 3 | `1u << 3` | `0x0000 0008` |
| 12 | `1u << 12` | `0x0000 1000` |
| 31 | `1u << 31` | `0x8000 0000` |
| 4 ve 5 | <code>(1u &lt;&lt; 4) &#124; (1u &lt;&lt; 5)</code> | `0x0000 0030` |

Dört temel işlem bu maskeyle yapılır ve gömülü yazılımın neredeyse her satırında karşına çıkar:

| İşlem | Kalıp | Ne yapar? | [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'deki örnek |
|---|---|---|---|
| <b>SET</b> | <code>reg &#124;= mask;</code> | Maskedeki bitleri 1 yapar, diğerlerine dokunmaz | <code>RCC_AHB1ENR &#124;= (1u &lt;&lt; 3);</code> |
| <b>CLEAR</b> | `reg &= ~mask;` | Maskedeki bitleri 0 yapar, diğerlerine dokunmaz | `GPIOD_MODER &= ~(3u << 24);` |
| <b>TOGGLE</b> | `reg ^= mask;` | Maskedeki bitleri tersler | `GPIOD_ODR ^= (1u << 12);` |
| <b>CHECK</b> | `if (reg & mask)` | Maskedeki bitlerden biri 1 mi? | `if (GPIOA_IDR & (1u << 0))` |

CLEAR'deki `~mask`, maskenin tersidir: hedef bitlerde 0, diğer bütün bitlerde 1. AND ile birleşince 0'lar hedefi temizler, 1'ler geri kalanı korur:

```
 reg          = 1010 1000 0000 0000 0000 0000 0000 0000   (0xA800 0000)
 mask         = 1000 0000 0000 0000 0000 0000 0000 0000   (1u << 31)
 ~mask        = 0111 1111 1111 1111 1111 1111 1111 1111
 reg & ~mask  = 0010 1000 0000 0000 0000 0000 0000 0000   (0x2800 0000)
```

[`bitops_demo.c`](../code/05_bitwise/bitops_demo.c) programı dört işlemi `GPIOA_MODER`'in reset değeriyle başlayan bir değişken üzerinde adım adım uygulayıp her sonucu ikilik olarak yazdırır:

![bitops_demo çıktısı: SET, CLEAR, TOGGLE, CHECK ve MODER5 alanı işlemlerinin ikilik gösterimi](../images/bitwise/01_bitops_demo.png)

```bash
cd ~/Embedded_System/code/05_bitwise
make bitops_demo
./bitops_demo
```

<b>CHECK'in sonucu 0 ya da maskedir, 1 değil.</b> `reg & (1u << 4)` bit kuruluysa 16 döndürür. Bu yüzden şöyle yazmak hatalıdır:

```c
if ((reg & (1u << 4)) == 1)   /* YANLIŞ: hiçbir zaman doğru değil */
if ((reg & (1u << 4)) != 0)   /* doğru */
if ((reg >> 4) & 1u)          /* doğru: sonuç 0 veya 1 */
```

---

## <a name="c5-53-çok-bitli-alanlar-okudeğiştiryaz"></a>5.3 Çok Bitli Alanlar: Oku–Değiştir–Yaz

Register'ların çoğu tek bitlerden değil, birkaç bitlik <b>alanlardan</b> (field) oluşur: `GPIOx_MODER`'de her pin için 2 bit, `GPIOx_AFRL`'de 4 bit, `RCC_PLLCFGR`'de 9 bitlik `PLLN`. Bir alana yeni bir değer yazmak iki adımdır:

1. <b>Temizle:</b> Alanın bütün bitlerini 0 yap.
2. <b>Yaz:</b> Yeni değeri alanın yerine kaydırıp OR'la.

```c
/* alan: [hi:lo], genişlik w = hi - lo + 1, maske = ((1u << w) - 1) << lo */
reg = (reg & ~mask) | ((value << lo) & mask);
```

Neden önce temizliyoruz? Çünkü OR sadece 1 yapabilir, 0 yapamaz. `MODER5` (bit 11:10) şu an `11` (analog) iken `10` (AF) yazmak istediğini düşün:

```
 Yanlış: reg |= (2u << 10)
   alan önce 11, OR 10  ->  11   (değişmedi!)

 Doğru:  reg = (reg & ~(3u << 10)) | (2u << 10)
   alan önce 11, temizle -> 00, OR 10 -> 10
```

Değeri yazarken `& mask` ile kırpmak, alana sığmayan bir değerin <b>komşu alanı bozmasını</b> önler: 4 bitlik alana yanlışlıkla 0x1F yazılırsa fazladan bit bir sonraki alana taşar.

### <a name="c5-alan-formülleri"></a>Alan formülleri

| Register | Alan | Genişlik | Pin/numara y için konum | Maske |
|---|---|---|---|---|
| `GPIOx_MODER` | `MODERy` | 2 | `2y` | `3u << (2 * y)` |
| `GPIOx_OSPEEDR`, `PUPDR` | aynı | 2 | `2y` | `3u << (2 * y)` |
| `GPIOx_AFRL` (y = 0–7) | `AFRLy` | 4 | `4y` | `0xFu << (4 * y)` |
| `GPIOx_AFRH` (y = 8–15) | `AFRHy` | 4 | `4(y − 8)` | `0xFu << (4 * (y - 8))` |
| `RCC_PLLCFGR` | `PLLN` | 9 | 6 | `0x1FFu << 6` |

### <a name="c5-ayrılmış-bitlerin-reset-değeri-0-olmayabilir"></a>Ayrılmış bitlerin reset değeri 0 olmayabilir

Okuma-değiştirme-yazmanın bir faydası da ayrılmış bitleri korumasıdır. `RCC_PLLCFGR` bunun öğretici bir örneğidir:

![RM0090 RCC_PLLCFGR: reset değeri 0x2400 3010, bit 31:28 ayrılmış alanı ve "reset değerinde tutulmalı" cümlesi işaretli](../images/bitwise/rm_pllcfgr.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.2 "RCC PLL configuration register (RCC_PLLCFGR)", s. 227</sub>

- ① Reset değeri `0x2400 3010`.
- ② Bit 31:28 ayrılmış (Reserved).
- ③ "Reserved, must be kept at reset value."

Ama `0x2400 3010`'un en üst hanesi `2` = `0010`: ayrılmış <b>bit 29 reset'te 1'dir</b>. Bu register'a doğrudan `0x0740 2A04` gibi bir değer yazan kod bit 29'u sıfırlar ve belgenin kuralını çiğner. Doğru yol mevcut değeri okuyup sadece kendi alanlarını değiştirmektir; sonuç `0x2740 2A04` olur ([Lab 4.3](#c5-512-uygulamalı-lab-ve-kodlama-soruları)). Bu hata çoğu zaman hiçbir belirti vermez; ama ileride aynı yonganın yeni bir revizyonunda o bit bir anlam kazanırsa sahadaki cihaz değişen davranışla karşılaşır.

---

## <a name="c5-54-yardımcı-makrolar-ve-adlandırma"></a>5.4 Yardımcı Makrolar ve Adlandırma

Aynı kalıpları her seferinde elle yazmak hem yorucu hem hataya açıktır. Bu yüzden her projede küçük bir bit yardımcıları başlığı bulunur. Kitabın başlığı: [`bitops.h`](../code/05_bitwise/bitops.h).

```c
#define BIT(n)                  (1u << (n))
#define BITS_MASK(hi, lo)       ((~0u >> (31u - (hi))) & (~0u << (lo)))

#define SET_BITS(reg, mask)     ((reg) |= (mask))
#define CLEAR_BITS(reg, mask)   ((reg) &= ~(mask))
#define TOGGLE_BITS(reg, mask)  ((reg) ^= (mask))
#define READ_BITS(reg, mask)    ((reg) & (mask))

#define FIELD_GET(reg, msk, pos)        (((reg) & (msk)) >> (pos))
#define FIELD_PREP(value, msk, pos)     (((uint32_t)(value) << (pos)) & (msk))
#define FIELD_SET(reg, msk, pos, value) \
    ((reg) = ((reg) & ~(msk)) | FIELD_PREP((value), (msk), (pos)))
```

Makrolardaki her argümanın parantez içinde olduğuna dikkat et: `BIT(n + 1)` yazıldığında `1u << (n + 1)` açılır, `1u << n + 1` değil. Makro yazmanın kuralları ve tuzakları [Bölüm 10](#c10-bölüm-10--önişlemci-makrolar-ve-inline-fonksiyonlar)'da. Aynı işlemleri tip denetimli `static inline` fonksiyonlarla da yazabilirsin; ikisinin karşılaştırması da orada.

### <a name="c5-cmsis-adlandırması-_pos-ve-_msk"></a>CMSIS adlandırması: `_Pos` ve `_Msk`

Arm'ın CMSIS standardı ve ST'nin aygıt başlıkları her alan için iki sabit tanımlar. Kitap boyunca aynı adlandırmayı kullanacağız (kendi `stm32f407xx.h` başlığımız [Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)'de):

```c
#define RCC_PLLCFGR_PLLN_Pos    6u                               /* en düşük bit  */
#define RCC_PLLCFGR_PLLN_Msk    (0x1FFu << RCC_PLLCFGR_PLLN_Pos)  /* 0x0000 7FC0   */
#define RCC_PLLCFGR_PLLSRC      (1u << 22)                       /* tek bitlik alan */

/* Kullanım */
reg = (reg & ~RCC_PLLCFGR_PLLN_Msk) | (168u << RCC_PLLCFGR_PLLN_Pos);
n   = (reg & RCC_PLLCFGR_PLLN_Msk) >> RCC_PLLCFGR_PLLN_Pos;
```

Adlar doğrudan reference manual'daki register ve alan adlarıdır; kodu okuyan kişi belgeyi açıp aynı adı arayabilir. `0x7FC0` gibi "sihirli sayılar" yerine adlı sabitler kullanmak hem okunurluğu hem de hata yakalamayı kolaylaştırır.

### <a name="c5-derleyici-bu-kalıpları-tanır"></a>Derleyici bu kalıpları tanır

Bu C kalıpları Cortex-M4'te çoğu zaman <b>tek bir komuta</b> dönüşür ([`bitops_arm.c`](../code/05_bitwise/bitops_arm.c)):

![bitops_arm.c'nin Cortex-M4 için -O2 derlemesi: SET için ORR, CLEAR için BIC, TOGGLE için EOR, CHECK ve alan okuma için UBFX, alan yazma için BFI](../images/bitwise/02_bitops_arm.png)

```bash
make bitops_arm.lst
grep -A2 -E '_bit>|field_' bitops_arm.lst
```

| C kalıbı | Komut | Anlamı |
|---|---|---|
| <code>r &#124; (1u &lt;&lt; 3)</code> | `ORR` | OR |
| `r & ~(1u << 5)` | `BIC` | Bit clear: AND NOT (tersleme ayrıca yapılmaz) |
| `r ^ (1u << 12)` | `EOR` | XOR |
| `(r >> 7) & 1u` | `UBFX` | Unsigned bit field extract |
| <code>(r & ~(0xF &lt;&lt; 8)) &#124; ((v & 0xF) &lt;&lt; 8)</code> | `BFI` | Bit field insert |

`BFI` ve `UBFX`, Armv7-M mimarisiyle (Cortex-M3/M4/M7) gelen alan komutlarıdır:

![PM0214 Bölüm 3.9.1: BFC ve BFI komutlarının sözdizimi ve işleyişi; BFI açıklaması vurgulu](../images/bitwise/pm_bfi.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 3.9.1 "BFC and BFI", s. 139</sub>

"Temizle, kaydır, OR'la" şeklindeki üç adımlı C ifadesi tek bir `BFI R0, R1, #8, #4` komutuna dönüşüyor: R1'in en düşük 4 bitini R0'ın bit 8'inden başlayan alana kopyala. Bu yüzden okunur makrolar yazmak performanstan bir şey kaybettirmez. (Cortex-M0'da bu komutlar yoktur; orada aynı kod birkaç komuta dönüşür.)

---

## <a name="c5-55-kaydırma-tuzakları"></a>5.5 Kaydırma Tuzakları

Kaydırma işleçleri C'nin tanımsız davranış barındıran köşelerinden biridir. Standardın kuralları:

![C11 standardı 6.5.7: sağ işlenen negatif veya genişliğe eşit/büyükse tanımsız; işaretli sola kaydırmada taşma tanımsız; negatif sayıyı sağa kaydırmak uygulamaya bağlı](../images/bitwise/c11_shift.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.5.7 paragraf 3–5, s. 94–95</sub>

| # | Kural | Örnek | Sonuç |
|---|---|---|---|
| ① | Kaydırma miktarı negatif ya da (terfi etmiş) sol işlenenin genişliğine eşit/büyükse <b>tanımsız</b> | `x << 32` (x 32 bit) | Tanımsız. Cortex-M'de genellikle 0, x86'da genellikle x (işlemci miktarın sadece alt 5 bitini kullanır) |
| ② | İşaretli bir değerin sola kaydırılmış sonucu tipe sığmazsa <b>tanımsız</b> | `1 << 31` | Tanımsız; doğrusu `1u << 31` |
| ③ | Negatif işaretli değeri sağa kaydırmak <b>uygulamaya bağlı</b> | `-16 >> 2` | GCC/Arm: aritmetik kaydırma, −4 |

İki tuzak daha bu kurallardan doğar:

<b>Küçük tipler önce `int`'e terfi eder.</b> `uint8_t b = 0x80;` iken `b << 24` ifadesinde b önce işaretli `int`'e çevrilir; `0x80 << 24` = `0x8000 0000` `int`'e sığmaz ve ② gereği tanımsızdır. Bir byte dizisinden 32 bitlik değer oluştururken bu yüzden önce işaretsiz geniş tipe çeviririz ([4.8](#c4-48-endianness-byte-sırası)'teki `load_be32`):

```c
uint32_t v = (uint32_t)p[0] << 24;   /* doğru */
uint32_t w = p[0] << 24;             /* p[0] >= 0x80 ise tanımsız */
```

<b>Döndürmede (rotate) 0 kaydırma.</b> `(x << n) | (x >> (32 - n))` kalıbında n = 0 iken `x >> 32` olur ve ① gereği tanımsızdır. Doğru yazım için [5.7](#c5-57-klasik-bit-bulmacaları)'deki `rotate_left`'e bak.

![shifts programı: tanımlı kaydırmaların sonuçları ve UBSan ile derlenmiş sürümün 1 << 31'de durması](../images/bitwise/04_shifts.png)

```bash
make shifts shifts-san
./shifts
./shifts-san
```

> [!TIP]
> Bit işlemlerinde kural basit: <b>işaretsiz tipler kullan</b>, sabitlere `u` ekle, küçük tipleri kaydırmadan önce `uint32_t`'ye çevir. BARR-C:2018 ve MISRA C bit işleçlerinin işaretli tiplerle kullanılmasını yasaklar.

---

## <a name="c5-56-okudeğiştiryaz-atomik-değildir"></a>5.6 Oku–Değiştir–Yaz Atomik Değildir

[1.8](#c1-18-derle-yükle-çalıştır)'de `RCC_AHB1ENR |= (1u << 3);` satırının üç komuta (oku, değiştir, yaz) dönüştüğünü gördük. Bu üç komutun arasına bir <b>kesme</b> girerse ne olur?

### <a name="c5-hata-senaryosu"></a>Hata senaryosu

Ana döngü yeşil LED'i (PD12) yakıyor, bir zamanlayıcı kesmesi de kırmızı LED'i (PD14) yakıyor. İkisi de `GPIOD_ODR |= ...` kullanıyor:

```
 Ana döngü:  GPIOD_ODR |= (1u << 12)           Kesme:  GPIOD_ODR |= (1u << 14)

 ldr  r3, [ODR]     ; r3 = 0x0000
                ---- kesme gelir ---->
                                               ldr  r3, [ODR]   ; 0x0000
                                               orr  r3, #0x4000
                                               str  r3, [ODR]   ; ODR = 0x4000, kırmızı yandı
                <--- kesmeden dönüş ---
 orr  r3, #0x1000   ; r3 = 0x1000  (eski değerden!)
 str  r3, [ODR]     ; ODR = 0x1000  ->  KIRMIZI SÖNDÜ
```

Ana döngü ODR'yi kesmeden <b>önce</b> okudu ve kesmeden <b>sonra</b> eski değerin üzerine yazdı; kesmenin yaptığı değişiklik kayboldu. Bu hata nadiren, rastgele zamanlarda ortaya çıkar ve laboratuvarda yeniden üretmek çok zordur. Bu tür hatalara <b>yarış durumu</b> (race condition) denir.

### <a name="c5-çözüm-1--donanımın-atomik-registerları-bsrr"></a>Çözüm 1 — Donanımın atomik register'ları: BSRR

ST bu sorunu GPIO için donanımda çözmüştür:

![RM0090 Bölüm 8.3: GPIOx_BSRR'nin amacı, GPIO register'larına atomik oku/değiştir erişimi sağlamak ve okuma ile değiştirme arasında IRQ riskini ortadan kaldırmaktır](../images/bitwise/rm_gpio_atomic.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.3 "GPIO functional description", s. 270</sub>

`BSRR`'ye yazmak için önce okumak gerekmez ([3.5](#c3-35-register-açıklamasını-okumak)): 0 yazılan bitler etkisizdir. Tek bir `STR` komutu sadece istenen pini değiştirir; arada kesme girecek "boşluk" yoktur.

### <a name="c5-çözüm-2--bit-banding"></a>Çözüm 2 — Bit-banding

Cortex-M3/M4'ün bit-banding özelliği SRAM'in ve çevre birimi bölgesinin ilk 1 MB'ındaki <b>her bit için</b> ayrı bir 32 bitlik "takma ad" (alias) adresi tanımlar. Bu adrese 1 yazmak ilgili biti kurar, 0 yazmak temizler; işlem donanım tarafından atomik olarak yapılır:

![PM0214 Bölüm 2.2.5: çevre birimi bit-band bölgesi ve alias bölgesi tablosu, alias adresinin hesap formülü](../images/bitwise/pm_bitband.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.2.5 "Bit-banding", Table 15, s. 32</sub>

![RM0090 Bölüm 2.3.3: SRAM'deki 0x2000 0300 adresinin bit 2'si için alias adresi hesabı örneği](../images/bitwise/rm_bitband_example.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 2.3.3 "Bit banding", s. 69</sub>

`GPIOD_ODR`'nin bit 12'si (PD12) için hesap: çevre birimi bit-band bölgesi `0x4000 0000`'da, alias bölgesi `0x4200 0000`'da başlar. `GPIOD_ODR` = `0x4002 0C14`, yani bölgenin başından ofset `0x0002 0C14`. Her byte 8 bit, her bit alias'ta 4 byte (1 word) yer kapladığı için byte başına 32 byte:

```
alias = 0x4200 0000 + (0x0002 0C14 × 32) + (12 × 4)
      = 0x4200 0000 + 0x0041 8280 + 0x30
      = 0x4241 82B0
```

(Formül "byte ofseti ve byte içindeki bit" ile yazılmıştır; bit 12, `0x0002 0C15` byte'ının 4. bitidir: `0x20C15 × 32 + 4 × 4` aynı sonucu verir.)

### <a name="c5-üç-yolu-karşılaştırmak"></a>Üç yolu karşılaştırmak

![Üç yolun Cortex-M4 komutları: ODR ile oku-değiştir-yaz üç komut, BSRR ve bit-band tek yazma](../images/bitwise/03_gpio_arm.png)

```bash
grep -A5 '<led_on_' bitops_arm.lst
```

| Yöntem | Kod | Komut | Atomik mi? |
|---|---|---|---|
| ODR oku-değiştir-yaz | <code>GPIOD_ODR &#124;= (1u &lt;&lt; 12);</code> | `LDR` + `ORR` + `STR` | Hayır |
| BSRR | `GPIOD_BSRR = (1u << 12);` | `STR` | Evet |
| Bit-band | `*(volatile uint32_t *)0x424182B0 = 1;` | `STR` | Evet |

Her register'ın BSRR gibi bir karşılığı yoktur. O durumlarda kullanılacak genel çözümler:

- <b>Kesmeleri kısa süre kapatmak</b> (kritik bölge): `__disable_irq(); reg |= m; __enable_irq();` (Bölüm 16).
- <b>Bit-banding</b>: sadece Cortex-M3/M4'te ve sadece ilk 1 MB'lık bölgelerde vardır; Cortex-M0, M7 ve M33'te yoktur.
- <b>LDREX/STREX</b> (özel yükle/sakla) komutlarıyla kilitsiz güncelleme (Bölüm 31).
- Register'a sadece tek bir yerden (ya sadece ana döngüden ya sadece kesmeden) yazacak şekilde tasarım yapmak.

> [!IMPORTANT]
> `volatile` bu sorunu <b>çözmez</b>. `volatile` derleyicinin okuma ve yazmaları silmesini veya birleştirmesini engeller ([Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)); ama oku-değiştir-yaz yine üç ayrı komuttur. Mülakatlarda "volatile atomikliği garanti eder mi?" sorusunun cevabı <b>hayır</b>dır.

---

## <a name="c5-57-klasik-bit-bulmacaları"></a>5.7 Klasik Bit Bulmacaları

Gömülü yazılım mülakatlarının canlı kodlama bölümünde en sık sorulan problemler bit bulmacalarıdır: kısa sürede yazılır, kenar durumları vardır ve adayın bit düşüncesini doğrudan gösterir. Hepsi testleriyle birlikte [`puzzles.c`](../code/05_bitwise/puzzles.c) dosyasında.

### <a name="c5-kurulu-bitleri-saymak-popcount"></a>Kurulu bitleri saymak (popcount)

Saf yöntem 32 bitin her birine bakar. <b>Kernighan yöntemi</b> ise `x & (x - 1)` ifadesinin en düşük 1 bitini sildiği gözlemine dayanır; döngü sadece 1 sayısı kadar döner:

```c
unsigned popcount_kernighan(uint32_t x)
{
    unsigned count = 0;
    while (x) {
        x &= x - 1u;           /* en düşük 1'i sil */
        count++;
    }
    return count;
}
```

Neden çalışır? `x - 1`, en düşük 1 bitini 0 yapar ve onun sağındaki bütün 0'ları 1 yapar. AND bu ikisini birleştirince en düşük 1 silinir, geri kalan değişmez:

```
 x       = 0101 1000
 x - 1   = 0101 0111
 x & ... = 0101 0000      (en düşük 1 silindi)
```

Cortex-M4'te bir "popcount" komutu yoktur; GCC'nin `__builtin_popcount()` fonksiyonu bir kütüphane çağrısına (`__popcountsi2`) dönüşür. Çok sık kullanılıyorsa tablo yöntemi ([Lab 4.5](#c5-512-uygulamalı-lab-ve-kodlama-soruları)) daha hızlıdır.

### <a name="c5-2nin-kuvveti-mi"></a>2'nin kuvveti mi?

2'nin kuvvetlerinin tek bir 1 biti vardır; o biti silince sıfır kalır. Sıfırı ayrıca dışarıda bırakmak gerekir:

```c
int is_power_of_two(uint32_t x)
{
    return x != 0u && (x & (x - 1u)) == 0u;
}
```

### <a name="c5-en-düşük-kurulu-bit"></a>En düşük kurulu bit

İkiye tümleyende `-x = ~x + 1` olduğu için `x & -x` sadece en düşük 1 bitini bırakır: `0x58 & -0x58` = `0x08`. İşaretsiz tipte `-x` yazmak tanımlıdır ve aynı sonucu verir (2<sup>32</sup> − x).

### <a name="c5-bitleri-ters-çevirmek"></a>Bitleri ters çevirmek

Bit 0 ile bit 31'i, bit 1 ile bit 30'u... yer değiştirmek:

```c
uint32_t reverse_bits(uint32_t x)
{
    uint32_t r = 0;
    for (int i = 0; i < 32; i++) {
        r = (r << 1) | (x & 1u);   /* x'in en düşük bitini r'nin sağına it */
        x >>= 1;
    }
    return r;
}
```

GCC bu döngüyü tanımaz; ama Cortex-M3/M4/M7'de bu işi yapan tek bir komut vardır: <b>`RBIT`</b> ([4.8](#c4-48-endianness-byte-sırası)'teki PM0214 alıntısının son satırı). Kitabın kodu ARM için derlendiğinde inline assembly ile bu komutu kullanır (CMSIS'te `__RBIT()`; inline assembly Bölüm 10'da):

```c
#if defined(__arm__)
    uint32_t r;
    __asm__("rbit %0, %1" : "=r"(r) : "r"(x));
    return r;
#endif
```

### <a name="c5-döndürme-eşlik-en-yüksek-bit"></a>Döndürme, eşlik, en yüksek bit

```c
uint32_t rotate_left(uint32_t x, unsigned n)
{
    n &= 31u;                                    /* n = 0 iken x >> 32 olmasın */
    return (x << n) | (x >> ((32u - n) & 31u));
}

unsigned parity(uint32_t x)                      /* 1 sayısı tek mi? */
{
    x ^= x >> 16;  x ^= x >> 8;  x ^= x >> 4;  x ^= x >> 2;  x ^= x >> 1;
    return x & 1u;
}

int highest_set_bit(uint32_t x)                  /* log2 tabanı, x = 0 için -1 */
{
    return (x == 0u) ? -1 : 31 - __builtin_clz(x);
}
```

`parity`, her adımda 32 biti ikiye katlayıp XOR'lar; sonunda bütün bitlerin XOR'u (yani 1 sayısının tek/çift olduğu) bit 0'da kalır. UART'ın parite biti (Bölüm 22) tam olarak budur. `__builtin_clz` baştaki sıfırları sayar (count leading zeros); `x = 0` için tanımsız olduğu için bu durum ayrıca kontrol edilir.

![puzzles programının çıktısı: bütün bulmacaların sonuçları ve testlerin geçmesi](../images/bitwise/05_puzzles.png)

```bash
make puzzles
./puzzles
```

![Bulmacaların Cortex-M4 komutları: RBIT, CLZ, ROR, NEG + AND](../images/bitwise/06_puzzles_arm.png)

```bash
make puzzles_arm.lst
```

| Bulmaca | Fikir | Karmaşıklık | Cortex-M4 |
|---|---|---|---|
| popcount | `x &= x - 1` | 1 sayısı kadar tur | Kütüphane çağrısı |
| 2'nin kuvveti | `x && !(x & (x - 1))` | O(1) | `SUBS` + `ANDS` |
| En düşük bit | `x & -x` | O(1) | `NEGS` + `ANDS` |
| Bit ters çevirme | Döngü veya tablo | 32 tur | `RBIT` |
| En yüksek bit | `31 - clz(x)` | O(1) | `CLZ` |
| Döndürme | İki kaydırma + OR | O(1) | `ROR` |
| Eşlik | XOR katlama | 5 adım | `EOR` + kaydırmalı işlenen |

---

## <a name="c5-58-özet"></a>5.8 Özet

- AND 0'larla temizler, OR 1'lerle kurar, XOR 1'lerle tersler. Bit işlemlerini her zaman işaretsiz tiplerle ve parantezle yaz.
- Dört kalıp: SET <code>&#124;=</code>, CLEAR `&= ~`, TOGGLE `^=`, CHECK `&`. CHECK'in sonucu 0 veya maskedir.
- Çok bitli alan: önce temizle, sonra kaydırılmış ve maskelenmiş değeri OR'la. Ayrılmış bitleri korumak için okuma-değiştirme-yazma kullan; reset değerleri 0 olmayabilir (`RCC_PLLCFGR` bit 29).
- `_Pos`/`_Msk` adlandırması belgeyle birebir eşleşir; derleyici kalıpları `BIC`, `BFI`, `UBFX` gibi tek komutlara çevirir.
- `x << 32`, `1 << 31`, küçük tipin taşacak kadar sola kaydırılması tanımsızdır; negatif sayıyı sağa kaydırmak uygulamaya bağlıdır.
- Oku-değiştir-yaz atomik değildir; kesmelerle yarış durumu oluşturur. Çözümler: BSRR gibi set/reset register'ları, bit-banding, kritik bölge, LDREX/STREX. `volatile` atomiklik sağlamaz.
- Bulmacaların anahtarı: `x & (x - 1)` en düşük 1'i siler, `x & -x` en düşük 1'i bırakır.

| Akılda kalsın | |
|---|---|
| n. biti kur | <code>r &#124;= 1u &lt;&lt; n</code> |
| n. biti temizle | `r &= ~(1u << n)` |
| n. biti tersle | `r ^= 1u << n` |
| n. bit kurulu mu | `(r >> n) & 1u` |
| [hi:lo] maskesi | `((1u << (hi - lo + 1)) - 1) << lo` (genişlik < 32) |
| Alana yaz | <code>r = (r & ~msk) &#124; ((v &lt;&lt; pos) & msk)</code> |
| Bit-band alias (çevre birimi) | `0x4200 0000 + ofset × 32 + bit × 4` |

---

## <a name="c5-59-karşılaşılabilecek-problemler"></a>5.9 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Bir alana yazılan değer "tutmuyor" | Alan temizlenmeden OR'landı; eski 1'ler kaldı | Önce `&= ~mask`, sonra OR |
| Bir alana yazınca komşu pin/alan bozuluyor | Değer alana sığmadı ve maskelenmedi; ya da `=` ile bütün register yazıldı | `(v << pos) & msk`; oku-değiştir-yaz |
| `if (reg & MASK == MASK)` hiç doğru olmuyor | `==` önceliği `&`'den yüksek | <code>if ((reg & MASK) == MASK)</code>; `-Wparentheses` uyarısını oku |
| Bit kontrolü `== 1` ile hep yanlış | `reg & (1u << n)` sonucu 0 veya 2<sup>n</sup> | `!= 0` veya `(reg >> n) & 1u` |
| 31. bitle çalışan kod derleyiciye göre farklı davranıyor | `1 << 31` işaretli taşma | `1u << 31` |
| Byte dizisinden 32 bit oluşturunca negatif/çöp değer | `p[0] << 24` int'e terfi edip taşıyor | `(uint32_t)p[0] << 24` |
| Döndürme fonksiyonu n = 0'da yanlış sonuç | `x >> 32` tanımsız | Kaydırma miktarını `& 31` ile sınırla |
| Bir LED ara sıra, rastgele sönüyor | Ana döngü ve kesme aynı register'a oku-değiştir-yaz yapıyor | BSRR, bit-band veya kritik bölge |

---

## <a name="c5-510-mini-proje"></a>5.10 Mini Proje

### <a name="c5-gereksinim"></a>Gereksinim

Bir register değerini reference manual'daki alanlarına ayırıp her alanın değerini ve anlamını yazan <b>`regdecode`</b> komut satırı aracını yaz:

```bash
./regdecode RCC_PLLCFGR 0x24003010
```

Hata ayıklarken GDB'den okuduğun bir register değerini (`x/wx` ile, [3.14](#c3-314-mini-proje)) bu araçla anında çözebileceksin. Yeni bir register eklemek <b>kodu değiştirmeden</b>, sadece bir tabloya satır ekleyerek yapılabilmeli.

### <a name="c5-tasarım"></a>Tasarım

Bilgiyi koddan ayırmak: her register bir alan listesidir, her alan bir ad, bit aralığı ve (varsa) değer adlarından oluşur. Bu yaklaşıma <b>tablo güdümlü</b> (table-driven) tasarım denir ve gömülü yazılımda çok kullanılır (komut yorumlayıcılar, durum makineleri, register tanımları):

```c
struct field {
    const char *name;
    unsigned hi, lo;                 /* bit aralığı [hi:lo] */
    const char *const *values;       /* değer adları; NULL ise sayı olarak yaz */
    unsigned nvalues;
};

static const char *const pllsrc_values[] = { "HSI", "HSE" };
static const char *const pllp_values[]   = { "/2", "/4", "/6", "/8" };
static const struct field pllcfgr_fields[] = {
    { "PLLQ",   27, 24, NULL, 0 },
    { "PLLSRC", 22, 22, pllsrc_values, 2 },
    { "PLLP",   17, 16, pllp_values, 4 },
    { "PLLN",   14,  6, NULL, 0 },
    { "PLLM",    5,  0, NULL, 0 },
};
```

`GPIOx_MODER` gibi her pin için aynı alanın tekrarlandığı register'lar için `repeat` alanı kullanılır: 16 pin × 2 bit. (`struct` ve diziler [Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri) ve 8'de ayrıntılı anlatılıyor; burada sadece veri tutmak için kullanılıyorlar.)

### <a name="c5-kod"></a>Kod

Bölümün kodu: [`code/05_bitwise/regdecode/regdecode.c`](../code/05_bitwise/regdecode/regdecode.c). İşin kalbi tek bir fonksiyon:

```c
static uint32_t extract(uint32_t value, unsigned hi, unsigned lo)
{
    unsigned width = hi - lo + 1u;
    uint32_t mask = (width == 32u) ? 0xFFFFFFFFu : ((1u << width) - 1u);
    return (value >> lo) & mask;
}
```

32 bitlik alan özel durumu yine `1u << 32`'nin tanımsız olmasından ([5.5](#c5-55-kaydırma-tuzakları)).

### <a name="c5-test"></a>Test

![regdecode çıktısı: RCC_PLLCFGR'nin reset değeri ve 168 MHz değeri, USART_SR'nin reset değeri](../images/bitwise/07_regdecode.png)

```bash
cd ~/Embedded_System/code/05_bitwise/regdecode
make
./regdecode RCC_PLLCFGR 0x24003010
./regdecode RCC_PLLCFGR 0x27402A04
./regdecode USART_SR 0xC0
```

Sonuçları belgeyle karşılaştır:

- Reset değeri: PLL girişi HSI (16 MHz), M = 16 → 1 MHz, N = 192 → 192 MHz VCO, P = 2 → 96 MHz.
- `0x2740 2A04`: HSE (8 MHz), M = 4, N = 168, P = 2, Q = 7 → Bölüm 14'te kuracağımız 168 MHz ayarı ([Lab 4.3](#c5-512-uygulamalı-lab-ve-kodlama-soruları)).
- `USART_SR` reset değeri `0xC0`: TXE ve TC 1, yani gönderme tamponu boş ve iletim tamamlanmış durumda.

![regdecode ile GPIOA_MODER reset değerinin pin pin çözülmesi](../images/bitwise/08_regdecode_moder.png)

<b>Genişletme:</b> `GPIOx_AFRL` ve `RCC_CFGR` register'larını tabloya ekle. Bölüm 3'te öğrendiğin erişim tiplerini (`rw`, `rc_w1`...) de alan tanımına ekleyip çıktıda göster.

---

## <a name="c5-511-teorik-değerlendirme-soruları"></a>5.11 Teorik Değerlendirme Soruları

1. `0x5A & 0x0F`, <code>0x5A &#124; 0x0F</code>, `0x5A ^ 0x0F` ve `~0x5A` (32 bit) sonuçları nedir?
2. `x & 0`, <code>x &#124; 0</code>, `x ^ x`, `x ^ 0` ifadeleri neye eşittir?
3. `flags & 0x04` ile `flags && 0x04` arasındaki fark nedir? `flags = 0x03` için her birinin sonucu nedir?
4. `reg &= ~(1u << 7);` satırı adım adım ne yapar? `~` olmasaydı ne olurdu?
5. Çok bitli bir alana yazmadan önce neden alanı temizlemek gerekir? Bir örnekle göster.
6. `GPIOB_AFRH` register'ında PB9'un alanı hangi bitlerdir? AF4 yazmak için maske ve değer nedir?
7. `RCC_PLLCFGR`'nin reset değeri `0x2400 3010` iken bu register'a `0x0740 2A04` yazmanın sakıncası nedir?
8. `if ((reg & (1u << 5)) == 1)` neden hatalıdır?
9. `1 << 31`, `1u << 32` ve `(uint8_t)0x80 << 24` ifadelerinden hangileri tanımsızdır? Neden?
10. Oku-değiştir-yaz neden atomik değildir? Bir kesmeyle nasıl bir hata oluşur?
11. STM32F4'te bir GPIO pinini atomik olarak 1 yapmanın iki yolu nedir?
12. `GPIOA_ODR`'nin (`0x4002 0014`) bit 5'i için bit-band alias adresini hesapla.
13. `x & (x - 1)` ve `x & -x` ne yapar? `x = 0x68` için sonuçları nedir?

### <a name="c5-cevap-anahtarı"></a>Cevap Anahtarı

1. `0x5A` = `0101 1010`, `0x0F` = `0000 1111`. AND = `0x0A`, OR = `0x5F`, XOR = `0x55`, `~0x5A` = `0xFFFF FFA5`.
2. 0, x, 0, x.
3. `&` bit bit AND'dir: `0x03 & 0x04` = 0. `&&` mantıksal VE'dir: iki taraf da sıfırdan farklı olduğu için 1.
4. `1u << 7` = `0x80` maskesini oluşturur, `~` ile `0xFFFF FF7F` yapar (bit 7 hariç hepsi 1), AND ile bit 7'yi temizleyip diğerlerini korur. `~` olmasaydı `reg &= 0x80` bit 7 dışındaki bütün bitleri silerdi.
5. OR sadece 1 yapabilir. Alan `11` iken `10` yazmak için OR'larsan sonuç `11` kalır; önce temizleyince `00 | 10` = `10` olur.
6. PB9 `AFRH`'nin `AFRH1` alanıdır (9 − 8 = 1): bit 7:4. Maske `0xF << 4` = `0xF0`, değer `4 << 4` = `0x40`. `AFRH = (AFRH & ~0xF0u) | 0x40u;`
7. Reset değerinde ayrılmış bit 29 = 1'dir; `0x0740 2A04` bu biti 0 yapar ve "reset değerinde tutulmalı" kuralını çiğner. Doğrusu oku-değiştir-yaz: `0x2740 2A04`.
8. `reg & (1u << 5)` bit kuruluysa 32 döndürür, 1 değil; koşul hiç doğru olmaz.
9. Üçü de tanımsızdır: `1 << 31` işaretli `int`'te taşar; `1u << 32` genişliğe eşit kaydırmadır; `(uint8_t)0x80 << 24` önce `int`'e terfi eder ve `0x8000 0000` `int`'e sığmaz.
10. Derleyici onu okuma, değiştirme ve yazma için üç ayrı komuta çevirir. Okuma ile yazma arasında gelen bir kesme aynı register'ı değiştirirse, ana kod eski okunan değerin üzerine yazar ve kesmenin değişikliği kaybolur.
11. `GPIOx_BSRR`'nin BSy bitine 1 yazmak ve ODR bitinin bit-band alias adresine 1 yazmak.
12. Ofset `0x0002 0014`. `0x4200 0000 + 0x2 0014 × 32 + 5 × 4` = `0x4200 0000 + 0x40 0280 + 0x14` = `0x4240 0294`.
13. `x & (x - 1)` en düşük 1 bitini siler; `x & -x` sadece en düşük 1 bitini bırakır. `0x68` = `0110 1000`: `0x68 & 0x67` = `0x60`; `0x68 & -0x68` = `0x08`.

---

## <a name="c5-512-uygulamalı-lab-ve-kodlama-soruları"></a>5.12 Uygulamalı Lab ve Kodlama Soruları

Çözümler: [`code/05_bitwise/lab/`](../code/05_bitwise/lab/). `make` hepsini derler, `make test` testli çözümleri çalıştırır.

<b>Lab 4.1 — Kâğıt üzerinde.</b> `reg = 0x0000 F0F0` iken her satırın sonucunu (birbirinden bağımsız olarak) onaltılık yaz.

```c
reg |= (1u << 0) | (1u << 31);           /* (a) */
reg &= ~0x00F0u;                         /* (b) */
reg ^= 0xFFFFu;                          /* (c) */
reg = (reg & ~(0xFu << 8)) | (0x5u << 8);/* (d) */
(reg >> 12) & 0xFu;                      /* (e) okunan değer */
```

<b>Çözüm:</b> (a) `0x8000 F0F1`, (b) `0x0000 F000`, (c) `0x0000 0F0F`, (d) `0x0000 F5F0`, (e) `0xF`.

<b>Lab 4.2 — Maskeleme hatalarını düzelt.</b> [`mask_bugs.c`](../code/05_bitwise/lab/mask_bugs.c)'deki beş yardımcı fonksiyonun hepsi testten geçemiyor. Derleyici uyarısını ve test çıktısını kullanarak hataları bul.

```c
uint32_t clear_bit(uint32_t reg, unsigned n)      /* (A) n. biti temizle */
{
    return reg | ~(1u << n);
}

uint32_t write_field(uint32_t reg, uint32_t v)    /* (B) bit 11:8'e v yaz */
{
    return reg | (v << 8);
}

int bit4_is_set(uint32_t reg)                     /* (C) bit 4 kurulu mu? */
{
    return (reg & 1u << 4 == 1u << 4);
}

int bit_is_set(uint32_t reg, unsigned n)          /* (D) 0 veya 1 döndürmeli */
{
    return (reg & (1u << n)) == 1u;
}

uint32_t toggle_bit(uint32_t reg, unsigned n)     /* (E) n. biti tersle */
{
    return reg & ~(1u << n);
}
```

![mask_bugs: -Wparentheses uyarısı ve beş testin de başarısız olması](../images/bitwise/09_lab_mask.png)

<b>Çözüm</b> ([`mask_fixed.c`](../code/05_bitwise/lab/mask_fixed.c)):

- (A) Temizlemek AND ister: `reg & ~(1u << n)`.
- (B) Alan önce temizlenmeli ve değer maskelenmeli: <code>(reg & ~(0xFu &lt;&lt; 8)) &#124; ((v & 0xFu) &lt;&lt; 8)</code>.
- (C) `==` önce hesaplanır: `1u << 4 == 1u << 4` = 1, ifade `reg & 1` olur. Doğrusu `(reg & (1u << 4)) != 0`.
- (D) Sonuç 0 veya 2<sup>n</sup>'dir: `(reg >> n) & 1u`.
- (E) Terslemek XOR'dur: `reg ^ (1u << n)`.

<b>Lab 4.3 — `RCC_PLLCFGR` makroları.</b> [5.3](#c5-53-çok-bitli-alanlar-okudeğiştiryaz)'teki register açıklamasını kullanarak `PLLM`, `PLLN`, `PLLP`, `PLLSRC`, `PLLQ` için `_Pos`/`_Msk` makrolarını yaz. Ardından:

1. Mevcut register değerini, M, N, P, Q ve kaynak bilgisini alıp yeni değeri döndüren `pllcfgr_make()` fonksiyonunu yaz. `PLLP` alanının kodlamasına dikkat et (00 = /2, 01 = /4...). Ayrılmış bitler korunmalı.
2. Register değerinden VCO giriş, VCO, sistem ve USB frekanslarını hesaplayan `pllcfgr_decode()` fonksiyonunu yaz.
3. HSE = 8 MHz ile 168 MHz sistem saati ve 48 MHz USB saati veren değerleri bul. VCO girişi 1–2 MHz, VCO 100–432 MHz aralığında olmalı.

<b>Çözüm</b> ([`pllcfgr.c`](../code/05_bitwise/lab/pllcfgr.c)): M = 4 (8 / 4 = 2 MHz, ST'nin önerdiği değer), N = 168 (VCO 336 MHz), P = 2 (168 MHz), Q = 7 (48 MHz).

```c
reg |= ((uint32_t)(p / 2u - 1u) << RCC_PLLCFGR_PLLP_Pos) & RCC_PLLCFGR_PLLP_Msk;  /* 2,4,6,8 -> 0..3 */
```

![pllcfgr programının çıktısı: reset değerinden ve 168 MHz değerinden hesaplanan frekanslar](../images/bitwise/10_lab_pllcfgr.png)

Hesapta önce bölüp (`in / m`, 2 MHz) sonra çarpmak (`× n`) 32 bitlik taşmayı önler: 8 000 000 × 168 = 1,3 milyar, sığar ama sınırda; 16 MHz × 432 sığmaz.

<b>Lab 4.4 — Genel alan fonksiyonları.</b> Herhangi bir `[hi:lo]` aralığı için `bits_mask()`, `field_extract()` ve `field_insert()` fonksiyonlarını yaz. Tek bitlik (`[5:5]`), tam genişlikli (`[31:0]`) alanlarda ve alana sığmayan değerlerde doğru çalışmalı.

<b>Çözüm</b> ([`fields.c`](../code/05_bitwise/lab/fields.c)):

```c
uint32_t bits_mask(unsigned hi, unsigned lo)
{
    unsigned width = hi - lo + 1u;
    uint32_t ones = (width >= 32u) ? 0xFFFFFFFFu : ((1u << width) - 1u);
    return ones << lo;
}
```

<b>Lab 4.5 — Tablo ile hızlandırma.</b> 16 elemanlı (nibble) tablolarla `popcount` ve `reverse_byte` fonksiyonlarını yaz; `reverse_byte` ile 32 bitlik ters çevirme yap. Tablo yöntemiyle döngü yöntemini bellek ve hız açısından karşılaştır.

<b>Çözüm</b> ([`lookup.c`](../code/05_bitwise/lab/lookup.c)): 16 byte'lık tablo her nibble'ı tek erişimle işler; 32 bit için popcount en çok 8, ters çevirme 8 tablo erişimi gerektirir. 256 elemanlı tablo erişim sayısını yarıya indirir ama 256 byte Flash harcar. Cortex-M4'te ters çevirme için `RBIT` her ikisinden de iyidir; tablo yöntemi Cortex-M0 gibi bu komutun olmadığı çekirdeklerde anlamlıdır.

---

## <a name="c5-513-mülakat-soruları-ve-cevapları"></a>5.13 Mülakat Soruları ve Cevapları

<b>S1. (Canlı kodlama) Bir değişkenin n. bitini kuran, temizleyen, tersleyen ve kontrol eden makroları yaz.</b>

<b>İdeal cevap:</b>

```c
#define BIT_SET(x, n)     ((x) |=  (1u << (n)))
#define BIT_CLEAR(x, n)   ((x) &= ~(1u << (n)))
#define BIT_TOGGLE(x, n)  ((x) ^=  (1u << (n)))
#define BIT_CHECK(x, n)   (((x) >> (n)) & 1u)
```

Konuşarak: "`1u` kullanıyorum ki n = 31'de işaretli taşma olmasın. Argümanları parantez içine alıyorum ki `BIT_SET(a, i + 1)` doğru açılsın. CHECK'i sağa kaydırıp 1 ile maskeliyorum, böylece sonuç her zaman 0 veya 1 oluyor."

<b>Sık yapılan hatalar:</b> `1 << n` (işaretli), parantezsiz argümanlar, CHECK'te `& (1 << n)` sonucunu 1 ile karşılaştırmak.

---

<b>S2. (Canlı kodlama) 32 bitlik bir sayıdaki 1 bitlerini sayan fonksiyonu yaz. Karmaşıklığı nedir? Daha hızlısı?</b>

<b>İdeal cevap:</b> Önce saf yöntem (32 tur), sonra Kernighan yöntemi:

```c
unsigned count_set_bits(uint32_t x)
{
    unsigned count = 0;
    while (x) {
        x &= x - 1u;    /* her turda en düşük 1 silinir */
        count++;
    }
    return count;
}
```

Tur sayısı 1 bitlerinin sayısı kadardır (en kötü 32). Daha hızlı seçenekler: 16 veya 256 elemanlı tablo, paralel toplama ("SWAR": `x - ((x >> 1) & 0x55555555)`...), donanım komutu olan işlemcilerde `__builtin_popcount` (Cortex-M4'te yok, kütüphane çağrısı). Seçim bellek/hız ödünleşimine bağlıdır.

<b>Mülakatçı neyi ölçüyor?</b> `x & (x - 1)`'i bilip bilmediğini ve alternatifleri ödünleşimleriyle tartışabilmeni.

---

<b>S3. Bir sayının 2'nin kuvveti olup olmadığını tek satırda kontrol et.</b>

<b>İdeal cevap:</b> `return x && !(x & (x - 1));` 2'nin kuvvetlerinin tek bir 1 biti vardır; `x - 1` o biti siler ve sağındakileri 1 yapar, AND sıfır verir. `x = 0` ayrıca dışarıda bırakılır; aksi halde 0 yanlışlıkla 2'nin kuvveti sayılır.

<b>Sık yapılan hata:</b> 0 durumunu unutmak. Mülakatçı bunu özellikle sorar.

---

<b>S4. (Canlı kodlama) 32 bitlik bir sayının bitlerini ters çevir.</b>

<b>İdeal cevap:</b> Döngü yöntemi ([5.7](#c5-57-klasik-bit-bulmacaları)). Ardından iyileştirmeleri söylemek: "Böl ve yönet" yöntemi 5 adımda yapar (`x = ((x >> 1) & 0x55555555) | ((x & 0x55555555) << 1)`, sonra 2'şer, 4'er, 8'er, 16'şar bit takası); tablo yöntemi byte başına bir erişim; Cortex-M3/M4/M7'de tek `RBIT` komutu (CMSIS `__RBIT()`).

---

<b>S5. (Canlı kodlama) Bir register'ın bit 11:8 alanına 5 değerini yaz; diğer bitlere dokunma.</b>

<b>İdeal cevap:</b>

```c
reg = (reg & ~(0xFu << 8)) | ((5u & 0xFu) << 8);
```

"Önce maskeyi oluşturuyorum (`0xF << 8` = `0xF00`), tersiyle AND'leyip alanı temizliyorum, sonra değeri yerine kaydırıp OR'luyorum. Değeri de maskeliyorum ki yanlış bir değer komşu alana taşmasın. Bu register bir donanım register'ıysa `volatile` ile erişiyorum ve kesmelerle paylaşılıyorsa bu satırı kritik bölgeye alıyorum."

<b>Ek puan:</b> Cortex-M4'te derleyicinin bunu tek `BFI` komutuna çevirdiğini bilmek.

---

<b>S6. `GPIOD->ODR |= (1 << 12);` satırında ne sorun olabilir? Nasıl düzeltirsin?</b>

<b>İdeal cevap:</b> İki sorun var. Birincisi `1 << 12` işaretlidir; 12 için zararsız ama 31 için tanımsız olurdu, `1u` kullanırım. İkincisi, satır oku-değiştir-yaz'dır, atomik değildir: aynı porta bir kesme de yazıyorsa okumayla yazma arasındaki değişiklik kaybolur. STM32'de `GPIOD->BSRR = (1u << 12);` tek yazmayla atomik olarak kurar, `BSRR = (1u << (12 + 16))` temizler. Genel register'larda kritik bölge, Cortex-M3/M4'te bit-banding veya LDREX/STREX kullanılır. `volatile` bu sorunu çözmez.

<b>Mülakatçı neyi ölçüyor?</b> Eşzamanlılık bilincini. Bu soru "volatile atomik midir?" sorusuna köprüdür.

---

<b>S7. `x & (x - 1)` ve `x & -x` ne işe yarar?</b>

<b>İdeal cevap:</b> `x & (x - 1)` en düşük 1 bitini siler (popcount, 2'nin kuvveti kontrolü). `x & -x` sadece en düşük 1 bitini bırakır (bir bayrak kümesinden en düşük öncelikli/en düşük numaralı bayrağı seçmek, Fenwick ağaçları). İkisi de ikiye tümleyen gösterimin sonucudur.

---

<b>S8. Geçici değişken kullanmadan iki değişkenin değerini değiştir. Gerçek kodda bunu kullanır mısın?</b>

<b>İdeal cevap:</b>

```c
a ^= b;
b ^= a;
a ^= b;
```

Ama kullanmam: `a` ve `b` aynı bellek konumunu gösteriyorsa (ör. `swap(&x, &x)`) değer sıfırlanır; ayrıca üç bağımlı işlem modern işlemcilerde geçici değişkenli takastan (derleyicinin register'larla yaptığı) daha yavaştır ve okunurluğu düşürür. Bu bir bilgi sorusudur, iyi bir pratik değil.

<b>Mülakatçı neyi ölçüyor?</b> Hileyi bilmenin yanında, hilenin neden kullanılmaması gerektiğini söyleyebilmeni.

---

<b>S9. Register erişimi için bit-field struct mı kullanırsın, maske makroları mı?</b>

<b>İdeal cevap:</b> Maske makroları. Bit-field'ların bellekteki sırası, hizalaması ve erişim genişliği C standardında derleyiciye bırakılmıştır; derleyiciden derleyiciye değişebilir. Ayrıca her bit-field ataması derleyicinin ürettiği bir oku-değiştir-yaz'dır ve birden fazla alanı tek yazmada değiştirmek (bazı register'lar bunu gerektirir) mümkün olmaz. CMSIS ve ST başlıkları da bu yüzden struct + `_Pos`/`_Msk` makrosu kullanır. Bit-field'ları sadece taşınabilirliğin önemli olmadığı, yazılım içi veri yapılarında kullanırım (ayrıntısı [Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)).

---

<b>S10. Bir sayının tek mi çift mi olduğunu, 8'e bölümünü ve 8'e göre kalanını bit işlemleriyle bul.</b>

<b>İdeal cevap:</b> Tek/çift: `x & 1u`. 8'e bölüm: `x >> 3`. Kalan: `x & 7u`. Bunlar sadece <b>işaretsiz</b> sayılar ve 2'nin kuvvetleri için geçerlidir; negatif işaretli sayılarda `-7 >> 3` = −1 iken `-7 / 8` = 0 ve `-7 & 7` = 1 iken `-7 % 8` = −7'dir. Modern derleyiciler `x / 8`'i zaten kaydırmaya çevirir; okunur olan `/` ve `%`'yi yazmak, işaretli sayılarda doğru sonucu da garanti eder. Ring buffer'larda (Bölüm 23) boyutu 2'nin kuvveti seçip `index & (SIZE - 1)` kullanmak bu yüzden yaygındır.

---

<b>S11. `1 << 32` ne verir?</b>

<b>İdeal cevap:</b> Tanımsız davranıştır: kaydırma miktarı tipin genişliğine eşit veya büyük olamaz (C11 §6.5.7p3). Pratikte x86 kaydırma miktarının sadece alt 5 bitini kullandığı için 1 verebilir, ARM'da 0; derleyici ise sabit ifadelerde başka bir şey yapabilir. Ayrıca `1` işaretli olduğu için `1 << 31` de tanımsızdır. Tam genişlikli maske gerekiyorsa `~0u` veya `0xFFFFFFFFu` yazarım.

---

<b>S12. (Canlı kodlama) Bir byte'ın iki nibble'ını yer değiştir. Bir sayının en yüksek kurulu bitini bul.</b>

<b>İdeal cevap:</b>

```c
uint8_t swap_nibbles(uint8_t b) { return (uint8_t)((b << 4) | (b >> 4)); }

int highest_set_bit(uint32_t x)
{
    if (x == 0u) return -1;
    int n = 0;
    while (x >>= 1) n++;       /* ya da: 31 - __builtin_clz(x) -> tek CLZ komutu */
    return n;
}
```

`swap_nibbles`'ta `b << 4` int'e terfi eder ve `0xAB0` olur; `uint8_t`'ye dönüşte üst bitler atılır. `__builtin_clz(0)` tanımsız olduğu için sıfır ayrıca ele alınır.

---

## <a name="c5-514-kaynakça"></a>5.14 Kaynakça

<b>Standartlar ve belgeler</b>

- ISO/IEC 9899:2011 (C11), taslak N1570. §6.5.7 (kaydırma işleçleri), §6.5.10–6.5.12 (bit işleçleri), §6.5.3.3 (`~`), §6.5.13–14 (mantıksal işleçler).
- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.2.5 (bit-banding), 3.5.4 (CLZ), 3.5.8 (RBIT), 3.9 (BFC, BFI, SBFX, UBFX).
- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 2.3.3 (bit banding), 7.3.2 (`RCC_PLLCFGR`), 8.3 ve 8.4.7 (`GPIOx_BSRR`).
- Arm, [CMSIS-Core (Cortex-M)](https://arm-software.github.io/CMSIS_6/latest/Core/index.html): `_Pos`/`_Msk` adlandırması, `__RBIT()`, `__CLZ()` gibi komut fonksiyonları.
- MISRA C:2023, Rule 10.1 (bit işleçleri işaretli işlenenlerle kullanılmamalı), Rule 12.2 (kaydırma miktarı sınırları).
- Michael Barr, <i>Embedded C Coding Standard (BARR-C:2018)</i>, Bölüm 5.3 (işaretli/işaretsiz) ve 6.x (bit işlemleri).

<b>Kitaplar ve makaleler</b>

- Henry S. Warren Jr., <i>Hacker's Delight</i>, 2. baskı, Addison-Wesley, 2012. Bölüm 2 (temel bit işlemleri), Bölüm 5 (bit sayma), Bölüm 7 (bit ters çevirme). Bit bulmacalarının ana kaynağı.
- Sean Eron Anderson, ["Bit Twiddling Hacks"](https://graphics.stanford.edu/~seander/bithacks.html), Stanford Üniversitesi.
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı. Bölüm 6.7 (bit-band işlemleri), Bölüm 5 (komut seti).
- Nigel Jones, ["Efficient C Code for 8-bit Microcontrollers"](https://barrgroup.com/) ve ["A 'C' Test: The 0x10 Best Questions"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/) (soru 7: bit kurma/temizleme).
- Embedded Artistry, ["Bitwise Operations in C"](https://embeddedartistry.com/) yazıları.


<div class="page-break"></div>

# <a name="c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek"></a>Bölüm 6 — `volatile`, `const`, `static`, `extern`: Anahtar Kelimeler ve Bellek

> <b>Bu bölümde:</b>
> - Bir değişkenin Flash'ta mı RAM'de mi, `.text`, `.rodata`, `.data`, `.bss` bölümlerinden hangisinde yaşadığını `nm`, `size` ve `objdump` ile göreceksin.
> - `volatile` olmadan derleyicinin -O2'de bir bekleme döngüsünü sonsuz döngüye çevirdiğini, bir register yazmasını sildiğini gerçek Cortex-M4 koduyla göreceksin.
> - `volatile`'ın üç kullanım yerini ve <b>çözmediği</b> sorunları (atomiklik, sıralama) öğreneceksin.
> - `const`'un Flash'a yerleşimini, işaretçilerle birlikte okunmasını ve `const volatile`'ı çözeceksin.
> - `static`'in üç farklı anlamını, `extern` ile değişken paylaşmayı ve linker'ın "undefined reference", "multiple definition" hatalarını öğreneceksin.
> - SysTick kesmesiyle çalışan bir LED programını önce `volatile`'sız (donuyor), sonra `volatile`'lı (çalışıyor) yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı) — ilk program ve vektör tablosu, [Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim) — tipler, [Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler) — oku-değiştir-yaz'ın atomik olmaması.

---

## <a name="c6-61-bir-değişken-bellekte-nerede-yaşar"></a>6.1 Bir Değişken Bellekte Nerede Yaşar?

Masaüstü programlarında değişkenlerin nerede durduğu pek düşünülmez. Mikrodenetleyicide ise iki çok farklı bellek vardır: kalıcı ama yazması zahmetli <b>Flash</b> (1 MB) ve hızlı ama sınırlı, elektrik kesilince silinen <b>SRAM</b> (192 KB). Derleyici her değişkeni ve fonksiyonu bir <b>bölüme</b> (section) koyar, linker bu bölümleri belleğe yerleştirir:

| Bölüm | İçinde ne var? | Nerede? | Örnek |
|---|---|---|---|
| `.text` | Makine kodu (fonksiyonlar) | Flash | `int main(void) { ... }` |
| `.rodata` | Salt okunur veri: `const` global diziler, metin sabitleri | Flash | `const uint8_t table[256]`, `"STM32F407"` |
| `.data` | İlk değeri sıfırdan farklı global ve `static` değişkenler | RAM'de çalışır, ilk değerleri Flash'ta saklanır | `uint32_t boot_count = 7;` |
| `.bss` | İlk değeri olmayan veya 0 olan global ve `static` değişkenler | RAM, açılışta sıfırlanır | `uint32_t error_count;` |
| stack | Fonksiyonların yerel değişkenleri, dönüş adresleri | RAM'in sonundan aşağı büyür | `uint32_t local[4];` |
| heap | `malloc` ile ayrılan bellek | RAM (varsa) | [Bölüm 9](#c9-bölüm-9--bellek-yönetimi-stack-heap-ve-statik-bellek) |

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
- `banner` (bir işaretçi) `.data`'da, RAM'de; gösterdiği `"STM32F407"` metni ise `.rodata`'da, Flash'ta. `const char *` "gösterilen karakterler const" demektir, işaretçinin kendisi değil ([6.4](#c6-64-const-salt-okunur)).
- `file_local` listede <b>hiç yok</b>. `static` olduğu için başka dosya onu göremez; bu dosyada da hiç değiştirilmiyor. Derleyici bunu fark edip değişkeni tamamen silmiş, yerine doğrudan 3 sabitini kullanmış. `static`, derleyiciye optimizasyon için çok değerli bir bilgi verir ([6.5](#c6-65-static-üç-farklı-anlam)).

### <a name="c6-size-ve-bölüm-başlıkları"></a>`size` ve bölüm başlıkları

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

[Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'deki en küçük startup bu iki döngüyü içermediği için global değişken kullanmamıştık. C standardı, statik ömürlü bir değişkenin değerinin programın başında hazır olmasını şart koşar ([6.7](#c6-67-kapsam-ömür-ve-bağlantı)); işletim sistemsiz bir sistemde bu vaadi yerine getiren <b>senin startup kodundur</b>.

> [!TIP]
> RAM kıt bir kaynaktır. Değişmeyecek her tabloyu `const` yap: `.data`'dan `.rodata`'ya geçer, RAM kullanımı düşer ve startup'ın kopyalama süresi kısalır. 256 byte'lık `crc_table` `const` olmasaydı 256 byte Flash <b>ve</b> 256 byte RAM harcardı.

---

## <a name="c6-62-volatile-derleyiciye-bu-değer-senin-bilmediğin-yollarla-değişir-demek"></a>6.2 `volatile`: Derleyiciye "Bu Değer Senin Bilmediğin Yollarla Değişir" Demek

### <a name="c6-derleyicinin-hakkı-as-if-kuralı"></a>Derleyicinin hakkı: "as-if" kuralı

C standardı derleyiciye büyük bir serbestlik tanır: Program, <b>gözlemlenebilir davranışı</b> aynı kaldığı sürece istediği gibi dönüştürülebilir ("as-if" kuralı). Optimizasyon yapan bir derleyici bu yüzden:

- Bir değişkeni bir kez okuyup değerini register'da tutar, tekrar tekrar bellekten okumaz.
- Sonucu hiç kullanılmayan hesapları ve "boş" döngüleri siler.
- Art arda iki yazmanın ilkini, ikincisi onu ezeceği için siler.
- Bellek erişimlerinin sırasını değiştirir.

Masaüstü programında bunların hepsi zararsız ve faydalıdır. Ama derleyici sadece <b>kendi gördüğü kodu</b> bilir. Bir değişkeni bir kesme fonksiyonu, bir DMA denetleyicisi veya donanımın kendisi değiştiriyorsa (bir durum register'ı gibi), derleyicinin varsayımları yanlış olur.

<b>`volatile`</b> bu varsayımları kaldırır. C standardı şöyle der:

![C11 standardı 6.7.3p6-7, örnek ve dipnot 134: const nesneyi değiştirmek tanımsızdır; volatile nesneye her erişim soyut makinenin kurallarına göre yapılmalıdır; volatile bellek eşlemeli giriş/çıkış portu veya kesme fonksiyonunun eriştiği nesne için kullanılır](../images/keywords/c11_volatile.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.7.3 paragraf 6–7, örnek 1 ve dipnot 134, s. 122</sub>

- ① `const` bir nesneyi `const` olmayan bir yoldan değiştirmeye çalışmak tanımsız davranıştır ([6.4](#c6-64-const-salt-okunur)).
- ② `volatile` bir nesne "uygulamanın bilmediği yollarla değiştirilebilir"; ona yapılan her erişim kaynak koddaki gibi, <b>tam olarak yazıldığı kadar ve yazıldığı sırada</b> değerlendirilmelidir.
- ③ Standardın kendi örneği: `extern const volatile int real_time_clock;` (sadece okunan ama donanımın sürekli değiştirdiği bir saat).
- ④ Dipnot: `volatile`, <b>bellek eşlemeli bir giriş/çıkış portu</b> veya <b>asenkron bir kesme fonksiyonunun eriştiği nesne</b> için kullanılır; böyle nesnelere yapılan işlemler "optimize edilip atılamaz".

### <a name="c6-dört-örnek-gerçek-cortex-m4-kodu"></a>Dört örnek, gerçek Cortex-M4 kodu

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

<b>3. Boş bekleme döngüsü.</b> `delay_plain` tamamen silindi: geriye sadece `bx lr` (fonksiyondan dön) kaldı. [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'deki `delay()` fonksiyonunun parametresini bu yüzden `volatile` yapmıştık. (Zamanlama için doğru araç SysTick ve zamanlayıcılardır; bu bölümün mini projesi bunun ilk örneği.)

<b>4. Bir durum register'ını iki kez okumak.</b> `read_twice_plain` register'ı bir kez okuyup sonucu ikiyle çarpıyor (`lsls r0, r0, #1`). Donanım register'larında <b>her okumanın bir anlamı vardır</b>: bir sonraki okumada değer değişmiş olabilir ve bazı register'larda okumanın kendisi bir etki yaratır (USART'ın `SR`'den sonra `DR`'yi okuyarak bayrak temizleme sırası, Bölüm 22). `volatile`'lı sürüm iki ayrı `ldr` yapıyor.

> [!NOTE]
> `-O0` ile derlediğinde dört örneğin hepsi `volatile`'sız da "doğru" çalışır, çünkü optimizasyon yapılmaz. Bu, `volatile` hatalarının en sinsi yanıdır: debug derlemede (`-O0`) her şey çalışır, release derlemede (`-O2`) cihaz kilitlenir. `make O=0` ile kendin dene.

---

## <a name="c6-63-volatile-ne-zaman-kullanılır-neyi-çözmez"></a>6.3 `volatile` Ne Zaman Kullanılır, Neyi Çözmez?

### <a name="c6-üç-kullanım-yeri"></a>Üç kullanım yeri

| Durum | Neden? | Örnek |
|---|---|---|
| <b>Donanım register'ları</b> | Değeri donanım değiştirir; yazmaların ve okumaların her birinin bir etkisi vardır | `#define GPIOD_ODR (*(volatile uint32_t *)0x40020C14u)` |
| <b>Kesme ile ana kod arasında paylaşılan değişkenler</b> | Kesme, derleyicinin "görmediği" bir anda değeri değiştirir | `static volatile uint32_t g_ticks;` |
| <b>Birden fazla görev (RTOS) veya DMA ile paylaşılan bellek</b> | Başka bir yürütme bağlamı veya bus master değeri değiştirir | DMA'nın doldurduğu tampon, görevler arası bayrak (Bölüm 28 ve 32) |

Bir de daha nadir bir kullanım: `setjmp`/`longjmp` arasında değeri korunması gereken yerel değişkenler.

### <a name="c6-volatile-ile-işaretçiler"></a>`volatile` ile işaretçiler

`volatile` (ve `const`) bir bildirimde nerede durduğuna göre farklı şeyi niteler. Kural: <b>bildirimi sağdan sola oku</b>, niteleyici solundaki şeyi (en solda ise sağındaki tipi) niteler.

| Bildirim | Sağdan sola okuma | Ne zaman? |
|---|---|---|
| `volatile uint32_t *p;` | p, volatile uint32_t'ye işaretçi | Register'ı gösteren işaretçi: <b>en sık kullanılan</b> |
| `uint32_t *volatile p;` | p, uint32_t'ye volatile işaretçi | İşaretçinin kendisini bir kesme değiştiriyorsa (ör. ISR'ın güncellediği tampon işaretçisi) |
| `volatile uint32_t *volatile p;` | p, volatile uint32_t'ye volatile işaretçi | İkisi birden |
| `volatile uint32_t *const p = ...;` | p, volatile uint32_t'ye const işaretçi | Sabit adresteki bir register: işaretçi değişmez, gösterdiği değer değişir |

[Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'den beri kullandığımız makronun anlamı artık tam olarak okunabilir:

```c
#define GPIOD_ODR   (*(volatile uint32_t *)0x40020C14u)
```

| Parça | Anlamı |
|---|---|
| `0x40020C14u` | Register'ın adresi, işaretsiz bir tamsayı |
| `(volatile uint32_t *)` | Bu sayıyı "volatile uint32_t'ye işaretçi" tipine çevir |
| `*( ... )` | O adresteki değeri al: okunabilir ve yazılabilir bir nesne ([Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri)) |

### <a name="c6-volatile-atomiklik-sağlamaz"></a>`volatile` atomiklik sağlamaz

[5.6](#c5-56-okudeğiştiryaz-atomik-değildir)'da gördüğümüz yarış durumu `volatile` ile düzelmez. `volatile`'ın garantisi şudur: her erişim <b>yapılır</b> ve kaynak koddaki sıradadır. Ama `g_counter++` yine üç komuttur (oku, artır, yaz) ve arasına kesme girebilir:

```c
static volatile uint32_t g_counter;

void TIM2_IRQHandler(void) { g_counter++; }   /* kesme */
void main_loop(void)       { g_counter++; }   /* ana kod: oku-artır-yaz, kesilebilir */
```

Ana kod `g_counter`'ı okuduktan sonra kesme gelir ve onu artırırsa, ana kod eski değerin bir fazlasını yazar; kesmenin artırması kaybolur. Çözüm: kritik bölge (kesmeleri kısa süre kapatmak), `LDREX/STREX` ile atomik işlem, C11 `_Atomic` ([6.8](#c6-68-kısaca-register-restrict-inline-_atomic)) veya tasarımı "her değişkene tek bir yer yazar" kuralıyla yapmak.

Daha da sinsi bir durum: 32 bitlik işlemcide 64 bitlik bir değişkeni okumak <b>tek bir işlem değildir</b>. Bu durum [Lab 5.4](#c6-613-uygulamalı-lab-ve-kodlama-soruları)'te gerçek derleyici çıktısıyla inceleniyor.

### <a name="c6-volatile-sıralamayı-da-tam-garanti-etmez"></a>`volatile` sıralamayı da tam garanti etmez

`volatile` erişimler kendi aralarında yeniden sıralanmaz. Ama derleyici <b>volatile olmayan</b> erişimleri volatile olanların önüne veya arkasına taşıyabilir. Tipik hata, bir DMA tamponunu doldurup DMA'yı başlatan koddur:

```c
uint8_t buf[64];                     /* volatile değil */
fill(buf);                           /* tampona yaz */
DMA_S0CR |= DMA_SxCR_EN;             /* volatile: DMA'yı başlat */
```

Derleyici `buf`'a yazmaları `EN` bitinin yazılmasından sonraya taşıyabilir (veya bir kısmını register'da bekletebilir); DMA eksik veriyi gönderir. Çözüm bir <b>bellek bariyeri</b>dir: derleyici için `__asm__ volatile("" ::: "memory")`, işlemci ve bus için `DMB`/`DSB` komutları (CMSIS'te `__DMB()`, `__DSB()`). Ayrıntısı Bölüm 16 ve 28'de.

> [!IMPORTANT]
> Mülakat cümlesi: <b>"`volatile` görünürlük (visibility) sağlar, atomiklik (atomicity) ve sıralama (ordering) sağlamaz."</b> Derleyiciye "bu değişkeni önbelleğe alma, her erişimi yap" der; eşzamanlı erişimi güvenli hale getirmez.

### <a name="c6-her-şeyi-volatile-yapmak-çözüm-değildir"></a>Her şeyi `volatile` yapmak çözüm değildir

`volatile`, derleyicinin optimizasyonlarını o değişken için kapatır; gereksiz yere kullanmak kodu yavaşlatır ve büyütür. Mini projede `volatile`'lı program 308, `volatile`'sız program 264 byte çıkacak. Bir kural olarak: `volatile`'ı sadece derleyicinin bilmediği bir değiştiricisi olan nesnelere koy, kesme ile paylaşılan değişkeni ise fonksiyon içinde yerel bir kopyaya alıp onunla çalış ([Lab 5.3](#c6-613-uygulamalı-lab-ve-kodlama-soruları)).

---

## <a name="c6-64-const-salt-okunur"></a>6.4 `const`: Salt Okunur

`const` "bu nesneyi değiştirmeyeceğim" sözüdür. İki faydası vardır: derleyici yanlışlıkla değiştirme girişimini derleme anında yakalar ve statik ömürlü `const` nesneler <b>Flash'a</b> yerleştirilir.

### <a name="c6-flasha-yerleşim"></a>Flash'a yerleşim

```c
const uint8_t crc_table[256] = { ... };   /* .rodata, Flash, 0 byte RAM          */
uint8_t       crc_table[256] = { ... };   /* .data, 256 byte Flash + 256 byte RAM */
```

Konfigürasyon tabloları, font bitmap'leri, sinüs tabloları, metinler... hepsi `const` olmalı. [6.1](#c6-61-bir-değişken-bellekte-nerede-yaşar)'deki `nm` çıktısında `crc_table`'ın `0x0800 0104` adresinde, Flash'ta olduğunu gördük.

> [!WARNING]
> `const` bir nesneyi işaretçi dönüşümüyle (`*(uint8_t *)&crc_table[0] = 5;`) değiştirmeye çalışmak tanımsız davranıştır ([6.2](#c6-62-volatile-derleyiciye-bu-değer-senin-bilmediğin-yollarla-değişir-demek)'deki alıntıda ①). Bilgisayarda bu genellikle "segmentation fault" ile biter; Cortex-M4'te Flash'a sıradan bir `STR` komutuyla yazmak sessizce etkisiz kalır veya bir BusFault üretir (Bölüm 29). Aynı durum metin sabitleri için de geçerlidir: `char *s = "abc"; s[0] = 'x';` tanımsızdır; `const char *s` yaz.

### <a name="c6-const-ile-işaretçiler"></a>`const` ile işaretçiler

[6.3](#c6-63-volatile-ne-zaman-kullanılır-neyi-çözmez)'teki sağdan sola okuma kuralı `const` için de geçerli:

| Bildirim | Okuma | İşaretçiyi değiştirebilir miyim? | Gösterilen değeri değiştirebilir miyim? |
|---|---|---|---|
| `const uint32_t *p` | const uint32_t'ye işaretçi | Evet | Hayır |
| `uint32_t const *p` | (aynısı) | Evet | Hayır |
| `uint32_t *const p` | uint32_t'ye const işaretçi | Hayır | Evet |
| `const uint32_t *const p` | const uint32_t'ye const işaretçi | Hayır | Hayır |

En sık kullanılan biçim fonksiyon parametrelerindedir: `void uart_send(const uint8_t *data, size_t len);` imzası, fonksiyonun tamponu değiştirmeyeceğini hem okura hem derleyiciye söyler. Bu yüzden `const` bir dizi de güvenle verilebilir. Buna <b>const-correctness</b> denir ve iyi bir sürücü API'sinin işaretidir.

Hangi satırın derlenmeyeceğini [Lab 5.2](#c6-613-uygulamalı-lab-ve-kodlama-soruları)'de derleyicinin hata mesajlarıyla göreceksin.

### <a name="c6-const-volatile-çelişki-değil"></a>`const volatile`: Çelişki değil

İkisi bir arada kullanılabilir mi? Evet; anlamları farklı eksenlerdedir:

- `const`: <b>Benim kodum</b> bu nesneyi değiştirmeyecek.
- `volatile`: <b>Başka biri</b> (donanım) bu nesneyi değiştirebilir.

Salt okunur bir donanım register'ı tam olarak budur. Örneğin `USART_SR`'nin `TXE` biti `r` (salt okunur) erişim tipindedir ([3.5](#c3-35-register-açıklamasını-okumak)), ama değeri donanım tarafından sürekli değişir:

```c
volatile const uint32_t *const USART2_SR = (volatile const uint32_t *)0x40004400u;

while ((*USART2_SR & (1u << 7)) == 0u) { }   /* TXE'yi bekle: her turda okunur */
*USART2_SR = 0;                              /* derleme hatası: salt okunur */
```

[6.2](#c6-62-volatile-derleyiciye-bu-değer-senin-bilmediğin-yollarla-değişir-demek)'teki C11 örneği de aynı fikirdir: `extern const volatile int real_time_clock;`. CMSIS başlıkları bunun için `__I` (`volatile const`), `__O` (`volatile`, sadece yazılır), `__IO` (`volatile`) makrolarını tanımlar; [Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)'de kendi başlığımızda kullanacağız.

### <a name="c6-const-cde-sabit-ifade-değildir"></a>`const` C'de "sabit ifade" değildir

C'de (C++'ın aksine) `const int N = 10;` bir <b>derleme anı sabiti</b> sayılmaz: statik ömürlü bir dizinin boyutu, `case` etiketi veya bit-field genişliği olarak kullanılamaz. Bunlar için `#define`, `enum` veya C23'teki `constexpr` kullanılır:

| Yöntem | Tip denetimi | Hata ayıklayıcıda görünür mü? | Dizi boyutu olabilir mi? | Bellek |
|---|---|---|---|---|
| `#define N 10` | Yok (metin değiştirme) | Hayır | Evet | Yok |
| `enum { N = 10 };` | `int` | Evet | Evet | Yok |
| `static const int N = 10;` | Var | Evet | Hayır (C'de) | Optimizasyonla genellikle yok |

---

## <a name="c6-65-static-üç-farklı-anlam"></a>6.5 `static`: Üç Farklı Anlam

`static` C'nin en çok anlam yüklenmiş anahtar kelimesidir. Nerede kullanıldığına göre üç farklı iş yapar:

| Nerede? | Anlamı | Ne değişir? |
|---|---|---|
| <b>Fonksiyon içindeki değişken</b> | Statik saklama süresi | Değişken stack'te değil `.data`/`.bss`'te yaşar; değeri çağrılar arasında korunur; <b>ilk değeri programın başında bir kez</b> verilir |
| <b>Dosya kapsamındaki değişken</b> | İç bağlantı (internal linkage) | Değişken sadece bu `.c` dosyasından görülebilir; başka dosyalardaki aynı adlı değişkenlerle çakışmaz |
| <b>Fonksiyon</b> | İç bağlantı | Fonksiyon sadece bu dosyadan çağrılabilir |

### <a name="c6-fonksiyon-içi-static"></a>Fonksiyon içi `static`

```c
uint32_t next_id(void)
{
    static uint32_t id;       /* programın başında 0, sonra her çağrıda korunur */
    uint32_t step = 1;        /* her çağrıda yeniden 1 */
    id += step;
    return id;
}
```

`static uint32_t id = 0;` satırı fonksiyon her çağrıldığında çalışmaz: `id` programın başında startup tarafından ilklendirilir ([6.1](#c6-61-bir-değişken-bellekte-nerede-yaşar)'de `.bss`'te `id.0` olarak görmüştük). Fonksiyon içi `static` değişkenler, durumunu hatırlaması gereken fonksiyonlar için kullanılır: bir debounce sayacı, bir durum makinesinin durumu, ilk çağrıyı algılayan bir bayrak.

> [!WARNING]
> Fonksiyon içi `static` değişken kullanan bir fonksiyon <b>yeniden girilebilir (reentrant) değildir</b>: Hem ana koddan hem bir kesmeden (veya iki RTOS görevinden) çağrılırsa ikisi aynı değişkeni paylaşır ve birbirinin durumunu bozar. Bölüm 33'te bu konuya geri döneceğiz.

### <a name="c6-dosya-kapsamında-static-kapsülleme"></a>Dosya kapsamında `static`: Kapsülleme

C'de sınıf veya `private` yoktur; bir modülün iç durumunu gizlemenin yolu `static`'tir. Bir sürücünün bütün iç değişkenleri ve yardımcı fonksiyonları `static` olmalı, dışarıya sadece başlık dosyasındaki arayüz açılmalıdır. Bu kuralın üç faydası var:

1. <b>Ad çakışması olmaz:</b> `uart.c` ve `spi.c` dosyalarında ikisi de `static uint8_t s_buffer[64];` tanımlayabilir.
2. <b>Değişikliği kim yapıyor?</b> sorusunun cevabı tek dosyadadır; hata ayıklama kolaylaşır.
3. <b>Derleyici daha iyi optimize eder:</b> [6.1](#c6-61-bir-değişken-bellekte-nerede-yaşar)'deki `file_local` gibi hiç değişmeyen `static` değişkenler sabitlere dönüşür, tek yerden çağrılan `static` fonksiyonlar çağıranın içine gömülür (inline).

Bu kitabın kod stili (BARR-C ile uyumlu): dosyaya özel değişkenler `s_` önekiyle (`s_peak`), global değişkenler `g_` önekiyle (`g_event_count`) adlandırılır; global değişkenlerden mümkün olduğunca kaçınılır.

---

## <a name="c6-66-extern-ve-bağlantı-birden-fazla-dosyada-çalışmak"></a>6.6 `extern` ve Bağlantı: Birden Fazla Dosyada Çalışmak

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

### <a name="c6-linkerın-gözünden"></a>Linker'ın gözünden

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

### <a name="c6-extern-fonksiyonlarda"></a>`extern` fonksiyonlarda

Fonksiyonlar varsayılan olarak dış bağlantılıdır; `extern void f(void);` ile `void f(void);` aynı şeydir. Fonksiyon bildirimlerinde `extern` yazmak gereksizdir ama bazı kod standartları okunurluk için ister.

---

## <a name="c6-67-kapsam-ömür-ve-bağlantı"></a>6.7 Kapsam, Ömür ve Bağlantı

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

## <a name="c6-68-kısaca-register-restrict-inline-_atomic"></a>6.8 Kısaca: `register`, `restrict`, `inline`, `_Atomic`

| Anahtar kelime | Anlamı | Gömülüde |
|---|---|---|
| `register` | "Bu değişkeni register'da tut" önerisi; adresi alınamaz | Modern derleyiciler yok sayar; kullanma (C++17'de kaldırıldı) |
| `restrict` (C99) | Bu işaretçinin gösterdiği belleğe başka bir işaretçiden erişilmeyecek sözü | DSP ve `memcpy` gibi fonksiyonlarda derleyicinin daha agresif optimize etmesini sağlar. Söz tutulmazsa tanımsız davranış. `memcpy`'nin parametreleri `restrict`'tir; çakışan bölgeler için `memmove` gerekir ([Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri)). |
| `inline` (C99) | Fonksiyonun çağrı yerine gömülmesi önerisi | Başlıklarda `static inline` olarak kullanılır; makrolara tip denetimli alternatif ([Bölüm 10](#c10-bölüm-10--önişlemci-makrolar-ve-inline-fonksiyonlar)) |
| `_Atomic` (C11) | Atomik nesne: işlemleri kesintisiz yapılır | Cortex-M3/M4'te 32 bitlik işlemler `LDREX/STREX` ile yapılır; 64 bit ve Cortex-M0'da kütüphane çağrısı gerekir. `<stdatomic.h>`. Bölüm 32. |

---

## <a name="c6-69-özet"></a>6.9 Özet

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

## <a name="c6-610-karşılaşılabilecek-problemler"></a>6.10 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Debug (`-O0`) derlemede çalışan program release (`-O2`) derlemede donuyor | ISR veya donanımın değiştirdiği değişken `volatile` değil | Paylaşılan değişkenleri `volatile` yap; register erişimlerinde `volatile` işaretçi kullan |
| Bekleme (`delay`) fonksiyonu hiç beklemiyor | Boş döngü optimizasyonla silindi | Sayaç `volatile` veya doğru araç: SysTick/timer |
| Bir kilit açma veya komut dizisi çalışmıyor | Art arda yazmaların ilki silindi (register `volatile` değil) | Register'a `volatile` ile eriş |
| Sayaç ara sıra bir değer kaybediyor | `volatile` değişkende oku-değiştir-yaz yarışı | Kritik bölge, tek yazar veya `_Atomic` |
| 64 bitlik zaman damgası ara sıra büyük sıçrama yapıyor | 32 bitlik çekirdekte 64 bitlik okuma iki parça | Tekrar okuma veya kritik bölge ([Lab 5.4](#c6-613-uygulamalı-lab-ve-kodlama-soruları)) |
| Global değişken açılışta rastgele değerli | Startup `.data`'yı kopyalamıyor veya `.bss`'i sıfırlamıyor | Startup kodunu kontrol et (Bölüm 13) |
| RAM yetmiyor, `.data` büyük | Değişmeyen tablolar `const` değil | Tabloları `const` yap: `.rodata`'ya geçer |
| `multiple definition of 'x'` | Başlıkta değişken tanımı | Başlıkta `extern`, tanım tek `.c`'de |
| `undefined reference to 'x'` | Tanım yok, `static` değişkene erişim veya `.c` dosyası derlemeye eklenmemiş | Tanımı ve bağlantıyı kontrol et; Makefile'daki kaynak listesini kontrol et |
| Eski proje yeni GCC'de link hatası veriyor | GCC 10+ varsayılan `-fno-common` | Başlıklardaki tanımları `extern` bildirime çevir |

---

## <a name="c6-611-mini-proje"></a>6.11 Mini Proje

### <a name="c6-gereksinim"></a>Gereksinim

SysTick kesmesi her 1 ms'de bir sayacı artırsın. Ana döngü bu sayaca bakarak yarım saniyede bir yeşil ve kırmızı LED'i dönüşümlü yaksın. Aynı programı sayaç `volatile` olmadan da derle ve farkı hem kartta hem derleyici çıktısında göster.

### <a name="c6-belgeden-systick"></a>Belgeden: SysTick

SysTick, Cortex-M çekirdeğinin içindeki 24 bitlik, aşağı sayan bir zamanlayıcıdır; register'ları çekirdek çevre birimi olduğu için PM0214'dadır ([3.8](#c3-38-programming-manual-çekirdek-çevre-birimleri)). Ayrıntısı Bölüm 19'da; burada sadece üç register yeterli:

![PM0214 STK_CTRL: CLKSOURCE, TICKINT ve ENABLE bitleri işaretli](../images/keywords/pm_stk_ctrl.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.5.1 "SysTick control and status register (STK_CTRL)", s. 247</sub>

① `CTRL`'nin üç biti: `CLKSOURCE` = 1 işlemci saati (AHB), `TICKINT` = 1 sıfıra ulaşınca kesme üret, `ENABLE` = 1 sayacı başlat.

![PM0214 STK_LOAD: RELOAD alanı ve N çevrimlik periyot için RELOAD = N − 1 kuralı vurgulu](../images/keywords/pm_stk_load.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.5.2 "SysTick reload value register (STK_LOAD)", s. 248</sub>

N saat çevriminde bir kesme için `RELOAD = N − 1`. Reset sonrası işlemci 16 MHz HSI ile çalıştığı için 1 ms = 16 000 çevrim, `RELOAD = 15 999`.

Kesme fonksiyonunun adı `SysTick_Handler`'dır; startup kodundaki vektör tablosunun 15. girişi bu adı gösterir. Startup'ta bu ad `weak` olarak `Default_Handler`'a bağlı; bizim yazdığımız aynı adlı fonksiyon onun yerini alır ([Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup) ve [Bölüm 10](#c10-bölüm-10--önişlemci-makrolar-ve-inline-fonksiyonlar)).

### <a name="c6-kod"></a>Kod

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
- LED'ler `BSRR` ile sürülüyor ([5.6](#c5-56-okudeğiştiryaz-atomik-değildir)); oku-değiştir-yaz yok.
- `(g_ticks - start) < ms` karşılaştırması, sayaç 2<sup>32</sup>'de sarsa bile doğru çalışır; çünkü işaretsiz çıkarma modülo 2<sup>32</sup>'dir ([Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim), 3.3). Bölüm 18'de ayrıntısıyla.
- `g_ticks` 32 bit olduğu için Cortex-M4'te tek `LDR` ile okunur; okuma atomiktir.

### <a name="c6-derleme-ve-karşılaştırma"></a>Derleme ve karşılaştırma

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

### <a name="c6-kartta-test"></a>Kartta test

```bash
make flash P=blink_ok
make flash P=blink_bug
```

- `blink_ok`: Yeşil ve kırmızı LED yarım saniyede bir yer değiştirir.
- `blink_bug`: <b>Yeşil LED yanar ve öyle kalır.</b> Program ilk `wait_ms(500)` çağrısında takılır.

İlginç olan şu: `blink_bug` takılıyken SysTick kesmesi <b>çalışmaya devam eder</b>. GDB ile bağlanıp (`make debug` benzeri bir hedefle veya Bölüm 35'teki yöntemle) `print g_ticks` komutunu birkaç saniye arayla çalıştırırsan değerin arttığını görürsün. Sayaç artıyor, ama ana kod ona bakmıyor. Bu deney "`volatile`'ı unuttum" hatasının kartta nasıl göründüğünü bir kez görmen için tasarlandı: belirti genellikle "program donuyor" veya "bir yerde takılıyor"dur ve kesme fonksiyonu kusursuz çalışıyormuş gibi görünür.

<b>Genişletme:</b> `g_ticks`'i `volatile` bırak ama `wait_ms`'te `g_ticks`'i yerel bir değişkene <b>bir kez</b> kopyalayıp döngüde o kopyayı karşılaştır. Ne olur? Neden?

---

## <a name="c6-612-teorik-değerlendirme-soruları"></a>6.12 Teorik Değerlendirme Soruları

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

### <a name="c6-cevap-anahtarı"></a>Cevap Anahtarı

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

## <a name="c6-613-uygulamalı-lab-ve-kodlama-soruları"></a>6.13 Uygulamalı Lab ve Kodlama Soruları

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

<b>Lab 5.5 — Başlık dosyasını düzelt.</b> [`linkage/bad/`](../code/06_keywords/linkage/bad/) klasöründeki proje "multiple definition of 'g_mode'" hatası veriyor ([6.6](#c6-66-extern-ve-bağlantı-birden-fazla-dosyada-çalışmak)). Hatayı düzelt; `g_mode`'u sadece `uart.c` değiştirebilsin, `main.c` sadece okuyabilsin.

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

## <a name="c6-614-mülakat-soruları-ve-cevapları"></a>6.14 Mülakat Soruları ve Cevapları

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

<b>İdeal cevap:</b> `*ptr` volatile olduğu için iki ayrı okuma yapılır; arada değer değişirse sonuç iki farklı sayının çarpımı olur, kare değil. Değer bir kez yerel değişkene okunmalı: `int v = *ptr; return v * v;`. Ayrıca `int` çarpımı taşabilir; gerçek bir sürücüde dönüş tipi `long long` veya `uint32_t` değer için `uint64_t` olmalıdır ([Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)).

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

<b>İdeal cevap:</b> (1) Eksik `volatile`: ISR veya donanımın değiştirdiği bir değişken ya da register. (2) Tanımsız davranış: işaretli taşma, ilklendirilmemiş yerel değişken, dizi sınırı dışına yazma, strict aliasing ihlali; optimizasyon bunları farklı sonuçlara dönüştürür ([Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)). (3) Zamanlama: optimize kod daha hızlı çalıştığı için bir çevre birimine çok erken erişiliyor (ör. saat açma gecikmesi, [3.9](#c3-39-errata-okumak)) veya boş bekleme döngüleri silinmiş. (4) Stack kullanımının değişmesi ve taşma. Teşhis için: `-Wall -Wextra`, UBSan (bilgisayarda), `-O2 -g` ile GDB, sorunlu fonksiyonu `-O0` ile derleyip daraltmak.

---

## <a name="c6-615-kaynakça"></a>6.15 Kaynakça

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


<div class="page-break"></div>

# <a name="c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri"></a>Bölüm 7 — İşaretçiler ve Fonksiyon İşaretçileri

> <b>Bu bölümde:</b>
> - Adres, işaretçi, `*` ve `&` kavramlarını bellek şemasıyla öğrenecek, işaretçi aritmetiğinin neden tip boyutuna göre ilerlediğini C standardından okuyacaksın.
> - Dizi ile işaretçinin ilişkisini, bir dizinin fonksiyona geçerken neden işaretçiye dönüştüğünü ve bunun `sizeof` tuzağını göreceksin.
> - Mülakatların bir numaralı canlı kodlama sorularını (`strlen`, `strcpy`, `memcpy`, `memset`, `memmove`) yazacak, derleyicinin kendi `memset`'ini nasıl sonsuz özyinelemeye çevirdiğini gerçek Cortex-M4 koduyla göreceksin.
> - `const` işaretçi kombinasyonlarını, işaretçinin işaretçisini ve `void *` ile genel fonksiyonları öğreneceksin.
> - Reference manual'dan bir register adresini okuyup işaretçiyle eriştiğin kodu yazacak, adrese ofset eklerken yapılan klasik hatayı assembly'de yakalayacaksın.
> - Fonksiyon işaretçileriyle callback, atlama tablosu ve durum makinesi kuracak; vektör tablosunun aslında bir fonksiyon işaretçisi dizisi olduğunu göreceksin.
> - NULL, sarkan, başıboş ve hizasız işaretçileri; strict aliasing kuralını ve STM32F4'te NULL'a erişmenin neden hata vermediğini öğreneceksin.
> - Fonksiyon işaretçisi tablosuyla çalışan, bilgisayarda ve kartta aynı kodla derlenen bir komut yorumlayıcı yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim) — tip boyutları ve endianness, [Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek) — `volatile`, `const` ve bellek bölümleri.

---

## <a name="c7-71-adres-i̇şaretçi--ve-"></a>7.1 Adres, İşaretçi, `*` ve `&`

Bellek, her byte'ının bir numarası (<b>adresi</b>) olan uzun bir dizidir. STM32F407'de SRAM `0x2000 0000`'dan, Flash `0x0800 0000`'dan başlar; çevre birimlerinin register'ları da `0x4000 0000` civarında birer adrestir ([3.6](#c3-36-register-haritası-ve-adres-hesabı)). <b>İşaretçi</b> (pointer), değeri bir adres olan değişkendir.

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

İki operatör var ve birbirinin tersidir:

| İfade | Okunuşu | Değeri (yukarıdaki örnekte) |
|---|---|---|
| `&x` | x'in adresi | `0x2000 0100` |
| `p` | p'nin değeri | `0x2000 0100` |
| `*p` | p'nin gösterdiği nesne | `10`; `*p = 20` yazınca `x` 20 olur |
| `&p` | p'nin kendi adresi | `0x2000 0104` |

`*` iki farklı yerde görünür: bildirimde (`int *p`) "p bir işaretçidir" demektir, ifadede (`*p = 20`) "p'nin gösterdiği yere eriş" demektir. Bildirimi şöyle okumak kolaylaştırır: "`*p` bir `int`'tir".

C'de fonksiyon argümanları <b>her zaman değerle</b> (by value) geçer. Bir fonksiyonun çağıranın değişkenini değiştirebilmesinin tek yolu, o değişkenin adresini almasıdır:

```c
static void set_to_42(int *p)
{
    *p = 42;                 /* p'nin gösterdiği yere yaz */
}

set_to_42(&x);               /* x artık 42 */
```

[`basics.c`](../code/07_pointers/basics.c) bunları ve sonraki başlıkların konularını sırayla deniyor. Adresler her çalıştırmada ve her platformda farklı olduğundan program adreslerin kendisini değil, <b>farklarını</b> yazdırıyor:

![basics programının çıktısı: işaretçiyle değer değiştirme, p + 1'in tipe göre kaç byte ilerlediği, dizi ve işaretçi eşdeğerliği ve *p++ ile (*p)++ farkı](../images/pointers/01_basics.png)

```bash
cd ~/Embedded_System/code/07_pointers
make basics
./basics
```

### <a name="c7-i̇şaretçinin-boyutu"></a>İşaretçinin boyutu

Bir işaretçi, gösterdiği tip ne olursa olsun bir adres tutar; boyutu da adres genişliğidir. Cortex-M4 32 bitlik bir işlemcidir: `char *`, `uint32_t *`, `double *`, bir yapıya veya fonksiyona işaretçi, hepsi <b>4 byte</b>'tır (`__SIZEOF_POINTER__ = 4`, [4.5](#c4-45-cnin-tamsayı-tipleri-ve-boyutları)). Bilgisayardaki 64 bitlik programda 8 byte'tır; yukarıdaki çıktıda `sizeof(q) = 8` bu yüzden. Bir işaretçiyi tamsayı olarak saklamak gerekiyorsa `uint32_t` değil `uintptr_t` kullan: her platformda işaretçiye yetecek genişliktedir.

> [!NOTE]
> Terminal görüntülerindeki host programları gerçekten derlenip çalıştırıldı. Görüntüdeki `sizeof(q) = 8` 64 bitlik bilgisayara aittir; aynı kod kartta 4 verir. Kitap boyunca platforma bağlı bir değer görürsen yanında ARM'daki karşılığı da yazılıdır.

---

## <a name="c7-72-adres-aritmetiği-ve-diziler"></a>7.2 Adres Aritmetiği ve Diziler

Bir işaretçiye 1 eklemek adresi 1 byte değil, <b>gösterilen tipin boyutu kadar</b> ilerletir. `basics` çıktısının ikinci kısmı bunu gösteriyor: `char *` 1, `uint16_t *` 2, `uint32_t *` 4, `double *` 8, 8 byte'lık bir yapıya işaretçi 8 byte ilerliyor. Yani `p + n` adresi şudur:

```text
(char *)p + n * sizeof(*p)
```

Kural C standardında şöyle yazılı:

![C11 6.5.6 paragraf 8-9: işaretçiye tamsayı eklemek, dizinin bir ötesi ve ptrdiff_t](../images/pointers/c11_pointer_arith.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.5.6 paragraf 8–9, s. 93</sub>

① `P` dizinin i. elemanını gösteriyorsa `P + N` i+n. elemanı, `P - N` i−n. elemanı gösterir. Birim byte değil, <b>eleman</b>dır.

② Dizinin son elemanından <b>bir sonrası</b>nı gösteren işaretçi geçerlidir (döngü sınırı olarak karşılaştırmak için), ama `*` ile okunamaz. Dizinin dışına daha fazla çıkmak tanımsız davranıştır; adres sadece hesaplansa bile.

③ İki işaretçinin farkı, aradaki <b>eleman sayısıdır</b> ve tipi `ptrdiff_t`'dir (işaretli). `basics`'teki `end - q = 5 eleman = 20 byte` satırı bunu gösteriyor. İki işaretçi aynı dizinin içini göstermiyorsa farkları tanımsızdır.

### <a name="c7-dizinin-adı-bir-işaretçiye-dönüşür"></a>Dizinin adı bir işaretçiye dönüşür

Bir dizinin adı, neredeyse her ifadede dizinin <b>ilk elemanının adresine</b> dönüşür. Köşeli parantez de aslında işaretçi aritmetiğinin kısaltmasıdır:

![C11 6.3.2.1 paragraf 3 (dizi ifadesinin işaretçiye dönüşmesi) ve 6.5.2.1 paragraf 2 (E1[E2], *((E1)+(E2)) ile özdeştir)](../images/pointers/c11_arrays.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.3.2.1 paragraf 3, s. 54 ve §6.5.2.1 paragraf 2, s. 80</sub>

① `sizeof`, `&` ve dizi ilklendiren metin sabiti dışında, "T dizisi" tipindeki her ifade "T'ye işaretçi"ye çevrilir ve ilk elemanı gösterir. Buna dizinin <b>bozunması</b> (array decay) denir.

② `E1[E2]`, `*((E1) + (E2))` ile <b>özdeştir</b>. Bu yüzden `a[2]`, `*(a + 2)`, `q[2]` ve `*(q + 2)` aynı şeydir. Toplama değişmeli olduğu için `2[a]` da geçerlidir (çıktıda görüyorsun); bunu kodda değil, sadece mülakatta kullan.

Dizi ile işaretçi aynı şey <b>değildir</b>. Farkları:

| | `int a[5];` | `int *q = a;` |
|---|---|---|
| Bellekte ne var? | 5 tane `int` (20 byte) | Bir adres (ARM'da 4 byte) |
| `sizeof` | 20 | 4 (bilgisayarda 8) |
| Atanabilir mi? | Hayır: `a = q;` derlenmez | Evet: `q = &a[2];` |
| `&` sonucu | `&a`: "5 int'lik diziye işaretçi" (`int (*)[5]`) | `&q`: "int işaretçisine işaretçi" (`int **`) |

Eleman sayısını bulmanın klasik yolu `sizeof(a) / sizeof(a[0])`'dır. Bu sadece dizinin <b>kendisi</b> görünürken çalışır.

### <a name="c7-fonksiyon-parametresindeki-dizi"></a>Fonksiyon parametresindeki dizi

Bir fonksiyon parametresini dizi gibi yazsan da derleyici onu işaretçi olarak okur. `void print_size(int arr[10])` aslında `void print_size(int *arr)`'dır; `10` hiçbir şey ifade etmez:

![decay programı: GCC sizeof on array function parameter uyarısı veriyor; main içinde sizeof 40, fonksiyon içinde 8](../images/pointers/02_decay.png)

```bash
make decay
./decay
```

GCC bunu `-Wall` ile yakalıyor. Fonksiyon içindeki `sizeof(arr)` işaretçinin boyutudur: kartta 4, bilgisayarda 8. Bu yüzden C'de dizi alan her fonksiyon <b>uzunluğu ayrı bir parametre</b> olarak alır: `memcpy(dst, src, n)`, `sum(const int *arr, size_t n)`. Gömülü kodda en sık görülen taşma hatalarından biri, uzunluk yerine `sizeof(parametre)` kullanmaktır ([Lab 6.5](#c7-714-uygulamalı-lab-ve-kodlama-soruları)).

### <a name="c7-p-p-ve-p"></a>`*p++`, `(*p)++` ve `*++p`

Bu ifadeler sürücü kodunda (tampon doldururken, metin işlerken) sürekli geçer. Son ek `++`, `*`'dan önce bağlanır ama değeri <b>artırmadan önceki</b> değerdir:

| İfade | Ne yapar? | `basics` çıktısında |
|---|---|---|
| `v = *p++` | `*p`'yi oku, sonra `p`'yi ilerlet | `v = 10`, `q` artık `a[1]`'de |
| `(*p)++` | Gösterilen değeri artır, `p` yerinde | `a[1]` 20'den 21'e |
| `v = *++p` | Önce `p`'yi ilerlet, sonra oku | `v = 30`, `q` artık `a[2]`'de |
| `++*p` | Gösterilen değeri artır, yeni değeri ver | ([Lab 6.1](#c7-714-uygulamalı-lab-ve-kodlama-soruları)) |

---

## <a name="c7-73-dizgiler-ve-kendi-string-fonksiyonlarımız"></a>7.3 Dizgiler ve Kendi String Fonksiyonlarımız

C'de metin (string), sonu `'\0'` (değeri 0 olan byte) ile işaretlenmiş bir `char` dizisidir. `"LED"` metni bellekte 4 byte kaplar: `'L' 'E' 'D' '\0'`. Uzunluk bilgisi hiçbir yerde saklanmaz; onu bulmanın tek yolu `'\0'`'a kadar saymaktır.

İki bildirim çok benzer görünür ama bellekte bambaşkadır ([6.4](#c6-64-const-salt-okunur)):

```c
char        buf[] = "LED";   /* 4 byte'lık dizi: RAM'de, değiştirilebilir */
const char *msg   = "LED";   /* işaretçi: metin .rodata'da (Flash), DEĞİŞTİRİLEMEZ */
```

`msg[0] = 'l';` C'de tanımsız davranıştır. Kartta metin Flash'ta olduğu için yazma hiçbir şey yapmaz (veya Flash denetleyicisi bir hata bayrağı kurar). Bilgisayarda metin salt okunur sayfadadır ve program çöker. C, tarihi sebeplerle metin sabitlerini `const char` değil `char` dizisi sayar; bu yüzden `char *msg = "LED";` uyarısız derlenir. `-Wwrite-strings` bayrağı bu boşluğu kapatır ([Lab 6.5](#c7-714-uygulamalı-lab-ve-kodlama-soruları)).

### <a name="c7-beş-fonksiyon"></a>Beş fonksiyon

Mülakatlarda en sık istenen canlı kodlama soruları bunlardır. [`mystring.c`](../code/07_pointers/mystring.c)'deki çözümler (kütüphanedekilerle karışmasın diye `my_` önekli):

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
        /* atama, karşılaştırma ve ilerleme tek satırda */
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

Dikkat edilecekler (mülakatçı bunları sorar):

- Okunan taraf `const`: fonksiyonun kaynağı değiştirmeyeceğinin sözü. `strcpy` ve `memcpy` hedef işaretçiyi döndürür; bu, `strcpy(a, b)`'yi başka bir ifadenin içinde kullanmaya izin verir.
- `strcpy` hedefin yeterince büyük olduğunu <b>kontrol etmez</b>. Gömülü kodda tampon taşmasının bir numaralı sebebidir. Standart `strncpy` ise kaynak uzunsa hedefi `'\0'` ile <b>bitirmez</b>; o da güvenli değildir. `mystring.c`'deki `my_strlcpy` (BSD `strlcpy`'nin karşılığı) en fazla `size - 1` karakter kopyalar ve sonucu her zaman `'\0'` ile bitirir.
- `memcpy` ve `memset`, `void *` alır: her tipe çalışırlar. İçeride byte'lara erişmek için `uint8_t *`'a çevrilir ([7.6](#c7-76-void--ve-genel-fonksiyonlar)).
- `memset`'in değer parametresi `int`'tir ama her byte'a `(uint8_t)c` yazılır. `memset(arr, 1, sizeof arr)` bir `int` dizisinin elemanlarını 1 değil, `0x01010101` yapar.

### <a name="c7-çakışan-bölgeler-memcpy-ve-memmove"></a>Çakışan bölgeler: `memcpy` ve `memmove`

![C11 7.24.2.1 memcpy (bölgeler çakışırsa tanımsız) ve 7.24.2.2 memmove (geçici diziye kopyalanmış gibi)](../images/pointers/c11_memcpy_memmove.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §7.24.2.1–7.24.2.2, s. 362–363</sub>

① `memcpy`'de kaynak ve hedef çakışırsa davranış tanımsızdır. ② `memmove` ise "n karakter önce geçici bir diziye, oradan hedefe kopyalanmış gibi" çalışır: çakışma olsa da sonuç doğrudur.

Geçici dizi gerekmez; kopyalama yönünü seçmek yeter. Hedef kaynaktan <b>önde</b> ise baştan sona, <b>arkada</b> ise sondan başa kopyalanır:

```c
void *my_memmove(void *dst, const void *src, size_t n)
{
    uint8_t *d = dst;
    const uint8_t *s = src;
    if (d == s || n == 0) {
        return dst;
    }
    if (d < s) {                      /* hedef önde: baştan sona güvenli */
        while (n--) {
            *d++ = *s++;
        }
    } else {                          /* hedef arkada: sondan başa */
        d += n;
        s += n;
        while (n--) {
            *--d = *--s;
        }
    }
    return dst;
}
```

Fark çıktıda açıkça görünüyor. `"123456789"` metnini 2 byte sağa kaydırıyoruz:

![mystring programı: my_memmove doğru sonuç verirken aynı kaydırmayı my_memcpy ile yapmak metni bozuyor; bütün testler OK](../images/pointers/03_mystring.png)

```bash
make mystring
./mystring
```

`my_memcpy` baştan sona kopyaladığı için `'1'`'i 3. byte'a yazdığında, 3. byte'taki `'3'`'ü okumadan ezmiş olur; sonra o `'1'`'i tekrar kopyalar ve desen `"1212..."` diye tekrarlanır. Ring buffer'da veriyi kaydırmak, bir protokol paketinin başlığını atmak gibi işler tam bu durumdur: bölgeler çakışıyorsa `memmove` kullan.

> [!TIP]
> Gerçek `memcpy` uygulamaları byte byte değil, mümkün olduğunda 4'er byte (Cortex-M4'te `LDR`/`STR`, hatta `LDM`/`STM` ile 16–32 byte) kopyalar. Bunun için önce adresleri hizalar, sonra büyük parçaları kopyalar, kalan byte'ları tek tek bitirir. Mülakatta byte'lık çözümü yazdıktan sonra bunu söylemek artı puandır; hizasız erişimin bedeli [7.9](#c7-79-tehlikeli-adresler-null-sarkan-hizasız)'da.

### <a name="c7-derleyici-tuzağı-kendi-memsetin-kendini-çağırıyor"></a>Derleyici tuzağı: kendi `memset`'in kendini çağırıyor

Kütüphanesiz (`-nostdlib`) bir projede `memset` ve `memcpy`'yi kendin yazman gerekir; çünkü derleyici büyük bir yapıyı sıfırlarken veya kopyalarken bu fonksiyonları <b>kendisi çağırır</b>. Ama `-O2`'de GCC bir şey daha yapar: "byte byte doldur" döngüsünü tanır ve yerine `memset` çağrısı koyar. Fonksiyonun adı `memset` ise sonuç şudur ([`memset_arm.c`](../code/07_pointers/memset_arm.c)):

![memset_arm.lst: memset fonksiyonu döngü yerine kendini bl ile çağırıyor, clear_buffer de memset'e dallanıyor; -fno-tree-loop-distribute-patterns ile döngü geri geliyor](../images/pointers/04_memset_trap.png)

```bash
make memset_arm.lst memset_arm_fixed.lst
```

`memset`'in gövdesinde döngü yok: `bl 0 <memset>` ile <b>kendini</b> çağırıyor. Kartta bu, her çağrıda stack'e 8 byte daha koyan sonsuz bir özyinelemedir; stack RAM'in altına taşar ve program HardFault'a düşer (stack taşması [Bölüm 9](#c9-bölüm-9--bellek-yönetimi-stack-heap-ve-statik-bellek)'da, HardFault Bölüm 29'da). Sıradan `clear_buffer` fonksiyonu da döngü yerine `memset`'e dallanıyor; bu normaldir ve genellikle daha hızlıdır.

Çözüm, kendi `memset`/`memcpy`'ni derlerken bu dönüşümü kapatmaktır: `-fno-tree-loop-distribute-patterns` (ikinci liste) ya da bütün projeyi `-ffreestanding` ile derlemek. `mystring` programı da bu yüzden bu bayrakla derleniyor; yoksa `my_memcpy`'nin çakışma örneği kütüphanenin `memcpy`'sine dönüşüp farklı bir sonuç verebilirdi.

---

## <a name="c7-74-const-ile-i̇şaretçiler-dört-kombinasyon"></a>7.4 `const` ile İşaretçiler: Dört Kombinasyon

Bir işaretçili bildirimde iki şey sabit olabilir: <b>gösterilen değer</b> ve <b>işaretçinin kendisi</b>. Bildirimi değişken adından başlayıp sağdan sola oku ([6.4](#c6-64-const-salt-okunur)):

| Bildirim | Okunuşu | `*p = 5` | `p = &b` | Tipik kullanım |
|---|---|---|---|---|
| `int *p` | int'e işaretçi | ✓ | ✓ | Değiştirilecek çıktı parametresi |
| `const int *p` (= `int const *p`) | const int'e işaretçi | ✗ | ✓ | Salt okunan girdi: `strlen(const char *s)` |
| `int *const p` | int'e const işaretçi | ✓ | ✗ | Sabit adresli register |
| `const int *const p` | const int'e const işaretçi | ✗ | ✗ | Flash'taki sabit tablo, salt okunur register |

`const`, `*`'ın solundaysa gösterilen değere, sağındaysa işaretçiye aittir. `const int` ile `int const` aynıdır.

İki dönüşüm kuralı fonksiyon arayüzlerinde önemlidir:

- `int *` → `const int *` dönüşümü <b>otomatiktir</b> (ve güvenlidir): `strlen(buf)` çağrısında `char *buf` sorunsuzca `const char *` parametreye geçer.
- Ters yön (`const int *` → `int *`) uyarı verir. Bir `const`'u cast ile atıp gösterilen değeri değiştirmek, nesne gerçekten `const` tanımlanmışsa tanımsız davranıştır (ve Flash'taki bir tabloya yazmaya çalışmaktır).

Bir fonksiyonun parametresindeki `const` bir <b>sözleşmedir</b>: `void uart_write(const uint8_t *data, size_t len)` imzasını gören herkes `data`'nın değiştirilmeyeceğini bilir ve Flash'taki bir diziyi bile güvenle verebilir.

---

## <a name="c7-75-adresin-adresi-adres-dizileri-ve-çok-boyutlu-diziler"></a>7.5 Adresin Adresi, Adres Dizileri ve Çok Boyutlu Diziler

### <a name="c7-i̇şaretçinin-işaretçisi"></a>İşaretçinin işaretçisi

`int **pp` "int'e işaretçiye işaretçi"dir. En sık iki kullanımı:

<b>1. Fonksiyonun, çağıranın işaretçisini değiştirmesi.</b> Bir ayrıştırıcının (parser) okuduğu kadar ilerlemesi gibi:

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

İşaretçiyi değerle (`const char *p`) alsaydık, fonksiyon kendi kopyasını ilerletirdi; `cursor` yerinde kalırdı. Kural genel: <b>bir şeyi değiştirmek için onun adresini ver</b>. O şey bir işaretçiyse, işaretçinin adresini.

<b>2. Bağlı listede özel durumsuz silme.</b> Listeden düğüm silerken "silinen baş düğüm mü?" sorusu genellikle ayrı bir `if` gerektirir. "Değiştirilecek bağın adresini" tutan bir `struct node **` bu özel durumu ortadan kaldırır ([`list.c`](../code/07_pointers/lab/list.c), [Lab 6.4](#c7-714-uygulamalı-lab-ve-kodlama-soruları)):

```c
static void remove_all(struct node **pp, int value)
{
    while (*pp != NULL) {
        if ((*pp)->value == value) {
            *pp = (*pp)->next;        /* bağı atla: düğüm listeden çıktı */
        } else {
            pp = &(*pp)->next;        /* sonraki bağa geç */
        }
    }
}
```

`pp` başta `&head`'i, sonra sırayla her düğümün `next` alanının adresini gösterir. `*pp = ...` ister `head`'i ister bir `next`'i değiştirsin, kod aynıdır.

### <a name="c7-i̇şaretçi-dizisi-ve-iki-boyutlu-dizi"></a>İşaretçi dizisi ve iki boyutlu dizi

İki tablo aynı işi görüyor ama bellekte çok farklı:

```c
const char *const names_ptr[] = { "green", "orange", "red", "blue" };   /* (1) */
const char        names_2d[][7] = { "green", "orange", "red", "blue" };  /* (2) */
```

```text
(1) İşaretçi dizisi: 4 × 4 = 16 byte işaretçi + metinler ayrı ayrı (6+7+4+5 = 22 byte)
    names_ptr[0] ──> "green\0"
    names_ptr[1] ──> "orange\0"
    names_ptr[2] ──> "red\0"
    names_ptr[3] ──> "blue\0"

(2) İki boyutlu dizi: 4 satır × 7 byte = 28 byte, tek blok, kısa metinlerin sonu boş
    | g r e e n \0 \0 | o r a n g e \0 | r e d \0 \0 \0 \0 | b l u e \0 \0 \0 |
```

Metinlerin uzunlukları çok farklıysa (1) daha az yer kaplar; hepsi aynı uzunluktaysa (2) işaretçilerin 16 byte'ından kurtulur. İkisi de `const` olduğu için Flash'tadır. Komut yorumlayıcının renk tablosu (1) biçimindedir ([7.12](#c7-712-mini-proje)).

İki boyutlu dizi bellekte <b>satır satır</b> (row-major) saklanır: `m[i][j]`, `m`'nin başından `i * SÜTUN + j` eleman ötededir. Fonksiyona geçerken ilk boyut düşer, diğerleri tipin parçası olarak kalmak zorundadır:

```c
void print_matrix(const int m[][4], size_t rows);   /* m'nin tipi: const int (*)[4] */
void print_matrix(const int (*m)[4], size_t rows);  /* aynısı */
```

`int **` bir iki boyutlu diziyi <b>gösteremez</b>: `int **` işaretçilere işaretçidir, `int m[3][4]` ise 12 tane `int`'ten oluşan tek bir bloktur. `print(int **m)`'ye `m`'yi vermek derleyici uyarısı verir ve çalışma anında yanlış adreslere erişir.

---

## <a name="c7-76-void--ve-genel-fonksiyonlar"></a>7.6 `void *` ve Genel Fonksiyonlar

`void *` "tipi belirtilmemiş bir şeye işaretçi"dir. C standardı herhangi bir nesne işaretçisinin `void *`'a ve geri çevrilebileceğini garanti eder:

![C11 6.3.2.3: void * dönüşümü, null işaretçi sabiti ve tamsayıdan işaretçiye dönüşüm](../images/pointers/c11_pointers.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.3.2.3 paragraf 1–5, s. 55</sub>

① Her nesne işaretçisi `void *`'a çevrilip geri çevrilebilir; sonuç asıl işaretçiye eşittir. C'de bu dönüşüm <b>otomatiktir</b>: `uint8_t *d = dst;` cast gerektirmez (C++'ta gerektirir). ② ve ③'e [7.7](#c7-77-tamsayıdan-adrese-registera-doğrudan-erişim) ve [7.9](#c7-79-tehlikeli-adresler-null-sarkan-hizasız)'da döneceğiz.

`void *` ile iki şey yapılamaz:

- <b>`*` ile erişilemez</b>: derleyici kaç byte okuyacağını bilmez. Önce gerçek tipe çevrilir.
- <b>Aritmetik yapılamaz</b>: `p + 1` standart C'de geçersizdir (GCC bir eklenti olarak 1 byte ilerletir, `-Wpointer-arith` uyarır). Byte byte ilerlemek için `uint8_t *` kullan.

`void *`'ın asıl değeri, <b>her tiple çalışan</b> fonksiyonlar yazmaktır. `memcpy`, `memset` ve standart kütüphanenin sıralama fonksiyonu `qsort` böyledir. `qsort`, sıraladığı elemanların tipini bilmez; iki elemanı karşılaştırmayı senin vereceğin bir fonksiyona bırakır ([`fnptr.c`](../code/07_pointers/fnptr.c)):

```c
static int cmp_u16(const void *a, const void *b)
{
    uint16_t x = *(const uint16_t *)a;     /* void * önce gerçek tipe çevrilir */
    uint16_t y = *(const uint16_t *)b;
    return (x > y) - (x < y);              /* -1, 0, 1 */
}

qsort(adc, n, sizeof(adc[0]), cmp_u16);
```

Burada `cmp_u16` bir <b>fonksiyon işaretçisi</b> olarak geçiyor ([7.8](#c7-78-fonksiyon-adresleri-ve-callbackler)). `return x - y;` yazmak kısa görünür ama `int` için taşabilir (`INT_MIN - 1`); karşılaştırma ifadesi her tipte güvenlidir.

Sürücülerde sık görülen bir desen de callback'e bir `void *ctx` (bağlam) eklemektir: callback'i kaydeden kod kendi verisinin adresini verir, olay olduğunda aynı adres callback'e geri gelir. Böylece aynı callback birden fazla nesne (iki UART, üç buton) için kullanılabilir:

```c
typedef void (*uart_rx_cb_t)(void *ctx, uint8_t byte);
void uart_set_rx_callback(uart_rx_cb_t cb, void *ctx);
```

---

## <a name="c7-77-tamsayıdan-adrese-registera-doğrudan-erişim"></a>7.7 Tamsayıdan Adrese: Register'a Doğrudan Erişim

Gömülü C'nin masaüstü C'den en belirgin farkı burada: bir sayıyı adrese çevirip o adrese yazmak. Akış her zaman aynı: <b>belgeden oku → hesapla → kodla → doğrula</b>.

### <a name="c7-belgeden-oku"></a>Belgeden oku

Yeşil LED PD12'ye bağlı. GPIOD'nin çıkış register'ı `GPIOD_ODR`'nin adresi iki yerden gelir:

![RM0090 Tablo 1'de GPIOD satırı (0x4002 0C00 - 0x4002 0FFF) ve 8.4.6'da GPIOx_ODR'nin adres ofseti 0x14](../images/pointers/rm_gpiod_odr.png)

<sub>Kaynak: RM0090 Rev 22, Tablo 1 "STM32F4xx register boundary addresses", s. 65 ve Bölüm 8.4.6 "GPIO port output data register (GPIOx_ODR)", s. 285</sub>

① GPIOD bloğunun taban adresi `0x4002 0C00`. ② `ODR`'nin bu bloğun içindeki ofseti `0x14`. Bitler `rw`; bit 12 = `ODR12` = PD12.

### <a name="c7-hesapla"></a>Hesapla

```text
GPIOD_ODR = 0x4002 0C00 + 0x14 = 0x4002 0C14
PD12 için maske = 1 << 12 = 0x0000 1000
```

### <a name="c7-kodla"></a>Kodla

Adres bir tamsayıdır; önce "32 bitlik volatile bir nesneye işaretçi" tipine çevrilir, sonra `*` ile o nesneye erişilir ([6.3](#c6-63-volatile-ne-zaman-kullanılır-neyi-çözmez)):

```c
#define GPIOD_BASE      0x40020C00u
#define GPIOD_ODR_OFS   0x14u
#define GPIOD_ODR       (*(volatile uint32_t *)(GPIOD_BASE + GPIOD_ODR_OFS))

GPIOD_ODR |= (1u << 12);                 /* PD12 = 1: yeşil LED yanar */
```

Aynı şey, adı olan sabit bir işaretçiyle de yazılabilir; hata ayıklayıcıda değişken olarak görünmesi gibi küçük bir avantajı vardır:

```c
static volatile uint32_t *const gpiod_odr = (volatile uint32_t *)(GPIOD_BASE + GPIOD_ODR_OFS);

*gpiod_odr |= (1u << 12);
```

C standardı tamsayıdan işaretçiye dönüşümün sonucunu "gerçeklemeye bağlı" bırakır (yukarıdaki C11 alıntısında ③). GCC'nin ARM için davranışı belgelidir ve beklenendir: sayının bitleri olduğu gibi adres olur. Bu yüzden bu satırlar taşınabilir C değildir ama her ARM derleyicisinde çalışır; CMSIS ve bütün üretici başlıkları da böyle yazılır.

### <a name="c7-doğrula"></a>Doğrula

Derleyicinin ne ürettiğine bak ([`regaccess.c`](../code/07_pointers/regaccess.c)):

![regaccess.lst: led_on_macro 0x40020000 tabanına 0xC14 ofsetiyle erişiyor, led_on_wrong 0xC50'ye erişiyor, write_aa55 STRH ile 16 bit yazıyor](../images/pointers/05_regaccess.png)

```bash
make regaccess.lst
```

`led_on_macro`: GCC adresi `0x40020000` tabanı ve `#3092` (`0xC14`) ofseti olarak ikiye bölmüş; toplamı `0x40020C14`, yani doğru register. Ardından oku (`ldr.w`), bit 12'yi kur (`orr.w #4096`), yaz (`str.w`). Bu, [Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler)'te gördüğün oku-değiştir-yaz dizisidir.

### <a name="c7-klasik-hata-ofseti-işaretçiye-eklemek"></a>Klasik hata: ofseti işaretçiye eklemek

`led_on_wrong`'daki tek fark parantezin yeri:

```c
volatile uint32_t *odr = (volatile uint32_t *)GPIOD_BASE + GPIOD_ODR_OFS;   /* HATA */
```

Önce işaretçiye çevirip <b>sonra</b> `0x14` eklemek, [7.2](#c7-72-adres-aritmetiği-ve-diziler)'deki kural yüzünden 0x14 <b>eleman</b> ilerler: 0x14 × 4 = 0x50 byte. Listede ofset `0xc50`: kod `0x4002 0C50`'ye yazıyor. Orası GPIOD bloğunun içinde ayrılmış (reserved) bir alan; LED yanmaz ve derleyici hiçbir uyarı vermez. Doğru iki yol:

```c
(volatile uint32_t *)(GPIOD_BASE + GPIOD_ODR_OFS)   /* önce byte adresini topla, sonra çevir */
((volatile uint32_t *)GPIOD_BASE)[GPIOD_ODR_OFS / 4u] /* uint32_t dizisi gibi: indeks = ofset / 4 */
```

[Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)'de bu hesapları tamamen ortadan kaldıran yöntemi, register'ları bir `struct` ile haritalamayı göreceksin.

### <a name="c7-mülakat-klasiği-0x20000000-adresine-0xaa55-yaz"></a>Mülakat klasiği: "0x20000000 adresine 0xAA55 yaz"

```c
*(volatile uint16_t *)0x20000000u = 0xAA55u;
```

Listede (`write_aa55`) adres `mov.w`, değer `movw` ile yükleniyor ve `strh` (store halfword) ile 16 bit yazılıyor. Cevaptaki üç ayrıntı mülakatçının aradığı şeydir: (1) değer 16 bit olduğu için `uint16_t *`, (2) donanım adresine yazıldığı için `volatile`, (3) adres 2'ye bölünebildiği için hizalı erişim.

---

## <a name="c7-78-fonksiyon-adresleri-ve-callbackler"></a>7.8 Fonksiyon Adresleri ve Callback'ler

Bir fonksiyon da bellekte (Flash'ta) bir adreste durur; fonksiyonun adı, tıpkı dizinin adı gibi, o adrese dönüşür. Bu adresi tutan değişkene <b>fonksiyon işaretçisi</b> denir.

### <a name="c7-söz-dizimi"></a>Söz dizimi

```c
int add(int a, int b);

int (*fp)(int, int) = add;    /* fp: iki int alıp int döndüren fonksiyona işaretçi */
int r1 = fp(7, 2);            /* çağrı */
int r2 = (*fp)(7, 2);         /* aynısı, eski yazım */
```

`(*fp)`'deki parantez şarttır: `int *fp(int, int);` "int işaretçisi döndüren fonksiyon" bildirimidir. Fonksiyon işaretçisi tiplerini her seferinde yazmak zor olduğu için `typedef` kullanılır:

```c
typedef int (*binop_t)(int, int);    /* tip adı: binop_t */
binop_t op = sub;
```

Karmaşık bildirimleri okumak için <b>sağ-sol kuralı</b>: değişken adından başla, önce sağa (`[]` dizi, `()` fonksiyon), sonra sola (`*` işaretçi) bak, parantez bitince dışarı çık:

| Bildirim | Okunuşu |
|---|---|
| `int *a[4]` | a, 4 elemanlı bir dizi; elemanları int işaretçisi |
| `int (*b)[4]` | b, bir işaretçi; 4 elemanlı int dizisini gösterir |
| `int (*c[4])(int)` | c, 4 elemanlı bir dizi; elemanları işaretçi; int alıp int döndüren fonksiyonları gösterir |
| `int (*(*d)(int))(int)` | d, bir işaretçi; int alan bir fonksiyonu gösterir; o fonksiyon bir işaretçi döndürür; o da int alıp int döndüren bir fonksiyonu gösterir |
| `void (*const vt[16])(void)` | vt, 16 elemanlı bir dizi; elemanları sabit işaretçi; parametresiz ve değer döndürmeyen fonksiyonları gösterir (vektör tablosu) |

[Lab 6.2](#c7-714-uygulamalı-lab-ve-kodlama-soruları)'de bu bildirimleri kendin yazıp derleyiciye kontrol ettireceksin.

### <a name="c7-dört-kullanım"></a>Dört kullanım

[`fnptr.c`](../code/07_pointers/fnptr.c) dört tipik kullanımı gösteriyor:

<b>1. Callback.</b> Alt katman (sürücü) olay olduğunda ne yapılacağını bilmez; üst katman bir fonksiyon kaydeder, sürücü olay anında onu çağırır. Buton sürücüsü uygulamayı tanımak zorunda kalmaz:

```c
typedef void (*button_cb_t)(uint32_t press_count);
static button_cb_t s_on_press;               /* NULL: kayıtlı fonksiyon yok */

void button_register(button_cb_t cb) { s_on_press = cb; }

/* Kesme fonksiyonunun içinde (Bölüm 17): */
if (s_on_press != NULL) {                    /* çağırmadan önce NULL kontrolü */
    s_on_press(count);
}
```

<b>2. `qsort` gibi genel algoritmalar</b>: değişen kısım (karşılaştırma) fonksiyon olarak verilir ([7.6](#c7-76-void--ve-genel-fonksiyonlar)).

<b>3. Atlama tablosu (jump table).</b> Bir sayıya göre farklı fonksiyon çağırmak için uzun bir `switch` yerine fonksiyon işaretçisi dizisi. Komut kodu, mesaj tipi veya sistem çağrısı numarasıyla seçim yapan kodlarda yaygındır:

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

Tablo `static const`: Flash'ta durur, RAM harcamaz ve çalışma anında bozulamaz. Sınır kontrolü hayatidir: dışarıdan (UART'tan, CAN'den) gelen bir sayı tablonun dışına taşarsa işlemci, tablonun arkasında ne varsa onu adres sanıp oraya atlar.

<b>4. Tablo tabanlı durum makinesi.</b> Her durumun özellikleri (süre, sonraki durum, girişte çalışacak fonksiyon) bir tabloda; döngü sadece tabloyu okur:

```c
struct state_desc {
    const char *name;
    uint32_t    duration_s;
    enum state  next;
    void      (*on_enter)(void);             /* NULL olabilir */
};

static const struct state_desc fsm[STATE_COUNT] = {
    [RED]        = { "KIRMIZI",      5, RED_YELLOW, beep },
    [RED_YELLOW] = { "KIRMIZI+SARI", 1, GREEN,      NULL },
    [GREEN]      = { "YEŞİL",        4, YELLOW,     NULL },
    [YELLOW]     = { "SARI",         1, RED,        NULL },
};
```

Yeni bir durum eklemek tabloya bir satır eklemektir; mantık değişmez. `[RED] = ...` yazımı (C99 "designated initializer") tablonun sırasını `enum` ile bağlar: `enum`'a araya bir durum eklenirse tablo yanlış eşleşmez.

![fnptr programının çıktısı: fonksiyon işaretçisiyle çağrı, callback, qsort ile sıralanmış ADC değerleri, atlama tablosu ve trafik lambası durum makinesi](../images/pointers/06_fnptr.png)

```bash
make fnptr
./fnptr
```

### <a name="c7-vektör-tablosu-bir-fonksiyon-işaretçisi-dizisidir"></a>Vektör tablosu bir fonksiyon işaretçisi dizisidir

[Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)'daki açılış kodunda (`common/startup.c`) şu tanım vardı:

```c
typedef void (*vector_t)(void);

__attribute__((section(".isr_vector"), used))
const vector_t vector_table[16] = {
    (vector_t)&_estack,     /*  0: başlangıç SP       */
    Reset_Handler,          /*  1: Reset              */
    NMI_Handler,            /*  2: NMI                */
    ...
};
```

Bu, `const` bir fonksiyon işaretçisi dizisidir ve linker onu Flash'ın en başına koyar. İşlemci reset'te bu tablonun ilk kelimesini SP'ye, ikincisini PC'ye yükler; bir kesme geldiğinde ilgili girişi okuyup oraya atlar. Yani her kesme, donanımın yaptığı bir "fonksiyon işaretçisi üzerinden çağrı"dır. PM0214 tabloyu şöyle tanımlıyor:

![PM0214 2.3.4: her vektörün en düşük biti 1 olmalı (Thumb); tablonun ilk iki girişi başlangıç SP değeri ve Reset](../images/pointers/pm_vector_table.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.3.4 "Vector table", Figure 11, s. 40</sub>

① Her vektörün en düşük biti 1 olmalıdır: bu, işleyicinin Thumb kodu olduğunu gösterir. ② Ofset 0: başlangıç SP değeri, ofset 4: Reset işleyicisinin adresi.

Bölüm 6'nın programında tabloya bakalım:

![make vectors: .isr_vector bölümünün hex dökümü ve nm çıktısı; Reset_Handler 0x080000d8 iken tabloda 0x080000d9, SysTick_Handler 0x08000054 iken tabloda 0x08000055](../images/pointers/07_vectors.png)

```bash
make vectors
```

Little-endian olduğu için kelimeler byte'ları ters sırada görünür ([Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)): `00000220` = `0x2002 0000` (`_estack`), `d9000008` = `0x0800 00D9`. `nm`'e göre `Reset_Handler` `0x0800 00D8`'de; tablodaki değer bir fazlası. `SysTick_Handler` da `0x0800 0054`'te, tabloda `0x0800 0055`. Bu, ① numaralı kuralın uygulamasıdır ve derleyici/linker bunu senin yerine yapar: bir Thumb fonksiyonunun adresini aldığında en düşük biti 1 olan değer üretir.

Bu ayrıntı neden önemli? Cortex-M sadece Thumb komut setini çalıştırır. Bir fonksiyon işaretçisine elle bir sayı atayıp (bir bootloader'dan uygulamaya atlarken olduğu gibi) en düşük biti 0 bırakırsan, işlemci "ARM durumuna" geçmeye çalışır ve UsageFault (INVSTATE) oluşur. Bootloader kodlarında `((void (*)(void))(*(uint32_t *)(APP_ADDR + 4)))()` gibi satırlar görürsün: adres elle yazılmaz, uygulamanın kendi vektör tablosundan (en düşük biti zaten 1 olan değer) okunur.

> [!NOTE]
> `(vector_t)&_estack` bir nesne adresini fonksiyon işaretçisine çeviriyor. Standart C bu dönüşümü tanımlamaz (`-Wpedantic` uyarır); GCC'de beklendiği gibi çalışır. Tablonun ilk girişi kod değil, bir veri adresi olduğu için bu cast'e ihtiyaç var. Bölüm 13'te tabloyu bir `union` ile yazmak gibi alternatifleri göreceksin.

---

## <a name="c7-79-tehlikeli-adresler-null-sarkan-hizasız"></a>7.9 Tehlikeli Adresler: NULL, Sarkan, Hizasız

İşaretçi hataları gömülü sistemde iki sebepten daha tehlikelidir: çoğu zaman hata mesajı yoktur (MCU'da işletim sistemi "segmentation fault" demez) ve hata, bozulan bellekten çok uzakta bir yerde ortaya çıkar.

### <a name="c7-null-işaretçi"></a>NULL işaretçi

`0` değerli tamsayı sabiti (veya `(void *)0`) <b>null işaretçi sabitidir</b>; `NULL` makrosu bunu verir. Null işaretçi hiçbir nesneyi göstermediği garanti edilen değerdir ([7.6](#c7-76-void--ve-genel-fonksiyonlar)'daki C11 alıntısında ②). Bir fonksiyon "bulamadım" veya "kayıtlı değil" demek için NULL döndürür; çağıran kontrol etmelidir.

Masaüstünde NULL'a erişmek programı anında öldürür, hatayı bulmak kolaydır. STM32F4'te durum farklıdır:

![RM0090 2.4: BOOT0 = 0 iken ana Flash açılış alanı olarak seçilir ve 0x0000 0000'a eşlenir; işlemci 0x0000 0000'dan SP'yi, 0x0000 0004'ten Reset vektörünü alır](../images/pointers/rm_boot_alias.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 2.4 "Boot configuration", Tablo 2, s. 69–70</sub>

① Kart normal açıldığında (BOOT0 = 0) Flash, `0x0000 0000` adresinden de görünür (aliasing). ② İşlemci açılışta SP'yi `0x0000 0000`'dan alır. Yani `0` adresi geçerli, okunabilir bir adrestir ve orada vektör tablosunun ilk kelimesi durur. Sonuç:

- `*(uint32_t *)NULL` okuması <b>hata vermez</b>; `0x2002 0000` (başlangıç SP değeri) döner.
- NULL'a yazmak Flash'a yazmak demektir; Flash kilitli olduğu için yazma iptal edilir ve sadece `FLASH_SR`'de `PGSERR` bayrağı kurulur (RM0090 3.6.4). Program devam eder.
- NULL bir fonksiyon işaretçisini çağırmak, en düşük biti 0 olan bir adrese dallanmaktır. Cortex-M Thumb dışında bir duruma geçemeyeceği için anında UsageFault (INVSTATE) oluşur; fault işleyicileri ayrı açılmadıysa bu HardFault olarak görünür ([7.8](#c7-78-fonksiyon-adresleri-ve-callbackler)).

Bu yüzden NULL kontrolü MCU'da daha da önemlidir: hata seni durdurmaz, sessizce yanlış veriyle çalışmaya devam edersin. Profesyonel projelerde MPU ile `0x0000 0000` civarı erişime kapatılır ve NULL erişimi anında MemManage fault'a dönüşür (Bölüm 29).

### <a name="c7-sarkan-dangling-işaretçi"></a>Sarkan (dangling) işaretçi

Ömrü bitmiş bir nesneyi gösteren işaretçidir. En klasik hali, yerel bir dizinin adresini döndürmektir:

```c
static char *make_label(int n)
{
    char label[16];
    snprintf(label, sizeof(label), "LED%d", n);
    return label;                     /* HATA: label'ın ömrü burada biter */
}
```

Fonksiyon dönünce `label`'ın stack'teki yeri bir sonraki fonksiyon çağrısında başka verilerle ezilir. İkinci tipik hali `free` sonrası kullanmaktır (use-after-free). Başıboş (wild) işaretçi ise hiç ilk değer verilmemiş işaretçidir: rastgele bir adresi gösterir.

![dangers.c: GCC -Wall sarkan işaretçiyi ve free sonrası kullanımı yakalıyor, programda make_label NULL döndürüyor; -fanalyzer ilk değersiz işaretçiyi de buluyor](../images/pointers/08_dangers.png)

```bash
make dangers
./dangers
make analyze
```

İki ilginç gözlem:

- GCC `-O2`'de, yerel bir değişkenin adresini döndüren fonksiyonun <b>NULL döndürmesini</b> sağlıyor: madem bu adres kullanılamaz, en azından hemen fark edilsin. `-O0`'da ise geçerli görünen bir stack adresi döner ve hata ancak metin bozulduğunda fark edilir. Davranışın optimizasyona göre değişmesi, tanımsız davranışın tipik belirtisidir.
- `-Wall -Wextra`, `wild()` fonksiyonundaki ilk değersiz işaretçiyi <b>yakalayamadı</b>; GCC'nin statik analizörü (`-fanalyzer`) yakaladı. Statik analiz araçlarını Bölüm 34'te derleme sürecine ekleyeceğiz.

Korunma kuralları: işaretçiyi tanımlarken ilk değer ver (bilmiyorsan `NULL`); `free`'den sonra işaretçiyi `NULL` yap; yerel değişkenin adresini ömründen uzun yaşayacak bir yere (global değişken, kuyruk, DMA tanımlayıcısı) koyma.

### <a name="c7-hizasız-erişim"></a>Hizasız erişim

Bir `uint32_t`'nin adresi 4'e, `uint16_t`'nin adresi 2'ye bölünebiliyorsa erişim <b>hizalıdır</b> (aligned). Bir byte tamponunun ortasındaki 4 byte'ı `uint32_t` olarak okumak (sensör paketlerinde sık yapılır) hizasız erişim olabilir:

```c
uint8_t  rx[8];                                  /* UART'tan gelen paket */
uint32_t ts = *(uint32_t *)&rx[1];               /* adres 4'e bölünmüyor */
```

![PM0214 3.3.5: Cortex-M4 sadece LDR, LDRH, LDRSH, STR, STRH (ve T sürümleri) için hizasız erişimi destekler; diğerleri UsageFault üretir; UNALIGN_TRP ile hepsi yakalanabilir](../images/pointers/pm_unaligned.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 3.3.5 "Address alignment", s. 65</sub>

① Cortex-M4 tek kelimelik ve yarım kelimelik yükleme/saklama komutlarında hizasız erişimi destekler; donanım erişimi ikiye böler, daha yavaştır. ② Diğer komutlar (`LDRD`, `STRD`, `LDM`, `STM`) hizasız adreste <b>UsageFault</b> üretir. ③ `CCR` register'ındaki `UNALIGN_TRP` biti kurulursa bütün hizasız erişimler fault üretir.

Tuzak şurada: Kodun `LDR` mi `LDRD` mi üreteceğine derleyici karar verir. `uint64_t` okuyan veya iki komşu `uint32_t`'yi birlikte okuyan bir kod, optimizasyonla tek bir `LDRD`'ye dönüşebilir ve hizasız adreste çöker ([Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)'nın 64 bitlik sayaç lab'ında GCC tam olarak bunu üretmişti). Cortex-M0 ise hiçbir hizasız erişimi desteklemez. Taşınabilir ve her zaman doğru yol `memcpy`'dir; GCC küçük sabit boyutlu `memcpy`'leri tek bir `LDR`'ye çevirir, yani bedeli yoktur:

```c
uint32_t ts;
memcpy(&ts, &rx[1], sizeof(ts));                 /* hizadan bağımsız, doğru */
```

### <a name="c7-strict-aliasing-aynı-belleğe-farklı-tipte-bakmak"></a>Strict aliasing: Aynı belleğe farklı tipte bakmak

[Lab 6.1](#c7-714-uygulamalı-lab-ve-kodlama-soruları)'deki program bir `uint32_t` dizisine `uint16_t *` ile bakıyor ve GCC şaşırtıcı bir uyarı veriyor: "'w' is used uninitialized". Dizi ilk değerli olduğu halde! Sebep C'nin <b>strict aliasing</b> kuralıdır:

![C11 6.5 paragraf 7: bir nesneye sadece uyumlu tipte, işaretli/işaretsiz karşılığıyla, onu içeren bir yapı/birlikle veya karakter tipiyle erişilebilir; dipnot 88](../images/pointers/c11_aliasing.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.5 paragraf 7 ve dipnot 88, s. 77</sub>

① Bir nesneye sadece listedeki tiplerden biriyle erişilebilir. `uint32_t` bir nesneye `uint16_t` ile erişmek listede yok: tanımsız davranış. Derleyici bu kurala güvenerek "`uint16_t *` ile yapılan okuma `uint32_t` dizisini okuyamaz" varsayar ve okumayı dizinin ilklendirilmesinden önceye alabilir veya tamamen silebilir. ② <b>Karakter tipleri</b> (`char`, `unsigned char`, dolayısıyla `uint8_t`) her nesneye erişebilir. Bu yüzden `memcpy` ve hex dump ([Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)) güvenlidir.

Bir byte tamponunu farklı tipte yorumlamanın güvenli yolları: `memcpy` (yukarıdaki gibi), `union` ([Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)'de), ya da bütün projeyi `-fno-strict-aliasing` ile derlemek (Linux çekirdeği böyle derlenir). Register erişimleri bu kuraldan etkilenmez: `volatile` erişimler zaten optimize edilmez ve o adreste "tanımlı" bir C nesnesi yoktur.

---

## <a name="c7-710-özet"></a>7.10 Özet

- İşaretçi bir adres tutar; `&x` adres alır, `*p` gösterilen nesneye erişir. Cortex-M4'te her işaretçi 4 byte'tır; tamsayı olarak saklamak için `uintptr_t`.
- `p + n`, `n * sizeof(*p)` byte ilerler. `a[i]` ≡ `*(a + i)`. Dizinin bir ötesi karşılaştırılabilir, okunamaz.
- Dizinin adı ilk elemanının adresine dönüşür; fonksiyon parametresindeki dizi bir işaretçidir: `sizeof` işe yaramaz, uzunluğu ayrıca ver.
- Metin sabiti `.rodata`'dadır, değiştirilemez; `char s[]` RAM'de bir kopyadır. `strcpy` sınır kontrolü yapmaz, `strncpy` sonlandırmayı garanti etmez.
- Bölgeler çakışıyorsa `memmove`. Kendi `memset`/`memcpy`'ni `-fno-tree-loop-distribute-patterns` veya `-ffreestanding` ile derle.
- `const` `*`'ın solundaysa veri, sağındaysa işaretçi sabittir. Bildirimleri sağdan sola oku.
- Bir şeyi değiştirmek için adresini ver; o şey işaretçiyse işaretçinin adresini (`**`).
- `void *` her nesne işaretçisini tutar; erişmeden ve aritmetikten önce gerçek tipe çevrilir.
- Register erişimi: `(*(volatile uint32_t *)(TABAN + OFSET))`. Ofseti işaretçiye eklemek ofseti 4 ile çarpar.
- Fonksiyon işaretçileri: callback, atlama tablosu, durum makinesi, vektör tablosu. Tablolar `static const`, dışarıdan gelen indeks sınır kontrollü, callback çağırmadan önce NULL kontrolü. Thumb fonksiyon adreslerinin en düşük biti 1'dir.
- STM32F4'te NULL okuması hata vermez (0 adresi Flash'tır). Sarkan ve başıboş işaretçiler için `-Wall -Wextra` ve `-fanalyzer`. Hizasız erişim ve tip dönüşümüyle erişim için `memcpy`.

| Akılda kalsın | |
|---|---|
| Register'a erişim | `(*(volatile uint32_t *)(BASE + OFS))` |
| Eleman sayısı | `sizeof(a) / sizeof(a[0])` (sadece dizinin kendisinde) |
| Salt okunan parametre | `const uint8_t *data, size_t len` |
| Fonksiyon işaretçisi tipi | `typedef void (*cb_t)(void *ctx);` |
| Flash'ta tablo | `static const handler_t table[] = {...};` |
| Hizasız/tip değiştiren okuma | `memcpy(&v, buf + k, sizeof v);` |
| Çakışan kopyalama | `memmove` |

---

## <a name="c7-711-karşılaşılabilecek-problemler"></a>7.11 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Register'a yazılıyor ama hiçbir şey değişmiyor | Adres yanlış: ofset işaretçiye eklenmiş (×4), yanlış taban | Listede adresi kontrol et; `(tip *)(TABAN + OFSET)` |
| Fonksiyon içinde dizinin sadece ilk 4 (veya 8) byte'ı işleniyor | Parametrede `sizeof(dizi)` | Uzunluğu parametre olarak ver |
| Metin sonunda çöp karakterler | `'\0'` yok (`strncpy`, elle kopyalama) | `strlcpy` benzeri fonksiyon; tampon boyutunu `size - 1` sınırla |
| Kopyalanan veri tekrar eden bir desene dönüşüyor | Çakışan bölgelerde `memcpy` | `memmove` |
| Kendi `memset`'li proje açılışta HardFault | `memset` döngüsü kendini çağıran koda dönüştü (sonsuz özyineleme, stack taşması) | `-fno-tree-loop-distribute-patterns` veya `-ffreestanding` |
| Fonksiyonun döndürdüğü metin bir süre sonra bozuluyor | Yerel dizinin adresi döndürülmüş (sarkan işaretçi) | Tamponu çağıran versin veya `static` kullan (reentrant değil) |
| Callback çağrısında HardFault/UsageFault | Kayıtlı olmayan (NULL) callback çağrıldı veya en düşük biti 0 olan adres | Çağırmadan önce `!= NULL` kontrolü; adresleri elle yazma |
| Dışarıdan gelen komut numarasıyla program çöküyor | Atlama tablosunda sınır kontrolü yok | `if (idx >= COUNT) return;` |
| Paket ayrıştırmada `-O0`'da çalışan kod `-O2`'de UsageFault | Hizasız adreste `LDRD`/`LDM` | `memcpy` ile oku |
| `-O2`'de tip dönüşümüyle okunan değer yanlış, "used uninitialized" uyarısı | Strict aliasing ihlali | `memcpy`, `union` veya `-fno-strict-aliasing` |
| NULL'dan okunan değer hep `0x20020000` | STM32F4'te 0 adresi Flash'ın aynası; vektör tablosunun ilk kelimesi okunuyor | NULL kontrolü; MPU ile 0 bölgesini kapat (Bölüm 29) |

---

## <a name="c7-712-mini-proje"></a>7.12 Mini Proje

### <a name="c7-gereksinim"></a>Gereksinim

Metin olarak gelen komutları (`led green on`, `blink red 3`, `status`, `help`) çalıştıran bir komut yorumlayıcı yaz. Komutlar `switch`/`if` zinciriyle değil, <b>fonksiyon işaretçisi tablosuyla</b> seçilsin; yeni komut eklemek tabloya bir satır eklemek olsun. Yorumlayıcı donanımı bilmesin: aynı `cmd.c` hem bilgisayarda (girdi klavyeden/dosyadan, LED'ler ekrana yazılır) hem kartta (LED'ler PD12–PD15) derlensin. C kütüphanesine bağımlı olmasın (`strcmp`, `strtok`, `atoi` yok), çünkü kartta `-nostdlib` ile derlenecek.

UART sürücüsü Bölüm 22'de yazılacak; o zamana kadar kart sürümü komutları Flash'taki bir listeden okur. Bölüm 22'de aynı yorumlayıcıyı seri port üzerinden kullanacağız.

### <a name="c7-tasarım"></a>Tasarım

```text
           main_host.c (fgets)              main_stm32.c (Flash'taki betik)
                     \                         /
                      v                       v
                  cmd_execute(char *line)            cmd.c
                  split_args -> find_command -> handler(argc, argv)
                                    |
                                    v
                port_led_set / port_led_get / port_delay_ms / port_puts    port.h
                     /                                  \
              port_host.c (printf)               port_stm32.c (GPIOD_BSRR, SysTick)
```

Dosyalar: [`code/07_pointers/cmd_shell/`](../code/07_pointers/cmd_shell/).

### <a name="c7-komut-tablosu"></a>Komut tablosu

Her komut adı, kullanım metni ve onu işleyen fonksiyonun adresinden oluşur. Bütün işleyiciler aynı imzaya sahiptir; tablo bu yüzden tek tip bir dizi olabilir:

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

    if (argc < 0) {
        port_puts("hata: çok fazla argüman\n");
        return CMD_TOO_MANY;
    }
    if (argc == 0) {
        return CMD_EMPTY;
    }

    const struct command *cmd = find_command(argv[0]);
    if (cmd == NULL) {
        port_puts("hata: bilinmeyen komut '");
        port_puts(argv[0]);
        port_puts("' (help yaz)\n");
        return CMD_UNKNOWN;
    }

    int rc = cmd->handler(argc, argv);         /* fonksiyon işaretçisi üzerinden çağrı */
    if (rc == CMD_BAD_ARGS) {
        port_puts("kullanım: ");
        port_puts(cmd->usage);
        port_puts("\n");
    }
    return rc;
}
```

### <a name="c7-satırı-yerinde-bölmek"></a>Satırı yerinde bölmek

`split_args`, yeni bellek ayırmadan satırın kendisini böler: ayırıcıların (boşluk, sekme, satır sonu) yerine `'\0'` yazar ve her kelimenin başının adresini `argv`'ye koyar. `"led green on\n"` satırı bölündükten sonra:

```text
line:  l e d \0 g r e e n \0 o n \0
       ^        ^            ^
    argv[0]  argv[1]      argv[2]          argc = 3
```

```c
static int split_args(char *line, char *argv[], int max)
{
    int argc = 0;
    char *p = line;
    for (;;) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            *p++ = '\0';               /* ayırıcıları sonlandırıcıya çevir */
        }
        if (*p == '\0') {
            return argc;
        }
        if (argc == max) {
            return -1;
        }
        argv[argc++] = p;              /* kelimenin başı */
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
            p++;
        }
    }
}
```

Standart `strtok` aynı işi yapar ama kaldığı yeri gizli bir `static` değişkende tutar; iki görev veya bir kesme aynı anda kullanırsa birbirinin durumunu bozar (reentrant değildir). Kendi fonksiyonumuzun bütün durumu parametrelerde ve yerel değişkenlerdedir.

Bu tasarımın bir sonucu: `cmd_execute`'a verilen satır <b>değiştirilir</b>, bu yüzden parametre `const char *` değil `char *`'dır. Kart sürümünde komutlar Flash'taki `const` metinlerdir; değiştirilemedikleri için `main_stm32.c` her komutu önce RAM'deki bir tampona kopyalıyor. Bu, [7.3](#c7-73-dizgiler-ve-kendi-string-fonksiyonlarımız)'teki "metin sabiti değiştirilemez" kuralının pratikteki karşılığıdır.

Sayı okuyan `parse_u32` de `atoi`'den farklı olarak hatayı bildirir: boş metin, rakam olmayan karakter ve 32 biti aşan sayı reddedilir. `atoi("abc")` 0 döndürür ve "0" ile "hatalı girdi"yi ayırt etmenin yolu yoktur.

### <a name="c7-bilgisayarda-çalıştırma"></a>Bilgisayarda çalıştırma

![cmd_shell: make ile bilgisayar ve kart sürümünün derlenmesi, ./shell < demo.txt ile komutların çalışması; led, blink, status çıktıları ve hatalı komutlara verilen kullanım mesajları](../images/pointers/09_shell.png)

```bash
cd ~/Embedded_System/code/07_pointers/cmd_shell
make
./shell < demo.txt
./shell                 # elle komut yaz; çıkmak için Ctrl+D
```

Kart sürümü (`shell.elf`) 1720 byte. Bilgisayar sürümünde `blink` zamanı sadece sayıyor (`t=250 ms`), gerçekten beklemiyor. Bilinmeyen komut, hatalı renk ve sınır dışı sayı için yorumlayıcı doğru mesajı veriyor.

### <a name="c7-tablo-flashta-mı"></a>Tablo Flash'ta mı?

Tablo `static const` olduğu için `.rodata`'ya, yani Flash'a yerleşmeli. Kart sürümünde bakalım:

![shell.elf: nm ile cmd_ fonksiyonlarının ve commands tablosunun adresleri; objdump ile tablonun ilk 48 byte'ı](../images/pointers/10_shell_table.png)

`commands` `0x0800 0678`'de, küçük `r` harfi: `.rodata`, dosyaya özel. Her satırı 12 byte (üç işaretçi). İlk satırı little-endian olarak oku: `f4050008 f4050008 91000008` → `name = 0x0800 05F4`, `usage = 0x0800 05F4`, `handler = 0x0800 0091`. İki ilginç gözlem:

- `handler` = `cmd_help`'in adresi (`0x0800 0090`) + 1: Thumb biti ([7.8](#c7-78-fonksiyon-adresleri-ve-callbackler)).
- `name` ve `usage` aynı adres: ikisi de `"help"` metni ve derleyici aynı metni bir kez sakladı.

Tablo RAM'de olsaydı, bir tampon taşması `handler` alanını ezebilir ve bir sonraki komutta işlemciyi rastgele bir adrese gönderebilirdi. Flash'taki tablo çalışma anında bozulamaz.

### <a name="c7-kartta-test"></a>Kartta test

```bash
make flash
```

Kartta betik sırayla çalışır: yeşil LED yanar, kırmızı LED 3 kez yanıp söner, turuncu yanar, mavi 2 kez yanıp söner, turuncu ve yeşil söner; yarım saniye sonra betik baştan başlar.

<b>Genişletme:</b>

1. `led all on|off` komutunu ekle. Kaç dosyayı değiştirmen gerekti?
2. Tabloyu `name` alanına göre alfabetik sırala ve `find_command`'ı ikili aramaya (binary search) çevir. Bu, kaç komuttan sonra fark eder?
3. Her komuta bir `uint8_t min_args, max_args` alanı ekle ve argüman sayısı kontrolünü işleyicilerden alıp `cmd_execute`'a taşı.

---

## <a name="c7-713-teorik-değerlendirme-soruları"></a>7.13 Teorik Değerlendirme Soruları

1. `int x = 5; int *p = &x;` sonrası `p`, `*p`, `&p` ve `&x` ifadelerinin her biri neyi verir?
2. `uint32_t *p` `0x2000 0000`'ı gösteriyorsa `p + 3` hangi adrestir? `(uint8_t *)p + 3` ve `(uint32_t)p + 3` ne olur?
3. `a[i]` ifadesi standarda göre neye eşittir? `i[a]` neden derlenir?
4. Bir dizi ile bir işaretçi arasında üç fark say.
5. `void f(char s[100])` fonksiyonunun içinde `sizeof(s)` kaçtır (Cortex-M4)? Neden?
6. `*p++`, `(*p)++` ve `++*p` ifadelerini açıkla.
7. `char a[] = "STM32";` ve `const char *b = "STM32";` için `sizeof(a)`, `sizeof(b)`, `strlen(a)` ve `strlen(b)` kaçtır (Cortex-M4)? Hangisi Flash'ta?
8. `memcpy` ile `memmove` arasındaki fark nedir? `memmove` çakışmayı nasıl çözer?
9. `const int *p`, `int *const p` ve `const int *const p` için hangi atamalar yasaktır?
10. Bir fonksiyonun çağıranın işaretçisini değiştirebilmesi için parametre tipi ne olmalıdır? Bir örnek ver.
11. `void *` ile neden doğrudan `*p` veya `p + 1` yapılamaz?
12. `(volatile uint32_t *)0x40020C00 + 0x14` hangi adresi gösterir? Doğrusu nedir?
13. Vektör tablosundaki adresler neden tek sayıdır?
14. STM32F4'te `*(uint32_t *)0` okuması ne döndürür? Neden hata oluşmaz?
15. Cortex-M4'te hizasız bir adresten `LDR` ve `LDRD` ile okumanın sonucu nedir?

### <a name="c7-cevap-anahtarı"></a>Cevap Anahtarı

1. `p`: x'in adresi; `*p`: 5 (x'in değeri); `&p`: p'nin kendi adresi; `&x`: x'in adresi (`p` ile aynı).
2. `p + 3` = `0x2000 000C` (3 × 4 byte). `(uint8_t *)p + 3` = `0x2000 0003` (byte işaretçisi). `(uint32_t)p + 3` = `0x2000 0003` ama bir işaretçi değil, tamsayıdır.
3. `*((a) + (i))`. Toplama değişmeli olduğu için `*((i) + (a))` de aynıdır; `i[a]` bunun yazımıdır.
4. (1) `sizeof`: dizi bütün elemanların boyutu, işaretçi adres boyutu (4). (2) Dizinin adı atanamaz, işaretçi atanabilir. (3) Dizi elemanları kendisinde saklar, işaretçi başka yerdeki veriyi gösterir. (Ayrıca `&a`'nın tipi diziye işaretçidir.)
5. `sizeof(s)` = 4. Parametrede dizi bildirimi işaretçiye dönüşür (`char *s`); `100` yok sayılır.
6. `*p++`: `*p`'yi verir, sonra `p`'yi ilerletir. `(*p)++`: gösterilen değeri artırır (eski değeri verir), `p` değişmez. `++*p`: gösterilen değeri artırır ve yeni değeri verir.
7. `sizeof(a)` = 6 (5 karakter + `'\0'`), `sizeof(b)` = 4 (işaretçi), `strlen` ikisinde de 5. `a` (global ise) RAM'dedir, ilk değeri Flash'tan kopyalanır; `b`'nin gösterdiği metin Flash'tadır (`.rodata`).
8. `memcpy`'de bölgeler çakışırsa davranış tanımsızdır; `memmove` çakışmada da doğrudur. Hedef kaynaktan önceyse baştan sona, sonraysa sondan başa kopyalar; böylece henüz okunmamış byte'lar ezilmez.
9. `const int *p`: `*p = ...` yasak. `int *const p`: `p = ...` yasak. `const int *const p`: ikisi de yasak.
10. İşaretçinin işaretçisi: `T **`. Örnek: `parse_number(const char **pp)` okuduğu kadar `*pp`'yi ilerletir; bağlı listede başı değiştirebilen `remove_all(struct node **pp, ...)`.
11. `void`'in boyutu yoktur; derleyici kaç byte okuyacağını ve `+ 1`'in kaç byte ilerleteceğini bilemez. (GCC aritmetiğe eklenti olarak 1 byte ile izin verir.)
12. `0x4002 0C00 + 0x14 × 4 = 0x4002 0C50`. Doğrusu `(volatile uint32_t *)(0x40020C00u + 0x14u)` = `0x4002 0C14`.
13. Cortex-M Thumb kodu çalıştırır; bir dallanma adresinin en düşük biti 1 olmalıdır (Thumb durumu). Derleyici ve linker fonksiyon adreslerini bu şekilde üretir. Bit 0 olursa UsageFault (INVSTATE) oluşur.
14. Vektör tablosunun ilk kelimesini (başlangıç SP değeri, kartımızda `0x2002 0000`). Açılışta Flash `0x0000 0000` adresine de eşlenir; bu adres geçerli ve okunabilirdir.
15. `LDR` çalışır (donanım erişimi böler, daha yavaştır; `UNALIGN_TRP = 1` ise fault). `LDRD` her durumda UsageFault üretir.

---

## <a name="c7-714-uygulamalı-lab-ve-kodlama-soruları"></a>7.14 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/07_pointers/lab/`](../code/07_pointers/lab/). Hepsi bilgisayarda derlenip çalışır.

<b>Lab 6.1 — Çıktıyı tahmin et.</b> [`predict.c`](../code/07_pointers/lab/predict.c)'deki 12 satırın çıktısını önce kâğıda yaz, sonra çalıştır. Derlerken çıkan uyarıyı da açıkla.

```c
uint32_t w[4] = { 0x11223344u, 0x55667788u, 0x99AABBCCu, 0xDDEEFF00u };
uint32_t *pw = w;
uint8_t  *pb = (uint8_t *)w;
uint16_t *ph = (uint16_t *)&w[1];

(a) *(pw + 2)    (b) *(pb + 2)    (c) pb[4]    (d) *ph    (e) ph[1]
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

<b>Çözüm:</b> (a) `0x99AABBCC`: 2 eleman ileri. (b) `0x22`: little-endian; `w[0]`'ın byte'ları bellekte `44 33 22 11`. (c) `0x88`: 4. byte, `w[1]`'in en düşük byte'ı. (d) `0x7788`, (e) `0x5566`: `w[1]`'in alt ve üst yarısı. (f) 3 (eleman), (g) 12 (byte). (h) `G`, sonra `p` → `P`. (i) `p` önce `I`'ya ilerler: `I`. (j) `I` bir artar: `J`. (k) `GPJO`. (l) 5. Uyarı, (d) ve (e) satırlarındaki strict aliasing ihlalinden geliyor ([7.9](#c7-79-tehlikeli-adresler-null-sarkan-hizasız)): `uint32_t` dizisine `uint16_t *` ile erişmek tanımsız davranıştır; bu derlemede sonuç doğru çıktı ama derleyici okumayı ilklendirmeden önceye taşımakta serbesttir. `uint8_t *` ile yapılan (b) ve (c) ise güvenlidir. Düzeltme: `uint16_t h; memcpy(&h, (uint8_t *)&w[1], 2);`.

<b>Lab 6.2 — Bildirim yaz.</b> [`decl.c`](../code/07_pointers/lab/decl.c)'de her satırın üstünde Türkçe bir tarif var. Satırı sil, tarife göre bildirimi kendin yaz ve `make decl` ile derle. Dosya, her bildirimi `typedef`'lerle adım adım kurulmuş doğru tiple karşılaştırır (`__builtin_types_compatible_p`); yanlış yazarsan `_Static_assert` derlemeyi durdurur.

| | Tarif |
|---|---|
| (a) | int'e işaretçi dizisi, 4 eleman |
| (b) | 4 elemanlı int dizisine işaretçi |
| (c) | 4 elemanlı, her biri int alıp int döndüren fonksiyon işaretçisi dizisi |
| (d) | int alıp, "int alıp int döndüren fonksiyon işaretçisi" döndüren fonksiyona işaretçi |
| (e) | Sabit adresli, salt okunur 32 bitlik register'a sabit işaretçi |
| (f) | 16 elemanlı, Flash'ta duran sabit vektör tablosu |
| (g) | char işaretçisine işaretçi |

<b>Çözüm:</b> (a) `int *a[4];` (b) `int (*b)[4];` (c) `int (*c[4])(int);` (d) `int (*(*d)(int))(int);` (e) `volatile const unsigned *const e = ...;` (f) `void (*const f[16])(void);` (`typedef` ile: `handler_t const f[16];`) (g) `char **g;`. (d) gibi bildirimler gerçek kodda `typedef`'siz yazılmamalıdır: `typedef int (*int_fn_int)(int); int_fn_int (*d)(int);` çok daha okunur.

<b>Lab 6.3 — `memmove` yaz.</b> `memcpy`'yi kullanmadan, geçici dizi ayırmadan `my_memmove(void *dst, const void *src, size_t n)` yaz. Hem sağa hem sola kaydırmayı ve `dst == src` durumunu test et.

<b>Çözüm:</b> [7.3](#c7-73-dizgiler-ve-kendi-string-fonksiyonlarımız)'te ve [`mystring.c`](../code/07_pointers/mystring.c)'de. Test: `my_memmove(a + 2, a, 7)` → `"121234567"`, `my_memmove(a, a + 2, 7)` → `"345678989"`. Not: İlgisiz iki nesnenin adreslerini `<` ile karşılaştırmak standarda göre tanımsızdır; pratikte bütün düz adres uzaylı sistemlerde (Cortex-M dahil) çalışır ve kütüphane gerçeklemeleri de böyle yazılır. Tam taşınabilir sürüm `uintptr_t`'ye çevirip karşılaştırır.

<b>Lab 6.4 — Bağlı listeyi ters çevir.</b> Tek yönlü bir bağlı listeyi, yeni düğüm ayırmadan, yerinde ters çeviren `struct node *reverse(struct node *head)` fonksiyonunu yaz. Ardından değeri `v` olan bütün düğümleri silen `remove_all`'u baş düğüm için özel durum yazmadan gerçekle.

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

O(n) zaman, O(1) ek bellek. Kenar durumlar: boş liste (`NULL` döner), tek düğüm (kendisi döner). Özyinelemeli çözüm daha kısadır ama her düğüm için bir stack çerçevesi harcar; 1000 düğümlük bir liste küçük bir MCU stack'ini taşırabilir ([Bölüm 9](#c9-bölüm-9--bellek-yönetimi-stack-heap-ve-statik-bellek)). `remove_all` için [7.5](#c7-75-adresin-adresi-adres-dizileri-ve-çok-boyutlu-diziler)'e bak.

<b>Lab 6.5 — Hata avı.</b> [`ptr_bugs.c`](../code/07_pointers/lab/ptr_bugs.c)'deki beş fonksiyonun her birinde bir işaretçi hatası var. Hataları bul; GCC'nin hangilerini yakaladığına bak ve düzelt.

```c
char *to_upper_copy(const char *s)        /* (1) yerel char out[32] döndürüyor */
void swap(int a, int b)                   /* (2) */
uint32_t checksum(const uint8_t buf[64])  /* (3) sizeof(buf) kullanıyor */
void make_msg(char *dst)                  /* (4) char *msg = "LED ON"; msg[0] = 'l'; */
int average(const int *p, int n)          /* (5) for (i = 0; i <= n; i++) */
```

![make ptr_bugs: GCC yerel değişken adresini döndürmeyi, parametrede sizeof'u ve -Wwrite-strings ile metin sabitine const'suz işaretçiyi yakalıyor](../images/pointers/13_lab_bugs.png)

```bash
make ptr_bugs
```

<b>Çözüm</b> ([`ptr_fixed.c`](../code/07_pointers/lab/ptr_fixed.c)):

1. Sarkan işaretçi: tamponu çağıran versin: `char *to_upper_copy(char *out, size_t size, const char *s)`. GCC yakaladı.
2. `swap` kopyaları takas ediyor, çağıranın değişkenleri değişmiyor. `void swap(int *a, int *b)`. GCC yakalayamaz: kod geçerli C, sadece yanlış.
3. `sizeof(buf)` işaretçinin boyutu: uzunluğu parametre olarak al. GCC yakaladı.
4. Metin sabitine yazma: `char msg[] = "LED ON";`. GCC ancak `-Wwrite-strings` ile uyardı (görüntüde); `-fanalyzer` da "write to string literal" der.
5. `i <= n` bir eleman fazla okuyor (off-by-one): `i < n`. GCC yakalayamaz; bu tür hatalar için birim testi ve sınır denetleyicileri (bilgisayarda `-fsanitize=address`) gerekir.

Ders: Derleyici uyarıları hataların bir kısmını bulur. Hepsini bulmaz; bu yüzden uyarıları açık tut, statik analiz kullan ve test yaz.

<b>Lab 6.6 — Register adresi.</b> RM0090'den `GPIOA_IDR` ve `RCC_AHB1ENR`'nin adreslerini bul. Mavi butonun (PA0) durumunu okuyan bir makro ve fonksiyon yaz. Sonra şu satırdaki hatayı bul:

```c
#define GPIOA_IDR   (*(volatile uint32_t *)0x40020000u + 0x10u)
```

<b>Çözüm:</b> GPIOA tabanı `0x4002 0000` (Tablo 1), `IDR` ofseti `0x10` (RM0090 8.4.5) → `0x4002 0010`. `RCC` tabanı `0x4002 3800`, `AHB1ENR` ofseti `0x30` → `0x4002 3830`.

```c
#define GPIOA_IDR   (*(volatile uint32_t *)(0x40020000u + 0x10u))

static inline bool button_pressed(void)
{
    return (GPIOA_IDR & (1u << 0)) != 0u;       /* IDR0: PA0 */
}
```

Hatalı makroda parantez yanlış yerde: `*` önce `0x40020000`'daki register'ı (`GPIOA_MODER`) okuyor, sonra okunan <b>değere</b> 0x10 ekliyor. Makro artık bir nesne değil bir değer; `GPIOA_IDR = 5;` derlenmez, okuma ise yanlış register'dan ve 16 fazlasıyla döner. Bu, makroların bütün gövdesini paranteze almanın sebebidir ([Bölüm 10](#c10-bölüm-10--önişlemci-makrolar-ve-inline-fonksiyonlar)).

---

## <a name="c7-715-mülakat-soruları-ve-cevapları"></a>7.15 Mülakat Soruları ve Cevapları

<b>S1. İşaretçi nedir? `sizeof(int *)` ve `sizeof(char *)` kaçtır?</b>

<b>İdeal cevap:</b> Değeri bir bellek adresi olan değişkendir; tipi, o adreste ne tür bir nesne olduğunu ve işaretçi aritmetiğinin kaç byte ilerleyeceğini belirler. Boyutu gösterilen tipten bağımsızdır, adres genişliğine bağlıdır: Cortex-M gibi 32 bitlik bir sistemde 4, 64 bitlik bir bilgisayarda 8 byte. Tamsayı olarak saklanacaksa `uintptr_t` kullanılır.

<b>Sık yapılan hata:</b> `sizeof(char *)`'ın 1 olduğunu söylemek; ya da `int *`'ın boyutunu `int`'in boyutuyla karıştırmak.

---

<b>S2. Dizi ile işaretçi aynı şey midir?</b>

<b>İdeal cevap:</b> Hayır. Dizi elemanları kendisinde tutan bir bellek bloğudur; işaretçi başka yerdeki veriyi gösteren bir adrestir. Karışmalarının sebebi, dizinin adının çoğu ifadede ilk elemanın adresine dönüşmesi ve `a[i]`'nin `*(a + i)` ile tanımlanmasıdır. Farklar: `sizeof` (dizi bütün blok, işaretçi 4 byte), dizi adı atanamaz, `&a`'nın tipi `int (*)[N]`'dir. Fonksiyon parametresinde dizi gerçekten işaretçiye dönüşür; bu yüzden `sizeof` orada işe yaramaz ve uzunluk ayrıca verilir. Klasik bir link tuzağı da bir dosyada `char buf[16];` tanımlayıp diğerinde `extern char *buf;` bildirmektir: ikinci dosya dizinin ilk 4 byte'ını adres sanar.

<b>Mülakatçı neyi ölçüyor?</b> Dönüşüm kuralını (decay) ve bunun `sizeof` ile parametrelerdeki sonuçlarını bilip bilmediğini.

---

<b>S3. (Canlı kodlama) `memcpy` yaz. Sonra çakışan bölgelerde de çalışacak şekilde değiştir.</b>

<b>İdeal cevap:</b>

```c
void *my_memcpy(void *dst, const void *src, size_t n)
{
    uint8_t *d = dst;
    const uint8_t *s = src;
    while (n--) {
        *d++ = *s++;
    }
    return dst;
}
```

Çakışma için `memmove`: hedef kaynaktan sonraysa sondan başa kopyala ([7.3](#c7-73-dizgiler-ve-kendi-string-fonksiyonlarımız)). Konuşulması gerekenler: `const` kaynak, `void *` parametreler ve içeride `uint8_t *`, `n == 0` kenar durumu, dönüş değeri, `memcpy`'de çakışmanın tanımsız olduğu. İyileştirme: adresler hizalıysa 4'er byte kopyalamak (hizalama kontrolü `((uintptr_t)d | (uintptr_t)s) & 3u`), kalanları byte byte bitirmek. Gömülü bir ayrıntı: bu fonksiyon `-O2`'de kendini çağıran koda dönüşebilir; `-fno-tree-loop-distribute-patterns` ile derlenmelidir.

<b>Sık yapılan hata:</b> `void *` üzerinde doğrudan `*d++ = *s++` yazmak (derlenmez); `memmove`'da yönü ters seçmek.

---

<b>S4. (Canlı kodlama) Tek yönlü bağlı listeyi ters çevir.</b>

<b>İdeal cevap:</b> Üç işaretçiyle yerinde, O(n) zaman ve O(1) bellek ([Lab 6.4](#c7-714-uygulamalı-lab-ve-kodlama-soruları)). Önce `next`'i sakla, sonra bağı `prev`'e çevir, sonra ikisini ilerlet; döngü bitince yeni baş `prev`'dir. Boş ve tek elemanlı listeyi test et. Özyinelemeli çözümü de bildiğini ama gömülü sistemde stack derinliği yüzünden tercih etmediğini söyle.

<b>Mülakatçı neyi ölçüyor?</b> İşaretçileri kaybetmeden sırayla güncelleyebilmeni, kenar durumları kendiliğinden düşünmeni ve kodu örnek bir listeyle elde "çalıştırmanı".

---

<b>S5. Şu bildirimleri oku: `int (*fp[4])(int);`, `int *(*fp2)(char *);`, `void (*signal(int sig, void (*handler)(int)))(int);`</b>

<b>İdeal cevap:</b> Sağ-sol kuralıyla: (1) `fp`, 4 elemanlı bir dizi; elemanları int alıp int döndüren fonksiyonlara işaretçi (atlama tablosu). (2) `fp2`, char işaretçisi alıp int işaretçisi döndüren bir fonksiyona işaretçi. (3) `signal`, bir int ve bir "int alıp void döndüren fonksiyon işaretçisi" alan, aynı türden bir fonksiyon işaretçisi döndüren bir fonksiyondur. Gerçek kodda bunları `typedef void (*sighandler_t)(int); sighandler_t signal(int, sighandler_t);` diye yazardım.

<b>Sık yapılan hata:</b> `int *fp[4](int)` gibi parantezsiz yazmak: "fonksiyon dizisi" C'de geçersizdir.

---

<b>S6. Mutlak adres 0x20000000'a 16 bitlik 0xAA55 değerini yaz. (Nigel Jones'un "0x67a9 adresine 0xaa55 yaz" sorusunun Cortex-M sürümü.)</b>

<b>İdeal cevap:</b>

```c
*(volatile uint16_t *)0x20000000u = 0xAA55u;
```

Açıklama: tamsayı önce `volatile uint16_t *`'a çevrilir, sonra `*` ile yazılır. `uint16_t` çünkü değer 16 bit; `volatile` çünkü adresler genellikle donanımdır ve derleyici "kimse okumuyor" diye yazmayı silmemelidir; adres 2'ye bölündüğü için erişim hizalıdır. Derleyici bunu tek bir `STRH` komutuna çevirir. Okunurluk için: `#define SRAM_FLAG (*(volatile uint16_t *)0x20000000u)` ve `SRAM_FLAG = 0xAA55u;`. Orijinal sorudaki `0x67a9` tek bir adrestir: orada `uint16_t` yazmak hizasız erişimdir; Cortex-M4'te `STRH` ile çalışır ama yavaştır, Cortex-M0'da HardFault verir. Bunu söylemek artı puandır.

---

<b>S7. `const char *p`, `char const *p`, `char *const p` ve `const char *const p` arasındaki fark nedir?</b>

<b>İdeal cevap:</b> İlk ikisi aynıdır: gösterilen karakterler `const`, işaretçi değiştirilebilir (salt okunur metin parametresi). Üçüncüsü: işaretçi `const`, karakterler değiştirilebilir (sabit bir tampon). Dördüncüsü: ikisi de `const` (Flash'taki sabit metin tablosu). Kural: `const` `*`'ın solundaysa veriye, sağındaysa işaretçiye aittir; bildirimi sağdan sola oku.

---

<b>S8. `void *` nedir, nerede kullanırsın? `void *` üzerinde aritmetik yapılabilir mi?</b>

<b>İdeal cevap:</b> Tipi belirtilmemiş bir nesneye işaretçidir; her nesne işaretçisi ona ve geri dönüştürülebilir (C'de cast gerekmeden). Her tiple çalışan fonksiyonlarda kullanılır: `memcpy`, `memset`, `qsort`, `malloc`'un dönüşü, callback'lere verilen kullanıcı bağlamı (`void *ctx`), RTOS kuyruk API'leri. Erişmeden önce gerçek tipe çevrilir. Aritmetik standart C'de yoktur (boyutu bilinmez); GCC eklenti olarak byte aritmetiği yapar. Taşınabilir kodda `uint8_t *` kullanılır. Ayrıca fonksiyon işaretçileri `void *`'a standart olarak dönüştürülemez.

---

<b>S9. NULL işaretçiye erişirsen ne olur? Bir MCU'da durum farklı mıdır?</b>

<b>İdeal cevap:</b> C standardına göre tanımsız davranıştır. Masaüstünde işletim sistemi 0 sayfasını eşlemediği için program "segmentation fault" ile durur. STM32F4'te 0 adresi açılış belleğinin (normalde Flash'ın) aynasıdır; okuma hata vermez ve vektör tablosunun ilk kelimesini (başlangıç SP) döndürür, yazma Flash denetleyicisinde iptal edilir. Yani hata sessizdir. Korunma: NULL döndürebilen her fonksiyonun sonucunu kontrol etmek, işaretçileri NULL ile başlatmak ve `free` sonrası NULL yapmak; daha güçlüsü MPU ile 0 bölgesine erişimi kapatıp NULL erişimini MemManage fault'a çevirmek. NULL fonksiyon işaretçisini çağırmak Cortex-M'de UsageFault/HardFault ile sonuçlanır.

<b>Mülakatçı neyi ölçüyor?</b> Bellek haritasını ve masaüstü varsayımlarının MCU'da geçerli olmadığını bilmeni.

---

<b>S10. Fonksiyon işaretçilerini gömülü sistemde nerede kullanırsın?</b>

<b>İdeal cevap:</b> (1) Vektör tablosu: kesme işleyicilerinin adresleri, `const` bir fonksiyon işaretçisi dizisi. (2) Callback'ler: sürücü olay olunca (veri geldi, DMA bitti, buton basıldı) uygulamanın kaydettiği fonksiyonu çağırır; katmanlar birbirinden ayrılır. (3) Atlama tabloları: komut/mesaj koduna göre işleyici seçmek. (4) Durum makineleri: her durumun giriş/işleme fonksiyonu tabloda. (5) Sürücü arayüzleri: `struct uart_ops { int (*write)(...); int (*read)(...); }` ile aynı API'nin farklı donanımlar için gerçeklenmesi (Linux çekirdeğinin `file_operations`'ı gibi). Dikkat edilecekler: çağırmadan önce NULL kontrolü, tablo indeksinin sınır kontrolü, tabloların `const` (Flash'ta) olması ve Thumb biti.

---

<b>S11. `char s[] = "hello";` ve `char *p = "hello";` için `sizeof` ve `strlen` kaçtır? Hangisinde `s[0] = 'H'` yapılabilir?</b>

<b>İdeal cevap:</b> `sizeof(s)` = 6 (sonlandırıcı dahil), `strlen(s)` = 5. `sizeof(p)` = işaretçi boyutu (Cortex-M'de 4), `strlen(p)` = 5. `s` değiştirilebilir bir dizidir; `p` ise bir metin sabitini gösterir ve ona yazmak tanımsız davranıştır (kartta Flash'tadır). Doğru bildirim `const char *p = "hello";`; `-Wwrite-strings` bu hatayı yakalar.

---

<b>S12. Cortex-M4'te hizasız erişim ne olur? Bir sensör paketinin 1. byte'ından başlayan `uint32_t`'yi nasıl okursun?</b>

<b>İdeal cevap:</b> Cortex-M4 `LDR`/`STR`/`LDRH`/`STRH` için hizasız erişimi donanımda destekler (daha yavaş, ve `CCR.UNALIGN_TRP` ile kapatılabilir); `LDRD`, `STRD`, `LDM`, `STM` ise hizasız adreste UsageFault verir. Hangi komutun üretileceğine derleyici karar verdiği için `*(uint32_t *)&buf[1]` hem hizalama hem strict aliasing açısından güvensizdir. Doğrusu `memcpy(&v, &buf[1], 4);` (GCC bunu tek komuta çevirir) veya byte'ları kaydırarak birleştirmek: `v = buf[1] | (buf[2] << 8) | ((uint32_t)buf[3] << 16) | ((uint32_t)buf[4] << 24);`. İkinci yol paketin byte sırasını da açıkça belirler ([Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim), endianness).

<b>Mülakatçı neyi ölçüyor?</b> Mimari bilgiyi (hangi komut fault verir) C kuralıyla (aliasing) birleştirip taşınabilir bir çözüm üretebilmeni.

---

## <a name="c7-716-kaynakça"></a>7.16 Kaynakça

<b>Standartlar ve belgeler</b>

- ISO/IEC 9899:2011 (C11), taslak N1570. §6.3.2.1 (dizi → işaretçi dönüşümü), §6.3.2.3 (işaretçi dönüşümleri, null işaretçi), §6.5 paragraf 7 (strict aliasing), §6.5.2.1 (dizi indeksleme), §6.5.6 (işaretçi aritmetiği), §6.7.6 (bildiriciler), §7.24.2 (`memcpy`, `memmove`, `strcpy`).
- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 2.3 Tablo 1 (register sınır adresleri), 2.4 (açılış yapılandırması ve 0 adresinin eşlenmesi), 3.6.4 (Flash programlama hataları, `PGSERR`), 8.4.5–8.4.6 (`GPIOx_IDR`, `GPIOx_ODR`).
- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.3.4 (vektör tablosu), 3.3.5 (adres hizalama), 4.4.7 (`CCR`, `UNALIGN_TRP`).
- GCC belgeleri: [`-ffreestanding`, `-fno-tree-loop-distribute-patterns`](https://gcc.gnu.org/onlinedocs/gcc/Optimize-Options.html), [`-fanalyzer`](https://gcc.gnu.org/onlinedocs/gcc/Static-Analyzer-Options.html), `-Wwrite-strings`, `-Wpointer-arith`.
- MISRA C:2023, Rule 11.x (işaretçi dönüşümleri), Rule 18.1–18.6 (işaretçi aritmetiği ve ömrü), Rule 21.x (kütüphane fonksiyonları).

<b>Kitaplar ve makaleler</b>

- Brian W. Kernighan, Dennis M. Ritchie, <i>The C Programming Language</i>, 2. baskı, Bölüm 5 ("Pointers and Arrays"): `strcpy`'nin `while ((*s++ = *t++))` sürümü buradan gelir.
- Peter van der Linden, <i>Expert C Programming: Deep C Secrets</i>, Bölüm 3 (bildirimleri okumak), Bölüm 4 ve 9 ("arrays and pointers are not the same").
- Kenneth Reek, <i>Pointers on C</i>, Bölüm 6 ve 13.
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions for Would-be Embedded Programmers"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/) (soru 7: bildirimler, soru 12: mutlak adrese yazmak).
- Nigel Jones, ["Efficient C Tip: Use lookup tables of function pointers"](https://embeddedgurus.com/stack-overflow/) ve "Jump tables via function pointer arrays in C/C++", Embedded Systems Programming, 1999.
- Linus Torvalds, TED 2016 röportajı: işaretçinin işaretçisiyle bağlı listeden özel durumsuz silme ("good taste" örneği).
- John Regehr, ["The Strict Aliasing Situation is Pretty Bad"](https://blog.regehr.org/archives/1307).
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı. Bölüm 6.6 (hizasız erişim), Bölüm 7.5 (vektör tablosu).
- Interrupt (Memfault), ["How to write a bootloader from scratch"](https://interrupt.memfault.com/blog/how-to-write-a-bootloader-from-scratch) (vektör tablosundan uygulamaya atlamak).


<div class="page-break"></div>

# <a name="c8-bölüm-8--struct-union-bit-field-ve-register-haritalama"></a>Bölüm 8 — Struct, Union, Bit-field ve Register Haritalama

> <b>Bu bölümde:</b>
> - Yapıları (struct) tanımlamayı, ilk değer vermeyi, kopyalamayı ve fonksiyonlara geçirmeyi öğreneceksin.
> - `sizeof`'un neden alanların toplamından büyük çıktığını C standardı ve Arm'ın çağrı standardı (AAPCS) üzerinden okuyacak, yerleşimi GDB'ye alan alan sorduracaksın.
> - `packed` yapıların bedelini Cortex-M4 ve Cortex-M0 kodunu karşılaştırarak göreceksin.
> - Birliklerle (union) aynı belleğe farklı tiplerle bakmayı ve etiketli birlikleri öğreneceksin.
> - Bit-field'ların register haritalamada neden tehlikeli olduğunu assembly'de göreceksin.
> - RM0090'deki register haritalarından kendi `stm32f407xx.h` başlığını yazacak, ofsetleri `_Static_assert` ile derleme anında doğrulayacaksın.
> - Bir sensör paketini union ve struct ile ayrıştıracak, LED'leri kendi başlığınla süreceksin.
>
> <b>Ön koşul:</b> [Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim) — endianness, [Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler) — maskeler, [Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri) — işaretçiler ve register erişimi.

---

## <a name="c8-81-yapılar-ve-typedef"></a>8.1 Yapılar ve `typedef`

Yapı (struct), farklı tiplerdeki değişkenleri tek bir isim altında toplar. Bir sensör ölçümünü düşün: kanal, zaman damgası ve değer. Üç ayrı değişken yerine:

```c
typedef struct {
    uint8_t  channel;
    uint32_t timestamp;
    int16_t  value;
} sample_t;
```

`typedef` yapıya kısa bir ad verir; böylece her yerde `struct sample` yerine `sample_t` yazılır. İki yazım tarzı da yaygındır; Linux çekirdeği `struct` anahtar kelimesini görünür tutmayı tercih eder, CMSIS ve ST kütüphaneleri `typedef` kullanır. Bu kitapta register yapıları için CMSIS'e benzer şekilde `typedef` kullanacağız.

[`structs.c`](../code/08_structs/structs.c) temel işlemleri gösteriyor:

```c
sample_t a = { .channel = 2, .timestamp = 1000, .value = -5 };   /* adlı ilk değer (C99) */
sample_t b = a;                                                  /* bütün yapı kopyalanır */
b.value = 7;
sample_t *p = &b;
p->channel = 3;                                                  /* (*p).channel ile aynı */
```

- <b>Adlı ilk değer</b> (designated initializer) alanları sırasından bağımsız ve okunur kılar; belirtilmeyen alanlar 0 olur.
- Yapılar `=` ile kopyalanabilir, fonksiyondan değer olarak döndürülebilir. Kopyalama bütün byte'ları taşır; büyük yapılarda bu pahalıdır.
- `p->alan`, `(*p).alan`'ın kısaltmasıdır.

Bir yapıyı fonksiyona <b>değerle</b> vermek bütün yapıyı stack'e kopyalar. Gömülü kodda yapılar neredeyse her zaman `const` işaretçiyle geçirilir: sadece 4 byte'lık adres taşınır ve fonksiyonun yapıyı değiştirmeyeceği söz verilir.

```c
static void print_sample(const sample_t *s);
```

---

## <a name="c8-82-hizalama-ve-dolgu-sizeof-neden-büyük-çıkar"></a>8.2 Hizalama ve Dolgu: `sizeof` Neden Büyük Çıkar?

`sample_t`'nin alanları 1 + 4 + 2 = 7 byte. `sizeof` ise 12 diyor:

![structs programının çıktısı: sizeof(sample_t) 12, alanların ofsetleri 0, 4 ve 8; memset ile farklı doldurulmuş iki yapının memcmp ile farklı, alan alan karşılaştırmayla eşit çıkması](../images/structs/01_structs.png)

```bash
cd ~/Embedded_System/code/08_structs
make structs
./structs
```

Sebep <b>hizalama</b>dır (alignment). İşlemci 4 byte'lık bir değeri 4'ün katı olan bir adreste en hızlı okur ([7.9](#c7-79-tehlikeli-adresler-null-sarkan-hizasız)). Derleyici bu yüzden her alanı kendi hizasına oturtur ve arada boşluk kalırsa <b>dolgu</b> (padding) byte'ları ekler. C standardı bunun kurallarını genel olarak koyar:

![C11 6.7.2.1 paragraf 14-17: üyeler bildirim sırasıyla artan adreslerde, yapının içinde dolgu olabilir ama başında olamaz, sonunda da dolgu olabilir](../images/structs/c11_struct_layout.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.7.2.1 paragraf 14–17, s. 115</sub>

① Üyeler bildirildikleri sırayla, artan adreslere yerleşir; derleyici sırayı değiştiremez. ② Yapının içinde adsız dolgu olabilir, ama <b>başında</b> olamaz: yapının adresi ilk üyesinin adresidir. ③ Yapının <b>sonunda</b> da dolgu olabilir.

Her tipin hizasının ne olduğunu ve yapının hizasının nasıl hesaplanacağını ise platformun çağrı standardı söyler. Cortex-M için bu Arm'ın AAPCS32 belgesidir; temel tiplerin hizaları [4.5](#c4-45-cnin-tamsayı-tipleri-ve-boyutları)'teki tablodaydı (`uint16_t` 2, `uint32_t` 4, `double` ve `uint64_t` 8). Bileşik tipler için:

![AAPCS32 5.3.1-5.3.2: bir yapının hizası en çok hizalanan üyesinin hizasıdır; boyutu bu hizanın üyeleri tutmaya yeten en küçük katıdır; birliğin boyutu da en büyük üyeyi tutan en küçük kattır](../images/structs/aapcs_aggregates.png)

<sub>Kaynak: Arm IHI 0042 AAPCS32, 2024Q3, Bölüm 5.3.1 "Aggregates" ve 5.3.2 "Unions", s. 15</sub>

① Yapının hizası, en çok hizalanan üyesinin hizasıdır. ② Yapının boyutu, bu hizanın üyeleri tutmaya yeten <b>en küçük katıdır</b>; sondaki dolgu buradan gelir. ③ Birliğin boyutu da en büyük üyeyi tutan en küçük kattır.

`sample_t` için hesap:

```text
ofset 0      channel     (uint8_t, hiza 1)
ofset 1..3   dolgu       timestamp 4'ün katında başlamalı
ofset 4..7   timestamp   (uint32_t, hiza 4)
ofset 8..9   value       (int16_t, hiza 2)
ofset 10..11 dolgu       yapının hizası 4 -> boyut 4'ün katı olmalı: 12
```

Neden sonda da dolgu var? Bir `sample_t` dizisi düşün: ikinci eleman 12. byte'ta başlar. Boyut 10 olsaydı ikinci elemanın `timestamp`'i 14. byte'a, yani hizasız bir adrese düşerdi.

### <a name="c8-yerleşimi-derleyiciye-sormak"></a>Yerleşimi derleyiciye sormak

Hesabı elle yapmak yerine derleyicinin gerçekte ne yaptığına bakabilirsin. [`layout.c`](../code/08_structs/layout.c) birkaç yapıyı Cortex-M4 için `-g` (hata ayıklama bilgisi) ile derliyor; GDB'nin `ptype /o` komutu her alanın ofsetini, boyutunu ve aradaki boşlukları gösteriyor. Kart gerekmez, GDB sadece nesne dosyasındaki bilgiyi okur:

![make layout: GDB ptype /o ile sample_bad (3 byte boşluk, 3 byte sondaki dolgu, 12 byte), sample_good (8 byte), with_double (7 byte boşluk, 16 byte) ve sample_packed (6 byte) yapılarının yerleşimi](../images/structs/02_layout.png)

```bash
make layout
```

- `sample_bad` (1 + 4 + 1 byte): 3 byte boşluk + 3 byte sondaki dolgu = 12 byte. Alanların yarısı boşa.
- `sample_good`: <b>aynı alanlar, büyükten küçüğe sıralı</b>: 8 byte. Sadece sırayı değiştirmek 4 byte kazandırdı. 1000 elemanlık bir tampon için 4 KB, STM32F407'nin RAM'inin %2'si.
- `with_double`: `double`'ın hizası 8 olduğu için `id`'den sonra 7 byte boşluk, toplam 16.
- `sample_packed`: dolgu yok, 6 byte ([8.3](#c8-83-paketleme-ve-hizasız-erişimin-bedeli)).

Kural: <b>alanları hizası büyükten küçüğe sırala</b> (8, 4, 2, 1). GCC'ye dolgu eklediği her yeri sordurmak için `-Wpadded` vardır:

![make padded: GCC -Wpadded her dolgu için uyarı veriyor: padding struct to align timestamp, padding struct size to alignment boundary](../images/structs/03_padded.png)

```bash
make padded
```

`-Wpadded`'ı her zaman açık tutmak gürültülüdür (her dolgu bir hata değildir); yeni bir yapı tasarlarken veya bellek dar olduğunda kullan.

### <a name="c8-offsetof"></a>`offsetof`

Bir alanın yapının başından kaç byte uzakta olduğunu `<stddef.h>`'deki `offsetof(tip, alan)` makrosu verir. `structs` çıktısındaki `offsetof: channel=0 timestamp=4 value=8` satırı onunla üretildi. Register haritalamada ofsetleri doğrulamak için vazgeçilmezdir ([8.7](#c8-87-kendi-stm32f407xxh-başlığımız)).

### <a name="c8-dolgu-bytelarının-değeri-belirsizdir"></a>Dolgu byte'larının değeri belirsizdir

`structs` çıktısının üçüncü kısmı mülakatlarda sık sorulan bir tuzağı gösteriyor. `x` ve `y`'nin bütün alanları aynı; ama biri önce `0x00`, diğeri `0xEE` ile doldurulmuş. `memcmp` "FARKLI" diyor, çünkü dolgu byte'ları farklı. Yerel bir yapıda dolgu byte'larının değeri belirsizdir (stack'te önceden ne varsa). Bu üç sonuç doğurur:

- Yapıları `memcmp` ile karşılaştırma; alan alan karşılaştıran bir fonksiyon yaz.
- Bir yapıyı byte byte CRC'ye, şifrelemeye veya Flash'a yazıyorsan önce `memset(&s, 0, sizeof s)` ile sıfırla.
- Bir yapıyı olduğu gibi UART'tan veya ağdan gönderirsen dolgu byte'ları da (belki önceki bir verinin parçaları) gider ([8.11](#c8-811-mini-proje)).

---

## <a name="c8-83-paketleme-ve-hizasız-erişimin-bedeli"></a>8.3 Paketleme ve Hizasız Erişimin Bedeli

GCC'nin `__attribute__((packed))` özniteliği dolguyu tamamen kaldırır: alanlar art arda dizilir, yapının hizası 1 olur. Bir haberleşme protokolünün baytlarını birebir tarif etmek için caziptir. Bedeli ise derleyicinin alanlara hizasız erişmek zorunda kalmasıdır. [`packed.c`](../code/08_structs/packed.c) aynı fonksiyonu Cortex-M4 ve Cortex-M0 için derliyor:

![packed.lst ve packed_m0.lst: Cortex-M4 paketli yapıdaki ofset 1'deki alanı tek bir hizasız ldr.w ile okuyor, Cortex-M0 dört ldrb ve kaydırmalarla birleştiriyor; paketli alanın adresini almak Waddress-of-packed-member uyarısı veriyor](../images/structs/04_packed.png)

```bash
make packed.lst packed_m0.lst packed_warn
```

- Cortex-M4'te fark küçük: ofset 1'deki `timestamp` tek bir hizasız `ldr.w` ile okunuyor. Donanım bu erişimi ikiye böler; birkaç çevrim daha yavaştır ([7.9](#c7-79-tehlikeli-adresler-null-sarkan-hizasız)).
- Cortex-M0 hizasız erişimi hiç desteklemez: derleyici 4 ayrı byte okuyup kaydırarak birleştiriyor, 11 komut.
- Asıl tehlike işaretçide: paketli bir alanın adresini alırsan elinde `uint32_t *` tipinde ama hizasız bir işaretçi olur. Bu işaretçiyi alan kod (`memcpy`'ye değil de bir fonksiyona verilmiş olsun) alanın hizalı olduğunu varsayar; derleyici `LDRD`/`LDM` üretirse veya kod Cortex-M0'a taşınırsa HardFault. GCC bunu `-Waddress-of-packed-member` ile uyarıyor.

Paketli yapıları sadece <b>sınırda</b> kullan: dışarıdan gelen byte'ları tarif ederken. Programın içinde veriyi normal (hizalı) yapılarda tut. Mini projedeki ayrıştırıcı tam olarak böyle çalışıyor.

> [!WARNING]
> `packed` dolguyu kaldırır, <b>byte sırasını</b> değiştirmez. Paketli bir yapıyı big-endian bir protokolün (CAN'deki birçok sinyal, ağ başlıkları, birçok sensör) üzerine oturtursan çok byte'lı alanlar yanlış okunur. Endianness'ı her zaman ayrıca çöz ([Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)).

---

## <a name="c8-84-birlikler-aynı-belleğe-farklı-bakış"></a>8.4 Birlikler: Aynı Belleğe Farklı Bakış

Birlik (union), yapıya benzer ama bütün üyeleri <b>aynı adreste</b> başlar; boyutu en büyük üyesinin boyutudur (AAPCS'teki ③). Aynı anda sadece bir üyenin değeri anlamlıdır. [`unions.c`](../code/08_structs/unions.c) üç kullanımı gösteriyor:

![unions programı: 1.0f'nin bitleri 0x3F800000, -2.5f'nin işaret, üs ve kesir alanları; 0x11223344'ün byte'ları 44 33 22 11; etiketli birlikle sıcaklık, ivme ve metin mesajları](../images/structs/05_unions.png)

```bash
make unions
./unions
```

<b>1. Tip dönüştürme (type punning).</b> Bir `float`'ın bit desenini görmek veya bir byte dizisini sayı olarak okumak:

```c
typedef union {
    float    f;
    uint32_t u;
} float_bits_t;

float_bits_t fb = { .f = 1.0f };     /* fb.u = 0x3F800000 */
```

Bir üyeye yazıp başka bir üyeden okumak C'de tanımlı bir işlemdir:

![C11 6.5.2.3 dipnot 95: birliğin son yazılan üyesinden farklı bir üyesi okunursa, değerin ilgili kısmı yeni tipin nesne gösterimi olarak yeniden yorumlanır (type punning)](../images/structs/c11_union_punning.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.5.2.3 dipnot 95, s. 83</sub>

Yani [7.9](#c7-79-tehlikeli-adresler-null-sarkan-hizasız)'daki strict aliasing kuralının aksine, union ile tip dönüştürme C'de geçerlidir. (C++'ta tanımsızdır; C++ kodunda `memcpy` veya C++20 `std::bit_cast` kullanılır.) `memcpy` ile aynı iş her iki dilde de doğrudur ve derleyici onu da tek bir komuta çevirir; çıktıda iki yöntem aynı sonucu veriyor.

<b>2. Kelime ve byte'ları.</b> `union { uint32_t word; uint8_t bytes[4]; }` 32 bitlik bir değerin byte'larını gösterir: `0x11223344` için `44 33 22 11`. Bu, endianness'ı tespit etmenin klasik yoludur ([Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)). Sonuç işlemcinin byte sırasına bağlı olduğundan, bu yöntemle bir protokol paketi kurmak taşınabilir değildir.

<b>3. Etiketli birlik (tagged union).</b> Birlik, hangi üyenin geçerli olduğunu kendisi bilmez. Bu bilgiyi yanında bir `enum` taşır:

```c
typedef enum { MSG_TEMP, MSG_ACCEL, MSG_TEXT } msg_kind_t;

typedef struct {
    msg_kind_t kind;                           /* hangi üye geçerli? */
    union {                                    /* anonim birlik (C11) */
        int16_t temp_centi;
        struct { int16_t x, y, z; } accel;
        char    text[12];
    };
} msg_t;
```

Bir RTOS kuyruğunda farklı türde mesajları tek bir tiple taşımak veya bir komut yorumlayıcısında farklı argüman tiplerini saklamak için kullanılır. Boyut, en büyük üyeye göre belirlenir: `kind` 4 + birlik 12 = 16 byte. Çok farklı boyutlarda üyeler varsa en küçük mesaj bile en büyüğü kadar yer kaplar.

---

## <a name="c8-85-bit-fieldlar-ve-registerlar"></a>8.5 Bit-field'lar ve Register'lar

Bit-field, bir yapı alanının kaç bit kaplayacağını belirtir:

```c
typedef struct {
    uint32_t MODER0 : 2;     /* bit 1:0 ? */
    uint32_t MODER1 : 2;     /* bit 3:2 ? */
    uint32_t MODER2 : 2;
    uint32_t MODER3 : 2;
    uint32_t        : 24;    /* adsız alan: kalan bitler */
} moder_bits_t;
```

`GPIOA_MODER_BITS.MODER1 = 1;` yazmak maskelerden ve kaydırmalardan çok daha okunur görünür. Peki register haritalamada neden neredeyse hiç kullanılmaz? Çünkü bit-field'ların yerleşimini C standardı belirlemez:

![C11 6.7.2.1 paragraf 11: sığmayan bit-field'ın sonraki birime mi geçeceği, birim içindeki sıranın yüksekten düşüğe mi düşükten yükseğe mi olduğu gerçeklemeye bağlıdır; dipnot 125: int bit-field'ın işaretli olup olmadığı da gerçeklemeye bağlıdır](../images/structs/c11_bitfields.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.7.2.1 paragraf 11 ve dipnot 125, s. 114</sub>

① Bitlerin birim içinde <b>hangi uçtan</b> başlayarak yerleşeceği (bit 0'dan mı, bit 31'den mi), sığmayan bir alanın sonraki birime geçip geçmeyeceği ve birimin hizası gerçeklemeye bağlıdır. ② Tipi düz `int` olan bir bit-field'ın işaretli mi işaretsiz mi olduğu bile derleyiciye bağlıdır.

ARM'da GCC, AAPCS'in kurallarını izler: little-endian'da ilk alan en düşük bitlerden başlar, yani yukarıdaki yapı beklendiği gibi çalışır. Ama aynı başlık big-endian bir çekirdekte, başka bir derleyicide veya farklı bir ABI'de farklı bitlere yazar. Bu taşınabilirlik sorunu tek başına bir sebeptir; ikincisi daha sinsidir. Aynı işi bit-field ile ve maskeyle yapan iki fonksiyonun koduna bak ([`bitfield.c`](../code/08_structs/bitfield.c)):

![bitfield.lst: bit-field ile iki alan yazmak iki ayrı oku-BFI-yaz dizisine derleniyor; maskeyle aynı iş tek okuma, BIC, ORR ve tek yazma](../images/structs/06_bitfield.png)

```bash
make bitfield.lst
```

- `set_outputs_bitfield`: her alan ayrı bir <b>oku-değiştir-yaz</b>: iki okuma, iki yazma. Register'a ara bir değer yazılıyor (MODER0 değişmiş, MODER1 henüz eski). Bir GPIO için zararsız görünebilir; ama bir saat bölücüsünü, bir UART'ın bit uzunluğunu veya bir zamanlayıcının modunu iki adımda değiştirmek, donanımın bir an için geçersiz bir yapılandırma görmesi demektir.
- Yazmayla temizlenen (`rc_w1`) bitleri olan bir durum register'ında bit-field'a yazmak felakettir: oku-değiştir-yaz, okunan 1 bitlerini geri yazarak <b>başka</b> bayrakları da temizler ([3.5](#c3-35-register-açıklamasını-okumak)).
- `set_outputs_mask`: tek okuma, iki alanı birden temizle (`bic`), yeni değeri koy (`orr`), tek yazma.
- Erişim genişliği: bit-field'ın birim tipi `uint8_t` olsaydı derleyici register'a byte erişimi yapabilirdi. Bazı çevre birimleri sadece 32 bitlik erişimi kabul eder (STM32F4'te DCMI ve bazı çekirdek register'ları gibi). GCC'nin `-fstrict-volatile-bitfields` seçeneği (ARM'da varsayılan) `volatile` bit-field'lara bildirilen tipin genişliğinde erişmeyi garanti eder; ama bu bir derleyici davranışıdır, standart değil.

Sonuç: register'lar için <b>struct (32 bitlik alanlar) + maske makroları</b>; bit-field'ları ise sadece programın içindeki, donanıma ve kabloya dokunmayan veriler (bayrak kümeleri, sıkıştırılmış durum bilgisi) için kullan. CMSIS ve ST başlıkları da bu yüzden bit-field kullanmaz.

---

## <a name="c8-86-struct-overlay-ile-register-haritalama"></a>8.6 Struct Overlay ile Register Haritalama

Bir çevre biriminin register'ları bellekte art arda dizilir. GPIO register haritası:

![RM0090 Tablo 40 (devamı): GPIO register haritası; ofset sütunu 0x0C'den 0x24'e ve 0x14'teki GPIOx_ODR satırı işaretli](../images/structs/rm_gpio_map.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.4.11, Tablo 40 "GPIO register map and reset values", s. 290</sub>

① Ofsetler 4'er artıyor: `0x00 MODER`, `0x04 OTYPER`, `0x08 OSPEEDR`, `0x0C PUPDR`, `0x10 IDR`, `0x14 ODR`, `0x18 BSRR`, `0x1C LCKR`, `0x20 AFRL`, `0x24 AFRH`. ② `ODR` ofset `0x14`'te ([7.7](#c7-77-tamsayıdan-adrese-registera-doğrudan-erişim)'de elle hesapladığımız değer).

Bu düzen, alanları 32 bitlik ve aralarında boşluk olmayan bir C yapısının düzeniyle birebir aynıdır. O halde bir yapı tanımlayıp onu çevre biriminin taban adresine "oturtabiliriz" (struct overlay):

```c
typedef struct {
    __IO uint32_t MODER;      /* 0x00 */
    __IO uint32_t OTYPER;     /* 0x04 */
    __IO uint32_t OSPEEDR;    /* 0x08 */
    __IO uint32_t PUPDR;      /* 0x0C */
    __I  uint32_t IDR;        /* 0x10 salt okunur */
    __IO uint32_t ODR;        /* 0x14 */
    __O  uint32_t BSRR;       /* 0x18 salt yazılır */
    __IO uint32_t LCKR;       /* 0x1C */
    __IO uint32_t AFR[2];     /* 0x20 AFRL, 0x24 AFRH */
} GPIO_TypeDef;

#define GPIOD   ((GPIO_TypeDef *)0x40020C00u)

GPIOD->ODR |= (1u << 12);     /* derleyici: 0x40020C00 + offsetof(ODR) = 0x40020C14 */
```

`__IO`, `__I` ve `__O` CMSIS'ten gelen adlardır: `__IO` = `volatile`, `__I` = `volatile const` (salt okunur), `__O` = `volatile` (salt yazılır; C'de "sadece yazılabilir" niteleyicisi olmadığı için bir belgeleme işaretidir). Her alanın `volatile` olması, [Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)'daki bütün kuralların her register için otomatik geçerli olması demektir.

Ofsetlerin hiçbir yerde açıkça yazılmadığına dikkat et: `ODR`'nin 0x14'te olduğunu derleyici, öncesindeki beş alanın boyutundan çıkarıyor. Bu yüzden struct'ın alanlarının sırası ve boyutu <b>tam olarak</b> belgeyle aynı olmalı; aradaki boşluklar ayrılmış (reserved) alanlarla doldurulmalı ([8.7](#c8-87-kendi-stm32f407xxh-başlığımız)).

### <a name="c8-kod-aynı-kazanç-başka-yerde"></a>Kod aynı, kazanç başka yerde

[`overlay.c`](../code/08_structs/overlay.c) Bölüm 7'nin makrolu erişimini struct'lı erişimle karşılaştırıyor:

![overlay.lst: led_on_macro 0x40020000 + 0xC14 ile 32 bitlik ldr.w/str.w kullanıyor, led_on_struct GPIOD tabanı + 20 ile 16 bitlik ldr/str kullanıyor; pin_set port + 0x18'e yazıyor; overlay_errors: salt okunur IDR'ye yazma ve olmayan ODRR alanı derleme hatası veriyor](../images/structs/07_overlay.png)

```bash
make overlay.lst overlay_errors
```

- `led_on_struct` aynı oku-değiştir-yaz dizisini üretiyor; hatta GCC tabanı `0x40020C00` olarak alıp küçük ofsetle (20) eriştiği için 16 bitlik komutlar kullanabildi. Struct'ın çalışma anında hiçbir bedeli yok.
- `pin_set(GPIO_TypeDef *port, uint32_t pin)`: aynı fonksiyon her port için çalışıyor. Bir port bir <b>işaretçi parametresi</b>; makrolarla bunu yapmak için her port için ayrı makro gerekirdi. Sürücü fonksiyonları (Bölüm 15) bu sayede tek bir yerde yazılır.
- Tip denetimi: salt okunur `IDR`'ye yazmak derleme hatası (`__I` = `const`), yanlış yazılmış bir register adı (`ODRR`) derleme hatası ve GCC doğrusunu öneriyor. Makrolarla yanlış adres sessizce derlenirdi.

---

## <a name="c8-87-kendi-stm32f407xxh-başlığımız"></a>8.7 Kendi `stm32f407xx.h` Başlığımız

Bu bölümden itibaren register'lara kendi aygıt başlığımızla erişeceğiz: [`code/drivers/stm32f407xx.h`](../code/drivers/stm32f407xx.h). Başlık şimdilik GPIO ve RCC'yi içeriyor; her çevre birimi bölümü kendi yapısını ekleyecek.

### <a name="c8-boşluklu-bir-harita-rcc"></a>Boşluklu bir harita: RCC

GPIO'nun register'ları arasında boşluk yoktu. RCC'ninkinde var:

![RM0090 Tablo 35: RCC register haritası; 0x1C ayrılmış satırı, 0x28-0x2C ayrılmış satırları ve 0x30 RCC_AHB1ENR satırı ile GPIODEN biti işaretli](../images/structs/rm_rcc_map_full.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.24, Tablo 35 "RCC register map and reset values", s. 266</sub>

① `0x1C` ayrılmış: `AHB3RSTR` (0x18) ile `APB1RSTR` (0x20) arasında 4 byte boşluk. ② `0x28` ve `0x2C` ayrılmış: 8 byte boşluk. ③ `0x30` `RCC_AHB1ENR`; bit 3 `GPIODEN`, Bölüm 1'den beri kullandığımız bit.

Boşluklar yapıda adsız değil, <b>adı olan</b> doldurma alanlarıyla temsil edilir:

```c
typedef struct {
    __IO uint32_t CR;          /* 0x00 */
    __IO uint32_t PLLCFGR;     /* 0x04 */
    __IO uint32_t CFGR;        /* 0x08 */
    __IO uint32_t CIR;         /* 0x0C */
    __IO uint32_t AHB1RSTR;    /* 0x10 */
    __IO uint32_t AHB2RSTR;    /* 0x14 */
    __IO uint32_t AHB3RSTR;    /* 0x18 */
         uint32_t RESERVED0;   /* 0x1C ayrılmış */
    __IO uint32_t APB1RSTR;    /* 0x20 */
    __IO uint32_t APB2RSTR;    /* 0x24 */
         uint32_t RESERVED1[2];/* 0x28-0x2C ayrılmış */
    __IO uint32_t AHB1ENR;     /* 0x30 */
    ...
    __IO uint32_t PLLI2SCFGR;  /* 0x84 */
} RCC_TypeDef;
```

Bir `RESERVED` alanını unutmak, ondan sonraki <b>bütün</b> register'ların 4 byte kaymasına yol açar: `RCC->AHB1ENR`'ye yazdığını sanırken `0x2C`'ye (ayrılmış alan) yazarsın, GPIO saati hiç açılmaz ve hata hiçbir uyarı vermez.

### <a name="c8-ofsetleri-derleme-anında-doğrulamak"></a>Ofsetleri derleme anında doğrulamak

Bu hatayı yakalamanın yolu, her register'ın ofsetini belgeyle karşılaştıran bir derleme anı kontrolüdür. C11'in `_Static_assert` bildirimi koşul yanlışsa derlemeyi durdurur:

```c
_Static_assert(offsetof(RCC_TypeDef, AHB1ENR)    == 0x30u, "RCC AHB1ENR");
_Static_assert(offsetof(RCC_TypeDef, APB1ENR)    == 0x40u, "RCC APB1ENR");
_Static_assert(offsetof(RCC_TypeDef, PLLI2SCFGR) == 0x84u, "RCC PLLI2SCFGR");
_Static_assert(sizeof(GPIO_TypeDef)              == 0x28u, "GPIO boyut");
```

Çalışma anında hiçbir maliyeti yoktur: kontrol derleyicinin içinde yapılır, koda hiçbir şey eklenmez. Başlıktaki her register için böyle bir satır var; bir `RESERVED` alanı silinirse veya bir register yanlış sıraya konursa başlık derlenmez. Ofsetleri RM0090'deki tablodan kopyaladığın için kontrol, "kodum belgeyle aynı mı?" sorusunun cevabıdır. (C23'te adı `static_assert`.)

### <a name="c8-başlığın-düzeni"></a>Başlığın düzeni

```c
/* 1) Taban adresleri (RM0090 Tablo 1) */
#define PERIPH_BASE       0x40000000u
#define AHB1PERIPH_BASE   (PERIPH_BASE + 0x00020000u)
#define GPIOD_BASE        (AHB1PERIPH_BASE + 0x0C00u)
#define RCC_BASE          (AHB1PERIPH_BASE + 0x3800u)

/* 2) Register yapıları + _Static_assert'ler (yukarıda) */

/* 3) Çevre birimi işaretçileri */
#define GPIOD   ((GPIO_TypeDef *)GPIOD_BASE)
#define RCC     ((RCC_TypeDef *)RCC_BASE)

/* 4) Bit alanları: <ÇEVRE>_<REGISTER>_<ALAN>_Pos / _Msk */
#define RCC_AHB1ENR_GPIODEN_Pos   3u
#define RCC_AHB1ENR_GPIODEN_Msk   (1u << RCC_AHB1ENR_GPIODEN_Pos)
#define GPIO_MODER_Msk(pin)       (3u << (2u * (pin)))
```

`_Pos`/`_Msk` adlandırması [5.4](#c5-54-yardımcı-makrolar-ve-adlandırma)'teki düzenin ve CMSIS'in aynısıdır. Artık GPIOD'nin saatini açmak:

```c
RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN_Msk;
```

Bölüm 1'deki `*(volatile uint32_t *)0x40023830 |= (1u << 3);` satırıyla aynı makine kodudur; ama ne yaptığını kendisi söyler.

---

## <a name="c8-88-cmsis-aygıt-başlığıyla-karşılaştırma"></a>8.8 CMSIS Aygıt Başlığıyla Karşılaştırma

ST, her mikrodenetleyici için bir CMSIS aygıt başlığı yayımlar (`stm32f407xx.h`, STM32CubeF4 paketinin ve `cmsis_device_f4` deposunun parçası, Apache-2.0 lisanslı). Oradaki GPIO tanımı:

```c
typedef struct
{
  __IO uint32_t MODER;    /*!< GPIO port mode register, Address offset: 0x00 */
  __IO uint32_t OTYPER;   /*!< GPIO port output type register, Address offset: 0x04 */
  __IO uint32_t OSPEEDR;  /*!< GPIO port output speed register, Address offset: 0x08 */
  __IO uint32_t PUPDR;    /*!< GPIO port pull-up/pull-down register, Address offset: 0x0C */
  __IO uint32_t IDR;      /*!< GPIO port input data register, Address offset: 0x10 */
  __IO uint32_t ODR;      /*!< GPIO port output data register, Address offset: 0x14 */
  __IO uint32_t BSRR;     /*!< GPIO port bit set/reset register, Address offset: 0x18 */
  __IO uint32_t LCKR;     /*!< GPIO port configuration lock register, Address offset: 0x1C */
  __IO uint32_t AFR[2];   /*!< GPIO alternate function registers, Address offset: 0x20-0x24 */
} GPIO_TypeDef;

#define GPIOD               ((GPIO_TypeDef *) GPIOD_BASE)
#define RCC_AHB1ENR_GPIODEN_Pos            (3U)
#define RCC_AHB1ENR_GPIODEN_Msk            (0x1UL << RCC_AHB1ENR_GPIODEN_Pos)
#define RCC_AHB1ENR_GPIODEN                RCC_AHB1ENR_GPIODEN_Msk
```

<sub>Kaynak: STMicroelectronics, STM32CubeF4 / cmsis_device_f4, <code>Include/stm32f407xx.h</code> (Apache License 2.0); kısaltılmış alıntı</sub>

Kendi başlığımız bilerek aynı adları ve düzeni kullanıyor; Bölüm 15'ten sonra yazdığın sürücüler küçük değişikliklerle CMSIS başlığıyla da derlenir. Farklar:

| | Kendi başlığımız | CMSIS aygıt başlığı |
|---|---|---|
| Kapsam | Kitapta kullanılan çevre birimleri, büyüyerek | Bütün çevre birimleri ve bütün bitler (~10 000 satır) |
| Salt okunur register (`IDR`) | `__I`: yazmak derleme hatası | `__IO` |
| Ofset doğrulama | Her register için `_Static_assert` | Yorumda yazılı, derleyici kontrol etmez |
| Kesme numaraları (`IRQn_Type`), çekirdek çevre birimleri (NVIC, SysTick, SCB) | Sonraki bölümlerde | `core_cm4.h` ile birlikte hazır |

Gerçek projelerde CMSIS başlığını kullanmak doğru tercihtir: hatası ayıklanmış, bütün bitleri içeren, herkesin tanıdığı bir dosyadır. Bu kitapta kendi başlığımızı yazmamızın sebebi, o dosyanın her satırının nereden geldiğini (hangi tablodan, hangi ofsetten) bilmendir. Mülakatlarda "HAL olmadan bir GPIO sürücüsü yaz" denildiğinde ihtiyacın olan şey tam olarak budur.

---

## <a name="c8-89-özet"></a>8.9 Özet

- Yapı alanları bildirim sırasıyla yerleşir; derleyici her alanı hizasına oturtur ve araya, sona dolgu ekler. Yapının hizası en büyük üye hizası, boyutu bu hizanın katıdır (AAPCS32).
- Alanları hizası büyükten küçüğe sırala. Yerleşimi `ptype /o` (GDB), `-Wpadded` ve `offsetof` ile doğrula.
- Dolgu byte'larının değeri belirsizdir: yapıları `memcmp` ile karşılaştırma, kabloya veya CRC'ye vermeden önce sıfırla.
- `packed` dolguyu kaldırır ama hizasız erişim getirir (M4'te yavaş, M0'da çok yavaş, işaretçiyle tehlikeli) ve byte sırasını çözmez. Sadece sınırda kullan.
- Union'da üyeler aynı adreste; C'de union ile tip dönüştürme tanımlıdır. Etiketli birlik, hangi üyenin geçerli olduğunu bir `enum` ile taşır.
- Bit-field'ların yerleşimi gerçeklemeye bağlıdır ve her alan ayrı bir oku-değiştir-yaz üretir: register'lar için kullanma.
- Register haritalama: 32 bitlik `volatile` alanlardan oluşan struct, ayrılmış alanlar `RESERVEDn`, taban adresine çevrilmiş işaretçi, her ofset için `_Static_assert`.

| Akılda kalsın | |
|---|---|
| Sıralama | Büyükten küçüğe: 8, 4, 2, 1 |
| Yerleşimi gör | `arm-none-eabi-gdb -batch -ex "ptype /o struct x" dosya.o` |
| Register yapısı | `typedef struct { __IO uint32_t A; uint32_t RESERVED0; ... } X_TypeDef;` |
| Çevre birimi işaretçisi | `#define GPIOD ((GPIO_TypeDef *)GPIOD_BASE)` |
| Ofset kontrolü | `_Static_assert(offsetof(T, REG) == 0x30u, "...");` |
| Yapı karşılaştırma | Alan alan; `memcmp` değil |
| Kablodaki veri | Byte byte veya `memcpy` + endianness çevirme |

---

## <a name="c8-810-karşılaşılabilecek-problemler"></a>8.10 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| `sizeof` beklenenden büyük, RAM yetmiyor | Dolgu | Alanları büyükten küçüğe sırala; `-Wpadded`, `ptype /o` |
| İçeriği aynı iki yapı `memcmp`'de farklı | Dolgu byte'ları farklı | Alan alan karşılaştır |
| Aynı yapının CRC'si her seferinde farklı | Dolgu byte'larında stack'ten kalan çöp | Önce `memset(&s, 0, sizeof s)` |
| Karşı tarafa gönderilen yapı yanlış okunuyor | Dolgu, farklı hizalama veya byte sırası | Paketi byte byte kur; çok byte'lı alanları açıkça sırala |
| Paketli yapı alanına işaretçiyle erişimde HardFault | Hizasız işaretçi (`LDRD`/`LDM` veya Cortex-M0) | Alanı `memcpy` ile kopyala; `-Waddress-of-packed-member` uyarılarını dinle |
| Register yapısında bir alandan sonraki her şey yanlış adreste | `RESERVED` alanı eksik veya fazla | Her register için `_Static_assert(offsetof(...))` |
| Bit-field ile register'a yazınca başka bir ayar da değişiyor | Her bit-field ayrı oku-değiştir-yaz; `rc_w1` bayrakları temizleniyor | Maske ile tek yazma |
| Başka derleyicide/ABI'de bit-field'lar ters bitlerde | Bit-field yerleşimi gerçeklemeye bağlı | Kabloya ve donanıma dokunan veride bit-field kullanma |
| Union'dan okunan değer platforma göre farklı | Byte sırası (endianness) farkı | Byte'lardan kaydırarak birleştir |

---

## <a name="c8-811-mini-proje"></a>8.11 Mini Proje

İki parçalı: (1) UART'tan gelen ikili bir sensör paketini ayrıştıran, bilgisayarda test edilen bir kütüphane; (2) kendi `stm32f407xx.h` başlığımızla yazılmış, struct overlay kullanan bir LED sürücüsü.

### <a name="c8-bölüm-1--sensör-paketi-ayrıştırıcı"></a>Bölüm 1 — Sensör paketi ayrıştırıcı

Bir sensör modülü (veya başka bir MCU) UART üzerinden şu biçimde paketler gönderiyor ([`packet.h`](../code/08_structs/packet/packet.h)):

```text
  0      1      2      3 ... 3+len-1     3+len
  +------+------+------+---------------+----------+
  | 0xA5 | type | len  |   payload     | checksum |
  +------+------+------+---------------+----------+

  checksum = type, len ve payload byte'larının XOR'u
  type 0x01 sıcaklık : int16 temp_centi (0.01 °C), uint32 time_ms          (len = 6)
  type 0x02 ivme     : int16 x, y, z (mg), uint32 time_ms                   (len = 10)
  Çok byte'lı alanlar little-endian.
```

<b>Gereksinimler:</b> Paketi doğrula (sync, uzunluk, tip, checksum); bozuk paketi hatayla reddet; sonucu program içinde rahat kullanılacak, hizalı bir yapıya (`sensor_event_t`) koy. Ayrıştırmayı iki yöntemle yaz ve karşılaştır.

<b>Kablodaki düzen: paketli yapılar.</b> Payload'ların byte düzeni dolgusuz yapılarla tarif ediliyor ve boyutları derleme anında kontrol ediliyor:

```c
struct __attribute__((packed)) payload_accel {
    int16_t  x, y, z;
    uint32_t time_ms;          /* ofset 6: hizasız */
};
_Static_assert(sizeof(struct payload_accel) == 10, "ivme yükü 10 byte olmalı");
```

<b>Yöntem 1: union + struct.</b> Ham byte'lar ve yapılandırılmış görünüm aynı bellekte:

```c
typedef union {
    uint8_t raw[sizeof(struct pkt_header) + PKT_MAX_PAYLOAD + 1];
    struct __attribute__((packed)) {
        struct pkt_header hdr;
        union {
            struct payload_temp  temp;
            struct payload_accel accel;
            uint8_t              bytes[PKT_MAX_PAYLOAD + 1];
        } payload;
    } f;
} packet_t;

/* packet_parse_union(): */
memcpy(pkt.raw, buf, n);                        /* byte'ları union'a kopyala */
out->accel.x = pkt.f.payload.accel.x;           /* aynı byte'lara yapı gözüyle bak */
```

Kısa ve okunur. Ama çok byte'lı alanları işlemcinin byte sırasıyla okur: little-endian bir işlemcide little-endian protokol için doğru, big-endian bir protokolde veya işlemcide yanlış.

<b>Yöntem 2: byte byte, taşınabilir.</b> Her çok byte'lı alan, byte'larından açıkça kurulur:

```c
static uint16_t get_le16(const uint8_t *p)
{
    return (uint16_t)(p[0] | (p[1] << 8));
}

static uint32_t get_le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

/* packet_parse_portable(): */
const uint8_t *p = &buf[3];                     /* payload'ın başı */
out->accel.x = (int16_t)get_le16(&p[0]);
out->accel.y = (int16_t)get_le16(&p[2]);
out->accel.z = (int16_t)get_le16(&p[4]);
out->time_ms = get_le32(&p[6]);
```

Bu kod her işlemcide, her derleyicide ve hizadan bağımsız olarak doğrudur. Protokol big-endian olsaydı sadece `get_be16`/`get_be32` yazmak yeterdi. (`(int16_t)` dönüşümü 32767'den büyük değerler için gerçeklemeye bağlıdır; GCC ve bütün yaygın derleyiciler ikiye tümleyen olarak çevirir, C23 bunu standart yaptı.)

<b>Test.</b> [`test_packet.c`](../code/08_structs/packet/test_packet.c) iki geçerli paketi iki yöntemle ayrıştırıp karşılaştırıyor ve üç bozuk paketi deniyor:

![test_packet: sıcaklık ve ivme paketlerinin hex dökümü, iki yöntemin aynı sonucu vermesi, bozuk bit, kısa paket ve sync hatalarının yakalanması ve OK](../images/structs/08_packet.png)

```bash
cd ~/Embedded_System/code/08_structs/packet
make && ./test_packet
```

<b>Taşınabilir yöntem yavaş mı?</b> Byte byte okuyup kaydırmak çok komut gibi görünür. Cortex-M4 için derlenmiş koda bakalım:

![packet_arm.lst: packet_parse_portable'da get_le16 tek bir ldrsh.w, get_le32 tek bir ldr.w komutuna dönüşmüş](../images/structs/09_packet_arm.png)

```bash
make packet_arm.lst
```

GCC, `p[0] | (p[1] << 8)` desenini tanıyor ve Cortex-M4'ün hizasız erişim desteğini kullanarak <b>tek bir</b> `ldrsh.w` (işaretli 16 bit yükle) ve `ldr.w` komutuna çeviriyor. Taşınabilir kod, bu işlemcide paketli yapı kadar hızlı. Cortex-M0'da derleyici byte okumalarını korur ama kod yine doğrudur. Bu yüzden profesyonel protokol kodunda tercih byte byte (veya `memcpy` + açık byte sırası çevirme) yöntemidir; struct overlay sadece doğrulanmış, aynı mimarili iki uç arasında kullanılır.

<b>Genişletme:</b> Paketleri UART'tan byte byte gelecek şekilde, bir durum makinesiyle (`WAIT_SYNC → TYPE → LEN → PAYLOAD → CHECKSUM`) ayrıştır. Bölüm 23'te bu ayrıştırıcıyı UART kesmesi ve ring buffer ile birleştireceğiz.

### <a name="c8-bölüm-2--struct-overlayli-led-sürücüsü"></a>Bölüm 2 — Struct overlay'li LED sürücüsü

[`led_overlay/main.c`](../code/08_structs/led_overlay/main.c) dört LED'i sırayla yakıyor. Her LED bir port ve pin çifti; tablo Flash'ta:

```c
typedef struct {
    GPIO_TypeDef *port;
    uint8_t       pin;
} led_t;

static const led_t leds[] = {
    { GPIOD, 12 }, { GPIOD, 13 }, { GPIOD, 14 }, { GPIOD, 15 },
};

static void led_init(const led_t *led)
{
    led->port->MODER = (led->port->MODER & ~GPIO_MODER_Msk(led->pin))
                     | (GPIO_MODER_OUTPUT << GPIO_MODER_Pos(led->pin));
}

static void led_write(const led_t *led, int on)
{
    led->port->BSRR = on ? GPIO_BSRR_BS(led->pin) : GPIO_BSRR_BR(led->pin);
}

int main(void)
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN_Msk;      /* GPIOD saati */
    (void)RCC->AHB1ENR;                           /* ES0182 2.2.13: bir okuma bekle */
    ...
}
```

![make: led_overlay.elf 304 byte](../images/structs/10_led_overlay.png)

```bash
cd ~/Embedded_System/code/08_structs/led_overlay
make
make flash
```

Kodda tek bir sayısal adres yok; her şey başlıktan geliyor. Kartta yeşil, turuncu, kırmızı ve mavi LED yaklaşık 0,15 saniye arayla sırayla yanar. Bir LED'i başka bir porta taşımak (ör. harici bir LED'i PA5'e bağlamak) tablodaki tek bir satırı değiştirmek demektir; tek ek iş o portun saatini açmaktır.

---

## <a name="c8-812-teorik-değerlendirme-soruları"></a>8.12 Teorik Değerlendirme Soruları

1. C standardı yapı üyelerinin sırası ve dolgu hakkında neyi garanti eder, neyi gerçeklemeye bırakır?
2. `struct { uint8_t a; uint32_t b; uint16_t c; }` Cortex-M4'te kaç byte'tır? Her alanın ofsetini ve dolguları yaz. En küçük sıralama hangisidir?
3. Bir yapının sonunda neden dolgu olur? Dizi örneğiyle açıkla.
4. `offsetof` ne döndürür? Hangi başlıktadır?
5. İki yapıyı `memcmp` ile karşılaştırmak neden hatalı olabilir?
6. `__attribute__((packed))`'in iki yararı ve iki zararı nedir?
7. Paketli bir yapının `uint32_t` alanını okumak Cortex-M4 ve Cortex-M0'da nasıl derlenir?
8. Union ile struct arasındaki fark nedir? Bir union'ın boyutu nasıl belirlenir?
9. C'de union ile tip dönüştürme (type punning) tanımlı mıdır? C++'ta?
10. Bit-field'ların register haritalamada kullanılmamasının üç sebebini yaz.
11. Struct overlay ile register erişiminde yapının alanları neden `volatile` olmalıdır?
12. RCC yapısında `RESERVED0` alanı unutulursa ne olur? Bu hatayı derleme anında nasıl yakalarsın?
13. `__I`, `__O` ve `__IO` neyi ifade eder?
14. Kablodan (UART/CAN/ağ) gelen bir paketi ayrıştırırken struct overlay yerine byte byte okumanın avantajları nelerdir?

### <a name="c8-cevap-anahtarı"></a>Cevap Anahtarı

1. Garanti: üyeler bildirim sırasıyla artan adreslerde; ilk üyenin önünde dolgu yok (yapının adresi = ilk üyenin adresi); boyut her üyeyi tutar. Gerçeklemeye bağlı: her tipin hizası, dolgu miktarı, bit-field yerleşimi.
2. `a` 0, dolgu 1–3, `b` 4–7, `c` 8–9, sondaki dolgu 10–11: 12 byte. En küçüğü `b, c, a`: 4 + 2 + 1 = 7, sondaki dolguyla 8 byte.
3. Yapı dizisinde her elemanın alanları da hizalı olmalıdır. Boyut, yapının hizasının katı olmazsa ikinci elemanın alanları hizasız adreslere düşer.
4. Bir alanın yapının başından byte cinsinden uzaklığını (`size_t`). `<stddef.h>`.
5. Dolgu byte'larının değeri belirsizdir; alanlar aynı olsa da dolgular farklı olabilir. (Ayrıca `float` alanlarda +0/−0 ve NaN karşılaştırması `memcmp` ile yanlış olur.)
6. Yararları: kablodaki/dosyadaki byte düzenini birebir tarif eder; bellekten kazandırır. Zararları: hizasız erişim (yavaş; M0'da çok yavaş), hizasız işaretçiler (HardFault riski); taşınabilir değildir ve endianness'ı çözmez.
7. M4: tek bir hizasız `LDR` (donanım böler). M0: dört `LDRB` ve kaydırma/birleştirme komutları.
8. Struct'ta her üyenin kendi yeri var, union'da hepsi aynı adreste başlar; aynı anda bir üye anlamlıdır. Boyut: en büyük üyeyi tutan, birliğin hizasının en küçük katı.
9. C'de tanımlıdır (C11 dipnot 95: byte'lar yeni tip olarak yorumlanır). C++'ta tanımsızdır; `memcpy` veya `std::bit_cast` kullanılır.
10. (1) Bit sırası ve yerleşimi gerçeklemeye bağlı (taşınabilir değil). (2) Her alan yazımı ayrı oku-değiştir-yaz; ara değerler donanıma görünür, `rc_w1` bayrakları istemeden temizlenir. (3) Erişim genişliği derleyiciye bağlı (byte erişimi kabul etmeyen register'lar).
11. Register değerleri donanım tarafından değişir ve her okuma/yazmanın bir yan etkisi olabilir; derleyici erişimleri birleştirmemeli, silmemeli ([Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)).
12. `APB1RSTR` ve sonraki bütün alanlar 4 byte kayar; `RCC->AHB1ENR` aslında `0x2C`'ye yazar. Her register için `_Static_assert(offsetof(RCC_TypeDef, AHB1ENR) == 0x30u, ...)`.
13. CMSIS erişim niteleyicileri: `__I` = `volatile const` (salt okunur), `__O` = `volatile` (salt yazılır, belgeleme amaçlı), `__IO` = `volatile` (okunur/yazılır).
14. Hizadan, dolgudan, işlemcinin byte sırasından ve derleyiciden bağımsızdır; çok byte'lı alanların byte sırası kodda açıkça görünür; Cortex-M4'te derleyici çoğu zaman aynı hızda kod üretir.

---

## <a name="c8-813-uygulamalı-lab-ve-kodlama-soruları"></a>8.13 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/08_structs/lab/`](../code/08_structs/lab/).

<b>Lab 7.1 — sizeof bilmecesi.</b> Cortex-M4 için her yapının boyutunu tahmin et. [`sizes.c`](../code/08_structs/lab/sizes.c)'deki `ANSWER_x` değerlerini kendi cevaplarınla değiştir ve `make sizes` ile derleyiciye kontrol ettir.

```c
struct a { char a; int b; char c; };
struct b { char a; char c; int b; };
struct c { char a; double d; };
struct d { short s; char c; };
struct e { int i; char c[5]; };
struct f { char c; struct { char x; int y; } in; };
union  g { char c[5]; int i; };
struct __attribute__((packed)) h { char a; int b; };
struct i { uint8_t a : 3; uint8_t b : 6; };
struct j { uint32_t a : 3; uint32_t b : 6; };
struct k { char c; uint64_t x; };
```

![make sizes doğru cevaplarla sessizce geçiyor; make sizes_wrong (a) için 6 cevabıyla static assertion failed hatası veriyor](../images/structs/11_lab_sizes.png)

```bash
cd ~/Embedded_System/code/08_structs/lab
make sizes
make sizes_wrong
```

<b>Çözüm:</b> (a) 12: 1 + 3 dolgu + 4 + 1 + 3 dolgu. (b) 8: iki `char` yan yana, 2 dolgu, `int`. (c) 16: `double` hizası 8. (d) 4: 2 + 1 + 1 dolgu (hiza 2). (e) 12: 4 + 5 = 9, 4'ün katına 12. (f) 12: iç yapı 8 byte ve hizası 4; dış: 1 + 3 + 8. (g) 8: en büyük üye 5 byte, hiza 4 → 8. (h) 5: dolgu yok. (i) 2: `a` 3 bit; `b` 6 bit kalan 5 bite sığmaz, bir sonraki `uint8_t` birimine geçer. (j) 4: iki alan aynı 32 bitlik birime sığar (9 bit). (k) 16: AAPCS'te `uint64_t`'nin hizası 8; 32 bitlik x86 Linux'ta (i386 System V ABI) aynı yapı 12 byte'tır: hizalama bir ABI kararıdır.

<b>Lab 7.2 — Yeniden sırala.</b> [`reorder.c`](../code/08_structs/lab/reorder.c)'deki 9 alanlı `config_bad` 28 byte. Alan eklemeden, silmeden ve `packed` kullanmadan en küçük hale getir.

<b>Çözüm:</b> Büyükten küçüğe sırala: iki `uint32_t`, iki `uint16_t`, beş 1 byte'lık alan: 4 + 4 + 2 + 2 + 5 = 17, 4'ün katına 20 byte. Dosyadaki `_Static_assert`'ler iki boyutu da doğruluyor; `make reorder` ile `-Wpadded` uyarılarını karşılaştır.

<b>Lab 7.3 — USART register yapısı.</b> RM0090 Bölüm 30.6'daki USART register'larından (`SR`, `DR`, `BRR`, `CR1`, `CR2`, `CR3`, `GTPR`) bir `USART_TypeDef` yaz, her ofseti `_Static_assert` ile doğrula ve USART2'nin taban adresini Tablo 1'den bularak `USART2` işaretçisini tanımla.

<b>Çözüm</b> ([`usart_regs.c`](../code/08_structs/lab/usart_regs.c)): Ofsetler 0x00'dan 0x18'e 4'er artar, arada boşluk yok. USART2 APB1'de, `0x4000 4400`'de:

```c
typedef struct {
    __IO uint32_t SR;      /* 0x00 */
    __IO uint32_t DR;      /* 0x04 */
    __IO uint32_t BRR;     /* 0x08 */
    __IO uint32_t CR1;     /* 0x0C */
    __IO uint32_t CR2;     /* 0x10 */
    __IO uint32_t CR3;     /* 0x14 */
    __IO uint32_t GTPR;    /* 0x18 */
} USART_TypeDef;

#define USART2_BASE   (APB1PERIPH_BASE + 0x4400u)
#define USART2        ((USART_TypeDef *)USART2_BASE)
```

Bölüm 22'de bu yapı `stm32f407xx.h`'ye taşınacak.

<b>Lab 7.4 — `container_of`.</b> Bir yapının içindeki bir üyenin adresinden, o üyeyi içeren yapının adresini bulan `container_of(ptr, type, member)` makrosunu yaz. Bir zamanlayıcı listesinde test et: liste kodu sadece `struct list_node`'u bilsin.

<b>Çözüm</b> ([`container_of.c`](../code/08_structs/lab/container_of.c)): Üyenin adresinden üyenin ofsetini çıkar. Byte aritmetiği için önce `char *`'a çevir ([7.2](#c7-72-adres-aritmetiği-ve-diziler)):

```c
#define container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

struct timer {
    uint32_t         period_ms;
    const char      *name;
    struct list_node node;           /* listeye bu alanla bağlanır */
};

struct timer *t = container_of(n, struct timer, node);
```

![container_of programı: offsetof(struct timer, node) 16 (64 bit bilgisayar, Cortex-M4'te 8); led, adc ve log zamanlayıcıları listeden geri bulunuyor; OK](../images/structs/12_lab_container_of.png)

Linux çekirdeğinin listeleri, FreeRTOS'un `ListItem_t`'si ve Zephyr'in `sys_slist`'i bu tekniği kullanır: bir nesne birden fazla listeye, ayrı bellek ayırmadan bağlanabilir.

<b>Lab 7.5 — Bit-field'dan maskeye.</b> Bir sensörün yapılandırma register'ı bir kütüphanede şöyle tanımlanmış (little-endian GCC, ilk alan bit 0):

```c
typedef struct {
    uint8_t odr      : 4;    /* çıkış veri hızı */
    uint8_t bdu      : 1;    /* blok güncelleme */
    uint8_t zen      : 1;
    uint8_t yen      : 1;
    uint8_t xen      : 1;
} ctrl_reg4_t;
```

Bunu `_Pos`/`_Msk` makrolarına çevir ve `odr = 6`, üç eksen açık, `bdu = 1` değerini tek bir byte olarak hesapla.

<b>Çözüm:</b>

```c
#define CTRL4_ODR_Pos  0u
#define CTRL4_ODR_Msk  (0xFu << CTRL4_ODR_Pos)
#define CTRL4_BDU_Pos  4u
#define CTRL4_BDU_Msk  (1u << CTRL4_BDU_Pos)
#define CTRL4_ZEN_Msk  (1u << 5)
#define CTRL4_YEN_Msk  (1u << 6)
#define CTRL4_XEN_Msk  (1u << 7)

uint8_t v = (uint8_t)((6u << CTRL4_ODR_Pos) | CTRL4_BDU_Msk
                      | CTRL4_ZEN_Msk | CTRL4_YEN_Msk | CTRL4_XEN_Msk);   /* 0xF6 */
```

Dikkat: Gerçek sensör datasheet'leri (LIS3DSH `CTRL_REG4` gibi) alanları genellikle <b>bit 7'den</b> başlayarak yazar; bit-field tanımı ile datasheet tablosunun sırası ters görünür. Maske makroları bu karışıklığı ortadan kaldırır: her alanın biti açıkça yazılıdır.

---

## <a name="c8-814-mülakat-soruları-ve-cevapları"></a>8.14 Mülakat Soruları ve Cevapları

<b>S1. Şu yapının `sizeof`'u kaçtır? Nasıl küçültürsün? `struct { char c; int i; short s; };`</b>

<b>İdeal cevap:</b> 32 bitlik bir ARM'da (ve çoğu platformda) 12: `c` 0'da, 3 byte dolgu, `i` 4–7, `s` 8–9, yapının hizası 4 olduğu için 2 byte sondaki dolgu. Alanları büyükten küçüğe sıralarsam (`i`, `s`, `c`) 4 + 2 + 1 = 7, sondaki dolguyla 8 byte. `packed` ile 7 olur ama hizasız erişim getirir; sadece kablodaki düzen için kullanırım. Doğrulamak için `sizeof`, `offsetof`, `-Wpadded` veya GDB'de `ptype /o`.

<b>Mülakatçı neyi ölçüyor?</b> Kuralı ezbere değil, sebebiyle (hizalı erişim, dizi elemanları) bilmeni. Cevabın sonunda "hangi ABI?" sorusunu sorman (32 bit ARM, x86-64...) artı puandır.

---

<b>S2. Dolgu (padding) neden var? Derleyici neden alanları kendisi yeniden sıralamıyor?</b>

<b>İdeal cevap:</b> İşlemciler hizalı adreslere tek erişimle ulaşır; hizasız erişim ya daha yavaştır ya da (Cortex-M0, birçok RISC işlemci) hiç desteklenmez. Derleyici her alanı tipinin hizasına oturtmak için boşluk bırakır; sondaki dolgu, yapı dizisinde her elemanın hizalı kalması içindir. C standardı üyelerin bildirim sırasıyla yerleşmesini zorunlu kılar; böylece aynı yapı farklı derleme birimlerinde ve farklı derleyicilerde aynı düzende olur, ilk üyenin adresi yapının adresidir ve "ortak başlangıç dizisi" kuralı çalışır. Sıralamayı programcı yapar.

---

<b>S3. Register haritalamada bit-field kullanır mısın?</b>

<b>İdeal cevap:</b> Hayır. (1) Bitlerin yerleşim sırası, birim genişliği ve taşma davranışı C standardında gerçeklemeye bağlıdır; başlık derleyiciye ve byte sırasına bağımlı olur. (2) Her alan ataması ayrı bir oku-değiştir-yaz üretir: iki alanı değiştirmek iki yazma demektir, donanım ara değeri görür; yazınca temizlenen (`rc_w1`) bayraklı register'larda okunan 1'ler geri yazılıp başka bayraklar temizlenir. (3) Erişim genişliği garanti değildir. Bunun yerine 32 bitlik `volatile` alanlı struct ve `_Pos`/`_Msk` makroları kullanırım; CMSIS de böyle yapar. Bit-field'ları sadece donanıma ve kabloya dokunmayan iç veri için (bayrak kümeleri) kullanırım.

<b>Sık yapılan hata:</b> "Bit-field daha okunur, kullanırım" deyip yerleşim ve erişim sorunlarından habersiz olmak.

---

<b>S4. Bir struct'ı olduğu gibi UART'tan veya ağdan göndermenin sakıncaları nelerdir?</b>

<b>İdeal cevap:</b> (1) Dolgu: karşı taraf farklı derleyici/ABI ile farklı düzen bekleyebilir; dolgu byte'ları da belirsiz veri taşır (bilgi sızıntısı). (2) Byte sırası: little-endian bir MCU ile big-endian bir protokol veya cihaz arasında çok byte'lı alanlar ters okunur. (3) Hizalama: alıcı tarafta tampona struct işaretçisi oturtmak hizasız erişim ve strict aliasing sorunları doğurur. (4) Tip boyutları (`int`, `long`, `bool`, `enum`) platforma göre değişir. (5) Sürümleme: yapı değişince eski cihazlarla uyum bozulur. Çözüm: açıkça tanımlanmış bir kablo formatı (alan sırası, boyut, byte sırası), byte byte serileştirme/ayrıştırma (`put_le32`/`get_le32`), sabit genişlikli tipler, bir sürüm alanı ve CRC. Ya da Protocol Buffers/nanopb, CBOR gibi bir serileştirme formatı.

<b>Mülakatçı neyi ölçüyor?</b> Bellek düzeninin sadece bir derleyici ve bir mimari için geçerli olduğunu, iki sistem arasındaki sözleşmenin ayrıca tanımlanması gerektiğini bilmeni.

---

<b>S5. Union nedir? Gömülü sistemde nerede kullanırsın?</b>

<b>İdeal cevap:</b> Bütün üyeleri aynı adreste başlayan, boyutu en büyük üyesi kadar olan bir tiptir; aynı anda bir üye anlamlıdır. Kullanımlar: (1) Etiketli birlik: bir `enum` ile birlikte farklı tipte mesajları tek bir tiple taşımak (RTOS kuyrukları, komut/olay yapıları). (2) Tip dönüştürme: `float`'ın bitlerine bakmak, 32 bitlik bir değerin byte'larına erişmek; C'de tanımlıdır, C++'ta değil. (3) Bellek tasarrufu: aynı anda kullanılmayan büyük tamponları paylaşmak. Dikkat: union'dan çok byte'lı değer okumak işlemcinin byte sırasına bağlıdır.

---

<b>S6. `__attribute__((packed))` ne yapar? Ne zaman kullanırsın?</b>

<b>İdeal cevap:</b> Dolguyu kaldırır, yapının hizasını 1 yapar. Bir protokol veya dosya formatının byte düzenini birebir tarif etmek için kullanılır. Bedeli: alanlara erişim hizasız olur; Cortex-M4'te `LDR`/`STR` donanımda bölünür (yavaş), Cortex-M0'da derleyici byte byte erişir; paketli bir alanın adresini almak hizasız bir işaretçi üretir ve bu işaretçi `LDRD`/`LDM` ile kullanılırsa HardFault olur (GCC `-Waddress-of-packed-member` ile uyarır). Byte sırası sorununu çözmez. Paketli yapıları sadece sınırda (alma/gönderme) kullanır, veriyi hemen normal hizalı yapılara aktarırım.

---

<b>S7. `offsetof` makrosunu sen yazsaydın nasıl yazardın? `container_of` nedir?</b>

<b>İdeal cevap:</b> Klasik gerçekleme: `#define offsetof(T, m) ((size_t)&(((T *)0)->m))`: 0 adresinde bir `T` varmış gibi yapıp üyenin adresini almak. Bu, standarda göre tanımsız davranışa yakındır (null işaretçi üzerinden üye erişimi), bu yüzden gerçek derleyiciler `__builtin_offsetof` kullanır; standart `<stddef.h>`'deki makroyu kullanmak gerekir. `container_of(ptr, type, member)`, bir üyenin adresinden onu içeren yapının adresini bulur: `(type *)((char *)ptr - offsetof(type, member))`. Linux çekirdeğindeki "intrusive" listelerin temelidir: liste düğümü nesnenin içine gömülür, ayrı bellek ayırmak gerekmez.

---

<b>S8. İki yapıyı `memcmp` ile karşılaştırmak doğru mudur?</b>

<b>İdeal cevap:</b> Genellikle hayır. Dolgu byte'larının değeri belirsizdir: alanları aynı iki yapı, dolgularındaki çöp yüzünden farklı çıkabilir. Ayrıca `float` alanlarda +0.0 ile −0.0 eşit sayılır ama byte'ları farklıdır, NaN kendine eşit değildir ama byte'ları aynı olabilir; işaretçi alanlarında gösterilen içerik karşılaştırılmaz. Doğrusu alan alan karşılaştıran bir fonksiyon yazmaktır. Yapıların hep `memset` ile sıfırlanarak oluşturulduğu ve dolgusuz olduğu garanti ediliyorsa `memcmp` çalışır, ama kırılgandır.

---

<b>S9. HAL kullanmadan bir çevre biriminin register'larına C'de nasıl erişirsin?</b>

<b>İdeal cevap:</b> Reference manual'daki register haritasından bir struct tanımlarım: her register `volatile uint32_t` bir alan, belgedeki sırayla; ayrılmış adres aralıkları `RESERVEDn` alanlarıyla doldurulur. Taban adresi bir işaretçiye çevrilir: `#define GPIOD ((GPIO_TypeDef *)0x40020C00u)`, erişim `GPIOD->ODR`. Her ofseti `_Static_assert(offsetof(GPIO_TypeDef, ODR) == 0x14, ...)` ile doğrularım. Bitler için `_Pos`/`_Msk` makroları. Salt okunur register'lar `volatile const`. Avantajları: tip denetimi, aynı sürücü fonksiyonunun bir port işaretçisi parametresiyle bütün portlarda çalışması, makrolu adreslerle aynı makine kodu. Gerçek projede ST'nin CMSIS aygıt başlığını kullanırım; içinde de tam olarak bu vardır.

---

<b>S10. Esnek dizi üyesi (flexible array member) nedir? Değişken uzunluklu bir paket için nasıl kullanırsın?</b>

<b>İdeal cevap:</b> Yapının son üyesi olarak boyutsuz bir dizi: `struct msg { uint8_t type; uint8_t len; uint8_t data[]; };`. `sizeof(struct msg)` dizi olmadan hesaplanır; yapı, arkasına `len` byte yer ayrılmış bir tamponun üzerine kurulur: `struct msg *m = (struct msg *)buf; m->data[i]`. Değişken uzunluklu protokol mesajlarında başlık ve veriyi tek blokta tutar. Dikkat: tampon yeterince büyük ve hizalı olmalı; yapı `=` ile kopyalanırsa dizi kopyalanmaz. C99'dan önceki `data[1]` hilesi tanımsız davranıştır.

---

<b>S11. Bir yapıyı fonksiyona değerle mi, işaretçiyle mi verirsin? Fonksiyondan yapı döndürmek doğru mudur?</b>

<b>İdeal cevap:</b> Küçük olmayan her yapıyı `const T *` ile veririm: sadece adres (4 byte) taşınır, kopyalama ve stack kullanımı olmaz, `const` de değiştirilmeyeceğini belgeler. Değerle vermek bütün yapıyı stack'e kopyalar; AAPCS'te 4 kelimeye (16 byte) kadar olan kısmı register'larda, fazlası stack'te geçer. Yapı döndürmek geçerlidir; derleyici çağıranın ayırdığı bir alana yazar (gizli bir işaretçi parametresiyle). Küçük yapılar (ör. `{ int16_t x, y; }`) için değerle döndürmek temiz ve verimlidir; büyükler için çağıranın verdiği bir işaretçiye doldurmayı tercih ederim.

---

<b>S12. (Canlı kodlama) Union kullanarak sistemin endianness'ını bulan bir fonksiyon yaz.</b>

<b>İdeal cevap:</b>

```c
bool is_little_endian(void)
{
    union { uint32_t word; uint8_t bytes[4]; } u = { .word = 1u };
    return u.bytes[0] == 1u;          /* en düşük byte ilk adreste mi? */
}
```

C'de union ile tip dönüştürme tanımlıdır. Alternatif: `uint32_t x = 1; return *(uint8_t *)&x == 1;` (karakter tipiyle erişim her zaman geçerlidir). Derleme anında bilmek için GCC'nin `__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__` makrosu daha iyidir: hiç kod üretmez. Cortex-M çekirdekleri neredeyse her zaman little-endian'dır (STM32'lerin hepsi); mimari big-endian'ı isteğe bağlı olarak destekler.

---

## <a name="c8-815-kaynakça"></a>8.15 Kaynakça

<b>Standartlar ve belgeler</b>

- ISO/IEC 9899:2011 (C11), taslak N1570. §6.5.2.3 (üye erişimi, dipnot 95: union ile tip dönüştürme), §6.7.2.1 (yapı ve birlik belirteçleri, bit-field'lar, esnek dizi üyesi), §6.7.10 (`_Static_assert`), §7.19 (`offsetof`).
- Arm, <i>Procedure Call Standard for the Arm Architecture (AAPCS32)</i>, IHI 0042, 2024Q3. Bölüm 5.3 (bileşik tipler), 8.1.7 (bit-field'ların C eşlemesi), 8.1.7.4 (volatile bit-field'lar).
- STMicroelectronics, <i>RM0090</i>, Rev 22. Tablo 1 (taban adresleri), 7.3.24 Tablo 35 (RCC register haritası), 8.4.11 Tablo 40 (GPIO register haritası), 30.6 (USART register'ları).
- STMicroelectronics, [cmsis_device_f4](https://github.com/STMicroelectronics/cmsis_device_f4), `Include/stm32f407xx.h` (Apache-2.0).
- Arm, CMSIS-Core: `__I`, `__O`, `__IO`, `__IM`, `__OM`, `__IOM` niteleyicileri ve aygıt başlığı kuralları.
- GCC belgeleri: `packed` ve `aligned` öznitelikleri, [`-Wpadded`, `-Waddress-of-packed-member`](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html), [`-fstrict-volatile-bitfields`](https://gcc.gnu.org/onlinedocs/gcc/Code-Gen-Options.html).
- GDB belgeleri: [`ptype /o`](https://sourceware.org/gdb/current/onlinedocs/gdb.html/Symbols.html) (yapı yerleşimi ve boşluklar).
- MISRA C:2023, Rule 6.1 (bit-field tipleri), Rule 19.2 (`union` kullanımı), Dir 4.6 (boyutu belli tipler).

<b>Kitaplar ve makaleler</b>

- Eric S. Raymond, ["The Lost Art of Structure Packing"](http://www.catb.org/esr/structure-packing/).
- Peter van der Linden, <i>Expert C Programming</i>, Bölüm 5 ("Thinking of Linking") ve yapı düzeni notları.
- Michael Barr, <i>Embedded C Coding Standard (BARR-C:2018)</i>, Kural 5.2 (sabit genişlikli tipler), 6.x (bit-field ve union kullanımı).
- Jacob Beningo, <i>Reusable Firmware Development</i>, Apress, 2017. Bölüm 4–5 (register haritalama, struct overlay, HAL tasarımı).
- Interrupt (Memfault), ["Embedded C/C++ Unit Testing Basics"](https://interrupt.memfault.com/blog/unit-testing-basics) ve ["Unaligned accesses on Cortex-M"](https://interrupt.memfault.com/blog/) yazıları.
- Linux çekirdeği, `include/linux/container_of.h` ve `include/linux/list.h`.


<div class="page-break"></div>

# <a name="c9-bölüm-9--bellek-yönetimi-stack-heap-ve-statik-bellek"></a>Bölüm 9 — Bellek Yönetimi: Stack, Heap ve Statik Bellek

> <b>Bu bölümde:</b>
> - STM32F407'nin bellek haritasını datasheet'ten okuyacak; Flash, SRAM1/SRAM2 ve CCM RAM'in ne işe yaradığını, linker script'in RAM'i `.data`, `.bss`, heap ve stack arasında nasıl paylaştırdığını göreceksin.
> - Bir fonksiyon çağrısının stack'te ne bıraktığını Cortex-M4 assembly'sinde okuyacak, her fonksiyonun stack kullanımını GCC'ye (`-fstack-usage`) hesaplatacaksın.
> - Özyinelemenin ve kesmelerin stack maliyetini, stack taşmasının belirtilerini ve stack'i "boyayarak" en yüksek kullanımı ölçmeyi öğreneceksin.
> - `malloc`/`free`'nin bare-metal'de nasıl çalıştığını (`_sbrk`), kod boyutuna maliyetini ve parçalanmayı (fragmentation) bir simülasyonda göreceksin.
> - Gömülü sistemlerde dinamik bellekten neden kaçınıldığını ve alternatiflerini (statik ayırma, blok havuzu, arena) öğreneceksin.
> - O(1) çalışan, birim testli bir sabit boyutlu blok havuzu (memory pool) yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek) — bellek bölümleri, [Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri) — işaretçiler, [Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama) — hizalama.

---

## <a name="c9-91-bir-programın-bellek-düzeni"></a>9.1 Bir Programın Bellek Düzeni

Masaüstünde her program kendi sanal adres uzayında çalışır; işletim sistemi stack'i büyütür, heap'e sayfa ekler, geçersiz bir erişimde programı durdurur. Bir mikrodenetleyicide bunların hiçbiri yoktur: fiziksel bellek, sabit adreslerde, olduğu gibi programındır. Nereye ne konacağına <b>sen</b> (linker script ile) karar verirsin.

### <a name="c9-belgeden-stm32f407nin-belleği"></a>Belgeden: STM32F407'nin belleği

![DS8626 Figure 18: STM32F40xxx bellek haritası; 0x2000 0000'daki 112 KB ve 16 KB SRAM, 0x1000 0000'daki 64 KB CCM data RAM ve 0x0800 0000'daki Flash işaretli](../images/memory/ds_memory_map_full.png)

<sub>Kaynak: DS8626 Rev 12, Bölüm 5, Figure 18 "STM32F40xxx memory map", s. 73</sub>

① SRAM `0x2000 0000`'dan başlar: önce 112 KB (SRAM1), hemen arkasından 16 KB (SRAM2): toplam 128 KB'lık kesintisiz bir blok. `0x2002 0000`'dan sonrası ayrılmış. ② CCM (core coupled memory) data RAM, 64 KB, `0x1000 0000`'da, ayrı bir yerde. ③ Flash `0x0800 0000`'dan başlar (1 MB).

RM0090 bu blokların farkını anlatıyor:

![RM0090 2.3.1: 192 KB sistem SRAM'i; SRAM1 ve SRAM2 0x2000 0000'da ve bütün AHB master'larınca erişilebilir; CCM 0x1000 0000'da ve sadece CPU tarafından D-bus üzerinden erişilebilir](../images/memory/rm_sram.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 2.3.1 "Embedded SRAM", s. 68</sub>

① Kartın "192 KB RAM"i tek bir blok değil: 128 KB + 64 KB. ② SRAM1/SRAM2'ye bütün bus master'lar (CPU, DMA, USB, Ethernet) erişebilir. ③ CCM'ye <b>sadece CPU</b> erişebilir: DMA oradaki bir tampona yazamaz.

Bu son ayrıntının pratik bir sonucu var. CCM sıfır bekleme durumlu ve bus matrisinden bağımsız olduğu için stack'i, sık kullanılan değişkenleri veya bir RTOS'un görev stack'lerini koymak için iyi bir yerdir. Ama stack CCM'deyse, stack'teki yerel bir diziyi DMA'ya vermek sessizce çalışmaz (Bölüm 28). Kitaptaki linker script'ler şimdilik sadece 128 KB'lık SRAM'i kullanıyor.

### <a name="c9-linker-script-rami-nasıl-paylaştırır"></a>Linker script RAM'i nasıl paylaştırır?

[Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)'daki linker script RAM'e sadece `.data` ve `.bss` koyuyordu; stack, RAM'in sonundan (`_estack`) aşağı büyüyordu ve ne kadar yer kaldığını kimse kontrol etmiyordu. Bu bölümün linker script'i ([`code/09_memory/common/linker.ld`](../code/09_memory/common/linker.ld)) heap ve stack için açıkça yer ayırıyor:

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

`ASSERT` sayesinde `.data + .bss + heap + stack` 128 KB'ı aşarsa program <b>link aşamasında</b> hata verir. Ama dikkat: bu, ayrılan alanların sığdığını garanti eder, stack'in 4 KB'ı aşmayacağını değil. Stack'in gerçekte ne kadar büyüdüğünü kimse kontrol etmez; [9.3](#c9-93-stack-taşması)'te onu ölçeceğiz.

---

## <a name="c9-92-stack-fonksiyon-çağrısı-ve-stack-çerçevesi"></a>9.2 Stack: Fonksiyon Çağrısı ve Stack Çerçevesi

Stack, fonksiyonların yerel değişkenlerini, kaydedilmesi gereken register'larını ve dönüş adreslerini tutan bellek bölgesidir. Cortex-M4'ün stack'i <b>tam azalan</b> (full descending) bir stack'tir:

![PM0214 2.1.2: işlemci tam azalan stack kullanır; SP son yazılan elemanı gösterir, push önce SP'yi azaltır sonra yazar](../images/memory/pm_stack.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.1.2 "Stacks", s. 17</sub>

① "Azalan": stack düşük adreslere doğru büyür. "Tam": SP, en son yazılan elemanı gösterir; `push` önce SP'yi 4 azaltır, sonra yazar. Bu yüzden başlangıç SP'si RAM'in sonunun <b>bir ötesi</b> olabilir (`0x2002 0000`): ilk `push` `0x2001 FFFC`'ye yazar.

### <a name="c9-bir-çağrının-stackte-bıraktığı-iz"></a>Bir çağrının stack'te bıraktığı iz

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

### <a name="c9-gccye-stack-kullanımını-sormak"></a>GCC'ye stack kullanımını sormak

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

`.su` dosyası her fonksiyonun <b>kendi</b> çerçevesini verir. Programın toplam stack ihtiyacı, çağrı grafiğindeki en derin yolun üzerindeki çerçevelerin toplamıdır: `main` → `a` → `b` → `c` zincirinde `su(main) + su(a) + su(b) + su(c)`. Bunu elle veya araçlarla (GCC `-fcallgraph-info`, puncover, ticari statik analizörler) hesaplarsın ([Lab 8.4](#c9-912-uygulamalı-lab-ve-kodlama-soruları)).

### <a name="c9-özyinelemenin-bedeli"></a>Özyinelemenin bedeli

`sum_rec` her düğüm için kendini çağırır ve her çağrı 16 byte'lık yeni bir çerçeve açar. 100 düğümlük bir liste 1,6 KB; 1000 düğümlük bir liste 16 KB stack ister: 4 KB'lık stack'i dört kez taşırır. Aynı işi yapan `sum_iter`'in stack kullanımı sıfırdır ve liste uzunluğundan bağımsızdır.

> [!NOTE]
> GCC bazen özyinelemeyi kendisi döngüye çevirir. Bu bölümün kart programında (`watermark.elf`) `return n->value + sum_rec(n->next);` satırı `-O2`'de tam olarak böyle bir döngüye dönüştü; bu yüzden orada `-fno-optimize-sibling-calls` ile derleniyor. `stack_usage.c`'de ise GCC özyinelemeyi kendi içine 7 kat açıp 48 byte'lık bir çerçeve üretmişti (`noinline` bunu engelliyor). Derleyicinin seni kurtarmasına güvenme: stack ihtiyacı belirsiz olan özyinelemeyi gömülü kodda kullanma ya da derinliğini sınırla. MISRA C Rule 17.2 özyinelemeyi tamamen yasaklar.

### <a name="c9-kesmeler-de-stack-kullanır"></a>Kesmeler de stack kullanır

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

## <a name="c9-93-stack-taşması"></a>9.3 Stack Taşması

Stack ayrılan alanı aşarsa altındaki belleğe yazar. Masaüstünde bu "segmentation fault" demektir; MCU'da genellikle <b>hiçbir şey olmaz</b>, en azından hemen. Bizim yerleşimimizde stack'in altında boş alan, onun altında heap, onun altında `.bss` ve `.data` var. Taşan stack önce heap'teki verileri, sonra global değişkenleri sessizce ezer. Belirtiler:

- Global bir değişken veya bir durum bayrağı, kimse yazmadığı halde değişiyor.
- Program bazı girdilerde (uzun bir komut, derin bir menü, çok sayıda iç içe kesme) rastgele çöküyor; hata ayıklayıcıda bakınca çöküş yeri her seferinde farklı.
- HardFault: ezilen bir dönüş adresi (LR) veya fonksiyon işaretçisi geçersiz bir yere atlatıyor.
- Hata `-O0`'da çıkmıyor, `-O2`'de çıkıyor (veya tersi): optimizasyon çerçeve boyutlarını değiştirdi.

### <a name="c9-statik-analiz-derleme-anında"></a>Statik analiz: derleme anında

GCC'ye bir sınır verip onu aşan fonksiyonlar için uyarı istemek en ucuz önlemdir:

![make stack_warn: big_local için stack usage is 1032 bytes, vla için stack usage might be unbounded uyarısı](../images/memory/03_stack_warn.png)

```bash
make stack_warn
```

`-Wstack-usage=256` her fonksiyonu tek tek kontrol eder; toplam derinliği bilmez. Büyük yerel dizileri ve VLA'ları yakalamak için yeterlidir. Büyük bir tampon gerçekten gerekiyorsa onu `static` yap (`.bss`'e taşınır, boyutu `size` çıktısında görünür) veya bir havuzdan al.

### <a name="c9-dinamik-ölçüm-stacki-boyamak"></a>Dinamik ölçüm: stack'i boyamak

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

### <a name="c9-taşmayı-yakalamak"></a>Taşmayı yakalamak

Ölçmek, taşmayı <b>önlemez</b>. Taşma anında hemen bir fault almak için üç yöntem var:

- <b>Stack'i RAM'in en altına koymak.</b> Stack `0x2000 0000`'dan yukarıda başlar ve `.data`/`.bss` onun üstüne konursa, taşan stack `0x2000 0000`'ın altına iner. Bellek haritasına göre ([9.1](#c9-91-bir-programın-bellek-düzeni)) orası ayrılmış (reserved) bir bölgedir: ilk yazma bir BusFault üretir. Maliyetsiz ve etkili bir yöntemdir; linker script'te sadece bölümlerin sırası değişir (Bölüm 13).
- <b>MPU koruma bölgesi.</b> Stack'in altına 32 byte'lık erişimsiz bir MPU bölgesi koymak; taşma MemManage fault'a dönüşür (Bölüm 29).
- <b>Kanarya.</b> Stack'in en altına bilinen bir değer yazıp periyodik olarak kontrol etmek. Taşmayı sonradan fark eder, ama hiçbir donanım gerektirmez. (`-fstack-protector` ise fonksiyon içindeki tampon taşmalarını yakalamak için her çerçeveye kanarya koyar; ayrı bir konudur.)

Cortex-M33 gibi Armv8-M çekirdeklerinde `MSPLIM`/`PSPLIM` register'ları stack sınırını donanımla denetler; Cortex-M4'te bu yoktur.

---

## <a name="c9-94-heap-malloc-ve-free-nasıl-çalışır"></a>9.4 Heap: `malloc` ve `free` Nasıl Çalışır?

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

### <a name="c9-kod-boyutuna-maliyeti"></a>Kod boyutuna maliyeti

Aynı işi statik bir diziyle ve `malloc`/`free` ile yapan iki program ([`heap_cost/main.c`](../code/09_memory/heap_cost/main.c)):

![heap_cost: static.elf 212 byte text ve 72 byte bss; heap.elf 880 byte text, 84 byte data ve 4116 byte bss; nm ile _malloc_r, _free_r, sbrk_aligned ve _impure_data'nın newlib-nano'dan geldiği görülüyor](../images/memory/07_heap_cost.png)

```bash
cd ~/Embedded_System/code/09_memory/heap_cost
make
make syms
```

`malloc` kullanmak (newlib-nano, en küçük C kütüphanesiyle) Flash'a yaklaşık 670 byte ve RAM'e 84 byte (`_impure_data`: kütüphanenin her iş parçacığı için tuttuğu durum) ekledi; bunun üzerine 4 KB heap. 1 MB Flash'lı bir STM32F407'de bu önemsiz görünebilir, ama 16 KB Flash'lı bir MCU'da değildir. Asıl maliyet ise boyutta değil, davranışta.

### <a name="c9-parçalanma-fragmentation"></a>Parçalanma (fragmentation)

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

### <a name="c9-sızıntı-memory-leak"></a>Sızıntı (memory leak)

`free` edilmeyen her blok, program bitene kadar kayıptır; gömülü bir cihazda program hiç bitmez. Sızıntılar genellikle hata yollarında olur: fonksiyon bir hata bulup erken döner ve ayırdığı belleği bırakmayı unutur ([Lab 8.3](#c9-912-uygulamalı-lab-ve-kodlama-soruları)). Masaüstünde Valgrind ve AddressSanitizer bunu bulur; MCU'da genellikle bunlar yoktur. Bu yüzden gömülü kod `malloc` sarmalayıcıları ve heap istatistikleriyle (açık blok sayısı, en düşük boş bellek) izlenir.

---

## <a name="c9-95-gömülü-sistemde-neden-dinamik-bellekten-kaçınılır"></a>9.5 Gömülü Sistemde Neden Dinamik Bellekten Kaçınılır?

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

## <a name="c9-96-alternatifler-statik-ayırma-blok-havuzu-ve-arena"></a>9.6 Alternatifler: Statik Ayırma, Blok Havuzu ve Arena

<b>Statik ayırma.</b> Bellek ihtiyacı derleme anında biliniyorsa en iyisi budur: global veya `static` diziler. Boyut `size` çıktısında görünür, linker sığmazsa hata verir, çalışma anında hiçbir maliyet yoktur.

```c
static uint8_t s_rx_buffer[256];             /* UART alım tamponu */
static struct sensor_sample s_log[128];      /* son 128 ölçüm */
```

<b>Sabit boyutlu blok havuzu (memory pool).</b> Çalışma anında ayırma gerekiyorsa ama nesnelerin boyutu belliyse (mesajlar, paketler, zamanlayıcılar): N tane eşit boyutlu blok önceden ayrılır, `alloc` ve `free` bunlardan birini verir/geri alır. Bütün bloklar aynı boyutta olduğu için parçalanma olamaz; hem `alloc` hem `free` O(1)'dir. Bu bölümün mini projesi ([9.10](#c9-910-mini-proje)).

<b>Arena (bump) ayırıcı.</b> Büyük bir bloktan sırayla parça verilir; tek tek serbest bırakma yoktur, hepsi birlikte sıfırlanır. Bir mesajı ayrıştırmak, bir komutu işlemek gibi "başla – kullan – hepsini bırak" işleri için idealdir. `alloc` bir toplama işlemidir ([Lab 8.2](#c9-912-uygulamalı-lab-ve-kodlama-soruları)).

<b>RTOS heap şemaları.</b> FreeRTOS beş tane sunar: `heap_1` (sadece ayır), `heap_2` (eski, birleştirmesiz), `heap_3` (`malloc`'u kilitle sarar), `heap_4` (birleştirmeli first-fit, en yaygın), `heap_5` (birden fazla bellek bölgesi, ör. SRAM + CCM). Bölüm 32'de.

| Yöntem | Ayırma süresi | Parçalanma | Serbest bırakma | Tipik kullanım |
|---|---|---|---|---|
| Statik | Yok (derleme anı) | Yok | Yok | Tamponlar, tablolar, sürücü durumları |
| Blok havuzu | O(1) | Yok (iç parçalanma olabilir) | Tek tek, O(1) | Mesajlar, paketler, olaylar |
| Arena | O(1) | Yok | Hepsi birden | Ayrıştırma, istek başına geçici veri |
| `malloc`/`free` | Belirsiz | Var | Tek tek | Masaüstü; gömülüde sadece açılışta |

---

## <a name="c9-97-segmentation-fault-mcuda-neye-karşılık-gelir"></a>9.7 "Segmentation Fault" MCU'da Neye Karşılık Gelir?

Bir MCU'da işletim sistemi olmadığı için "segmentation fault" mesajı da yoktur. Geçersiz bir bellek erişiminin sonucu, adresin bellek haritasında nereye düştüğüne bağlıdır:

| Erişim | Ne olur? |
|---|---|
| Geçerli RAM'in içinde ama başka bir değişkenin üzerinde (taşma, sarkan işaretçi) | <b>Hiçbir şey</b>: sessiz bozulma. En tehlikelisi |
| `0x0000 0000` (NULL) | Okuma Flash'ın aynasından değer döndürür, yazma iptal edilir ([7.9](#c7-79-tehlikeli-adresler-null-sarkan-hizasız)) |
| Ayrılmış (reserved) bir bölge, ör. `0x2002 0000` – `0x3FFF FFFF` | <b>BusFault</b>; BusFault açılmadıysa <b>HardFault</b> |
| Saati kapalı bir çevre biriminin register'ı | Okuma 0 döner, yazma etkisizdir; hata yok |
| MPU'nun yasakladığı bir bölge | <b>MemManage</b> fault (MPU yapılandırılmışsa) |
| Hizasız `LDRD`/`LDM` veya en düşük biti 0 olan bir dallanma adresi | <b>UsageFault</b> |

Fault işleyicisi yazılmadıysa bütün bunlar startup kodundaki `Default_Handler`'ın sonsuz döngüsünde biter ([Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)): program "donmuş" görünür. Bölüm 29'da fault register'larını (`CFSR`, `HFSR`, `BFAR`) okuyup hatanın hangi adresten ve hangi komuttan kaynaklandığını bulan bir fault işleyicisi yazacağız. Masaüstündeki "segmentation fault"un MCU'daki en yakın karşılığı budur: ama onu senin kurman gerekir.

---

## <a name="c9-98-özet"></a>9.8 Özet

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

## <a name="c9-99-karşılaşılabilecek-problemler"></a>9.9 Karşılaşılabilecek Problemler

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

## <a name="c9-910-mini-proje"></a>9.10 Mini Proje

### <a name="c9-gereksinim"></a>Gereksinim

Sabit boyutlu bloklardan oluşan bir bellek havuzu (memory pool) yaz:

- Bellek dışarıdan, statik bir diziden verilsin; heap ve `_sbrk` kullanılmasın.
- `pool_alloc` ve `pool_free` O(1) çalışsın: süreleri blok sayısından bağımsız olsun.
- Bloklar 8 byte hizalı olsun (içine `double` veya `uint64_t` içeren yapılar konabilsin).
- `pool_free` geçersiz işaretçileri (havuz dışı, blok başı olmayan) ve iki kez serbest bırakmayı reddetsin.
- En düşük boş blok sayısı (su seviyesi) izlensin: havuzun boyutu buna göre ayarlanır.
- Birim testleri bilgisayarda çalışsın; aynı kod kart için derlensin.

Dosyalar: [`code/09_memory/mempool/`](../code/09_memory/mempool/).

### <a name="c9-tasarım-boş-blokların-içinden-geçen-liste"></a>Tasarım: boş blokların içinden geçen liste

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

### <a name="c9-ayırma-ve-serbest-bırakma"></a>Ayırma ve serbest bırakma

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

### <a name="c9-kullanım"></a>Kullanım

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

### <a name="c9-test"></a>Test

[`test_pool.c`](../code/09_memory/mempool/test_pool.c) dört test fonksiyonu ve küçük bir `CHECK` makrosuyla (Bölüm 34'te Unity çerçevesine geçeceğiz) havuzu sınıyor: başlatma ve yuvarlama, havuz boşalana kadar ayırma (blokların hizalı ve çakışmasız olduğu, bütün bloğun kullanılabildiği), serbest bırakıp yeniden ayırma (su seviyesi), geçersiz ve çift serbest bırakma.

![test_pool: init, alloc_until_empty, free_and_reuse ve invalid_free testleri geçti; 31 kontrol, 0 hata](../images/memory/08_pool_test.png)

```bash
cd ~/Embedded_System/code/09_memory/mempool
make && ./test_pool
```

### <a name="c9-kartta-kod-ve-süre"></a>Kartta: kod ve süre

![pool_arm.lst: 212 byte; pool_alloc döngüsüz, 10 komut: free_list'i oku, boşsa NULL, sonraki boş bloğu al, free_list ve free_count'u yaz, gerekirse min_free'yi güncelle](../images/memory/09_pool_arm.png)

```bash
make pool_arm.lst
```

Bütün havuz 212 byte; `malloc`'un 670 byte'ının üçte biri. `pool_alloc` <b>döngüsüz</b> 10 komut: süresi havuzda kaç blok olduğundan bağımsız. Bir kesme içinden bile çağrılabilir; tek şart, kesme ile ana kodun aynı havuzu aynı anda değiştirmemesidir: `free_list`'in okunup yazılması arasına bir kesme girerse liste bozulur. Ortak kullanımda çağrılar kısa bir kritik bölgeye alınır (Bölüm 16 ve 33).

<b>Genişletme:</b>

1. Farklı boyutlarda üç havuz (32, 128, 512 byte) kur ve istenen boyuta göre en küçük uygun havuzdan veren bir `mem_alloc(size_t n)` yaz. Bu, birçok RTOS'un "çok havuzlu" ayırıcısıdır.
2. Çift serbest bırakmayı O(1)'de yakalamak için her blok için bir bitlik "dolu" haritası (bitmap) ekle ([Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler)).
3. `pool_alloc`'u kesmeleri kısa süre kapatarak (PRIMASK sakla-geri yükle, [Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek) Lab 5.4) güvenli hale getir.

---

## <a name="c9-911-teorik-değerlendirme-soruları"></a>9.11 Teorik Değerlendirme Soruları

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

### <a name="c9-cevap-anahtarı"></a>Cevap Anahtarı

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

## <a name="c9-912-uygulamalı-lab-ve-kodlama-soruları"></a>9.12 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/09_memory/`](../code/09_memory/) ve [`code/09_memory/lab/`](../code/09_memory/lab/).

<b>Lab 8.1 — Stack kullanımını tahmin et.</b> [`stack_usage.c`](../code/09_memory/stack_usage.c)'deki altı fonksiyonun Cortex-M4'teki çerçeve boyutunu tahmin et, sonra `make stack_usage.su` ile karşılaştır. Ardından `with_buffer`'daki diziyi 60 byte'a indir: çerçeve kaç olur? `static uint8_t buf[64];` yaparsan?

<b>Çözüm:</b> Tahminler [9.2](#c9-92-stack-fonksiyon-çağrısı-ve-stack-çerçevesi)'deki tablodaki gibi. 60 byte'lık dizi: 60 + 4 (LR) = 64, zaten 8'in katı → 64 byte. `static` dizi: `.bss`'e taşınır, çerçeve 8 byte'a (LR + hiza) iner; ama fonksiyon artık reentrant değildir (iki kesme aynı anda çağırırsa aynı tamponu paylaşır).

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

Kontrolü `a->used + pad + n > a->size` diye yazmak, çok büyük bir `n` için toplamayı taşırıp yanlışlıkla "sığar" dedirtebilir. Çıkarmalarla yazılmış hali taşmaz. Hizalama `(x + a - 1) & ~(a - 1)` kalıbıdır: `a - 1` alt bitleri seçen maske, `~(a - 1)` onları temizleyen maske ([Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler)); `align` 2'nin kuvveti olmalı.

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

## <a name="c9-913-mülakat-soruları-ve-cevapları"></a>9.13 Mülakat Soruları ve Cevapları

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

<b>İdeal cevap:</b> Bloklar statik bir diziden; boş bloklar, her boş bloğun ilk kelimesinde bir sonrakinin adresini tutan bir listeye (free list) bağlı. `alloc` listenin başını alır, `free` bloğu başa ekler: ikisi de O(1). Konuşulması gerekenler: blok boyutunun işaretçiyi tutacak kadar büyük ve hizalı (8'in katı) olması; `free`'de işaretçinin havuza ait ve blok başı olduğunun kontrolü; çift `free`'nin tespiti (O(n) liste taraması veya bir bitmap); su seviyesi istatistiği; kesme ile ana kod arasında kullanılacaksa kritik bölge. Çözüm [9.10](#c9-910-mini-proje)'da.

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

## <a name="c9-914-kaynakça"></a>9.14 Kaynakça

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


<div class="page-break"></div>

# <a name="c10-bölüm-10--önişlemci-makrolar-ve-inline-fonksiyonlar"></a>Bölüm 10 — Önişlemci, Makrolar ve Inline Fonksiyonlar

> <b>Bu bölümde:</b>
> - Önişlemcinin derleyiciden önce ne yaptığını `gcc -E` çıktısında göreceksin; kart seçimi ve debug/release ayrımını koşullu derlemeyle yapacaksın.
> - Makro yazmanın üç klasik tuzağını (parantez, yan etkili argüman, çift değerlendirme) gerçek açılımlarıyla göreceksin; çok satırlı makroların neden `do { } while (0)` ile yazıldığını derleme hatasıyla öğreneceksin.
> - `#` ve `##` operatörlerini C standardından okuyacak, X-macro tekniğiyle tek bir listeden enum, tablo ve doğrulama kodu üreteceksin.
> - `static inline` fonksiyonlarla makroları aynı Cortex-M4 koduna bakarak karşılaştıracaksın.
> - `_Static_assert`, `__FILE__`, `__LINE__` ve ARM derleyicisinin hazır makrolarını; gömülü yazılımda sık kullanılan GCC özniteliklerini (`weak`, `section`, `aligned`, `used`, `naked`...) `nm` ve `objdump` ile göreceksin.
> - X-macro ile tanımlanan hata kodları ve derleme anında filtrelenen, kapalı seviyeleri ikili dosyaya hiç girmeyen bir log sistemi yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler) — bit makroları, [Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek) — `static`, `inline`, [Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama) — register yapıları.

---

## <a name="c10-101-önişlemcinin-i̇şi"></a>10.1 Önişlemcinin İşi

C derleyicisi kaynak dosyayı doğrudan derlemez. Önce <b>önişlemci</b> (preprocessor) dosyayı bir metin olarak işler: `#include` edilen dosyaları içeri kopyalar, makroları açar, `#if` bloklarından seçilmeyenleri siler, yorumları kaldırır. Derleyicinin gördüğü şey bu işlemin sonucudur. Önişlemci C'yi bilmez: tipleri, değişkenleri, kapsamı tanımaz, sadece kelimeleri (token) değiştirir.

Bu çıktıyı görmek için `gcc -E` (önişlemeden sonra dur) kullanılır; `-P` satır işaretlerini (`# 12 "board.h"`) gizler. [`pre_demo.c`](../code/10_preprocessor/pre_demo.c) bir kart başlığını include ediyor ve birkaç makro kullanıyor:

```c
#include "board.h"

#define LED_PIN        12u
#define LED_MASK       (1u << LED_PIN)
#define DELAY_LOOPS    (CPU_HZ / 1000u)          /* board.h'den gelen CPU_HZ */

unsigned delay_loops(void)
{
#if DEBUG_BUILD
    return DELAY_LOOPS * 10u;                    /* debug: daha yavaş yanıp sönsün */
#else
    return DELAY_LOOPS;
#endif
}
```

![make pre_demo.i: önişlemci çıktısında makrolar açılmış ve #else dalı seçilmiş; pre_nucleo ile DEBUG_BUILD=1 dalı; pre_none ile kart seçilmeyince #error mesajı](../images/preproc/01_pre_demo.png)

```bash
cd ~/Embedded_System/code/10_preprocessor
make pre_demo.i
make pre_nucleo
make pre_none
```

Üç şey dikkat çekiyor:

- Derleyiciye giden metinde `LED_MASK`, `LED_PIN`, `CPU_HZ` gibi adlar <b>yok</b>; yerlerinde değerleri var. Makrolar ikili dosyada hiçbir iz bırakmaz, hata ayıklayıcı onları göremez (`const` değişkenlerden farkı, [Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)).
- `#if DEBUG_BUILD` derleme anında değerlendirilir; seçilmeyen dal derleyiciye hiç ulaşmaz. `-DDEBUG_BUILD=1` komut satırından bir makro tanımlar.
- `board.h`'deki `#error` kart seçilmediğinde derlemeyi anlaşılır bir mesajla durdurur. Yanlış yapılandırmayla sessizce derlenen bir projeden çok daha iyidir.

### <a name="c10-derleme-dört-aşamada"></a>Derleme dört aşamada

```text
main.c ──(önişlemci: cpp)──> main.i ──(derleyici: cc1)──> main.s ──(assembler: as)──> main.o
                                                                                         │
startup.o, diğer .o'lar, kütüphaneler ──────────────────────(linker: ld)─────────────> program.elf
```

`gcc` bu adımların hepsini sırayla çalıştıran bir sürücüdür. Her aşamanın çıktısını ayrı ayrı görmek mümkündür: `-E` (önişlemci), `-S` (assembly), `-c` (nesne dosyası). Bölüm 12'de bu zinciri adım adım izleyeceğiz.

### <a name="c10-include--ve"></a>`#include`: `"..."` ve `<...>`

`#include "board.h"` önce kaynak dosyanın klasöründe, sonra `-I` ile verilen klasörlerde arar. `#include <stdint.h>` sadece `-I` klasörlerinde ve sistem klasörlerinde arar. Kural: projenin kendi başlıkları için tırnak, derleyici ve kütüphane başlıkları için köşeli parantez.

---

## <a name="c10-102-nesne-ve-fonksiyon-benzeri-makrolar"></a>10.2 Nesne ve Fonksiyon Benzeri Makrolar

İki tür makro vardır:

```c
#define LED_PIN      12u               /* nesne benzeri: bir değerin adı */
#define SQUARE(x)    ((x) * (x))       /* fonksiyon benzeri: parametreli metin şablonu */
```

Fonksiyon benzeri makro bir fonksiyon <b>değildir</b>: argümanlar hesaplanıp aktarılmaz, metin olarak yerine konur. Bu basit kural üç tuzak doğurur. [`macro_traps.c`](../code/10_preprocessor/macro_traps.c) hepsini gösteriyor; önce önişlemcinin ne ürettiğine, sonra programın ne yazdırdığına bakalım:

![macro_traps: SQUARE_BAD(1 + 2) açılımı 1 + 2 * 1 + 2 ve sonucu 5, 10 * DOUBLE_BAD(3) açılımı 10 * 3 + 3 ve sonucu 33; MIN(read_sensor(), 25) read_sensor'ı iki kez çağırıyor; SQUARE(i++) açılımı ((i++) * (i++))](../images/preproc/02_macro_traps.png)

```bash
make macro_traps.i
make macro_traps && ./macro_traps
```

<b>1. Parantez.</b> `#define SQUARE_BAD(x) x * x` için `SQUARE_BAD(1 + 2)`, `1 + 2 * 1 + 2` olur: 5. `#define DOUBLE_BAD(x) x + x` için `10 * DOUBLE_BAD(3)`, `10 * 3 + 3` olur: 33. Kural: <b>her parametre ve bütün gövde parantez içinde</b>.

```c
#define SQUARE(x)    ((x) * (x))
#define DOUBLE(x)    ((x) + (x))
#define GPIOA_IDR    (*(volatile uint32_t *)(0x40020000u + 0x10u))   /* Lab 6.6 */
```

<b>2. Çift değerlendirme.</b> `MIN(a, b)` makrosu doğru parantezlense bile kazanan argümanı <b>iki kez</b> yazar: `((read_sensor()) < (25) ? (read_sensor()) : (25))`. Sensör iki kez okunur; ilk okuma 10, ikincisi 20 döndürdüğü için sonuç 10 değil 20. Bir register okuması, bir FIFO'dan veri çekme veya bir sayaç artırma da aynı şekilde iki kez yapılır.

<b>3. Yan etkili argüman.</b> `SQUARE(i++)`, `((i++) * (i++))` olur: aynı değişken araya bir sıralama noktası girmeden iki kez değiştiriliyor. Bu tanımsız davranıştır ([Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)); GCC bu durumu fark edip uyarıyor:

![make macro_traps: GCC operation on i may be undefined uyarısı veriyor ve hatanın SQUARE makrosunun tanımından geldiğini gösteriyor](../images/preproc/03_seqpoint.png)

Bu iki sorunun makro içinde genel bir çözümü yoktur. Ya argüman olarak yan etkisiz bir ifade verirsin (`int v = read_sensor(); MIN(v, 25)`), ya da makro yerine bir `static inline` fonksiyon yazarsın ([10.6](#c10-106-static-inline-fonksiyonlar-ve-makrolar)). GCC'nin ifade-deyim eklentisiyle tek değerlendirmeli bir `MIN` de yazılabilir ([Lab 9.1](#c10-1012-uygulamalı-lab-ve-kodlama-soruları)).

Birkaç yazım kuralı daha:

- Makro adları BÜYÜK HARF; böylece okuyan "burada metin değiştiriliyor" diye bilir.
- Fonksiyon benzeri makroda ad ile `(` arasında boşluk olmaz: `#define F (x) ...` "F" adlı nesne benzeri bir makrodur ve değeri `(x) ...`'dır.
- Makro sonunda `;` olmaz; çağıran koyar.

---

## <a name="c10-103-çok-satırlı-makrolar-do---while-0"></a>10.3 Çok Satırlı Makrolar: `do { } while (0)`

Bir makro birden fazla deyim içeriyorsa, onları sarmalamanın doğru yolu ilk bakışta tuhaf görünür. Neden basit bir `{ }` bloğu yetmez? [`dowhile.c`](../code/10_preprocessor/dowhile.c):

```c
/* HATALI: { } bloğu */
#define LED_TOGGLE(pin)  { s_odr ^= (1u << (pin)); printf(...); }

if (error)
    LED_TOGGLE(14u);        /* kırmızı */
else
    LED_TOGGLE(12u);        /* yeşil */
```

![make dowhile_bad: else without a previous if derleme hatası; do-while(0) sürümü derlenip doğru çalışıyor](../images/preproc/04_dowhile.png)

```bash
make dowhile_bad
make dowhile && ./dowhile
```

Açılımda `if (error) { ... };` oluşur: bloğun arkasındaki `;` ayrı bir boş deyimdir ve `if`'i sonlandırır. Ardından gelen `else`'in bağlanacağı bir `if` kalmaz. Çözüm, makroyu sonunda `;` bekleyen <b>tek bir deyime</b> çevirmektir:

```c
#define LED_TOGGLE(pin)                                               \
    do {                                                              \
        s_odr ^= (1u << (pin));                                       \
        printf("PD%u -> %u\n", (pin), (unsigned)((s_odr >> (pin)) & 1u)); \
    } while (0)
```

`do { ... } while (0)` gövdeyi bir kez çalıştırır ve sonunda `;` ister; derleyici döngüyü tamamen kaldırır, maliyeti sıfırdır. Satır sonlarındaki `\` makronun bir sonraki satırda devam ettiğini söyler; `\`'dan sonra boşluk bile olmamalıdır.

Linux çekirdeği, FreeRTOS ve CMSIS'teki çok satırlı makroların hepsi bu kalıpla yazılır.

---

## <a name="c10-104--ve--operatörleri-x-macro"></a>10.4 `#` ve `##` Operatörleri; X-Macro

### <a name="c10--metne-çevirme"></a>`#`: metne çevirme

![C11 6.10.3.1 paragraf 2 (__VA_ARGS__) ve 6.10.3.2 paragraf 2: # işaretinden sonra gelen parametre, argümanın yazımını içeren bir metin sabitine dönüşür](../images/preproc/c11_stringize.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.10.3.1 paragraf 2 ve §6.10.3.2 paragraf 2, s. 168</sub>

① `...` ile tanımlanan bir makroda `__VA_ARGS__`, değişken sayıdaki argümanların yerine geçer (log makrolarında kullanacağız). ② Gövdede `#` ile başlayan bir parametre, argümanın <b>yazıldığı haliyle</b> bir metin sabitine dönüşür.

`#`, hata mesajlarında ifadenin kendisini yazdırmak için çok kullanışlıdır:

```c
#define SHOW(expr)   printf("%-28s = %ld\n", #expr, (long)(expr))

SHOW(BIT_MSK(USART_SR_TXE));      /* "BIT_MSK(USART_SR_TXE)" = 128 */
```

### <a name="c10--birleştirme"></a>`##`: birleştirme

![C11 6.10.3.3 paragraf 3: yerine koyma listesindeki her ## silinir ve önceki token sonrakiyle birleştirilir](../images/preproc/c11_paste.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.10.3.3, s. 169</sub>

① `##` iki token'ı tek bir token yapar. Register ve bit adlarını parçalardan kurmak için kullanılır:

```c
#define REG(periph, reg)    periph##_##reg
#define BIT_MSK(name)       (1u << name##_Pos)

REG(GPIOD, ODR)             /* GPIOD_ODR */
BIT_MSK(USART_SR_TXE)       /* (1u << USART_SR_TXE_Pos) */
```

### <a name="c10-i̇ki-seviyeli-metne-çevirme"></a>İki seviyeli metne çevirme

`#` argümanı <b>açmadan</b> metne çevirir. Bir makronun değerini metin yapmak istiyorsan bir ara makro gerekir:

```c
#define STR_(x)     #x
#define STR(x)      STR_(x)

#define FW_MAJOR    2
#define FW_MINOR    7
#define FW_VERSION  STR(FW_MAJOR) "." STR(FW_MINOR)    /* "2" "." "7" -> "2.7" */
```

`STR_(FW_MAJOR)` doğrudan `"FW_MAJOR"` olur. `STR(FW_MAJOR)` ise önce argümanı açar (2), sonra `STR_(2)`'yi çağırır: `"2"`. Yan yana yazılan metin sabitlerini derleyici birleştirir.

![stringify: BIT_MSK açılımları 128 ve 160, REG(GPIOD, ODR), STR_(FW_MAJOR) "FW_MAJOR" ve STR(FW_MAJOR) "2", FW_VERSION "2.7", __FILE__, __LINE__ ve __func__](../images/preproc/05_stringify.png)

```bash
make stringify && ./stringify
```

### <a name="c10-x-macro-tek-liste-birden-fazla-çıktı"></a>X-macro: tek liste, birden fazla çıktı

Gömülü projelerde sık karşılaşılan bir sorun: bir `enum` (hata kodları, komutlar, durumlar) ve ona paralel bir tablo (adlar, açıklamalar, işleyiciler) ayrı ayrı tutulur. Biri güncellenip diğeri unutulduğunda tablo kayar: 5 numaralı hata 6 numaranın açıklamasıyla yazdırılır. <b>X-macro</b> tekniği bütün bilgiyi tek bir listede tutar ve her çıktıyı o listeden üretir:

```c
/*       ad              kod  açıklama */
#define ERROR_LIST(X)                                  \
    X(ERR_OK,             0,  "başarılı")              \
    X(ERR_TIMEOUT,        1,  "zaman aşımı")           \
    X(ERR_BUSY,           2,  "meşgul")                \
    ...

/* Çıktı 1: enum */
typedef enum {
#define X_ENUM(name, code, text) name = (code),
    ERROR_LIST(X_ENUM)
#undef X_ENUM
    ERR_COUNT
} err_t;

/* Çıktı 2: açıklama tablosu */
static const char *const s_texts[ERR_COUNT] = {
#define X_TEXT(name, code, text) [name] = text,
    ERROR_LIST(X_TEXT)
#undef X_TEXT
};
```

`ERROR_LIST` bir makro alır (`X`) ve her satır için onu çağırır. Hangi makroyu verirsen o çıktıyı üretir: `X_ENUM` enum satırları, `X_TEXT` tablo satırları. Yeni bir hata eklemek listeye bir satır eklemektir; enum ve bütün tablolar otomatik olarak güncellenir. Mini projede ([10.10](#c10-1010-mini-proje)) bu tekniği kullanacağız; [Lab 9.4](#c10-1012-uygulamalı-lab-ve-kodlama-soruları)'te register listeleri için.

---

## <a name="c10-105-koşullu-derleme"></a>10.5 Koşullu Derleme

| Yönerge | Ne yapar? |
|---|---|
| `#if İFADE` | İfade sıfırdan farklıysa bloğu tut. İfadede sadece tamsayı sabitleri ve makrolar olabilir; tanımsız bir ad 0 sayılır |
| `#ifdef AD` / `#ifndef AD` | Makro tanımlı mı / değil mi |
| `#if defined(A) && !defined(B)` | Birden fazla koşulu birleştirmek |
| `#elif`, `#else`, `#endif` | Dallar |
| `#error "mesaj"` | Derlemeyi mesajla durdur |
| `#warning "mesaj"` | Uyarı ver (C23'te standart, GCC'de eskiden beri) |
| `#undef AD` | Makroyu kaldır |
| `#pragma ...` | Derleyiciye özgü talimat (`#pragma once`, `#pragma GCC diagnostic`) |

`#if` derleme anında, `if` çalışma anında karar verir. `#if` ile çıkarılan kod derleyiciye hiç ulaşmaz: yazım hatası bile içerse derleme bozulmaz, ama aynı zamanda derleyici onu hiç denetlemez. Bu yüzden mümkün olan yerlerde normal bir `if` ile sabit bir koşul tercih edilir; derleyici ölü dalı yine siler, ama kodu derler ve denetler. Mini projedeki log makroları bunu kullanıyor: `if ((level) <= LOG_LEVEL)`.

### <a name="c10-tipik-kullanımlar"></a>Tipik kullanımlar

<b>Debug/release:</b> `-DDEBUG_BUILD=1` veya standart `NDEBUG` (tanımlıysa `assert` devre dışı kalır).

<b>Kart veya MCU seçimi:</b> [`board.h`](../code/10_preprocessor/board.h)'deki gibi; geçersiz seçimde `#error`.

<b>Derleyici ve mimari tespiti:</b> Derleyici, hedefini anlatan yüzlerce makroyu kendiliğinden tanımlar. ARM derleyicisine soralım:

![make arm_macros: __ARMEL__ 1 (little-endian), __ARM_ARCH 7, __ARM_ARCH_7EM__ 1 (Cortex-M4), __ARM_FEATURE_DSP 1, __ARM_FP 4 (tek duyarlık FPU), __GNUC__ 14, __thumb2__ 1](../images/preproc/06_arm_macros.png)

```bash
make arm_macros
```

Bu makrolar sayesinde aynı kaynak kod farklı çekirdeklere uyum sağlar. Örneğin CMSIS, `__ARM_FEATURE_DSP` tanımlıysa DSP komutlarını (SIMD), değilse C karşılığını kullanır; `__ARM_FP` tanımlı değilse FPU başlatma kodunu atlar. `-mfloat-abi=hard -mfpu=fpv4-sp-d16` bayrakları verilmeden derlenen kodda `__ARM_FP` tanımlı değildir ve kayan nokta işlemleri yazılımla yapılır (Bölüm 12).

### <a name="c10-include-guard-ve-pragma-once"></a>Include guard ve `#pragma once`

Bir başlık aynı derleme biriminde iki kez include edilirse içindeki tanımlar iki kez görünür ve derleme hatası verir. Her başlık bir <b>include guard</b> ile korunur:

```c
#ifndef BOARD_H
#define BOARD_H
/* ... başlığın içeriği ... */
#endif /* BOARD_H */
```

İlk include'da `BOARD_H` tanımsızdır, içerik işlenir ve `BOARD_H` tanımlanır; ikinci include'da bütün blok atlanır. `#pragma once` aynı işi tek satırla yapar; GCC, Clang, IAR ve Keil destekler ama standart değildir. Bu kitapta standart olan include guard kullanılıyor. Guard adının projede benzersiz olması gerekir: iki farklı klasördeki `config.h` aynı `CONFIG_H` adını kullanırsa ikincisi sessizce atlanır.

---

## <a name="c10-106-static-inline-fonksiyonlar-ve-makrolar"></a>10.6 `static inline` Fonksiyonlar ve Makrolar

`inline`, derleyiciye "bu fonksiyonu çağırmak yerine gövdesini çağrı yerine koyabilirsin" diye bir öneridir. Makrodan temel farkı, bunun bir <b>metin değiştirme olmamasıdır</b>:

![C11 6.7.4 dipnot 138: inline yerleştirme metin değiştirme değildir ve yeni bir fonksiyon oluşturmaz](../images/preproc/c11_inline.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.7.4 dipnot 138, s. 126</sub>

Inline bir fonksiyonun argümanları bir kez hesaplanır, tipleri denetlenir, kapsam kuralları geçerlidir; yani [10.2](#c10-102-nesne-ve-fonksiyon-benzeri-makrolar)'deki üç tuzağın hiçbiri yoktur. Peki bedeli? [`inline_vs_macro.c`](../code/10_preprocessor/inline_vs_macro.c) aynı işi bir makroyla ve bir `static inline` fonksiyonla yapıyor:

```c
#define MIN_MACRO(a, b)   ((a) < (b) ? (a) : (b))

static inline uint32_t min_u32(uint32_t a, uint32_t b)
{
    return (a < b) ? a : b;
}

uint32_t clamp_macro(uint32_t adc)  { return MIN_MACRO(adc, 4000u); }
uint32_t clamp_inline(uint32_t adc) { return min_u32(adc, 4000u); }
```

![inline_vs_macro.lst: clamp_macro ve clamp_inline aynı dört komuta derleniyor (cmp, it cs, movcs, bx lr); inline_warn: işaretli bir değeri min_u32'ye vermek -Wsign-conversion uyarısı veriyor](../images/preproc/07_inline.png)

```bash
make inline_vs_macro.lst inline_warn
```

İki fonksiyon <b>komutu komutuna aynı</b>: `-O2`'de inline fonksiyonun hiçbir çalışma anı bedeli yok. Kazanç tip denetiminde: `min_u32`'ye işaretli bir değer vermek `-Wsign-conversion` ile uyarı veriyor; aynı hatayı makro sessizce yutuyor.

Neden `static inline`? Başlıkta tanımlanan bir fonksiyon her `.c` dosyasına kopyalanır. `static`, her kopyanın o dosyaya özel kalmasını sağlar; linker'da "multiple definition" hatası olmaz ([6.5](#c6-65-static-üç-farklı-anlam)). Derleyici fonksiyonu her yerde inline ederse hiç kopya kalmaz.

| | Makro | `static inline` fonksiyon |
|---|---|---|
| Argümanlar | Metin olarak, belki birden fazla kez | Bir kez hesaplanır |
| Tip denetimi | Yok | Var |
| Hata ayıklama | Adım atılamaz, değeri görülemez | Adım atılabilir (`-O0`'da), yerel değişkenler görünür |
| Hata mesajları | Açılımın içinden gelir, uzun ve karışık | Fonksiyonun kendisinden gelir |
| Tipten bağımsız (generic) | Evet | Hayır (C11'de `_Generic` ile kısmen) |
| Derleme anı sabiti (dizi boyutu, `case`, `#if`) | Evet | Hayır |
| `#`, `##`, `__FILE__`/`__LINE__` (çağıranın) | Evet | Hayır |

Kural: <b>yapabildiğin her şey için `static inline` fonksiyon</b>; sabitler, koşullu derleme, metin işlemleri (`#`, `##`), çağıranın dosya/satır bilgisi ve tipten bağımsızlık gerektiğinde makro.

`inline` bir öneridir; derleyici `-O0`'da genellikle hiç inline etmez, `-Os`'de büyük fonksiyonları etmeyebilir. Zorlamak için `__attribute__((always_inline))`, engellemek için `__attribute__((noinline))` kullanılır ([10.8](#c10-108-gcc-öznitelikleri)).

---

## <a name="c10-107-derleme-anı-ve-çalışma-anı-kontrolleri"></a>10.7 Derleme Anı ve Çalışma Anı Kontrolleri

### <a name="c10-_static_assert-derleme-anında"></a>`_Static_assert`: derleme anında

[Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)'de register ofsetlerini doğrulamak için kullandığımız `_Static_assert(koşul, "mesaj")`, koşul yanlışsa derlemeyi durdurur. Kod üretmez; varsayımları belgelemenin en güçlü yoludur:

```c
_Static_assert(sizeof(struct pkt_header) == 3, "başlık 3 byte olmalı");
_Static_assert(ERR_COUNT <= 32, "hata kodları 5 bite sığmalı");
_Static_assert(__ARM_FP != 0 || !USE_FPU, "FPU kullanılıyor ama -mfpu verilmemiş");
```

C11'den önce aynı iş bir dizi boyutunu negatif yapma hilesiyle yapılırdı; [Lab 9.3](#c10-1012-uygulamalı-lab-ve-kodlama-soruları)'teki `BUILD_BUG_ON_ZERO` bunun bir ifade içinde kullanılabilen sürümüdür.

### <a name="c10-assert-çalışma-anında"></a>`assert`: çalışma anında

`<assert.h>`'nin `assert(koşul)` makrosu koşul yanlışsa dosya adını, satırı ve ifadeyi yazdırıp programı durdurur. Bunu C standardının zorunlu kıldığı iki hazır makro mümkün kılar:

![C11 6.10.8.1: zorunlu hazır makrolar; __FILE__ kaynak dosyanın adı, __LINE__ satır numarası](../images/preproc/c11_predefined.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.10.8.1, s. 175</sub>

① `__FILE__` ve `__LINE__` makronun <b>kullanıldığı</b> yerin dosya adını ve satırını verir. Bir fonksiyonda bu bilgi elde edilemez; bu yüzden `assert` ve log fonksiyonları makro olarak yazılır. (`__func__` ise C99'dan beri her fonksiyonun içinde tanımlı bir değişkendir.)

Masaüstündeki `assert` `stderr`'e yazar ve `abort()` çağırır; bare-metal'de ikisi de yoktur. Gömülü projeler kendi `ASSERT` makrolarını yazar:

```c
void assert_failed(const char *file, int line);          /* bilgiyi kaydet, LED yak, dur */

#define ASSERT(cond)                                     \
    do {                                                 \
        if (!(cond)) {                                   \
            assert_failed(LOG_FILE, __LINE__);           \
        }                                                \
    } while (0)
```

`assert_failed` dosya ve satırı RAM'de reset'ten etkilenmeyen bir alana (Bölüm 29'daki "kara kutu") yazabilir, bir hata ayıklayıcı bağlıysa `__asm__("bkpt #0")` ile durabilir veya watchdog'un sistemi yeniden başlatmasını bekleyebilir.

> [!NOTE]
> `__FILE__` derleyiciye verilen yolu içerir (`/home/mehmet/proje/src/drivers/uart.c` gibi) ve her `ASSERT`/log çağrısı bu metni Flash'a koyar. Yüzlerce kullanımda kilobaytlar eder. GCC 12+'nin `__FILE_NAME__` makrosu sadece dosya adını (`uart.c`) verir; mini projedeki `LOG_FILE` bunu kullanıyor. Daha da küçültmek için her dosyaya bir sayı (file ID) verilip metin yerine o kaydedilir.

---

## <a name="c10-108-gcc-öznitelikleri"></a>10.8 GCC Öznitelikleri

Öznitelikler (attribute), derleyiciye C'nin ifade edemediği bilgiyi verir. Gömülü yazılımda sık kullanılanlar ([`attrs.c`](../code/10_preprocessor/attrs.c)):

```c
__attribute__((weak))            void board_init_hook(void) { }
__attribute__((section(".ramfunc"))) uint32_t fast_crc_step(uint32_t crc, uint8_t b);
__attribute__((aligned(32)))     uint8_t dma_buffer[64];
__attribute__((used)) static const char fw_version[] = "FW 2.7";
__attribute__((noreturn))        void system_halt(void);
__attribute__((naked))           uint32_t get_msp(void);
```

![make attrs: nm'de board_init_hook W (weak), dma_buffer .bss'te ve bölümü 32 byte hizalı, fast_crc_step .ramfunc bölümünde, fw_version kullanılmadığı halde mevcut, get_msp'nin gövdesi sadece mrs ve bx lr](../images/preproc/08_attrs.png)

```bash
make attrs
```

| Öznitelik | Ne yapar? | Nerede kullanılır? |
|---|---|---|
| `weak` | Zayıf sembol: başka bir dosyada aynı adla güçlü bir tanım varsa o kullanılır (`nm`'de `W`) | Startup'taki kesme işleyicileri ([Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)), kütüphanelerdeki geri çağrı "kancaları" |
| `alias("ad")` | Bu sembol, başka bir sembolün diğer adıdır | `void SysTick_Handler(void) __attribute__((weak, alias("Default_Handler")));` |
| `section(".ad")` | Nesneyi adı verilen bölüme koyar | RAM'de çalışacak kod (`.ramfunc`), Flash'ın belirli bir sayfasındaki yapılandırma, `.noinit` alanı (Bölüm 13 ve 29) |
| `aligned(N)` | En az N byte hizalama | DMA tamponları, MPU bölgeleri, vektör tablosu (Bölüm 13 ve 28) |
| `packed` | Dolguyu kaldır | Kablodaki düzen ([Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)) |
| `used` | Hiçbir yerden referans verilmese de silme | Sürüm bilgisi, vektör tablosu, sadece asm'den çağrılan fonksiyonlar |
| `unused` | "Kullanılmıyor" uyarısını sustur | Sadece bazı yapılandırmalarda kullanılan değişkenler |
| `noreturn` | Fonksiyon geri dönmez | `system_halt`, `assert_failed`, `Reset_Handler` |
| `naked` | Prolog/epilog (register kaydetme, stack çerçevesi) üretme | Bağlam değiştirme gibi tamamen assembly olan fonksiyonlar (Bölüm 31) |
| `always_inline` / `noinline` | Inline kararını zorla | Kritik yoldaki küçük fonksiyonlar / ölçüm ve hata ayıklama |
| `format(printf, n, m)` | printf biçim denetimi | Log fonksiyonları (mini proje) |
| `deprecated("mesaj")` | Kullanıldığında uyarı ver | API değişiklikleri |

Çıktıdan gözlemler: `dma_buffer`'ın bulunduğu `.bss` bölümünün hizası `2**5` = 32 oldu. `fast_crc_step` `.text`'te değil, kendi `.ramfunc` bölümünde: linker script bu bölümü RAM'e yerleştirirse (ve startup onu Flash'tan kopyalarsa) fonksiyon RAM'den çalışır; Flash silinirken veya bekleme durumlarından kaçınmak için kullanılır. `fw_version` hiçbir yerden kullanılmadığı halde `.rodata`'da duruyor: `used` olmasaydı derleyici onu silerdi. `get_msp`'de `push`/`pop` yok; sadece yazdığımız iki komut var.

> [!WARNING]
> Öznitelikler GCC'ye (ve onunla uyumlu Clang'a) özgüdür. IAR ve Keil benzer şeyleri farklı yazımla (`#pragma location`, `__weak`, `__packed`) yapar. Taşınabilir kod için bunları CMSIS'in `cmsis_compiler.h`'ındaki gibi makrolarla sarmalamak yaygındır: `__WEAK`, `__PACKED`, `__ALIGNED(x)`, `__NO_RETURN`, `__STATIC_INLINE`. C23 ise bazılarına standart bir yazım getirdi: `[[noreturn]]`, `[[deprecated]]`, `[[maybe_unused]]`, `alignas`.

---

## <a name="c10-109-özet"></a>10.9 Özet

- Önişlemci derlemeden önce çalışan bir metin değiştiricidir: include, makro açma, koşullu derleme. Çıktısını `gcc -E -P` ile gör.
- Fonksiyon benzeri makrolarda her parametre ve bütün gövde parantez içinde olmalı. Makro argümanları birden fazla kez değerlendirilebilir; yan etkili argüman verme.
- Çok satırlı makrolar `do { ... } while (0)` ile tek bir deyime çevrilir.
- `#` argümanı metne, `##` iki token'ı tek token'a çevirir; bir makronun değerini metin yapmak için iki seviyeli `STR` gerekir. X-macro tek bir listeden enum, tablo ve doğrulama üretir.
- `#if` derleme anında karar verir; seçilmeyen kod derlenmez ve denetlenmez. Mümkünse sabit koşullu normal `if` kullan. Her başlık include guard ile korunur.
- `static inline` fonksiyonlar makrolarla aynı kodu üretir ve tip denetimi, tek değerlendirme, hata ayıklanabilirlik sağlar. Makroyu sabitler, koşullu derleme, `#`/`##` ve `__FILE__`/`__LINE__` için kullan.
- `_Static_assert` derleme anında, `ASSERT` çalışma anında doğrular. GCC öznitelikleri (`weak`, `section`, `aligned`, `used`, `naked`, `noreturn`) linker ve donanım ile konuşmanın yoludur.

| Akılda kalsın | |
|---|---|
| Önişlemci çıktısı | `gcc -E -P dosya.c` |
| Güvenli makro | `#define SQ(x) ((x) * (x))` |
| Çok satırlı makro | `do { ... } while (0)` |
| Makro değerini metin yapmak | `#define STR_(x) #x` + `#define STR(x) STR_(x)` |
| Tek listeden çok çıktı | X-macro: `#define LIST(X) X(a, 1) X(b, 2)` |
| Hazır makroları gör | <code>echo &#124; arm-none-eabi-gcc -dM -E -</code> |
| Fonksiyon yerine makro ne zaman? | Sabit, `#if`, `#`/`##`, `__FILE__`/`__LINE__`, tipten bağımsızlık |

---

## <a name="c10-1010-mini-proje"></a>10.10 Mini Proje

### <a name="c10-gereksinim"></a>Gereksinim

Bir sürücü projesi için hata kodu ve log altyapısı kur:

- Hata kodları tek bir listede tanımlansın; enum, ad tablosu (`"ERR_TIMEOUT"`) ve açıklama tablosu (`"zaman aşımı"`) bu listeden üretilsin ve birbirinden kayamasın.
- Hata dönen bir çağrıyı tek satırda kontrol edip, hata durumunda ifadenin metniyle loglayıp aynı hatayla dönen bir `TRY(expr)` makrosu olsun.
- Log makroları (`LOG_ERR`, `LOG_WRN`, `LOG_INF`, `LOG_DBG`) dosya adını ve satırı otomatik eklesin, printf biçim denetimi yapılsın.
- Log seviyesi derleme anında seçilsin; kapalı seviyelerin kodu ve metinleri ikili dosyaya hiç girmesin.

Dosyalar: [`code/10_preprocessor/errlog/`](../code/10_preprocessor/errlog/).

### <a name="c10-hata-kodları"></a>Hata kodları

[`errors.h`](../code/10_preprocessor/errlog/errors.h)'deki `ERROR_LIST` ve ondan üretilen enum [10.4](#c10-104--ve--operatörleri-x-macro)'te gösterildi. [`errors.c`](../code/10_preprocessor/errlog/errors.c) aynı listeden iki tablo ve bir dizi derleme anı kontrolü üretiyor:

```c
static const char *const s_names[ERR_COUNT] = {
#define X_NAME(name, code, text) [name] = #name,       /* # : ERR_TIMEOUT -> "ERR_TIMEOUT" */
    ERROR_LIST(X_NAME)
#undef X_NAME
};

/* Kodlar 0'dan başlayıp boşluksuz artmalı: tablo indeksi = kod */
#define X_CHECK(name, code, text) _Static_assert((code) < ERR_COUNT, #name " kodu tablonun dışında");
ERROR_LIST(X_CHECK)
#undef X_CHECK
```

`[name] = ...` (adlı ilk değer) tablonun sırasını enum değerine bağlar. `X_CHECK` her hata için bir `_Static_assert` üretir: biri listeye kod olarak 50 yazarsa derleme durur.

### <a name="c10-try-hata-yayma"></a>`TRY`: hata yayma

```c
#define TRY(expr)                                                         \
    do {                                                                  \
        err_t e_ = (expr);                                                \
        if (e_ != ERR_OK) {                                               \
            LOG_ERR("%s -> %s (%s)", #expr, err_text(e_), err_name(e_));  \
            return e_;                                                    \
        }                                                                 \
    } while (0)
```

Bu makro bir fonksiyon olarak yazılamaz: çağıranın fonksiyonundan `return` etmesi, ifadenin <b>metnini</b> (`#expr`) ve çağıranın satır numarasını kullanması gerekiyor. `e_` adı çağıranın değişkenleriyle çakışmasın diye alt çizgiyle bitiyor; `expr` bir kez değerlendiriliyor. Kullanımı ([`sensor.c`](../code/10_preprocessor/errlog/sensor.c)):

```c
err_t sensor_init(void)
{
    uint8_t id;
    TRY(bus_read(0x0F, &id));
    if (id != 0x3F) {
        LOG_WRN("beklenmeyen kimlik 0x%02X", id);
        return ERR_HW;
    }
    TRY(bus_write(0x20, 0x67));                   /* 100 Hz, üç eksen */
    LOG_INF("sensör hazır (kimlik 0x%02X)", id);
    return ERR_OK;
}
```

### <a name="c10-log-makroları"></a>Log makroları

[`log.h`](../code/10_preprocessor/errlog/log.h):

```c
#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_INF
#endif

#ifdef __FILE_NAME__
#define LOG_FILE __FILE_NAME__
#else
#define LOG_FILE __FILE__
#endif

void log_write(int level, const char *file, int line, const char *fmt, ...)
    __attribute__((format(printf, 4, 5)));

#define LOG_AT(level, ...)                                            \
    do {                                                              \
        if ((level) <= LOG_LEVEL) {                                   \
            log_write((level), LOG_FILE, __LINE__, __VA_ARGS__);      \
        }                                                             \
    } while (0)

#define LOG_ERR(...)  LOG_AT(LOG_LEVEL_ERR, __VA_ARGS__)
#define LOG_DBG(...)  LOG_AT(LOG_LEVEL_DBG, __VA_ARGS__)
```

- `...` ve `__VA_ARGS__`: biçim metni ve argümanları olduğu gibi `log_write`'a geçer.
- `format(printf, 4, 5)`: GCC, 4. parametreyi biçim metni, 5. ve sonrasını argümanlar olarak denetler; `LOG_INF("%d", "metin")` derleme uyarısı verir.
- `if ((level) <= LOG_LEVEL)`: iki taraf da sabit olduğu için derleyici yanlış dalı tamamen siler. `#if` yerine `if` kullanıldığı için kapalı log satırları da derlenip denetlenir; yazım hatası sessizce saklanmaz.

`log_write` platforma özgüdür: [`log_host.c`](../code/10_preprocessor/errlog/log_host.c) `vsnprintf` ile biçimlendirip ekrana yazar; Bölüm 22'de kart sürümü UART'a yazacak.

### <a name="c10-çalıştırma"></a>Çalıştırma

![errlog: hata tablosu ERROR_LIST'ten; normal açılışta [I] sensör hazır; okuma zaman aşımında [E] sensor.c:40 bus_read(0x0F, &id) -> zaman aşımı (ERR_TIMEOUT); yazma CRC hatası; debug sürümünde [D] satırları da görünüyor](../images/preproc/09_errlog.png)

```bash
cd ~/Embedded_System/code/10_preprocessor/errlog
make && ./errlog
make debug && ./errlog_debug
```

Hata mesajında hangi dosyanın hangi satırında, <b>hangi çağrının</b> (`bus_read(0x0F, &id)`), hangi hatayla başarısız olduğu yazıyor. Bu bilgilerin hepsi önişlemciden geliyor: `#expr`, `__FILE_NAME__`, `__LINE__` ve X-macro tabloları.

### <a name="c10-kapalı-loglar-gerçekten-yok-mu"></a>Kapalı loglar gerçekten yok mu?

Aynı `sensor.c`'yi Cortex-M4 için üç log seviyesiyle derleyip boyutlarını karşılaştıralım:

![make arm_sizes: sensor_dbg.o 387 byte, sensor_inf.o 263 byte, sensor_err.o 210 byte](../images/preproc/10_errlog_sizes.png)

```bash
make arm_sizes
```

Debug logları kapatmak 124 byte, uyarı ve bilgi loglarını da kapatmak 53 byte daha kazandırdı: kod ve biçim metinleri birlikte gitti. `arm-none-eabi-strings sensor_err.o` ile bakarsan `"bus_read  reg=0x%02X -> 0x%02X"` metninin artık nesne dosyasında olmadığını görürsün. Sahadaki üründe sadece hata logları, geliştirme sırasında hepsi: tek bir `-DLOG_LEVEL=` farkıyla.

<b>Genişletme:</b>

1. Her log satırına SysTick'ten bir zaman damgası ekle ([Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek) mini projesi).
2. `LOG_LEVEL`'ı dosya başına ayarlanabilir yap: `log.h`'yi include etmeden önce `#define LOG_LEVEL LOG_LEVEL_DBG` yazan dosya kendi seviyesini seçsin. (İpucu: bu zaten çalışıyor; neden?)
3. `__FILE_NAME__` metni yerine her dosyaya derleme anında bir sayı ver (`-DFILE_ID=7`) ve `log_write`'a metin yerine sayıyı geçir. Flash'ta ne kadar kazanırsın?

---

## <a name="c10-1011-teorik-değerlendirme-soruları"></a>10.11 Teorik Değerlendirme Soruları

1. Önişlemci derleme sürecinin hangi aşamasında çalışır? Çıktısını nasıl görürsün?
2. `#define SQUARE(x) x * x` için `SQUARE(a + 1)` ve `100 / SQUARE(2)` neye açılır?
3. Makro argümanlarının birden fazla kez değerlendirilmesi neden tehlikelidir? Bir gömülü örnek ver.
4. Çok satırlı bir makro neden `{ }` yerine `do { } while (0)` ile yazılır?
5. `#` ve `##` operatörleri ne yapar? Birer örnek ver.
6. `STR(FW_MAJOR)` için neden iki seviyeli bir makro gerekir?
7. X-macro tekniği hangi sorunu çözer?
8. `#if` ile `if` arasındaki fark nedir? Hangisi kodu derleyiciden saklar?
9. Include guard nasıl çalışır? `#pragma once`'dan farkı nedir?
10. `static inline` fonksiyonun makroya göre avantajları nelerdir? Hangi durumlarda makro gerekir?
11. Başlıkta tanımlanan bir inline fonksiyon neden `static` olur?
12. `_Static_assert` ile `assert` arasındaki fark nedir?
13. `__FILE__` ve `__LINE__` neden bir fonksiyonun içinde kullanılarak `assert` yazılamaz?
14. `weak`, `section` ve `used` özniteliklerinin birer gömülü kullanımını yaz.
15. Kapalı bir log seviyesinin kodu ve metinleri ikili dosyadan nasıl tamamen çıkar?

### <a name="c10-cevap-anahtarı"></a>Cevap Anahtarı

1. Derlemeden önce: kaynak metni include, makro açma ve koşullu derleme ile işler, derleyiciye metin verir. `gcc -E` (satır işaretleri olmadan `-E -P`).
2. `a + 1 * a + 1` (= 2a + 1) ve `100 / 2 * 2` (= 100). Doğrusu `((x) * (x))`.
3. Yan etkiler tekrarlanır ve sonuç değişir: bir donanım register'ını, FIFO'yu veya bir sensörü iki kez okumak; `i++`'yı iki kez yapmak (tanımsız davranış); pahalı bir fonksiyonu iki kez çağırmak.
4. `{ }` makrodan sonra gelen `;` ile birlikte iki deyim olur; `if (c) MACRO(); else ...` yapısında `else` bağlanamaz. `do { } while (0)` sonunda `;` bekleyen tek bir deyimdir.
5. `#x`: argümanın metni (`#define SHOW(e) printf(#e)`). `a##b`: iki token'ı birleştirir (`REG(GPIOD, ODR)` → `GPIOD_ODR`).
6. `#` argümanı açmadan metne çevirir; `STR_(FW_MAJOR)` `"FW_MAJOR"` olur. Ara makro önce argümanı açar (`2`), sonra metne çevirir (`"2"`).
7. Paralel tutulan enum ve tabloların birbirinden kaymasını: bütün bilgi tek listede, her çıktı ondan üretilir.
8. `#if` önişlemcide, derleme anında; seçilmeyen dal derleyiciye hiç gitmez (denetlenmez). `if` çalışma anında; sabit koşullu ölü dalı derleyici siler ama önce derler ve denetler.
9. `#ifndef X_H / #define X_H / ... / #endif`: ikinci include'da blok atlanır. `#pragma once` aynı işi yapar ama standart değildir; guard'da ad çakışması riski vardır, `#pragma once`'da dosya kimliğini belirleme (bağlantılar, kopyalar) riski.
10. Argümanlar bir kez hesaplanır, tip denetimi, kapsam kuralları, hata ayıklama, açık hata mesajları; aynı kod. Makro gerekir: derleme anı sabitleri (dizi boyutu, `case`, `#if`), `#`/`##`, çağıranın `__FILE__`/`__LINE__`'ı, çağıranın fonksiyonundan `return` (TRY), tipten bağımsızlık.
11. Başlık birden fazla `.c`'ye girer; `static` olmazsa her dosyada aynı adlı dış bağlantılı bir tanım oluşur ve linker "multiple definition" der (veya C99 inline kurallarıyla "undefined reference"). `static` her kopyayı dosyaya özel yapar.
12. `_Static_assert` derleme anında, sabit ifadelerle; kod üretmez. `assert` çalışma anında; `NDEBUG` tanımlıysa kaldırılır.
13. Bir fonksiyonun içindeki `__FILE__`/`__LINE__` fonksiyonun kendi tanımının yerini verir, çağıranınkini değil. Makro çağrıldığı yerde açıldığı için çağıranın yerini verir.
14. `weak`: startup'taki varsayılan kesme işleyicileri. `section`: RAM'den çalışacak fonksiyonlar, `.noinit` değişkenler. `used`: vektör tablosu, sürüm metni.
15. Log makrosunun koşulu derleme anı sabiti olduğunda (`if (level <= LOG_LEVEL)` veya `#if`) derleyici kapalı dalı siler; çağrı kalmayınca biçim metni de hiçbir yerden referans almaz ve nesne dosyasına konmaz.

---

## <a name="c10-1012-uygulamalı-lab-ve-kodlama-soruları"></a>10.12 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/10_preprocessor/lab/`](../code/10_preprocessor/lab/). Hepsi bilgisayarda derlenip çalışır (`-std=gnu11`: GCC eklentileri kullanılıyor).

<b>Lab 9.1 — `MIN` makrosu.</b> Mülakat klasiği: "`MIN(a, b)` makrosu yaz ve sorunlarını söyle." Sonra argümanları bir kez değerlendiren bir sürüm yaz.

<b>Çözüm</b> ([`min_safe.c`](../code/10_preprocessor/lab/min_safe.c)): `#define MIN(a, b) ((a) < (b) ? (a) : (b))`. Sorunları: argümanlar iki kez değerlendirilir (yan etkiler tekrarlanır), tip denetimi yok (işaretli/işaretsiz karşılaştırma tuzağı, [Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)), farklı tipler sessizce dönüştürülür. GCC eklentileriyle tek değerlendirmeli sürüm:

```c
#define MIN_SAFE(a, b)                         \
    ({                                         \
        __typeof__(a) a_ = (a);                \
        __typeof__(b) b_ = (b);                \
        a_ < b_ ? a_ : b_;                     \
    })
```

`({ ... })` (ifade-deyim) bir blok çalıştırıp son ifadesinin değerini döndürür; `__typeof__` argümanın tipinde geçici değişken açar. Standart C'de doğru cevap ise bir `static inline` fonksiyondur:

![min_safe: MIN_NAIVE sonucu 20 ve next_sample 2 kez çağrıldı; MIN_SAFE ve min_int sonucu 10, 1 kez çağrıldı](../images/preproc/11_lab_min.png)

<b>Lab 9.2 — Bir yıldaki saniye.</b> Nigel Jones'un "0x10 soru" testinin ilk sorusu: bir yıldaki saniye sayısını veren bir makro yaz (artık yılı yok say). Sonra bir yıldaki milisaniyeyi yaz.

![seconds: GCC 1000 * 60 * 60 * 24 * 365 için integer overflow in expression of type int results in 1471228928 uyarısı veriyor; MS_PER_YEAR_BAD 1471228928, doğru değer 31536000000](../images/preproc/12_lab_seconds.png)

```bash
make seconds && ./seconds
```

<b>Çözüm</b> ([`seconds.c`](../code/10_preprocessor/lab/seconds.c)): `#define SECONDS_PER_YEAR (60UL * 60UL * 24UL * 365UL)`. Mülakatçının baktığı noktalar: (1) `#define` sözdizimi (sonda `;` yok), (2) çarpımı açık bırakmak (31536000 yazmak yerine; derleyici zaten hesaplar), (3) `UL`: 16 bitlik `int`'li bir işlemcide (eski 8/16 bit MCU'lar) 31 536 000 `int`'e sığmaz, taşar; `UL` çarpımı `unsigned long`'da yapar. Cortex-M'de `int` 32 bit olduğu için saniye sığar, ama milisaniye sığmaz: `1000 * 60 * 60 * 24 * 365` `int`'te taşar ve GCC sonucu 1 471 228 928 olarak uyarıyor. Doğrusu `(1000ULL * 60 * 60 * 24 * 365)`: ilk sabit `unsigned long long` olunca bütün çarpım 64 bitte yapılır.

<b>Lab 9.3 — Güvenli `ARRAY_SIZE`.</b> `sizeof(a) / sizeof((a)[0])` bir işaretçiye uygulanırsa sessizce yanlış sonuç verir ([7.2](#c7-72-adres-aritmetiği-ve-diziler)). İşaretçiyle kullanıldığında derlenmeyen bir `ARRAY_SIZE` yaz.

<b>Çözüm</b> ([`array_size.c`](../code/10_preprocessor/lab/array_size.c)): Bir dizinin tipi (`uint16_t[5]`) ilk elemanının adresinin tipinden (`uint16_t *`) farklıdır; bir işaretçide ikisi aynıdır. Aynıysa negatif genişlikli bir bit-field oluşturarak derlemeyi durdur (Linux çekirdeğinin `__must_be_array` tekniği):

```c
#define BUILD_BUG_ON_ZERO(cond)  ((int)(sizeof(struct { int must_be_array : (cond) ? -1 : 1; }) * 0))
#define MUST_BE_ARRAY(a) \
    BUILD_BUG_ON_ZERO(__builtin_types_compatible_p(__typeof__(a), __typeof__(&(a)[0])))

#define ARRAY_SIZE(a)  (sizeof(a) / sizeof((a)[0]) + MUST_BE_ARRAY(a))
```

![array_size: dizi için ARRAY_SIZE 5; işaretçiyle kullanımda negative width in bit-field must_be_array derleme hatası](../images/preproc/13_lab_array_size.png)

```bash
make array_size && ./array_size
make array_size_bad
```

`MUST_BE_ARRAY` geçerli durumda 0 değerinde bir sabit ifadedir; sonuca hiçbir şey eklemez ve kod üretmez. Hatalı kullanımda GCC ayrıca `-Wsizeof-pointer-div` uyarısı da veriyor; ama uyarılar göz ardı edilebilir, derleme hatası edilemez.

<b>Lab 9.4 — X-macro ile register dökümü.</b> GPIO register'larının adını ve ofsetini tek bir X-macro listesinde tut. Listeden (1) her ofsetin [`stm32f407xx.h`](../code/drivers/stm32f407xx.h)'deki `GPIO_TypeDef` ile aynı olduğunu doğrulayan `_Static_assert`'leri, (2) bir GPIO portunun bütün register'larını adlarıyla yazdıran bir döküm fonksiyonunu üret.

<b>Çözüm</b> ([`regdump.c`](../code/10_preprocessor/lab/regdump.c)):

```c
#define GPIO_REG_LIST(X)  \
    X(MODER,   0x00)      \
    X(OTYPER,  0x04)      \
    ...
    X(LCKR,    0x1C)

#define X_CHECK(name, ofs) \
    _Static_assert(offsetof(GPIO_TypeDef, name) == (ofs), "GPIO " #name " ofseti tutmuyor");
GPIO_REG_LIST(X_CHECK)
#undef X_CHECK

static void gpio_dump(const char *port_name, GPIO_TypeDef *port)
{
#define X_PRINT(name, ofs) \
    printf("  %-8s +0x%02X = 0x%08X\n", #name, (unsigned)(ofs), (unsigned)port->name);
    GPIO_REG_LIST(X_PRINT)
#undef X_PRINT
}
```

![regdump: sahte GPIOD'nin MODER 0x55000000 ve ODR 0x00001000 dahil sekiz register'ı adı ve ofsetiyle yazdırılıyor](../images/preproc/14_lab_regdump.png)

Tek bir isim (`name`) üç farklı yerde üç farklı rolde kullanılıyor: `offsetof`'un alan adı, `#name` ile metin, `port->name` ile erişim. Bu döküm fonksiyonu Bölüm 15'te GPIO sürücüsünü hata ayıklarken UART'tan çağrılabilir.

<b>Lab 9.5 — Makro hata avı.</b> Her makroda bir hata var; bul ve düzelt.

```c
#define BIT(n)           1 << n
#define IS_SET(r, n)     r & BIT(n) != 0
#define CLEAR(r, mask)   r &= ~mask;
#define SWAP(a, b)       { int t = a; a = b; b = t; }
#define LED_ON()         GPIOD->BSRR = (1u << 12)  GPIOD->BSRR = (1u << 13)
```

<b>Çözüm:</b>

1. `BIT(n)`: parantez yok ve `1` işaretli. `BIT(3) * 2` → `1 << 3 * 2` = 64; `BIT(31)` tanımsız davranış ([5.5](#c5-55-kaydırma-tuzakları)). → `#define BIT(n) (1u << (n))`.
2. `IS_SET`: `!=`, `&`'den önce bağlanır: `r & (BIT(n) != 0)`. → `#define IS_SET(r, n) (((r) & BIT(n)) != 0u)`.
3. `CLEAR`: sonda `;` (çağrıdaki `;` ile iki deyim; `if/else` bozulur) ve `~mask` parantezsiz (`CLEAR(r, A | B)` → `~A | B`). → `#define CLEAR(r, mask) ((r) &= ~(mask))`.
4. `SWAP`: `{ }` (if/else sorunu), `int`'e sabitlenmiş tip, `t` adlı bir değişkenle çağrılınca (`SWAP(t, x)`) gölgeleme hatası. → `do { __typeof__(a) swap_tmp_ = (a); (a) = (b); (b) = swap_tmp_; } while (0)` ya da bir fonksiyon.
5. `LED_ON`: iki ifade arasında `;` yok (derlenmez); olsa da `if` ile kullanıldığında ikincisi koşulsuz çalışır. → `#define LED_ON() (GPIOD->BSRR = (1u << 12) | (1u << 13))`: tek yazmada iki bit.

---

## <a name="c10-1013-mülakat-soruları-ve-cevapları"></a>10.13 Mülakat Soruları ve Cevapları

<b>S1. İki sayının küçüğünü veren standart bir `MIN` makrosu yaz. Bu makroyu kullanırken nelere dikkat edersin?</b>

<b>İdeal cevap:</b> `#define MIN(a, b) ((a) < (b) ? (a) : (b))`: her argüman ve bütün ifade parantez içinde. Dikkat: argümanlar iki kez değerlendirilebilir; `MIN(x++, y)` veya `MIN(read_reg(), 10)` yan etkiyi tekrarlar. Tip denetimi yoktur; `MIN(-1, 1u)` işaretli/işaretsiz dönüşüm yüzünden `1u` döndürür. Çözümler: yan etkisiz argümanlar; tipli bir `static inline` fonksiyon; GCC'de `({ __typeof__(a) a_ = (a); ... })` ile tek değerlendirme. Bir de makronun adı çakışabilir: `<sys/param.h>` gibi başlıklar da `MIN` tanımlar.

<b>Mülakatçı neyi ölçüyor?</b> Makronun metin değiştirme olduğunu ve bunun sonuçlarını bilmeni. Sadece makroyu yazmak yarım cevaptır; tuzakları söylemek beklenir.

---

<b>S2. Makro mu inline fonksiyon mu? Hangisini ne zaman kullanırsın?</b>

<b>İdeal cevap:</b> Varsayılan olarak `static inline` fonksiyon: aynı makine kodunu üretir (optimizasyonla), argümanları bir kez hesaplar, tip denetimi yapar, hata ayıklanabilir, hata mesajları anlaşılırdır. Makroyu sadece fonksiyonun yapamadığı işler için kullanırım: derleme anı sabitleri (dizi boyutu, `case` etiketi, `#if`), koşullu derleme, `#`/`##` ile metin ve ad üretme, çağıranın `__FILE__`/`__LINE__`'ı (log, assert), çağıranın fonksiyonundan `return` (hata yayma), tipten bağımsız kod. `inline`'ın bir öneri olduğunu, `-O0`'da genellikle uygulanmadığını ve `always_inline` ile zorlanabileceğini de eklerim.

---

<b>S3. Bir yıldaki saniye sayısını veren bir önişlemci sabiti tanımla.</b>

<b>İdeal cevap:</b> `#define SECONDS_PER_YEAR (60UL * 60UL * 24UL * 365UL)`. Sonda `;` yok; çarpım açık (okunur, derleyici hesaplar); `UL` son eki: 16 bitlik `int`'li bir sistemde 31 536 000 `int`'e sığmaz ve çarpım taşar. `UL` ile çarpım en az 32 bitlik `unsigned long`'da yapılır. Milisaniye isteseydiniz 32 bit de yetmez; `ULL` gerekir.

<b>Mülakatçı neyi ölçüyor?</b> Sözdizimi, taşma farkındalığı ve tip bilgisi. Nigel Jones'a göre "UL'yi kendiliğinden ekleyen aday kazanır".

---

<b>S4. Çok satırlı bir makroyu neden `do { ... } while (0)` içine alırız?</b>

<b>İdeal cevap:</b> Makroyu, sonuna `;` konan tek bir deyim gibi davranır hale getirmek için. Düz `{ }` ile yazılırsa `if (c) MACRO(); else ...` yapısında `}` ve ardından gelen `;` iki deyim olur ve `else` "previous if" bulamaz. Parantezsiz yazılırsa `if (c) MACRO();` sadece ilk deyimi koşula bağlar. `do-while(0)` döngüsü derleyici tarafından tamamen kaldırılır. Alternatif: GCC'nin `({ })` ifade-deyimi (değer döndürmesi gerekiyorsa).

---

<b>S5. `#` ve `##` operatörlerini açıkla. Bir kullanım örneği ver.</b>

<b>İdeal cevap:</b> `#param`, argümanı olduğu gibi metne çevirir: `#define ASSERT(c) if (!(c)) fail(#c, __FILE__, __LINE__)` başarısız ifadeyi yazdırır. `a##b` iki token'ı birleştirir: `#define REG(p, r) p##_##r` → `REG(GPIOD, ODR)` = `GPIOD_ODR`; CMSIS'in `_Pos`/`_Msk` adlarını üretmek, X-macro'larda enum/fonksiyon adı üretmek. İnce nokta: `#` argümanı açmadan çevirir; bir makronun değerini metin yapmak için `#define STR(x) STR_(x)` / `#define STR_(x) #x` ikilisi gerekir.

---

<b>S6. X-macro nedir? Bir örnek ver.</b>

<b>İdeal cevap:</b> Bir veri listesini, parametre olarak bir makro alan tek bir makroda tutup, farklı makrolar vererek listeden farklı kodlar üretme tekniğidir. Örnek: `#define ERRORS(X) X(OK, "tamam") X(TIMEOUT, "zaman aşımı")`; `X_ENUM` ile `enum { OK, TIMEOUT }`, `X_STR` ile `{"tamam", "zaman aşımı"}` tablosu üretilir. Enum ile tablo birbirinden kayamaz, yeni öğe tek satırla eklenir. Kullanım yerleri: hata kodları, komut tabloları, durum makineleri, register listeleri, yapılandırma parametreleri. Dezavantajı: okunması ilk başta zordur, hata mesajları makro açılımından gelir.

---

<b>S7. `#include "x.h"` ile `#include <x.h>` farkı nedir? Include guard neden gerekir?</b>

<b>İdeal cevap:</b> Tırnak önce içeren dosyanın klasöründe, sonra `-I` ve sistem klasörlerinde arar; köşeli parantez sadece `-I` ve sistem klasörlerinde. Projenin başlıkları tırnakla, standart ve kütüphane başlıkları köşeli parantezle. Include guard (`#ifndef X_H / #define X_H / ... #endif`), aynı başlığın bir derleme biriminde iki kez işlenmesini önler; yoksa `typedef`, `struct` ve `enum` tanımları tekrarlanır ve derleme hatası olur. Guard bağlantı (link) sorunlarını çözmez: başlıkta değişken tanımı yapılırsa her `.c` dosyasında ayrı bir tanım oluşur ([Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)).

---

<b>S8. `const`, `enum` ve `#define` arasında sabit tanımlarken nasıl seçim yaparsın?</b>

<b>İdeal cevap:</b> [Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)'daki S10'a ek olarak önişlemci açısından: `#define` tipsiz bir metin değiştirmedir, hata ayıklayıcıda görünmez, kapsam tanımaz (bir başlıktaki `#define SIZE 10`, her yerdeki `SIZE` adını değiştirir); ama `#if`'te kullanılabilen tek seçenektir. `enum` tamsayı sabitleri için tipli, kapsamlı ve hata ayıklayıcıda görünürdür; `case` ve dizi boyutunda kullanılabilir. `static const` her tipte olabilir (float, yapı, tablo), Flash'ta durur, ama C'de sabit ifade değildir. Sıra: önce `enum`/`static const`, koşullu derleme veya tipten bağımsız sabit gerekiyorsa `#define`; `#define`'da sabitlere son ek (`u`, `UL`) ve parantez.

---

<b>S9. `volatile` bir register'ı okuyan bir makroyu iki kez kullanmak sorun olur mu? `#define STATUS (*(volatile uint32_t *)0x40004400)` için `if (STATUS & TXE && STATUS & TC)`?</b>

<b>İdeal cevap:</b> Evet: makro her kullanımda yeni bir `volatile` okuma demektir; iki okuma arasında register değişebilir ve koşul, aynı anda var olmamış bir duruma göre değerlendirilir. Ayrıca bazı durum register'larında okuma bir bayrağı temizler (USART'ta `SR` okunduktan sonra `DR` okunursa bazı hata bayrakları temizlenir); gereksiz okumalar yan etki yaratır. Doğrusu bir kez okuyup yerel değişkenle çalışmak: `uint32_t sr = STATUS; if ((sr & TXE) && (sr & TC))`. Bu, [Lab 5.3](#c6-613-uygulamalı-lab-ve-kodlama-soruları)'teki `square()` hatasının register sürümüdür.

---

<b>S10. `weak` sembol nedir? Startup kodunda neden kullanılır?</b>

<b>İdeal cevap:</b> Zayıf (weak) sembol, aynı adla güçlü bir tanım varsa linker'ın onu tercih ettiği bir tanımdır; güçlü tanım yoksa zayıf olan kullanılır. Startup kodunda bütün kesme işleyicileri `__attribute__((weak, alias("Default_Handler")))` ile tanımlanır: uygulama `void USART2_IRQHandler(void)` yazdığında vektör tablosu onu gösterir; yazmadığında tablo `Default_Handler`'ı (sonsuz döngü) gösterir. Kütüphanelerde de kullanıcıya isteğe bağlı "kancalar" sunmak için kullanılır (FreeRTOS'un `vApplicationIdleHook`'u gibi). Tuzak: işleyici adını yanlış yazarsan (`USART2_IRQHandle`) hiçbir hata almazsın; kesme geldiğinde program `Default_Handler`'da takılır. `nm`'de `W` harfiyle görünür.

---

<b>S11. Değişken sayıda argüman alan bir log makrosu yaz. Dosya adını ve satırı otomatik eklesin.</b>

<b>İdeal cevap:</b>

```c
void log_write(const char *file, int line, const char *fmt, ...)
    __attribute__((format(printf, 3, 4)));

#define LOG(...)  log_write(__FILE__, __LINE__, __VA_ARGS__)

LOG("sıcaklık %d.%d C", t / 10, t % 10);
```

`...` ve `__VA_ARGS__` (C99) argümanları olduğu gibi aktarır; biçim metnini `__VA_ARGS__`'ın içinde bırakmak, argümansız çağrıda (`LOG("başladı")`) sondaki virgül sorununu ortadan kaldırır. Biçim metni ayrı bir parametre olursa (`LOG(fmt, ...)`) argümansız çağrıda `fmt, ` kalır; bunun için GCC'nin `##__VA_ARGS__` eklentisi veya C23'ün `__VA_OPT__(,)` kullanılır. `format(printf, ...)` özniteliği biçim hatalarını derleme anında yakalar. Seviye filtresi sabit bir koşulla eklenirse kapalı loglar ikili dosyaya hiç girmez; Flash'ı korumak için `__FILE__` yerine `__FILE_NAME__` veya dosya ID'si kullanılır.

---

<b>S12. `#if 0` ile kod devre dışı bırakmak ile `/* */` ile yorum satırı yapmak arasındaki fark nedir?</b>

<b>İdeal cevap:</b> `/* */` iç içe geçmez: devre dışı bırakılan kodda bir `/* ... */` yorumu varsa ilk `*/` dış yorumu kapatır ve kodun geri kalanı derlenmeye çalışılır. `#if 0 ... #endif` iç içe yorumlardan etkilenmez ve içine başka `#if` blokları da alabilir. Ayrıca `#if 0` niyeti açıkça belirtir ve `#if 1` yapılarak hızlıca geri açılabilir. Yine de kalıcı olarak devre dışı bırakılmış kodu depoda tutmak yerine silmek ve sürüm kontrolüne güvenmek daha iyi bir alışkanlıktır (MISRA Dir 4.4).

---

## <a name="c10-1014-kaynakça"></a>10.14 Kaynakça

<b>Standartlar ve belgeler</b>

- ISO/IEC 9899:2011 (C11), taslak N1570. §5.1.1.2 (çeviri aşamaları), §6.7.4 (`inline`, dipnot 138), §6.7.10 (`_Static_assert`), §6.10 (önişlemci yönergeleri), §6.10.3 (makro yerine koyma, `#`, `##`, `__VA_ARGS__`), §6.10.8 (hazır makrolar), §7.2 (`assert`).
- GCC belgeleri: [The C Preprocessor](https://gcc.gnu.org/onlinedocs/cpp/) (özellikle "Macro Pitfalls", "Stringizing", "Concatenation", "Variadic Macros"), [Common Function Attributes](https://gcc.gnu.org/onlinedocs/gcc/Common-Function-Attributes.html), [Common Variable Attributes](https://gcc.gnu.org/onlinedocs/gcc/Common-Variable-Attributes.html), [Statement Exprs](https://gcc.gnu.org/onlinedocs/gcc/Statement-Exprs.html), [ARM Options](https://gcc.gnu.org/onlinedocs/gcc/ARM-Options.html).
- Arm, [ACLE (Arm C Language Extensions)](https://arm-software.github.io/acle/main/acle.html): `__ARM_ARCH`, `__ARM_FP`, `__ARM_FEATURE_DSP` makroları.
- Arm, CMSIS-Core `cmsis_compiler.h` / `cmsis_gcc.h`: `__WEAK`, `__PACKED`, `__ALIGNED`, `__STATIC_INLINE`, `__NO_RETURN`.
- MISRA C:2023, Dir 4.9 (fonksiyon benzeri makro yerine fonksiyon), Rule 20.x (önişlemci: 20.7 parametrelerin parantezlenmesi, 20.10 `#` ve `##` kullanımı), Dir 4.10 (include guard).

<b>Kitaplar ve makaleler</b>

- Brian W. Kernighan, Dennis M. Ritchie, <i>The C Programming Language</i>, 2. baskı, Bölüm 4.11 ("The C Preprocessor").
- Peter van der Linden, <i>Expert C Programming</i>, Bölüm 2 ("It's not a bug, it's a language feature"): makro tuzakları.
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions for Would-be Embedded Programmers"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/) (soru 1: `SECONDS_PER_YEAR`, soru 2: `MIN`).
- Randy Meyers, "The New C: X Macros", C/C++ Users Journal, Mayıs 2001.
- Linux çekirdeği: `include/linux/build_bug.h` (`BUILD_BUG_ON_ZERO`), `include/linux/compiler.h` (`__must_be_array`), `include/linux/minmax.h` (tip denetimli `min`/`max`).
- Michael Barr, <i>Embedded C Coding Standard (BARR-C:2018)</i>, Bölüm 6.3 (makrolar), 4.2 (başlık dosyaları).
- Interrupt (Memfault), ["Embedded C/C++ Unit Testing Basics"](https://interrupt.memfault.com/blog/unit-testing-basics) ve ["Firmware Logging"](https://interrupt.memfault.com/blog/) yazıları (derleme anında filtrelenen loglar, dosya ID'leri).


<div class="page-break"></div>

<div class="part-title">Kısım III<br>Mimari, Derleme ve Açılış</div>

<div class="page-break"></div>

# <a name="c11-bölüm-11--arm-cortex-m4-mimarisi"></a>Bölüm 11 — ARM Cortex-M4 Mimarisi

> <b>Bu bölümde:</b>
> - Cortex-M4 çekirdeğinin parçalarını (işlemci, NVIC, FPU, MPU, debug birimleri, bus arayüzleri) PM0214'deki blok şemasından okuyacaksın.
> - 16 çekirdek register'ını (R0–R15), program durum register'ını (xPSR) ve özel register'ları (PRIMASK, FAULTMASK, BASEPRI, CONTROL) öğreneceksin; özel register'lara C'den nasıl erişildiğini derleyicinin ürettiği `MRS`/`MSR` komutlarında göreceksin.
> - İki stack işaretçisini (MSP ve PSP), Thread/Handler modlarını ve yetkili/yetkisiz çalışmayı öğreneceksin.
> - Bir istisna geldiğinde donanımın stack'e ne yazdığını ve LR'ye konan EXC_RETURN değerinin ne anlama geldiğini çözeceksin.
> - Thumb-2 komut setine ve AAPCS çağrı kuralına gerçek Cortex-M4 koduyla bakacak, elle bir assembly fonksiyonu yazıp C'den çağıracaksın.
> - FPU'yu açmayı ve tembel stacking'i (lazy stacking) öğreneceksin; bu sırada PM0214'nin kendi içinde çeliştiği bir yeri bulacaksın.
> - Mini projede MSP'den PSP'ye geçen, SVC ile Handler moduna girip EXC_RETURN'ü yakalayan ve yetkisiz moda inip geri dönen bir program yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek) — `volatile` ve kritik bölge, [Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri) — vektör tablosu ve Thumb biti, [Bölüm 9](#c9-bölüm-9--bellek-yönetimi-stack-heap-ve-statik-bellek) — stack ve istisna çerçevesi.

---

## <a name="c11-111-cortex-m4ün-blok-şeması"></a>11.1 Cortex-M4'ün Blok Şeması

STM32F407 iki katmandan oluşur: Arm'ın tasarladığı <b>Cortex-M4 işlemcisi</b> ve ST'nin onun etrafına koyduğu çevre birimleri (GPIO, UART, zamanlayıcılar, ADC...). [Bölüm 3](#c3-bölüm-3--datasheet-ve-reference-manual-okumak)'te gördüğün gibi işlemcinin kendisini PM0214, çevre birimlerini RM0090 anlatır. İşlemcinin içi:

![PM0214 Figure 1: STM32 Cortex-M4 gerçeklemesi; NVIC, FPU ve işlemci çekirdeği, bellek koruma birimi ve bus matrisi işaretli](../images/cortex/pm_block.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 1.3, Figure 1 "STM32 Cortex-M4 implementation", s. 13</sub>

① <b>NVIC</b> (Nested Vectored Interrupt Controller): Kesmeleri önceliklendirir ve işlemciye iletir. Çekirdeğin bir parçasıdır; bu yüzden kesme gecikmesi kısadır (12 çevrim) ve kayıtları PM0214'dedir (Bölüm 15).

② <b>İşlemci çekirdeği ve FPU</b>: 3 aşamalı boru hattı (pipeline), Harvard mimarisi (komut ve veri ayrı yollardan), tek çevrimde 32 × 32 çarpma, donanım bölme, DSP (SIMD) komutları. FPU tek duyarlıklı (`float`) kayan nokta işlemlerini donanımda yapar ([11.9](#c11-119-fpu-ve-tembel-stacking)).

③ <b>MPU</b> (Memory Protection Unit): Belleği bölgelere ayırıp her bölgeye erişim hakkı verir (Bölüm 29).

④ <b>Bus matrisi</b>: Code arayüzü (Flash'tan komut ve sabit okuma: I-Code ve D-Code) ile SRAM/çevre birimi arayüzü (System bus) ayrıdır. İşlemci aynı anda hem komut çekip hem veri okuyabilir. Bus mimarisinin STM32 tarafı Bölüm 12'de.

Debug birimleri (Debug access port, Flash patch, Data watchpoints, ITM/SWV, ETM), [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'de kullandığın SWD bağlantısının arkasındaki donanımdır. GDB'de koyduğun breakpoint'ler ve watchpoint'ler bu birimlerdeki sınırlı sayıdaki karşılaştırıcıyı kullanır (Bölüm 35).

> [!NOTE]
> "Cortex-M4" ve "Armv7E-M" farklı şeylerdir. <b>Armv7E-M</b> mimaridir: komut seti, register'lar, istisna modeli. <b>Cortex-M4</b> bu mimarinin bir gerçeklemesidir: boru hattı, çevrim sayıları, bus arayüzleri. Cortex-M3 (Armv7-M) aynı modeli DSP ve FPU olmadan, Cortex-M7 (Armv7E-M) daha derin bir boru hattı ve önbellekle gerçekler. Bu bölümde anlatılanların çoğu bütün Armv7-M çekirdekleri için geçerlidir. [10.5](#c10-105-koşullu-derleme)'teki `__ARM_ARCH_7EM__` makrosu bu mimari adından gelir.

---

## <a name="c11-112-çekirdek-registerları"></a>11.2 Çekirdek Register'ları

İşlemcinin hesap yaparken kullandığı 16 adet 32 bitlik register vardır. Her C ifadesi sonunda bunlarla yapılan işlemlere dönüşür:

![PM0214 Table 2 ve Figure 2: Thread ve Handler modları; R0-R12 genel amaçlı register'lar, SP (R13) ve onun iki kopyası PSP ve MSP, LR (R14), PC (R15) ve özel register'lar](../images/cortex/pm_core_regs_full.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.1.2–2.1.3, Table 2 ve Figure 2 "Processor core registers", s. 18</sub>

① İşlemcinin iki modu: <b>Thread</b> (uygulama kodu) ve <b>Handler</b> (istisna işleyicileri). [11.5](#c11-115-çalışma-modları-ve-yetki-seviyeleri)'te.

② <b>SP (R13)</b>: Stack işaretçisi. Fiziksel olarak iki tanedir, <b>MSP</b> ve <b>PSP</b>; bir anda biri "SP" olarak görünür ([11.4](#c11-114-msp-ve-psp-ana-ve-süreç-stackleri)).

③ <b>LR (R14)</b>: Link register. `BL` (branch with link) ile bir fonksiyon çağrıldığında dönüş adresi buraya yazılır; fonksiyon `BX LR` ile döner. İstisna işleyicisinde ise özel bir değer taşır: EXC_RETURN ([11.6](#c11-116-kesme-girişinde-stack-çerçevesi-ve-exc_return)). <b>PC (R15)</b>: Program sayacı, çalışan komutun adresi.

④ <b>Özel register'lar</b>: PSR, PRIMASK, FAULTMASK, BASEPRI, CONTROL. Bunlar R0–R15 gibi doğrudan işlem görmez; sadece `MRS`/`MSR` komutlarıyla okunup yazılır ([11.3](#c11-113-özel-registerlar)).

R0–R7 "alçak" (low), R8–R12 "yüksek" (high) register'lardır. Ayrım komut kodlamasından gelir: 16 bitlik Thumb komutlarının çoğu register numarası için sadece 3 bit ayırır ve sadece R0–R7'ye erişebilir. Derleyici bu yüzden sık kullanılan değerleri alçak register'lara koymaya çalışır ([11.7](#c11-117-thumb-2-komut-setine-kısa-bakış)).

Reset anında üç register'ın değeri bellidir:

![PM0214 2.1.3: reset'te MSP 0x00000000 adresindeki değerle, LR 0xFFFFFFFF ile, PC 0x00000004'teki reset vektörüyle yüklenir; değerin 0. biti EPSR'ın T bitine gider ve 1 olmalıdır](../images/cortex/pm_sp_lr_pc.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.1.3, s. 19</sub>

① MSP, `0x0000 0000`'daki kelimeyle (vektör tablosunun ilk girişi) yüklenir. ② LR `0xFFFF FFFF` olur: `Reset_Handler`'dan geri dönülmeye çalışılırsa geçersiz bir adrese atlanır ve fault oluşur. ③ PC, `0x0000 0004`'teki reset vektörüyle yüklenir; değerin en düşük biti 1 olmalıdır ([7.8](#c7-78-fonksiyon-adresleri-ve-callbackler)'deki Thumb biti). Reset'ten `main`'e kadar her adımı Bölüm 13'te yazacağız.

---

## <a name="c11-113-özel-registerlar"></a>11.3 Özel Register'lar

### <a name="c11-program-durum-registerı-xpsr"></a>Program durum register'ı: xPSR

PSR üç register'ın birleşimidir; her biri farklı bitleri kullanır, bu yüzden tek bir 32 bitlik kelimede birlikte okunabilirler:

![PM0214 Figure 3 ve Table 6: APSR'da N, Z, C, V, Q bayrakları; IPSR'da ISR_NUMBER; EPSR'da T biti; IPSR değerleri 0 Thread modu, 11 SVCall, 15 SysTick, 16 IRQ0](../images/cortex/pm_psr.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.1.3, Figure 3 (s. 20) ve Table 6 (s. 22)</sub>

① <b>APSR</b> (Application PSR): Son işlemin sonucunu anlatan durum bayrakları: N (negatif), Z (sıfır), C (elde/borç), V (işaretli taşma), Q (doygunluk). Koşullu dallanmalar (`beq`, `bcs`...) bu bayraklara bakar. ([Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)'teki işaretli ve işaretsiz karşılaştırma farkı tam burada ortaya çıkar: `bcs`/`bcc` C bayrağına, `bge`/`blt` N ve V bayraklarına bakar.)

② <b>IPSR</b> (Interrupt PSR): Şu an çalışan istisnanın numarası. ④ 0 ise işlemci Thread modundadır, yani normal kod çalışıyordur. ⑤ 11 SVCall, ⑥ 15 SysTick, 16 ve üstü çevre birimi kesmeleri (IPSR = IRQ numarası + 16). Bir kodun kesme içinde mi çalıştığını anlamanın en güvenilir yolu IPSR'a bakmaktır; RTOS'lar "bu fonksiyon ISR'dan çağrılamaz" kontrolünü böyle yapar.

③ <b>EPSR</b> (Execution PSR): <b>T</b> biti işlemcinin Thumb durumunda olduğunu gösterir; Cortex-M'de her zaman 1 olmalıdır. T biti 0 olan bir adrese dallanmak (en düşük biti 0 olan bir fonksiyon işaretçisi) UsageFault üretir ([7.8](#c7-78-fonksiyon-adresleri-ve-callbackler)). ICI/IT bitleri `IT` bloklarının ve kesilen `LDM`/`STM` komutlarının durumunu tutar.

### <a name="c11-i̇stisna-maskeleri-primask-faultmask-basepri"></a>İstisna maskeleri: PRIMASK, FAULTMASK, BASEPRI

| Register | Bit | 1 (veya sıfırdan farklı) olunca | Komut |
|---|---|---|---|
| PRIMASK | 0 | NMI ve HardFault dışında <b>bütün</b> istisnalar engellenir | `cpsid i` / `cpsie i` |
| FAULTMASK | 0 | NMI dışında bütün istisnalar engellenir (HardFault dahil) | `cpsid f` / `cpsie f` |
| BASEPRI | 7:4 | Önceliği bu değer veya daha düşük (sayı olarak büyük veya eşit) istisnalar engellenir; 0 = maske yok | `msr basepri, rN` |

[Lab 5.4](#c6-613-uygulamalı-lab-ve-kodlama-soruları)'te kullandığın kritik bölge PRIMASK'tır. BASEPRI daha incelikli bir araçtır: Sadece belli bir öncelikten düşük kesmeleri kapatır, acil kesmeler (motor koruması, iletişim zaman aşımı) çalışmaya devam eder. FreeRTOS'un kritik bölgeleri Cortex-M3/M4'te BASEPRI ile yapılır ([Lab 10.4](#c11-1114-uygulamalı-lab-ve-kodlama-soruları), Bölüm 32).

### <a name="c11-control"></a>CONTROL

![PM0214 Table 11: CONTROL register'ında FPCA (bit 2), SPSEL (bit 1) ve nPRIV (bit 0); SPSEL Handler modunda 0 okunur ve yazmalar yok sayılır](../images/cortex/pm_control.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.1.3, Table 11 "CONTROL register bit definitions", s. 25</sub>

① <b>FPCA</b>: Şu an bir kayan nokta bağlamı var mı? İstisna girişinde FPU register'larının da saklanıp saklanmayacağına bu bit karar verir ([11.9](#c11-119-fpu-ve-tembel-stacking)).

② <b>SPSEL</b>: Thread modunda hangi stack işaretçisi kullanılsın: 0 = MSP, 1 = PSP. Vurgulu cümle önemli: Handler modunda SPSEL <b>0 okunur ve yazmalar yok sayılır</b>; Handler her zaman MSP kullanır. İşlemci, istisnadan dönerken SPSEL'i EXC_RETURN'e göre kendisi günceller.

③ <b>nPRIV</b>: Thread modunun yetki seviyesi: 0 = yetkili (privileged), 1 = yetkisiz (unprivileged).

### <a name="c11-cden-özel-registerlara-erişmek"></a>C'den özel register'lara erişmek

Özel register'ların bellek adresi yoktur; [Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri)'deki işaretçi yöntemiyle erişilemezler. C'de bunun tek yolu inline assembly'dir. [`core_regs.h`](../code/11_cortex_m4/core_regs.h) CMSIS'teki adlarla aynı fonksiyonları tanımlıyor:

```c
static inline __attribute__((always_inline)) uint32_t __get_CONTROL(void)
{
    uint32_t v;
    __asm__ volatile("mrs %0, control" : "=r"(v));
    return v;
}

/* CONTROL değiştikten sonra ISB: sonraki komutlar yeni ayarla çalışsın */
static inline __attribute__((always_inline)) void __set_CONTROL(uint32_t v)
{
    __asm__ volatile("msr control, %0\n\tisb" : : "r"(v) : "memory");
}
```

GCC'nin genişletilmiş asm yazımı: `"=r"(v)` "sonucu bir register'a yaz, sonra `v`'ye koy", `"r"(v)` "`v`'yi bir register'a yükle ve onu kullan" demektir. `volatile` derleyicinin bu satırı silmesini veya taşımasını engeller; `"memory"` derleyiciye "bu komut belleği etkileyebilir, öncesindeki ve sonrasındaki bellek erişimlerini yer değiştirme" der. Derleyicinin ürettiği kod:

![special_regs.lst: read_control tek mrs r0, CONTROL komutu; use_psp mrs, orr ve msr ardından isb; counter_add_atomic PRIMASK'ı saklıyor, cpsid i ile kesmeleri kapatıyor ve eski değeri geri yüklüyor; mask_low_priority BASEPRI'ye 0x50 yazıyor](../images/cortex/01_special_regs.png)

```bash
cd ~/Embedded_System/code/11_cortex_m4
make special_regs.lst
```

Her erişim tek bir komut; fonksiyon çağrısı maliyeti yok. `use_psp`'deki `isb` (Instruction Synchronization Barrier), boru hattındaki komutları boşaltır: CONTROL değiştikten sonraki komutlar yeni SP ile çalışsın diye. Gerçek projelerde bu fonksiyonları kendin yazmak yerine CMSIS-Core'un `cmsis_gcc.h` dosyasındakileri kullanırsın; ama içlerinde tam olarak bu satırlar vardır.

---

## <a name="c11-114-msp-ve-psp-ana-ve-süreç-stackleri"></a>11.4 MSP ve PSP: Ana ve Süreç Stack'leri

Cortex-M'de iki ayrı stack işaretçisi vardır:

- <b>MSP</b> (Main Stack Pointer): Reset'ten sonra kullanılan, vektör tablosunun ilk kelimesinden yüklenen stack işaretçisi. Handler modu (bütün istisna ve kesme işleyicileri) <b>her zaman</b> MSP kullanır.
- <b>PSP</b> (Process Stack Pointer): Thread modunda, CONTROL.SPSEL = 1 yapılırsa kullanılır. Reset'te değeri belirsizdir; kullanmadan önce yazılır.

Bare-metal bir programda (bu kitabın şimdiye kadarki bütün programları) sadece MSP kullanılır ve bu yeterlidir. İki stack işaretçisinin asıl amacı <b>işletim sistemleridir</b>:

```text
                     RTOS ile                                   Bare-metal

  Görev A  ──> PSP = A'nın stack'i (1 KB)          main + bütün fonksiyonlar ─┐
  Görev B  ──> PSP = B'nin stack'i (512 B)                                     ├─> MSP
  Görev C  ──> PSP = C'nin stack'i (2 KB)          kesme işleyicileri ─────────┘
  Kesmeler, çekirdek  ──> MSP (tek, ortak)
```

- Her görevin kendi stack'i olur; bağlam değiştirmek (context switch) PSP'yi diğer görevin stack'ine çevirmekten ibarettir (Bölüm 31).
- Kesmeler her zaman MSP'yi kullandığı için, görev stack'lerinin her birine "en kötü durumda iç içe geçen kesmelerin ihtiyacı kadar" pay eklemek gerekmez; bu pay sadece MSP'de bir kez ayrılır ([9.2](#c9-92-stack-fonksiyon-çağrısı-ve-stack-çerçevesi)).
- Bir görevin stack'i taşarsa kesmelerin ve çekirdeğin kullandığı MSP bölgesi etkilenmez.

Bir C fonksiyonunun içinden SP'yi değiştirmek tehlikelidir: Derleyici fonksiyonun yerel değişkenlerine SP'ye göre erişir ve SP aniden başka bir bölgeyi gösterirse o değişkenler "kaybolur". Bu yüzden MSP'den PSP'ye geçiş, ya yeni stack'e eski içerik kopyalanarak ya da mini projedeki gibi bir assembly fonksiyonunda, geçişten hemen sonra yeni bir fonksiyona atlanarak yapılır ([11.11](#c11-1111-mini-proje)).

---

## <a name="c11-115-çalışma-modları-ve-yetki-seviyeleri"></a>11.5 Çalışma Modları ve Yetki Seviyeleri

| | Thread modu | Handler modu |
|---|---|---|
| Ne çalışır? | Uygulama kodu (`main` ve çağırdıkları) | İstisna ve kesme işleyicileri |
| Nasıl girilir? | Reset; istisnadan dönüş | Bir istisna (kesme, fault, SVC, PendSV, SysTick) |
| Yetki | Yetkili veya yetkisiz (CONTROL.nPRIV) | Her zaman yetkili |
| Stack | MSP veya PSP (CONTROL.SPSEL) | Her zaman MSP |
| IPSR | 0 | İstisna numarası |

<b>Yetkisiz</b> (unprivileged) kodun yapamadıkları (PM0214 2.1.1):

- `MSR`/`MRS` ile çoğu özel register'a erişmek: CONTROL'e yazmak, PRIMASK'ı değiştirmek (`cpsid i` etkisizdir).
- Sistem kontrol alanına (System Control Space, `0xE000 E000`–`0xE000 EFFF`) erişmek: NVIC, SysTick, SCB. Erişim BusFault üretir.
- MPU yapılandırılmışsa, izin verilmeyen bellek bölgelerine erişmek.

Yetkisiz kod kendi yetkisini <b>yükseltemez</b>: CONTROL.nPRIV'i 0 yapmaya çalışması yok sayılır. Tek kapı `SVC` (Supervisor Call) komutudur: Bir istisna üretir, işlemci Handler moduna (her zaman yetkili) geçer, işleyici isteği denetleyip yerine getirir. İşletim sistemlerinin "sistem çağrısı" mekanizması budur:

```text
                 reset
                   │
                   v
   ┌──────────────────────────┐   CONTROL.nPRIV = 1     ┌────────────────────────────┐
   │  Thread, yetkili         │ ──────────────────────> │  Thread, yetkisiz          │
   │  (main, sürücü başlatma) │                         │  (uygulama görevleri)      │
   └──────────────────────────┘                         └────────────────────────────┘
        ^         │ istisna                                 istisna │ (svc, kesme)
        │         v                                                 v
        │   ┌───────────────────────────────────────────────────────────────┐
        └───│  Handler, her zaman yetkili, MSP                              │
     dönüş  │  (işleyici nPRIV'i değiştirebilir: SVC ile yetki geri verilir)│
            └───────────────────────────────────────────────────────────────┘
```

Bu ayrım küçük projelerde gereksiz görünür; ama bir hata ayıklama sırasında "uygulama kodu yanlışlıkla SysTick'i durdurdu" türünden hataları imkânsız hale getirir. Güvenlik gerektiren ürünlerde (ödeme terminalleri, tıbbi cihazlar) ve FreeRTOS-MPU gibi korumalı RTOS'larda zorunludur.

---

## <a name="c11-116-kesme-girişinde-stack-çerçevesi-ve-exc_return"></a>11.6 Kesme Girişinde Stack Çerçevesi ve EXC_RETURN

Bir kesme geldiğinde (ya da `svc` çalıştığında, bir fault oluştuğunda) donanım, yazılımın hiçbir şey yapmasına gerek kalmadan şunları yapar:

1. <b>Stacking</b>: O an kullanılan stack'e (MSP veya PSP) 8 kelimelik bir çerçeve yazar: R0–R3, R12, LR, PC, xPSR. FPU bağlamı varsa (CONTROL.FPCA = 1) S0–S15 ve FPSCR için de yer ayrılır ([9.2](#c9-92-stack-fonksiyon-çağrısı-ve-stack-çerçevesi)'teki şekil).
2. <b>Hizalama</b>: SP 8'in katı değilse, çerçeveden önce 4 byte boşluk bırakır (CCR.STKALIGN = 1, Cortex-M4'te varsayılan) ve bunu çerçevedeki xPSR'ın 9. bitinde işaretler. Böylece işleyici, AAPCS'in istediği 8 byte hizalı bir stack ile başlar.
3. Aynı anda vektör tablosundan işleyicinin adresini okur.
4. Handler moduna geçer (IPSR = istisna numarası), MSP'yi kullanmaya başlar.
5. <b>LR'ye EXC_RETURN yazar</b> ve işleyiciye atlar.

![PM0214 Figure 12: FPU'lu ve FPU'suz istisna stack çerçevesi](../images/memory/pm_stack_frame.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.3.7, Figure 12 "Cortex-M4 stack frame layout", s. 43</sub>

Çerçevedeki register'lar tam olarak AAPCS'te "çağrılanın bozabileceği" register'lardır (R0–R3, R12, LR) ([11.8](#c11-118-aapcs-çağrı-kuralı)). Çağrılanın koruması gereken R4–R11'i, işleyici C fonksiyonu olarak derlendiğinde derleyici zaten saklar. Sonuç: kesme işleyicileri sıradan C fonksiyonlarıdır; `__attribute__((interrupt))` gibi özel bir işarete gerek yoktur. Bu, Cortex-M'yi eski 8/16 bitlik mimarilerden ayıran en önemli özelliklerden biridir.

### <a name="c11-exc_return"></a>EXC_RETURN

İşleyici, normal bir fonksiyon gibi `bx lr` (veya `pop {..., pc}`) ile döner. Ama LR'de bir dönüş adresi değil, özel bir değer vardır:

![PM0214 2.3.7 ve Table 18: EXC_RETURN değerlerinin bit 31:5'i 1'dir; 0xFFFFFFF9 MSP ile Thread'e, 0xFFFFFFFD PSP ile Thread'e dönüş; 0xFFFFFFE1, E9, ED FPU çerçeveli dönüşler](../images/cortex/pm_exc_return.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.3.7 "Exception return", Table 18, s. 44</sub>

`0xFFFF FFxx` gibi bir değer geçerli bir kod adresi değildir (o bölge sistem alanıdır); işlemci PC'ye böyle bir değer yüklendiğini görünce bunun bir istisna dönüşü olduğunu anlar, çerçeveyi geri yükler ve kesilen koda döner. Değerin alt bitleri dönüşün nasıl olacağını söyler:

| Bit | 0 ise | 1 ise |
|---|---|---|
| 4 | Çerçeve FPU register'larını içeriyor (uzun çerçeve) | Kısa çerçeve (8 kelime) |
| 3 | Handler moduna dön (iç içe istisna) | Thread moduna dön |
| 2 | Çerçeve MSP'de; dönünce MSP kullan | Çerçeve PSP'de; dönünce PSP kullan |

Buna göre:

- ① `0xFFFF FFF9` = `...1001`: kısa çerçeve, Thread, MSP. Bare-metal programlarda gördüğün değer.
- ② `0xFFFF FFFD` = `...1101`: kısa çerçeve, Thread, PSP. RTOS görevleri.
- ③ `0xFFFF FFE9` / `FFED`: aynısı, ama FPU bağlamı da saklanmış. `0xFFFF FFF1` / `FFE1`: bir istisna başka bir istisnayı kesmiş (iç içe).

Bir fault işleyicisinin, hatanın oluştuğu yerin PC'sini bulmak için ilk yaptığı iş budur: EXC_RETURN'ün 2. bitine bakıp çerçevenin hangi stack'te olduğunu bulmak, sonra çerçevenin 7. kelimesini (yığılmış PC) okumak. Mini projede ([11.11](#c11-1111-mini-proje)) aynı tekniği SVC işleyicisinde kullanacağız; Bölüm 29'da HardFault analizinde.

> [!TIP]
> "Kesme gecikmesi 12 çevrim" sayısı buradan gelir: Stacking (8 kelimelik yazma) ile vektör okuma paralel yapılır ve toplam 12 saat çevrimi sürer. Bir kesme bitip hemen arkasından başka bir kesme bekliyorsa işlemci çerçeveyi geri yükleyip tekrar yazmaz; doğrudan ikinci işleyiciye geçer (<b>tail-chaining</b>, 6 çevrim). Yüksek öncelikli bir kesme, düşük öncelikli olanın stacking'i sırasında gelirse işlemci vektörü değiştirip önce yüksek öncelikliyi çalıştırır (<b>late arrival</b>). Bölüm 16'da.

---

## <a name="c11-117-thumb-2-komut-setine-kısa-bakış"></a>11.7 Thumb-2 Komut Setine Kısa Bakış

Cortex-M sadece <b>Thumb</b> komut setini çalıştırır. Thumb-2, 16 bitlik ve 32 bitlik komutları karıştırır: Sık kullanılan basit işlemler 16 bit (kod yoğunluğu), geri kalanlar 32 bit (güç). Komutun uzunluğunu derleyici seçer; `objdump`'ın ham byte'larını göstererek bakalım ([`thumb.c`](../code/11_cortex_m4/thumb.c)):

![thumb.lst: sum fonksiyonunda cbz, subs, movs, cmp, add, bne.n, bx lr gibi komutlar 16 bit, add.w ve ldr.w ile ön indeksli yükleme 32 bit; pack fonksiyonunda bfi, add.w ve addw 32 bit](../images/cortex/04_thumb.png)

```bash
make thumb.lst
```

Gözlemler:

- `.w` (wide) son eki 32 bitlik kodlamayı, `.n` (narrow) 16 bitliği zorlar; ikisi de yoksa uzunluğu komut ve işlenenler belirler.
- `ldr.w r2, [r3, #4]!` 32 bit: "önce `r3 += 4`, sonra `r2 = *r3`" (ön indeksli yazma, `!`). Dizi üzerinde yürüyen döngünün tek komutu.
- `pack`'teki `0x12345` sabiti bir komuta sığmadı: Derleyici iki toplamaya böldü (`0x12200` + `0x145`). 32 bitlik Thumb komutları sadece belirli desenlerdeki sabitleri (8 bitlik bir değerin kaydırılmış hali veya 12 bitlik bir sayı) doğrudan taşıyabilir; diğerleri ya böyle bölünür ya da [7.7](#c7-77-tamsayıdan-adrese-registera-doğrudan-erişim)'de gördüğün gibi fonksiyonun sonundaki bir sabit havuzundan (`.word`) `ldr` ile okunur.
- `bfi r0, r1, #20, #4`: [Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler)'te gördüğün bit alanı yerleştirme komutu; `reg &= ~(0xF << 20)` satırını derleyici ayrıca yazmadı, çünkü BFI eski bitleri zaten eziyor.

Okuman gereken komutların kısa listesi (listelerde en sık bunlar geçer):

| Komut | Anlamı | Örnek |
|---|---|---|
| `MOV`, `MOVS`, `MOVW`, `MOVT` | Register'a değer koy (`W`: alt 16 bit, `T`: üst 16 bit) | `movw r2, #0xaa55` |
| `LDR`, `LDRB`, `LDRH`, `LDRSH`, `LDRD` | Bellekten oku (32, 8, 16, işaretli 16, 64 bit) | `ldr r3, [r2, #20]` |
| `STR`, `STRB`, `STRH`, `STRD` | Belleğe yaz | `str r3, [r2, #24]` |
| `ADD`, `SUB`, `MUL`, `UDIV`, `SDIV` | Aritmetik | `add r0, r1` |
| `AND`, `ORR`, `EOR`, `BIC`, `LSL`, `LSR`, `ASR` | Bit işlemleri ([Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler)) | `bic.w r3, r3, #15` |
| `CMP`, `TST` | Karşılaştır / bit test et, sadece bayrakları ayarla | `tst.w lr, #4` |
| `B`, `Bcond` (`beq`, `bne`, `bcs`...) | Dallan (koşulsuz / koşullu) | `bne.n 1a` |
| `CBZ`, `CBNZ` | Register sıfırsa / değilse dallan (bayrak gerekmez) | `cbz r1, 16` |
| `BL` | Fonksiyon çağır: dönüş adresini LR'ye yaz, dallan | `bl 0 <sink>` |
| `BX LR` | LR'deki adrese dön | `bx lr` |
| `PUSH`, `POP` | Register listesini stack'e yaz / stack'ten oku | `push {r4, lr}` |
| `IT` | Sonraki 1–4 komutu koşula bağla ("if-then") | `it cs` + `movcs.w r0, #4000` |
| `MRS`, `MSR` | Özel register oku / yaz | `mrs r0, CONTROL` |
| `CPSID`, `CPSIE` | Kesmeleri kapat / aç (PRIMASK) | `cpsid i` |
| `DSB`, `DMB`, `ISB` | Bellek ve komut bariyerleri | `dsb sy` |
| `SVC`, `WFI`, `BKPT` | Supervisor call, kesme bekle, breakpoint | `svc 0` |

Bir fonksiyonun girişi ve çıkışı neredeyse her zaman aynı kalıptır: `push {r4, ..., lr}` ile korunan register'lar ve dönüş adresi saklanır, `pop {r4, ..., pc}` ile geri yüklenir; LR'nin değeri doğrudan PC'ye yüklendiği için `pop` aynı zamanda dönüştür. Yaprak fonksiyonlar (başka fonksiyon çağırmayanlar) LR'yi saklamaz ve `bx lr` ile döner.

---

## <a name="c11-118-aapcs-çağrı-kuralı"></a>11.8 AAPCS Çağrı Kuralı

C'de yazılmış iki fonksiyonun (veya C ile assembly'nin) birbirini çağırabilmesi, argümanların nereye konacağı ve hangi register'ların korunacağı konusunda anlaşmalarına bağlıdır. Bu anlaşma Arm'ın <b>AAPCS</b> (Procedure Call Standard for the Arm Architecture) belgesidir. [Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim) ve [Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)'de tip boyutları ve hizalama için kullandığımız belgenin register kuralları:

![AAPCS32 6.1.1: r0-r3 argüman/sonuç/geçici register'lar, r4-r11 değişken (korunan) register'lar, r12 IP, r13 SP, r14 LR, r15 PC](../images/cortex/aapcs_regs.png)

<sub>Kaynak: Arm IHI 0042 AAPCS32, 2024Q3, Bölüm 6.1.1 "Core registers", s. 17</sub>

① <b>R0–R3</b>: İlk dört argüman ve dönüş değeri. Çağrılan fonksiyon bunları serbestçe bozabilir (caller-saved / scratch). ② <b>R4–R11</b>: "Değişken" register'lar; çağrılan fonksiyon bunları kullanırsa önce saklayıp dönerken geri yüklemek zorundadır (callee-saved). ③ <b>R12</b> (IP): Geçici register; çağrılan bozabilir. ④ SP, LR, PC.

Kurallar özetle:

| Durum | Kural |
|---|---|
| İlk dört 32 bitlik argüman | R0, R1, R2, R3 |
| Beşinci ve sonraki argümanlar | Stack'te, `[sp]`, `[sp+4]`, ... (çağıran yazar) |
| 64 bitlik argüman | Bir register çifti; çift numaradan başlamalı (R0:R1 veya R2:R3) |
| 32 bitlik dönüş | R0 |
| 64 bitlik dönüş | R0 (alt), R1 (üst) |
| 4 byte'tan büyük yapı dönüşü | Çağıran yer ayırır; adresi gizli ilk argüman olarak R0'da |
| `float`/`double` (hard-float ABI) | S0–S15 / D0–D7'de; dönüş S0/D0 |
| Stack | Genel arayüzde SP 8'in katı ([9.2](#c9-92-stack-fonksiyon-çağrısı-ve-stack-çerçevesi)) |

Gerçek koda bakalım ([`aapcs.c`](../code/11_cortex_m4/aapcs.c)):

![aapcs.lst: add4 R0-R3'ü topluyor; add6 5. ve 6. argümanı stack'ten okuyor; mul64 umull ile sonucu R0:R1'e yazıyor; mix'te 64 bitlik b R2:R3'te ve R1 boş; make_vec yapıyı R0'daki adrese yazıyor; keep_alive R4-R6 ve LR'yi saklıyor](../images/cortex/02_aapcs.png)

```bash
make aapcs.lst
```

- `add4`: Dört argüman R0–R3'te, sonuç R0'da. Stack hiç kullanılmıyor.
- `add6`: 5. ve 6. argüman stack'ten (`[sp, #0]`, `[sp, #4]`) okunuyor. Dörtten fazla argüman her çağrıda stack'e yazma ve okuma demektir; çok argümanlı fonksiyonlar yerine bir yapıya işaretçi vermek gömülü kodda yaygın bir tercihtir.
- `mul64`: `umull` tek komutta 32 × 32 → 64 bit çarpar ve sonucu R0 (alt) ile R1'e (üst) yazar: 64 bitlik dönüş değerinin yeri.
- `mix(int32_t a, int64_t b)`: `a` R0'da; `b` R1:R2'ye değil, <b>R2:R3</b>'e konmuş, R1 boş kalmış. 64 bitlik değerler çift numaralı register'dan başlar.
- `make_vec`: 12 byte'lık yapı register'lara sığmaz; çağıran yeri ayırıp adresini R0'da verir, argümanlar bir kaydırılarak R1–R3'e geçer.
- `keep_alive`: `a`, `b` ve `a * b` iki `sink` çağrısından sonra hâlâ lazım. R0–R3 çağrıda bozulabileceği için derleyici bunları korunan R4–R6'ya taşıyor; ama onları kullanabilmek için önce kendisi saklamak zorunda (`push {r4, r5, r6, lr}`).

Çağıranın tarafı:

![caller'ın listesi: make_vec için R0'a yapının stack'teki adresi, add6'nın 5. ve 6. argümanı stack'e, mix için R3'e b'nin üst yarısı; fonksiyon pop {r4, r5, r6, pc} ile dönüyor](../images/cortex/03_aapcs_caller.png)

Bu kurallar mülakatların sevdiği bir konudur ("Bir C fonksiyonu assembly'den çağrılırken argümanlar nerededir?") ve hata ayıklarken çok işe yarar: Bir fonksiyonun başında durduğunda, R0–R3 argümanlarını gösterir; bir fault çerçevesindeki R0, fault anındaki fonksiyonun ilk argümanı (veya ara sonucu) olabilir.

---

## <a name="c11-119-fpu-ve-tembel-stacking"></a>11.9 FPU ve Tembel Stacking

STM32F407'nin FPU'su (FPv4-SP) tek duyarlıklı (`float`) kayan nokta işlemlerini donanımda yapar: toplama, çarpma, çarpıp toplama (`vfma`), bölme, karekök. `double` işlemleri yine yazılımla yapılır ([4.10](#c4-410-kayan-nokta-ve-sabit-nokta-sayılar)).

### <a name="c11-fpuyu-açmak"></a>FPU'yu açmak

Reset'ten sonra FPU <b>kapalıdır</b>. Bir FPU komutu çalıştırmak UsageFault (NOCP: no coprocessor) üretir. FPU, iki yardımcı işlemcinin (coprocessor 10 ve 11) erişim izniyle açılır:

![PM0214 4.6.1 CPACR: bit 23:20'deki CP11 ve CP10 alanları; 0b11 tam erişim](../images/cortex/pm_cpacr.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.6.1 "Coprocessor access control register (CPACR)", s. 253</sub>

① CP10 ve CP11 alanlarına `0b11` (tam erişim) yazılır: `SCB->CPACR |= 0xF << 20`. Ardından `DSB` ve `ISB` ile yazmanın tamamlanması ve sonraki komutların yeni ayarla çalışması sağlanır. CPACR'ın adresi `0xE000 ED88`'dir (SCB tabanı `0xE000 ED00` + `0x88`).

Bu işlem açılış kodunda, `main`'den <b>önce</b> yapılmalıdır. Derleyici, `-mfloat-abi=hard` ile derlenen bir projede FPU register'larını kayan nokta kullanmayan yerlerde de (ör. `memcpy`'yi hızlandırmak veya register baskısı altında değer saklamak için) kullanabilir; FPU açılmadan çalışan herhangi bir fonksiyon fault'a düşebilir. Bölüm 13'teki startup kodu bunu yapacak.

Aynı fonksiyonun FPU'lu ve FPU'suz derlenmiş hali ([`fpu.c`](../code/11_cortex_m4/fpu.c)):

![fpu_hard.lst: fpu_enable CPACR'a 0xF00000 yazıp dsb ve isb çalıştırıyor; lowpass vsub, vmul, vadd ile üç FPU komutu, argümanlar S0-S2'de; fpu_soft.lst: lowpass __aeabi_fsub, __aeabi_fmul, __aeabi_fadd kütüphane çağrıları](../images/cortex/05_fpu.png)

```bash
make fpu_hard.lst fpu_soft.lst
```

| | `-mfloat-abi=soft` | `-mfloat-abi=softfp` | `-mfloat-abi=hard` |
|---|---|---|---|
| Kayan nokta işlemleri | Kütüphane fonksiyonları (`__aeabi_fmul`...) | FPU komutları | FPU komutları |
| `float` argümanlar | R0–R3'te | R0–R3'te | S0–S15'te |
| Birbiriyle bağlanabilir mi? | soft ↔ softfp evet | | hard sadece hard ile |

`lowpass` FPU ile 3 komut (her biri 1 çevrim), FPU'suz 3 kütüphane çağrısı (her biri onlarca çevrim). Projedeki bütün dosyalar ve kütüphaneler <b>aynı</b> float ABI ile derlenmelidir; karıştırılırsa linker "uses VFP register arguments, ... does not" hatası verir (Bölüm 12).

### <a name="c11-tembel-stacking"></a>Tembel stacking

FPU kullanan bir kod kesilirse, kesme işleyicisi de FPU kullanabileceği için 16 FPU register'ı ve FPSCR'ın (17 kelime) saklanması gerekir. Bunu her kesmede yapmak, kesme gecikmesini 12 çevrimden yaklaşık 29 çevrime çıkarırdı; oysa çoğu kesme işleyicisi FPU kullanmaz. Cortex-M4'ün çözümü <b>tembel stacking</b>'dir (lazy stacking):

1. Kesme geldiğinde CONTROL.FPCA = 1 ise (kesilen kod FPU kullanmışsa) donanım uzun çerçeve için stack'te <b>yer ayırır</b> ama FPU register'larını <b>yazmaz</b>. Ayrılan alanın adresini FPCAR'a kaydeder ve LSPACT = 1 yapar.
2. İşleyici hiç FPU komutu çalıştırmazsa, dönüşte de bir şey yapılmaz. Kazanç: FPU'lu kodda bile kesme gecikmesi 12 çevrim.
3. İşleyici bir FPU komutu çalıştırırsa, işlemci o komutu durdurur, FPU register'larını ayrılmış alana yazar, LSPACT'ı temizler ve komuta devam eder.

Bu davranışı FPCCR register'ı denetler. Ve burada belge okumayla ilgili güzel bir ders var:

![PM0214 FPCCR: ASPEN ve LSPEN bit 31 ve 30; register şeklinde LSPACT bit 0'da; açıklama tablosunda ise "Bit 1 LSPACT" yazıyor; Arm DUI 0553 tablosunda LSPACT [0]](../images/cortex/fpccr_lspact.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.6.2 "Floating-point context control register (FPCCR)", s. 253–254; Arm DUI 0553B, Cortex-M4 Devices Generic User Guide, Table 4-51, s. 4-50</sub>

① <b>ASPEN</b> (bit 31): Bir FPU komutu çalışınca CONTROL.FPCA'yı otomatik olarak 1 yap. <b>LSPEN</b> (bit 30): Tembel stacking açık. İkisi de reset'te 1'dir (`FPCCR` reset değeri `0xC000 0000`); varsayılan ayar doğrudur ve genellikle değiştirilmez.

② PM0214'nin register şeklinde <b>LSPACT bit 0'da</b>. ③ Aynı belgenin bir sonraki sayfadaki açıklama tablosu ise "<b>Bit 1</b> LSPACT" diyor; bit 1 aslında USER bitidir ve bir satır yukarıda zaten "Bit 1 USER" olarak açıklanmıştır. ④ Arm'ın kendi kılavuzu (DUI 0553) tartışmayı bitiriyor: LSPACT <b>[0]</b>.

Belgeler de hata yapar. Bir register'ın bit numarası şekilde ve tabloda farklıysa iki kaynağa bak: Çekirdek register'ları için Arm'ın belgesi (DUI 0553, Armv7-M Architecture Reference Manual), çevre birimleri için reference manual'ın register haritası tablosu ve ST'nin CMSIS başlığı (`FPU_FPCCR_LSPACT_Pos` = 0). Errata belgeleri bu tür hataları düzeltmez; belgenin bir sonraki revizyonunu bekler.

---

## <a name="c11-1110-özet"></a>11.10 Özet

- Cortex-M4 = Armv7E-M mimarisinin bir gerçeklemesi: 3 aşamalı boru hattı, Harvard bus'ları, NVIC, FPU (tek duyarlık), MPU ve debug birimleri. Çekirdeği PM0214, çevre birimlerini RM0090 anlatır.
- R0–R12 genel amaçlı; SP (R13) fiziksel olarak MSP ve PSP; LR (R14) dönüş adresi veya EXC_RETURN; PC (R15). Reset'te MSP `0x0`'daki, PC `0x4`'teki değerle, LR `0xFFFF FFFF` ile yüklenir.
- xPSR = APSR (N, Z, C, V, Q) + IPSR (istisna numarası; 0 = Thread) + EPSR (T biti). PRIMASK, FAULTMASK, BASEPRI istisnaları maskeler; CONTROL: nPRIV, SPSEL, FPCA. Özel register'lara sadece `MRS`/`MSR` ile erişilir; CONTROL yazıldıktan sonra `ISB`.
- Thread modu uygulama, Handler modu istisna işleyicileri içindir. Handler her zaman yetkili ve MSP'dedir. Yetkisiz kod yetki kazanmak için `SVC` kullanır.
- İstisna girişinde donanım R0–R3, R12, LR, PC, xPSR'ı stack'e yazar (FPU'lu bağlamda +S0–S15, FPSCR), LR'ye EXC_RETURN koyar. EXC_RETURN bit 4: FPU çerçevesi yok, bit 3: Thread'e dön, bit 2: PSP.
- Thumb-2 16 ve 32 bitlik komutları karıştırır. AAPCS: argümanlar R0–R3 (sonra stack), dönüş R0 (64 bit R0:R1), R4–R11 korunur, 64 bitlik argüman çift register'dan başlar.
- FPU reset'te kapalıdır: CPACR'a CP10/CP11 tam erişim yaz, `DSB`+`ISB`. Tembel stacking FPU'lu kodda bile kesme gecikmesini düşük tutar.

| Akılda kalsın | |
|---|---|
| Kesmedeyim mi? | `__get_IPSR() != 0` |
| PSP'ye geç | `__set_PSP(top); __set_CONTROL(2); /* + ISB */` (assembly'de, yeni fonksiyona atlayarak) |
| Kritik bölge | PRIMASK sakla → `cpsid i` → geri yükle; seçici: BASEPRI |
| `0xFFFFFFF9` / `FFFD` | Thread + MSP / Thread + PSP, FPU çerçevesi yok |
| `0xFFFFFFE9` / `FFED` | Aynısı, FPU çerçeveli |
| Fault çerçevesini bul | `lr & 4 ? PSP : MSP`; yığılmış PC = çerçeve[6] |
| FPU'yu aç | <code>CPACR &#124;= 0xF &lt;&lt; 20; DSB; ISB;</code> main'den önce |

---

## <a name="c11-1111-mini-proje"></a>11.11 Mini Proje

### <a name="c11-gereksinim"></a>Gereksinim

Çalışma modlarını, iki stack işaretçisini ve EXC_RETURN'ü tek bir programda göster:

1. Reset sonrası durumu kaydet: Thread modu, yetkili, MSP (CONTROL = 0).
2. Ayrı bir görev stack'i hazırla, Thread modunda PSP'ye geç ve bir görev fonksiyonuna atla.
3. Görevden `svc #0` çağır; işleyicide IPSR'ı, EXC_RETURN'ü ve stack çerçevesindeki argümanı kaydet.
4. Yetkisiz moda in; CONTROL'ü geri yazmaya çalış ve başaramadığını kaydet.
5. `svc #1` ile yetkiyi geri iste; işleyici nPRIV'i temizlesin.
6. Bütün kaydedilenleri beklenen değerlerle karşılaştır: hepsi tutarsa yeşil, biri bile tutmazsa kırmızı LED.

Kod: [`code/11_cortex_m4/modes/main.c`](../code/11_cortex_m4/modes/main.c). Açılış kodu [Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)'dan, linker script [Bölüm 9](#c9-bölüm-9--bellek-yönetimi-stack-heap-ve-statik-bellek)'dan, register tanımları [Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)'deki `stm32f407xx.h`'den geliyor.

### <a name="c11-mspden-pspye-geçiş"></a>MSP'den PSP'ye geçiş

[11.4](#c11-114-msp-ve-psp-ana-ve-süreç-stackleri)'te söylendiği gibi SP'yi bir C fonksiyonunun ortasında değiştiremeyiz. Geçişi `naked` bir fonksiyon yapıyor ([10.8](#c10-108-gcc-öznitelikleri)): derleyici bu fonksiyona giriş/çıkış kodu eklemez, stack'e hiç dokunmaz:

```c
__attribute__((naked, noreturn)) void start_on_psp(uint32_t psp_top __attribute__((unused)),
                                                   void (*fn)(void) __attribute__((unused)))
{
    __asm__ volatile(
        "msr  psp, r0       \n"   /* PSP = görev stack'inin tepesi */
        "movs r2, #2        \n"
        "msr  control, r2   \n"   /* SPSEL = 1: Thread modu artık PSP kullanır */
        "isb                \n"   /* yeni stack ayarı sonraki komutlarda geçerli olsun */
        "bx   r1            \n"); /* fn'e atla (Thumb biti zaten 1) */
}

int main(void)
{
    g_report.control_reset = __get_CONTROL();       /* 1) */
    g_report.msp_reset = __get_MSP();
    ...
    start_on_psp((uint32_t)&s_task_stack[TASK_STACK_WORDS], task);
}
```

AAPCS sayesinde iki argüman R0 ve R1'de gelir ([11.8](#c11-118-aapcs-çağrı-kuralı)); assembly onları doğrudan kullanır. `task()` artık PSP üzerinde, temiz bir stack ile başlar ve geri dönmez. Görev stack'i `aligned(8)` ile tanımlanmış: AAPCS'in 8 byte hizalama kuralı.

### <a name="c11-svc-işleyicisi-çerçeveyi-bulmak"></a>SVC işleyicisi: çerçeveyi bulmak

```c
__attribute__((naked)) void SVC_Handler(void)
{
    __asm__ volatile(
        "tst   lr, #4          \n"   /* EXC_RETURN bit 2: 0 = MSP, 1 = PSP */
        "ite   eq              \n"
        "mrseq r0, msp         \n"
        "mrsne r0, psp         \n"   /* r0 = istisna çerçevesinin adresi */
        "mov   r1, lr          \n"   /* r1 = EXC_RETURN */
        "b     svc_handler_c   \n"); /* LR değişmedi: C fonksiyonu dönünce istisnadan çıkılır */
}

void svc_handler_c(uint32_t *frame, uint32_t exc_return)
{
    /* Çerçeve: [0]R0 [1]R1 [2]R2 [3]R3 [4]R12 [5]LR [6]PC [7]xPSR */
    const uint16_t *svc_insn = (const uint16_t *)(frame[6] - 2u);  /* PC: svc'den sonraki komut */
    uint32_t number = *svc_insn & 0xFFu;                            /* "svc #imm8" */
    ...
}
```

Üç teknik bir arada:

- <b>Hangi stack?</b> SVC Thread modundan gelebilir (MSP veya PSP üzerinde) ya da başka bir işleyiciden. Çerçeve, istisna anında kullanılan stack'tedir; EXC_RETURN'ün 2. biti hangisi olduğunu söyler ([11.6](#c11-116-kesme-girişinde-stack-çerçevesi-ve-exc_return)). Bunu C'de güvenle yapamayız: C fonksiyonu kendi `push`'larıyla SP'yi değiştirebilir. Bu yüzden ilk kısım `naked` assembly.
- <b>LR'yi bozmadan C'ye geçmek:</b> `bl` yerine `b` ile atlanıyor; LR hâlâ EXC_RETURN'ü tutuyor. `svc_handler_c` normal bir fonksiyon gibi `bx lr` ile döndüğünde aslında istisnadan dönmüş olur.
- <b>SVC numarası:</b> `svc #n` komutu 16 bittir ve `n` alt byte'ındadır. Çerçevedeki PC, `svc`'den <b>sonraki</b> komutu gösterir; 2 byte geri gidip komutu okuruz. Argüman ise çerçevenin R0'ındadır: İşletim sistemleri sistem çağrılarına numara ve argümanı böyle iletir.

Derleyicinin ürettiği kod:

![modes.lst: start_on_psp msr PSP, msr CONTROL, isb, bx r1; SVC_Handler tst.w lr #4, ite eq, mrseq r0 MSP, mrsne r0 PSP, mov r1 lr, b.w svc_handler_c; svc_handler_c çerçevenin 24. byte'ından PC'yi okuyor ve PC-2'deki byte'ı alıyor](../images/cortex/07_modes_lst.png)

Görev tarafı ([`main.c`](../code/11_cortex_m4/modes/main.c)):

```c
__attribute__((noreturn)) void task(void)
{
    g_report.control_task = __get_CONTROL();       /* 2) SPSEL = 1 */
    g_report.sp_task = __get_SP();
    g_report.psp_task = __get_PSP();

    SVC_CALL(0, 0x1234u);                          /* 3) */

    __set_CONTROL(__get_CONTROL() | CONTROL_nPRIV);/* 4) yetkisiz moda in */
    g_report.control_unpriv = __get_CONTROL();
    __set_CONTROL(0u);                             /* yetkisizken CONTROL'e yazmak etkisiz */
    g_report.control_after_try = __get_CONTROL();

    SVC_CALL(1, 0u);                               /* 5) */
    g_report.control_repriv = __get_CONTROL();
    ...
}
```

![task'ın listesi: SP okunuyor, svc 0 ile R0 = 0x1234, CONTROL'e nPRIV, CONTROL'e 0 yazma denemesi ve svc 1](../images/cortex/08_modes_task.png)

### <a name="c11-derleme"></a>Derleme

![make: modes.elf 524 byte; nm ile task, SVC_Handler, start_on_psp, g_report, s_task_stack (tepesi 0x20000438) ve _estack adresleri](../images/cortex/06_modes_build.png)

```bash
cd ~/Embedded_System/code/11_cortex_m4/modes
make
make lst
make flash
```

### <a name="c11-kartta-test-ve-gdb"></a>Kartta test ve GDB

Kart doğru çalışıyorsa <b>yeşil LED</b> yanar. Ayrıntıya GDB ile bakılabilir (Bölüm 35'te GDB'yi ayrıntılı kullanacağız; şimdilik iki terminalde `make debug` ve `make gdb`):

![Temsili GDB oturumu: SVC_Handler'da lr 0xfffffffd, msp 0x2001fff0, psp 0x20000418, control 0, xpsr 0x0100000b; PSP'deki çerçevede R0 0x1234 ve yığılmış PC; g_report'un bütün alanları ve ok = 1](../images/cortex/09_gdb_modes.png)

> [!NOTE]
> Bu GDB görüntüsü <b>temsilidir</b>: Kart bağlı olmadan hazırlandı; adresler `modes.elf`'in gerçek sembol adreslerinden ve kodun akışından hesaplandı. Kendi kartında `msp`, flag bitleri gibi değerler biraz farklı çıkabilir; `lr`, `control`, `xpsr`'ın alt byte'ı ve `g_report` alanları aynı olmalıdır.

Okunacaklar:

- SVC_Handler'da `lr = 0xFFFF FFFD`: Thread'e dön, PSP kullan, FPU çerçevesi yok (programda kayan nokta yok).
- `psp = 0x2000 0418` = görev stack'inin tepesi (`0x2000 0438`) − 32 byte: donanımın yazdığı 8 kelimelik çerçeve. `x/8wx $psp` bu çerçeveyi gösterir; ilk kelime argüman (`0x1234`), yedinci kelime `svc 0`'dan sonraki komutun adresi (`0x0800 0058`). R1'deki `0x0800 0041`, `start_on_psp`'ye verilen `task` adresidir (Thumb bitiyle); yığılmış LR (`0x0800 019F`) ise `main`'in `bl start_on_psp` komutunun dönüş adresi: `task` hiç `bl` ile çağrılmadığı için LR o değerde kaldı.
- `control = 0`: Handler modunda SPSEL 0 okunur ([11.3](#c11-113-özel-registerlar)'teki vurgulu cümle).
- `xpsr`'ın alt 9 biti 11: SVCall. Bit 24 (T) 1.
- `control_unpriv = control_after_try = 3`: Yetkisiz kod CONTROL'ü 0 yapamadı. `control_repriv = 2`: SVC işleyicisi nPRIV'i temizledi, SPSEL 1 kaldı.

<b>Genişletme:</b>

1. Yetkisizken SysTick'in kontrol register'ına (`0xE000 E010`) yazmayı dene. Ne olur? (İpucu: Sistem kontrol alanına yetkisiz erişim BusFault üretir; bizim startup'ımızda BusFault ayrı açılmadığı için HardFault olur ve program `Default_Handler`'da takılır. Kırmızı LED bile yanmaz.)
2. `svc #2` ile çağrılınca görevin istediği LED'i yakan bir "sistem çağrısı" ekle: görev yetkisiz kalsın, GPIO'ya doğrudan değil SVC üzerinden erişsin.
3. Görevde bir `float` hesabı yap, FPU'yu startup'ta aç ve `-mfloat-abi=hard` ile derle. EXC_RETURN ne olur?

---

## <a name="c11-1112-karşılaşılabilecek-problemler"></a>11.12 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| İlk `float` işleminde HardFault (CFSR'da NOCP) | FPU açılmamış | Startup'ta <code>CPACR &#124;= 0xF &lt;&lt; 20</code>, `DSB`, `ISB`; `main`'den önce |
| Linker: "uses VFP register arguments, ... does not" | Dosyalar farklı float ABI ile derlenmiş | Bütün proje ve kütüphaneler aynı `-mfloat-abi` |
| PSP'ye geçtikten sonra yerel değişkenler bozuk, rastgele fault | SP bir C fonksiyonunun ortasında değiştirildi | Geçişi `naked` bir fonksiyonda yap ve yeni bir fonksiyona atla |
| CONTROL'ü değiştirdikten sonra ara sıra yanlış stack | `MSR CONTROL`'den sonra `ISB` yok | `__set_CONTROL` içinde `isb` |
| `cpsid i` kesmeleri kapatmıyor | Kod yetkisiz (nPRIV = 1) | Kritik bölgeyi yetkili kodda veya SVC üzerinden yap |
| Yetkisiz kodda HardFault | NVIC/SysTick/SCB'ye (System Control Space) erişim | Bu erişimleri yetkili koda taşı (SVC) |
| Fault işleyicisinde yanlış PC bulunuyor | Çerçeve MSP'de aranmış ama PSP'deymiş (veya tersi) | EXC_RETURN bit 2'ye bak |
| `Reset_Handler`'dan `main` dönünce fault | LR = `0xFFFF FFFF`'e dönülmeye çalışıldı | `main`'den sonra sonsuz döngü (Bölüm 13) |
| C ve assembly fonksiyonu birbirini çağırınca değerler bozuluyor | AAPCS ihlali: R4–R11 saklanmamış, SP 8'e hizalı değil, 64 bitlik argüman yanlış register'da | Korunan register'ları `push`/`pop` et, hizayı koru, çift register kuralı |

---

## <a name="c11-1113-teorik-değerlendirme-soruları"></a>11.13 Teorik Değerlendirme Soruları

1. PM0214 ve RM0090 arasındaki iş bölümü nedir? NVIC hangisinde anlatılır?
2. R0–R7 ile R8–R12 neden "alçak" ve "yüksek" diye ayrılır?
3. Reset'te MSP, PC ve LR hangi değerlerle yüklenir?
4. xPSR hangi üç register'dan oluşur? Bir kodun kesme içinde çalışıp çalışmadığını nasıl anlarsın?
5. PRIMASK, FAULTMASK ve BASEPRI arasındaki fark nedir? BASEPRI = 0x50 ne anlama gelir?
6. CONTROL register'ının üç bitini açıkla. Handler modunda SPSEL okununca ne döner?
7. MSP ve PSP'nin her biri ne zaman kullanılır? RTOS'ta neden iki ayrı stack işaretçisi gerekir?
8. Yetkisiz kod neleri yapamaz? Yetkiyi nasıl geri alır?
9. Bir istisna girişinde donanım hangi register'ları stack'e yazar? Neden tam olarak bunlar?
10. `0xFFFF FFF9`, `0xFFFF FFFD` ve `0xFFFF FFED` EXC_RETURN değerlerini çöz.
11. Thumb-2'de `ldr r0, =0x12345678` gibi büyük bir sabit nasıl yüklenir?
12. AAPCS'e göre `int64_t f(int32_t a, int64_t b, int32_t c)` fonksiyonunun argümanları ve dönüş değeri nerededir?
13. Hangi register'ları çağrılan fonksiyon korumak zorundadır?
14. FPU nasıl açılır? Açılmadan bir FPU komutu çalışırsa ne olur?
15. Tembel stacking hangi sorunu çözer, nasıl çalışır?

### <a name="c11-cevap-anahtarı"></a>Cevap Anahtarı

1. PM0214 Arm çekirdeğini ve çekirdek çevre birimlerini (NVIC, SysTick, SCB, MPU, FPU) anlatır; RM0090 ST'nin çevre birimlerini (GPIO, RCC, UART...). NVIC PM0214'de; ama hangi IRQ numarasının hangi çevre birimine ait olduğu RM0090'nin vektör tablosundadır.
2. 16 bitlik Thumb komutlarının çoğu register için 3 bit ayırır, sadece R0–R7'ye erişebilir. Yüksek register'lar için çoğunlukla 32 bitlik komut gerekir.
3. MSP: `0x0000 0000`'daki kelime (vektör tablosunun ilk girişi). PC: `0x0000 0004`'teki reset vektörü (bit 0 → T biti, 1 olmalı). LR: `0xFFFF FFFF`.
4. APSR (N, Z, C, V, Q bayrakları), IPSR (istisna numarası), EPSR (T biti, IT/ICI). IPSR 0'dan farklıysa kod bir istisna işleyicisinde (Handler modunda) çalışıyordur.
5. PRIMASK: NMI ve HardFault dışında her şeyi maskeler. FAULTMASK: NMI dışında her şeyi (HardFault dahil). BASEPRI: sadece önceliği belli bir değer ve daha düşük olanları. 0x50: öncelik değeri (bit 7:4) 5 ve daha büyük (yani 5–15 arası, daha düşük öncelikli) istisnalar engellenir; 0–4 çalışır.
6. nPRIV (bit 0): Thread modu yetkisiz; SPSEL (bit 1): Thread modunda PSP; FPCA (bit 2): FPU bağlamı aktif. Handler modunda SPSEL 0 okunur ve yazmalar yok sayılır.
7. MSP: reset sonrası, bütün Handler modu ve bare-metal Thread kodu. PSP: SPSEL = 1 iken Thread modu; RTOS'ta görevler. Her görevin kendi stack'i olur, bağlam değiştirme PSP'yi değiştirmektir; kesmeler tek bir MSP'yi kullandığı için görev stack'lerine kesme payı eklenmez ve görev stack taşmaları çekirdeği bozmaz.
8. Çoğu özel register'a yazamaz (CONTROL, PRIMASK...), `cpsid` etkisizdir, System Control Space'e (NVIC, SysTick, SCB) erişemez, MPU'nun yasakladığı bölgelere erişemez. Yetkiyi kendisi yükseltemez; `SVC` ile bir istisna üretir, yetkili işleyici gerekeni yapar.
9. R0–R3, R12, LR, PC, xPSR (FPU bağlamı varsa S0–S15, FPSCR). Bunlar AAPCS'te çağrılanın bozabileceği register'lardır; R4–R11'i işleyici C fonksiyonu derleyici tarafından zaten korur. Böylece işleyici sıradan bir C fonksiyonu olabilir.
10. `F9`: Thread'e dön, MSP, kısa çerçeve. `FD`: Thread'e dön, PSP, kısa çerçeve. `ED`: Thread'e dön, PSP, FPU'lu uzun çerçeve.
11. Sabit, fonksiyonun yakınındaki bir sabit havuzuna (`.word`) konur ve PC'ye göreli `ldr` ile okunur; ya da `movw` (alt 16 bit) + `movt` (üst 16 bit) ile iki komutta kurulur. Bazı desenler (kaydırılmış 8 bitlik değer, 12 bitlik sayı) tek komuta sığar.
12. `a` R0; `b` R2:R3 (R1 boş kalır, 64 bit çift register'dan başlar); `c` stack'te `[sp]`. Dönüş R0 (alt) ve R1 (üst).
13. R4–R11 (ve SP). Çağrılan bunları kullanırsa girişte saklar, çıkışta geri yükler. R0–R3, R12, LR ve APSR bayrakları çağrıda bozulabilir.
14. CPACR'da CP10 ve CP11'e tam erişim (`|= 0xF << 20`), ardından `DSB` ve `ISB`. Açılmadan FPU komutu UsageFault (NOCP) üretir; ayrı açılmadıysa HardFault.
15. FPU'lu kod kesildiğinde 17 FPU kelimesini her seferinde saklamak kesme gecikmesini artırırdı. Tembel stacking çerçevede yer ayırır ama yazmaz (LSPACT = 1, adres FPCAR'da); işleyici bir FPU komutu çalıştırırsa o anda saklar, çalıştırmazsa hiç saklamaz.

---

## <a name="c11-1114-uygulamalı-lab-ve-kodlama-soruları"></a>11.14 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/11_cortex_m4/lab/`](../code/11_cortex_m4/lab/). Hepsi ARM için derlenir; kart gerekmez.

<b>Lab 10.1 — EXC_RETURN'ü çöz.</b> Bir fault işleyicisinde LR'de şu değerleri görüyorsun. Her biri için: istisnadan önce işlemci hangi moddaydı, çerçeve hangi stack'te, FPU register'ları çerçevede mi? Yığılmış PC'ye ulaşmak için hangi adresi okursun?

`0xFFFF FFF9`, `0xFFFF FFFD`, `0xFFFF FFE9`, `0xFFFF FFF1`

<b>Çözüm:</b>

| EXC_RETURN | Önceki mod | Çerçeve | FPU | Yığılmış PC |
|---|---|---|---|---|
| `F9` | Thread | MSP | Yok | `*(MSP + 24)` |
| `FD` | Thread | PSP | Yok | `*(PSP + 24)` |
| `E9` | Thread | MSP | Var (çerçeve 26 kelime; S0–S15, FPSCR R0–xPSR'ın <b>üstünde</b>) | `*(MSP + 24)` |
| `F1` | Handler (iç içe istisna) | MSP | Yok | `*(MSP + 24)` |

FPU'lu çerçevede de ilk 8 kelime aynı yerdedir ([9.2](#c9-92-stack-fonksiyon-çağrısı-ve-stack-çerçevesi)'teki şekil): R0 en düşük adreste, PC 7. kelimede. Fark sadece çerçevenin toplam boyutundadır; işleyiciden önceki SP'yi hesaplarken önemlidir.

<b>Lab 10.2 — Argümanlar nerede?</b> [`aapcs_quiz.c`](../code/11_cortex_m4/lab/aapcs_quiz.c)'deki üç fonksiyon için her argümanın yerini tahmin et; sonra `make aapcs_quiz.lst aapcs_quiz_hard.lst` ile çağıranın koduna bak.

```c
int32_t q1(int8_t a, int64_t b, int32_t c, int32_t d);
float   q2(float x, int32_t n, float y);
int32_t q3(struct pair p, int32_t k);      /* struct pair { int16_t lo, hi; } */
```

![aapcs_quiz.lst: q1'de c ve d stack'ten ldrd ile okunuyor; çağıran c=5 ve d=6'yı strd ile stack'e yazıyor, a = -1 R0'da, b'nin alt yarısı R2, üst yarısı R3'te; q2 soft ABI'de x R0'da, n R1'de, y R2'de bit deseni olarak; struct pair {3, 4} tek kelime olarak R0'da](../images/cortex/10_lab_aapcs.png)

<b>Çözüm:</b> `q1`: `a` R0 (8 bit de olsa bir register'ın tamamı), `b` R2:R3 (R1 boş), `c` `[sp]`, `d` `[sp+4]`. Dört register'dan fazlası lazım olduğu için c ve d stack'e taştı. `q2` soft ABI'de: `x` R0, `n` R1, `y` R2; `float`'lar tamsayı register'larında bit deseni olarak (`0x3FC00000` = 1.5f). Hard ABI'de (`aapcs_quiz_hard.lst`): `x` S0, `y` S1, `n` R0; kayan nokta ve tamsayı argümanlar ayrı register kümelerinden sayılır; dönüş S0. `q3`: 4 byte'lık yapı tek bir register'a sığar ve değerle R0'da geçer (`0x00040003`: `lo` = 3 alt yarıda, `hi` = 4 üst yarıda; little-endian, [Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)); `k` R1.

<b>Lab 10.3 — Elle assembly.</b> AAPCS'e uyan, `int32_t asm_sum(const int32_t *a, uint32_t n)` fonksiyonunu assembly'de yaz ve C'den çağır.

<b>Çözüm</b> ([`asm_sum.S`](../code/11_cortex_m4/lab/asm_sum.S)):

```asm
    .syntax unified
    .thumb
    .global asm_sum
    .type   asm_sum, %function
asm_sum:
    movs    r2, #0              /* r2 = toplam */
    cbz     r1, 2f              /* n == 0 ise doğrudan dön */
1:
    ldr     r3, [r0], #4        /* r3 = *a; a += 4 (post-index) */
    adds    r2, r2, r3
    subs    r1, r1, #1          /* n-- ve bayrakları ayarla */
    bne     1b
2:
    mov     r0, r2              /* dönüş değeri R0'da */
    bx      lr
```

![asm_test.lst: main dizi adresini R0'a, n = 5'i R1'e koyup bl ile asm_sum'u çağırıyor ve R0'daki sonucu g_sum'a yazıyor; asm_sum'un döngüsü](../images/cortex/11_lab_asm.png)

```bash
make asm_test.elf asm_test.lst
```

Sadece R0–R3 kullanıldığı için hiçbir register saklanmıyor; yaprak fonksiyon olduğu için LR de saklanmıyor. `.type asm_sum, %function` önemlidir: Linker bu sayede `bl` ile çağrılırken Thumb bitini doğru ayarlar. `1:`/`1b` yerel etiketlerdir (`b`: geriye doğru en yakın `1:`). Dosya uzantısı büyük `.S`: önce C önişlemcisinden geçer, yorumlar ve `#define` kullanılabilir. Kartta `print g_sum` 150 vermeli.

Bir de şunu düşün: Bu fonksiyonu GCC'nin `-O2` ile ürettiği [`thumb.c`](../code/11_cortex_m4/thumb.c)'deki `sum` ile karşılaştır. Elle yazılan assembly'nin her zaman daha hızlı olduğu bir efsanedir; modern derleyiciler bu tür döngülerde genellikle en az elle yazılan kadar iyi kod üretir. Assembly'yi derleyicinin erişemediği şeyler için kullan: özel register'lar, bağlam değiştirme, açılış kodu.

<b>Lab 10.4 — BASEPRI ile kritik bölge.</b> Sadece önceliği 5 ve daha düşük kesmeleri maskeleyen, iç içe çağrılabilen bir kritik bölge yaz (iç içe çağrıda dış bölgenin maskesini düşürmemeli).

<b>Çözüm</b> ([`basepri.c`](../code/11_cortex_m4/lab/basepri.c)):

```c
static inline uint32_t crit_enter(void)
{
    uint32_t old = basepri_get();
    __asm__ volatile("msr basepri_max, %0" : : "r"(5u << 4) : "memory");  /* sadece yükseltir */
    return old;
}

static inline void crit_exit(uint32_t old)
{
    __set_BASEPRI(old);
}
```

![basepri.lst: mrs ile eski BASEPRI saklanıyor, 0x50 BASEPRI_MAX'a yazılıyor, işlemden sonra eski değer geri yükleniyor](../images/cortex/12_lab_basepri.png)

STM32F4'te öncelik alanı 4 bittir ve bit 7:4'te durur; öncelik 5 → `5 << 4` = `0x50`. `BASEPRI_MAX`'a yazmak sadece maskeyi <b>sıkılaştırır</b>: mevcut BASEPRI zaten daha sıkıysa (ör. 0x30) dokunmaz. Böylece iç içe çağrılarda iç bölge dış bölgenin maskesini gevşetmez. Eski değeri saklayıp geri yüklemek, PRIMASK'taki "sakla-geri yükle" kuralının aynısıdır ([Lab 5.4](#c6-613-uygulamalı-lab-ve-kodlama-soruları)). Dikkat: BASEPRI'nin maskelediği bir kesme işleyicisi, bu kritik bölgeyle korunan veriye dokunabilir; korumayı sadece maskelenen kesmelere karşı sağlar.

<b>Lab 10.5 — Hata avı.</b> Bir öğrenci PSP'ye geçişi şöyle yazmış; program bazen çalışıyor, bazen `task()` yanlış değerlerle çalışıyor. Neden?

```c
void start_task(void)
{
    uint32_t stack_top = (uint32_t)&s_task_stack[256];
    void (*entry)(void) = task;
    __set_PSP(stack_top);
    __set_CONTROL(0x2);          /* SPSEL = 1 */
    entry();                      /* yerel değişken artık hangi stack'te? */
}
```

<b>Çözüm:</b> `stack_top` ve `entry` yerel değişkenler; derleyici onları register'da veya MSP üzerindeki stack çerçevesinde tutar. `__set_CONTROL(0x2)`'den sonra SP artık PSP'dir (ve PSP'nin gösterdiği bölge boştur). Derleyici `entry`'yi stack'e koymuşsa (`-O0`'da kesin koyar), `entry()` çağrısından önce onu `[sp, #n]`'den okur: ama okuduğu yer artık PSP'nin altındaki boş bellektir; çöp bir adrese atlanır. `-O2`'de değişkenler register'da kaldığı için "çalışıyor gibi" görünür. Ayrıca fonksiyon dönerse `pop {..., pc}` dönüş adresini de yanlış stack'ten okur. Doğrusu: geçişi stack'e hiç dokunmayan bir `naked` fonksiyonda yapıp yeni fonksiyona atlamak ([11.11](#c11-1111-mini-proje)).

---

## <a name="c11-1115-mülakat-soruları-ve-cevapları"></a>11.15 Mülakat Soruları ve Cevapları

<b>S1. MSP ile PSP arasındaki fark nedir? Neden iki stack işaretçisi var?</b>

<b>İdeal cevap:</b> İkisi de SP'nin (R13) fiziksel kopyalarıdır; bir anda biri aktiftir. MSP reset'te vektör tablosunun ilk kelimesinden yüklenir; Handler modu (bütün istisna ve kesmeler) her zaman MSP kullanır. PSP, CONTROL.SPSEL = 1 iken Thread modunda kullanılır. Amaç işletim sistemleridir: her görevin kendi stack'i PSP ile gösterilir, bağlam değiştirme PSP'yi değiştirmekle yapılır; kesmeler ve çekirdek tek bir MSP'yi kullandığı için görev stack'lerine kesme payı eklemek gerekmez ve bir görevin stack taşması çekirdeğin stack'ini bozmaz. Bare-metal kodda genellikle sadece MSP kullanılır.

<b>Mülakatçı neyi ölçüyor?</b> İkisinin varlığını bilmekten öte <b>neden</b> var olduklarını (RTOS, izolasyon, stack bütçesi) anlatabilmeni.

---

<b>S2. Bir kesme geldiğinde Cortex-M donanımı neler yapar?</b>

<b>İdeal cevap:</b> (1) O an kullanılan stack'e (MSP veya PSP) R0–R3, R12, LR, PC, xPSR'ı yazar (stacking); FPU bağlamı varsa S0–S15 ve FPSCR için yer ayırır (tembel stacking). Gerekirse 8 byte hizalama için 4 byte boşluk bırakır. (2) Aynı anda vektör tablosundan işleyicinin adresini okur. (3) Handler moduna geçer, IPSR'a istisna numarasını yazar, MSP'yi kullanmaya başlar. (4) LR'ye EXC_RETURN yazar ve işleyiciye atlar. Toplam 12 çevrim. İşleyici `bx lr` ile dönünce donanım EXC_RETURN'ü tanır, çerçeveyi geri yükler. Stacking'deki register'lar AAPCS'te çağrılanın bozabileceği register'lar olduğu için işleyici sıradan bir C fonksiyonu olarak yazılabilir. Tail-chaining ve late arrival'ı eklemek artı puandır.

---

<b>S3. LR'de 0xFFFFFFF9 görürsen ne anlarsın?</b>

<b>İdeal cevap:</b> Bir istisna işleyicisinin içindeyim ve bu bir dönüş adresi değil EXC_RETURN değeridir. Alt bitleri: bit 4 = 1 (FPU çerçevesi yok, kısa 8 kelimelik çerçeve), bit 3 = 1 (Thread moduna dönülecek), bit 2 = 0 (çerçeve MSP'de, dönüşte MSP kullanılacak). Yani istisna, MSP kullanan normal uygulama kodunu (tipik bare-metal) kesmiş. `0xFFFFFFFD` olsaydı PSP (RTOS görevi), `0xFFFFFFE9`/`ED` olsaydı FPU bağlamı da saklanmış, `0xFFFFFFF1` olsaydı başka bir istisna işleyicisi kesilmiş olurdu. Fault analizi için yığılmış PC'yi `*(MSP + 24)` adresinden okurum.

---

<b>S4. Cortex-M'de Thread ve Handler modu, yetkili ve yetkisiz çalışma nedir?</b>

<b>İdeal cevap:</b> Thread modu uygulama kodu, Handler modu istisna işleyicileri içindir. Handler her zaman yetkilidir ve MSP kullanır. Thread modu CONTROL.nPRIV ile yetkili veya yetkisiz olabilir. Yetkisiz kod çoğu özel register'ı değiştiremez, kesmeleri kapatamaz, System Control Space'e (NVIC, SysTick, SCB) erişemez, MPU'nun yasakladığı bölgelere erişemez ve kendi yetkisini yükseltemez; bunun için `SVC` ile bir istisna üretir. İşletim sistemleri bu ayrımla uygulama görevlerini çekirdekten izole eder (FreeRTOS-MPU, Zephyr userspace).

---

<b>S5. PRIMASK, FAULTMASK ve BASEPRI ne işe yarar? Kritik bölge için hangisini kullanırsın?</b>

<b>İdeal cevap:</b> PRIMASK = 1 NMI ve HardFault dışındaki bütün istisnaları engeller (`cpsid i`); FAULTMASK HardFault'u da engeller (sadece NMI geçer, fault işleyicilerinde kullanılır); BASEPRI belirli bir öncelik değerinden daha düşük öncelikli istisnaları engeller. Kısa ve basit kritik bölgeler için PRIMASK'ı saklayıp kapatıp geri yüklerim (iç içe çağrılarda yanlışlıkla kesmeleri açmamak için "aç" değil "geri yükle"). Yüksek öncelikli, zamana duyarlı kesmeler kapanmasın istiyorsam BASEPRI (`BASEPRI_MAX` ile sadece sıkılaştırarak) kullanırım; FreeRTOS'un `configMAX_SYSCALL_INTERRUPT_PRIORITY` yaklaşımı budur. Kritik bölgeyi mümkün olduğunca kısa tutarım: kesme gecikmesi kritik bölge süresi kadar uzar.

---

<b>S6. AAPCS'e göre bir fonksiyonun argümanları ve dönüş değeri nerede? Hangi register'ları korumak zorundasın?</b>

<b>İdeal cevap:</b> İlk dört 32 bitlik argüman R0–R3, sonrakiler stack'te (çağıran yazar, `[sp]`'den başlayarak). 64 bitlik bir argüman çift numaralı register'dan başlayan bir çifte konur (R0:R1 veya R2:R3); gerekirse bir register boş kalır. Dönüş R0'da, 64 bitlik dönüş R0:R1'de; büyük yapılar için çağıran yer ayırıp adresini gizli argüman olarak R0'da verir. Hard-float ABI'de `float`/`double` S/D register'larında. Çağrılan fonksiyon R4–R11'i (ve SP'yi) korumak zorundadır; R0–R3, R12, LR ve bayraklar bozulabilir. Stack genel arayüzlerde 8 byte hizalı olmalıdır.

<b>Mülakatçı neyi ölçüyor?</b> Assembly ile C'yi birleştirebilmeni ve hata ayıklayıcıda register'ları yorumlayabilmeni.

---

<b>S7. Bir fonksiyonun içinde `__set_CONTROL(2)` ile PSP'ye geçersen ne olur?</b>

<b>İdeal cevap:</b> SP aniden PSP'nin gösterdiği bölgeye döner; fonksiyonun MSP üzerindeki stack çerçevesindeki yerel değişkenlere ve kaydedilen dönüş adresine artık SP üzerinden erişilemez. Derleyici yerel bir değişkeni `[sp, #n]`'den okursa yanlış değeri alır; fonksiyon dönerken `pop {..., pc}` yanlış stack'ten dönüş adresi okur ve fault oluşur. `-O2`'de değişkenler register'da kaldığı için hata gizlenebilir. Doğru yol: PSP'yi hazırlayıp CONTROL'ü değiştiren ve hemen yeni bir fonksiyona atlayan `naked` bir assembly fonksiyonu; ya da RTOS'larda olduğu gibi ilk görevi bir istisna dönüşüyle (EXC_RETURN = `0xFFFFFFFD`) başlatmak. CONTROL yazıldıktan sonra `ISB` de unutulmamalı.

---

<b>S8. FPU'yu nasıl açarsın? FPU kullanan kodun kesme gecikmesine etkisi nedir?</b>

<b>İdeal cevap:</b> SCB->CPACR'da CP10 ve CP11 alanlarına tam erişim (`|= 0xF << 20`), ardından `DSB` ve `ISB`; bunu startup'ta, `main` ve herhangi bir C kodundan önce yaparım, çünkü `-mfloat-abi=hard` ile derleyici FPU register'larını beklenmedik yerlerde kullanabilir. Açılmadan FPU komutu UsageFault (NOCP) verir. Kesme gecikmesi: kesilen kod FPU kullanmışsa (CONTROL.FPCA = 1) çerçeve 26 kelimeye çıkar; ama tembel stacking (FPCCR.LSPEN, varsayılan açık) sayesinde FPU register'ları için sadece yer ayrılır, yazma ancak işleyici bir FPU komutu çalıştırırsa yapılır. Bu yüzden FPU kullanmayan işleyiciler için gecikme değişmez; FPU kullanan işleyicilerde ilk FPU komutu saklama maliyetini öder. RTOS'ta bağlam değiştirici EXC_RETURN'ün 4. bitine bakıp FPU register'larını da saklar.

---

<b>S9. Cortex-M'de neden kesme işleyicileri sıradan C fonksiyonu olarak yazılabilir? 8051 veya AVR'dan farkı nedir?</b>

<b>İdeal cevap:</b> Çünkü donanım, AAPCS'te çağrılanın bozabileceği register'ları (R0–R3, R12, LR, PC, xPSR) istisna girişinde otomatik olarak saklar ve dönüşte geri yükler; korunan R4–R11'i ise derleyici normal fonksiyon kuralıyla saklar. Dönüş de normal bir `bx lr` ile yapılır, LR'deki EXC_RETURN sayesinde donanım bunun bir istisna dönüşü olduğunu anlar. Vektör tablosu da fonksiyon adreslerinden oluşur. 8051/AVR gibi mimarilerde işleyicinin özel bir dönüş komutu (`RETI`) kullanması ve register'ları kendisinin saklaması gerekir; bu yüzden derleyiciye `__interrupt` / `ISR()` gibi işaretlerle bildirilir. Cortex-M'de bu sayede kesme işleyicileri C'de yazılır ve vektör tablosu bile C'de bir dizi olarak tanımlanabilir.

---

<b>S10. `SVC` komutu ne işe yarar? SVC işleyicisi çağıranın argümanlarını nasıl okur?</b>

<b>İdeal cevap:</b> `SVC #imm` senkron bir istisna (numara 11) üretir; yetkisiz koddan yetkili koda geçmenin ve işletim sistemi servislerini çağırmanın standart yoludur (sistem çağrısı). İşleyici, EXC_RETURN'ün 2. bitine bakarak çerçevenin MSP'de mi PSP'de mi olduğunu bulur; çerçevenin ilk dört kelimesi çağıranın R0–R3'üdür (argümanlar). SVC numarası komutun kendisindedir: çerçevedeki PC, `svc`'den sonraki komutu gösterir; `*(uint16_t *)(PC - 2) & 0xFF` numarayı verir. Sonuç döndürmek için işleyici çerçevedeki R0'ı değiştirir; dönüşte çağıranın R0'ı olarak geri yüklenir. Bu kısım assembly'de yazılır, çünkü C fonksiyonunun kendi `push`'ları SP'yi değiştirebilir.

---

<b>S11. Thumb ve Thumb-2 nedir? Cortex-M neden ARM (32 bitlik) komut setini çalıştırmaz?</b>

<b>İdeal cevap:</b> Klasik ARM işlemcileri iki komut seti çalıştırırdı: 32 bitlik ARM ve kod yoğunluğu için 16 bitlik Thumb; ikisi arasında `BX` ile geçilirdi (adresin en düşük biti durumu seçer). Thumb-2, 16 bitlik Thumb komutlarına 32 bitlik komutlar ekleyerek ARM setinin yeteneklerini tek bir karışık uzunluklu kümede toplar: hem yoğun hem güçlü. Cortex-M sadece Thumb-2 çalıştırır; iki set arasında geçiş olmadığı için donanım basitleşir ve kod küçülür. Ama adreslerin en düşük biti kuralı kalmıştır: fonksiyon adreslerinin ve vektörlerin bit 0'ı 1 olmalıdır; 0 olursa işlemci ARM durumuna geçmeye çalışır ve UsageFault (INVSTATE) olur.

---

<b>S12. Bir kodun kesme içinde mi yoksa normal bağlamda mı çalıştığını nasıl anlarsın? Neden gerekebilir?</b>

<b>İdeal cevap:</b> IPSR'ı okurum (`mrs r0, ipsr`, CMSIS `__get_IPSR()`): 0 ise Thread modundayım, sıfırdan farklıysa bir istisna işleyicisindeyim ve değer istisnanın numarasıdır (16 ve üstü IRQ: IRQ numarası = IPSR − 16). Gerekli olduğu yerler: RTOS API'lerinin ISR'dan çağrılamayan sürümleri (FreeRTOS'ta `xQueueSend` ile `xQueueSendFromISR` farkı; kütüphane yanlış sürümün çağrıldığını bu kontrolle yakalar), uzun süren veya bloklayan işlemlerin kesmeden yapılmasını engelleyen assert'ler, log fonksiyonlarının kesme içinde tampona yazıp normal bağlamda doğrudan UART'a yazması.

---

## <a name="c11-1116-kaynakça"></a>11.16 Kaynakça

<b>Belgeler</b>

- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 1.3 (blok şeması), 2.1 (programcı modeli: modlar, stack'ler, çekirdek ve özel register'lar), 2.3 (istisna modeli, vektör tablosu, istisna girişi ve dönüşü, EXC_RETURN), 3 (komut seti), 4.4.7 (CCR), 4.6 (FPU: CPACR, FPCCR, FPCAR).
- Arm, <i>Cortex-M4 Devices Generic User Guide</i>, DUI 0553B. Bölüm 2 (işlemci), 4.6 (FPU register'ları, Table 4-51 FPCCR).
- Arm, <i>Armv7-M Architecture Reference Manual</i>, DDI 0403E. Bölüm B1.4 (register'lar), B1.5 (istisna modeli, B1.5.6 istisna girişi, B1.5.8 dönüş), B1.5.7 (stack hizalama).
- Arm, <i>Procedure Call Standard for the Arm Architecture (AAPCS32)</i>, IHI 0042, 2024Q3. Bölüm 6 (temel çağrı kuralı), 6.1.2 (VFP register'ları), 6.5 (argüman aktarımı).
- Arm, <i>Application Note 298: Cortex-M4(F) Lazy Stacking and Context Switching</i>.
- Arm, CMSIS-Core: `cmsis_gcc.h` (`__get_CONTROL`, `__set_PSP`, `__get_IPSR`, `__set_BASEPRI_MAX`...).
- GCC belgeleri: [Extended Asm](https://gcc.gnu.org/onlinedocs/gcc/Extended-Asm.html), [ARM Function Attributes (`naked`)](https://gcc.gnu.org/onlinedocs/gcc/ARM-Function-Attributes.html), [ARM Options (`-mfloat-abi`, `-mfpu`)](https://gcc.gnu.org/onlinedocs/gcc/ARM-Options.html).

<b>Kitaplar ve makaleler</b>

- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı, Newnes, 2014. Bölüm 4 (mimari), 5 (komut seti), 8 (istisnalar, EXC_RETURN), 13 (FPU, lazy stacking), 10 (OS desteği: SVC, PendSV, PSP).
- Trevor Martin, <i>The Designer's Guide to the Cortex-M Processor Family</i>, 2. baskı, Newnes. Bölüm 3–5.
- Interrupt (Memfault), ["A Practical Guide to ARM Cortex-M Exception Handling"](https://interrupt.memfault.com/blog/arm-cortex-m-exceptions-and-nvic) ve ["How to debug a HardFault on an ARM Cortex-M MCU"](https://interrupt.memfault.com/blog/cortex-m-hardfault-debug).
- Interrupt (Memfault), ["Cortex-M Context Switching"](https://interrupt.memfault.com/blog/cortex-m-rtos-context-switching) (PSP, EXC_RETURN, FPU).
- Miro Samek, "Modern Embedded Systems Programming" ders dizisi, bölüm 15–25 (Cortex-M istisna modeli, bağlam değiştirme).

