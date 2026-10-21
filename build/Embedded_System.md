# Embedded System

**ARM Cortex-M4 ve STM32F407 ile Register Seviyesinde Gömülü Yazılım**

## <a name="icindekiler"></a>İçindekiler

- [Önsöz](#c0-önsöz)

**Kısım I — Başlarken**

- [Bölüm 1 — Gömülü Sistemlere Giriş ve Geliştirme Ortamı](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)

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
| | 2. Datasheet ve Reference Manual Okumak | Datasheet, reference manual, errata ve şematikte aradığını bul |
| <b>II — Gömülü Sistemler için C</b> | 3. Veri Tipleri, Sayı Sistemleri ve Bellekte Gösterim | İkilik/onaltılık sistem, `stdint.h`, taşma, endianness |
| | 4. Bit Düzeyinde İşlemler | SET, CLEAR, TOGGLE, CHECK; register alanlarını güvenle değiştir |
| | 5. `volatile`, `const`, `static`, `extern` | Değişkenlerin bellekte nerede yaşadığını ve derleyicinin onlara ne yaptığını gör |
| | 6. İşaretçiler ve Fonksiyon İşaretçileri | Adreslerle çalış, callback ve atlama tabloları yaz |
| | 7. Struct, Union, Bit-field ve Register Haritalama | Padding'i hesapla, kendi `stm32f407xx.h` başlığını yaz |
| | 8. Bellek Yönetimi: Stack, Heap ve Statik Bellek | Stack taşmasını ölç, memory pool yaz |
| | 9. Önişlemci, Makrolar ve Inline Fonksiyonlar | Güvenli makrolar, X-macro, GCC öznitelikleri |
| <b>III — Mimari, Derleme ve Açılış</b> | 10. ARM Cortex-M4 Mimarisi | Register'lar, MSP/PSP, modlar, istisna stack çerçevesi |
| | 11. C Kodundan Makine Koduna: Derleme Süreci | `-E`, `-S`, `-c`, link; ELF'i `objdump` ve `readelf` ile incele |
| | 12. Bellek Haritası, Bus Mimarisi ve Memory-Mapped I/O | Adres uzayı, bus matrisi, bit-banding |
| | 13. Linker Script Yazmak | `.text`, `.data`, `.bss` yerleşimi, VMA/LMA, map dosyası |
| | 14. Startup Kodu, Vektör Tablosu ve Reset Akışı | Reset'ten `main`'e kadar her adımı kendin yaz |
| <b>IV — Temel Çevre Birimleri</b> | 15. RCC: Saat Ağacı ve Çevre Birimi Saatleri | HSE + PLL ile 168 MHz, Flash bekleme durumları |
| | 16. GPIO Sürücüsü | İlk sürücü API'n, buton ve debounce |
| | 17. İstisnalar, Kesmeler ve NVIC | Öncelikler, pending/active, kritik bölge |
| | 18. EXTI: Harici Kesmeler | Kesmeyle buton okuma |
| | 19. SysTick ile Zaman Tabanı | `delay_ms`, `millis`, bloklamayan zamanlama |
| | 20. Zamanlayıcılar (TIM): Sayma ve Periyodik Kesme | PSC/ARR hesabı, periyodik kesme |
| | 21. PWM Üretimi ve Input Capture | LED parlaklığı, servo, frekans ölçümü |
| | 22. ADC ile Analog Okuma | Potansiyometre, dahili sıcaklık sensörü |
| <b>V — Seri Haberleşme</b> | 23. UART: Temeller ve Polling Sürücüsü | Baud rate hesabı, `printf` yönlendirme |
| | 24. UART Kesmeleri ve Ring Buffer | Kesmeli alma, komut satırı arayüzü |
| | 25. SPI | Kart üzerindeki ivmeölçerle konuş |
| | 26. I2C | Olay sırası, MPU6050 sürücüsü, bus kurtarma |
| | 27. CAN-Bus Protokolü | Çerçeve yapısı, arbitrasyon, bit zamanlaması |
| | 28. bxCAN Sürücüsü | Filtreler, posta kutuları, iki düğümlü ağ |
| <b>VI — İleri Konular</b> | 29. DMA | CPU'suz veri taşıma, dairesel tampon, UART+DMA |
| | 30. Fault'lar, Watchdog ve Güvenilir Yazılım | HardFault analizi, IWDG/WWDG |
| | 31. Düşük Güç Modları | Sleep, Stop, Standby; akım ölçümü |
| | 32. RTOS Kavramları ve Bağlam Değiştirme | Kendi mini zamanlayıcını yaz |
| | 33. FreeRTOS Entegrasyonu | Görevler, kuyruklar, mutex'ler |
| | 34. Thread-Safe Sürücü Tasarımı ve Yazılım Mimarisi | Sürücüleri RTOS'a uyarla, katmanlı mimari |
| <b>VII — Profesyonel Geliştirme ve Mülakat</b> | 35. Make, CMake ve GCC Bayrakları | Gerçek bir build sistemi |
| | 36. Kod Kalitesi: MISRA C, Statik Analiz ve Birim Test | Donanımsız test, statik analiz |
| | 37. GDB ve OpenOCD ile Hata Ayıklama | Breakpoint, watchpoint, register inceleme |
| | 38. Mülakata Hazırlık: Soru Bankası ve Canlı Kodlama | Bütün konuların tekrarı ve canlı kodlama kalıpları |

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
| <b>Canlı kodlama (whiteboard)</b> | Tahtada veya paylaşılan bir editörde 15–30 dakikalık kod yazma: ring buffer, bit sayma, sürücü fonksiyonu, durum makinesi | Her bölümdeki "(Canlı kodlama)" etiketli sorular, lab soruları, Bölüm 38 |
| <b>Sistem tasarımı</b> | "Bir veri kaydedici / motor kontrol kartı yazılımı tasarla": katmanlar, görevler, kesmeler, bellek bütçesi | Bölüm 34 ve 38 |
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
| 1. hafta | Bölüm 3–9: gömülü C. Bütün mülakat sorularını kâğıtta çöz. |
| 2. hafta | Bölüm 10, 13, 14, 17: mimari, linker, açılış ve kesmeler. "Reset'ten `main`'e" sorusunu ezbere değil anlayarak anlatabil. |
| 3. hafta | Bölüm 16, 20, 23–26: GPIO, zamanlayıcı, UART (ring buffer!), SPI, I2C. Hesap sorularını tekrar et. |
| 4. hafta | Bölüm 29–33 ve 38: DMA, fault, RTOS ve soru bankası. Canlı kodlama kalıplarını süre tutarak yaz. |

### <a name="c0-konulara-göre-mülakat-yol-haritası"></a>Konulara göre mülakat yol haritası

Sık sorulan konuların kitaptaki yeri:

| Mülakat konusu | Bölümler |
|---|---|
| Bit işlemleri, maskeler, bit bulmacaları | 4, 38 |
| `volatile`, `const`, `static`, `extern` | 5 |
| İşaretçiler, fonksiyon işaretçileri, `memcpy`/`memmove` | 6 |
| `sizeof`, padding, struct ve union soruları | 7 |
| Stack/heap, bellek sızıntısı, `malloc` gömülüde | 8 |
| Makro tuzakları | 9 |
| Reset'ten `main`'e kadar neler olur? | 13, 14 |
| Kesmeler, öncelikler, ISR kuralları, kritik bölge | 17, 18 |
| Zamanlayıcı ve baud rate hesapları | 20, 21, 23 |
| Ring buffer (canlı kodlama klasiği) | 24 |
| SPI / I2C / UART / CAN karşılaştırmaları | 23–28 |
| DMA, HardFault, watchdog | 29, 30 |
| RTOS: mutex/semafor, öncelik tersine dönmesi, bağlam değiştirme | 32–34 |
| Debug ve test yaklaşımı | 36, 37 |

---

## <a name="c0-gerekenler"></a>Gerekenler

| Donanım | Neden? |
|---|---|
| <b>STM32F4DISCOVERY</b> (STM32F407G-DISC1) | Kitabın kartı. Üzerinde programlayıcı/debugger (ST-LINK) olduğu için ayrıca bir şey gerekmez. |
| USB Type-A – Mini-B kablo | Karta güç vermek ve ST-LINK ile programlamak için |
| USB-TTL seri dönüştürücü (<b>3.3 V</b>) | UART bölümleri (Bölüm 23–24) ve sonrasında `printf` çıktısı için |
| Lojik analizör (8 kanal, 24 MHz; ucuz klonlar yeterli) | UART, SPI, I2C, CAN ve PWM sinyallerini görmek için |
| Breadboard, jumper kablolar, LED'ler, 330 Ω–10 kΩ dirençler, buton, 10 kΩ potansiyometre | GPIO, EXTI ve ADC deneyleri |
| MPU6050 modülü (GY-521) | I2C bölümü (Bölüm 26) |
| 2 adet CAN alıcı-verici modülü (SN65HVD230, 3.3 V) | İki düğümlü CAN ağı (Bölüm 28) |
| SG90 servo motor | PWM bölümü (Bölüm 21) |

| Yazılım | Not |
|---|---|
| <b>Arm GNU Toolchain</b> (14.2.Rel1) | `arm-none-eabi-gcc`, `gdb`, `objdump`, `size`... Kurulum: [1.6](#c1-16-geliştirme-ortamını-kurmak) |
| <b>OpenOCD</b> (0.12.0) | Karta program yüklemek ve GDB ile bağlanmak için |
| <b>GNU Make</b>, ileride <b>CMake</b> ve <b>Ninja</b> | Derleme |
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

Belgelerin nasıl okunacağı [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'de ilk kez, Bölüm 2'de ayrıntılı olarak anlatılır.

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
> "Gerçek zamanlı" demek "çok hızlı" demek değildir. 1 saniyede bir ölçüm yapıp bunu hiç geciktirmeyen bir sistem gerçek zamanlıdır; ortalaması 1 µs olan ama ara sıra 100 ms takılan bir sistem değildir. Bu kavram Bölüm 32'de RTOS ile birlikte tekrar ele alınacak.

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

Bu kitap bare-metal ile başlar, Bölüm 32–34'te RTOS'a geçer. İkisinin temeli aynıdır: register'ları, kesmeleri ve belleği anlamak.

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
> Aynı reference manual (`RM0090`) STM32F405/415/407/417/427/437/429/439 yongalarının hepsini anlatır. Bir çevre biriminin senin yongada olup olmadığını <b>datasheet</b> söyler. Örneğin `RM0090` Ethernet'i anlatır ama STM32F405'te Ethernet yoktur. Bu yüzden ikisini birlikte okursun; ayrıntısı Bölüm 2'de.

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
| 3 eksenli ivmeölçer | SPI1 (PA5, PA6, PA7), CS = PE3 | Bölüm 25'te |
| Ses DAC'ı | I2C1 (PB6, PB9) + I2S3 | Bölüm 26'da kimliğini okuyacağız |
| X2 kristali | PH0, PH1 | 8 MHz HSE saat kaynağı (Bölüm 15) |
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

Bu kitabın en önemli alışkanlığı şudur: <b>Her sayının belgede bir kaynağı vardır.</b> Kodu yazmadan önce adresleri reference manual'dan bulalım. Burada sadece yolu göreceksin; nasıl aranacağını Bölüm 2 adım adım anlatıyor.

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

Bölümün kodu: [`code/01_introduction/blink/`](../code/01_introduction/blink/). Dört dosyadan oluşur:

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

- `#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830u)`: "`RCC_AHB1ENR` dediğim yer, `0x40023830` adresindeki 32 bitlik değerdir." Bu satırdan sonra register'ı bir değişken gibi okuyup yazabilirsin. Neden böyle yazıldığı Bölüm 6 (işaretçiler) ve Bölüm 5'te (`volatile`) açıklanıyor.
- `|= (1u << 3)`: "Bit 3'ü 1 yap, diğer bitlere dokunma." `1u << 3` sayısı `0b1000`'dir.
- `&= ~(3u << 24)`: "Bit 25 ve 24'ü 0 yap, diğerlerine dokunma." İki adımlı bu temizle-yaz kalıbının adı <b>read-modify-write</b>'tır.
- `^= (1u << 12)`: "Bit 12'yi tersle." 1 ise 0, 0 ise 1 olur.
- `delay()`: İşlemciyi boş bir döngüde döndürerek bekletir. Kaba bir yöntemdir; doğrusunu Bölüm 19'da SysTick ile yapacağız.

Bit işlemleri Bölüm 4'ün konusu. Şimdilik "belgede bit 3 diyorsa koddaki `1u << 3` ona karşılık gelir" demen yeterli.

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
> Bu en küçük startup kodu, global değişkenlerin ilk değerlerini RAM'e kopyalamaz ve sıfırlanması gerekenleri sıfırlamaz (`.data` ve `.bss`). Bu yüzden bu bölümdeki programlarda <b>global değişken kullanma</b>; sadece fonksiyon içindeki (yerel) değişkenleri ve `const` dizileri kullan. Eksiksiz startup kodu Bölüm 13 ve 14'te yazılacak.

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
3. Yonganın kimliğini okur (`device id = 0x10076413`: STM32F40x/41x ailesi) ve programı Flash'a yazar.
4. Yazılanı geri okuyup karşılaştırır (`Verified OK`) ve yongayı resetler.

Reset'ten sonra <b>yeşil LED yanıp sönmeye başlar.</b>

> [!NOTE]
> LED yaklaşık 0,25 saniyede bir durum değiştirir. Hesap kabaca şöyle: reset sonrası işlemci 16 MHz HSI saatiyle çalışır; `delay` döngüsünün her turu yaklaşık 8 saat çevrimi sürer; 500 000 × 8 / 16 000 000 ≈ 0,25 s. Bu sadece bir tahmindir: optimizasyon seviyesini değiştirirsen süre de değişir. Kesin zamanlama Bölüm 19'un konusu.

### <a name="c1-adım-3--binarynin-içine-bakmak"></a>Adım 3 — Binary'nin içine bakmak

Karta yazılan `blink.bin` dosyasının ilk 16 byte'ına bakalım:

![blink.bin'in ilk 16 byte'ı: vektör tablosundaki SP ve Reset_Handler adresleri](../images/intro/04_vector_table.png)

```bash
xxd -l 16 blink.bin
arm-none-eabi-nm -n blink.elf
```

- İlk 4 byte `00 00 02 20`. Cortex-M <b>little-endian</b>'dır: en düşük anlamlı byte önce gelir. Ters çevirince `0x2002 0000` = `_estack`. İşlemci açılınca stack işaretçisine (SP) bu değeri yükler.
- Sonraki 4 byte `79 00 00 08` → `0x0800 0079`. `nm` çıktısında `Reset_Handler` `0x0800 0078`'de. Aradaki 1 fark bir hata değildir: adresin en düşük biti, fonksiyonun <b>Thumb</b> komut setinde olduğunu işlemciye söyler. Cortex-M sadece Thumb çalıştırdığı için bu bit her zaman 1 olmalıdır (Bölüm 10 ve 14).

### <a name="c1-cden-makine-koduna"></a>C'den makine koduna

`main`'in ilk satırı olan `RCC_AHB1ENR |= (1u << 3);` işlemcide hangi komutlara dönüştü?

![objdump çıktısı: RCC_AHB1ENR |= (1 << 3) satırının oku-değiştir-yaz komutları](../images/intro/05_objdump_main.png)

```bash
arm-none-eabi-objdump -d blink.elf | grep -A7 '<main>:'
```

Tek satırlık C kodu üç adımlı bir işlemdir: register'ı <b>oku</b> (`ldr`), bit 3'ü <b>değiştir</b> (`orr #8`), sonucu geri <b>yaz</b> (`str`). Bu read-modify-write dizisinin arasına bir kesme girerse ne olacağı, Bölüm 4 ve 17'de önemli bir mülakat konusu olarak karşına çıkacak.

---

## <a name="c1-19-bu-programda-neler-var"></a>1.9 Bu Programda Neler Var?

40 satırlık bu program, kitabın neredeyse bütün temel konularına dokunuyor. Hangi satırın hangi bölümde ayrıntılandığı:

| Programdaki yer | Konu | Bölüm |
|---|---|---|
| Adresleri ve bit numaralarını bulmak | Datasheet ve reference manual okumak | 2 |
| `uint32_t`, `0x40023830u` | Veri tipleri, onaltılık sayılar | 3 |
| <code>&#124;=</code>, `&= ~`, `^=`, `<<` | Bit işlemleri | 4 |
| `volatile` | Derleyici optimizasyonu ve donanım register'ları | 5 |
| `*(volatile uint32_t *)0x...` | İşaretçiyle adrese erişim | 6 |
| `#define` | Önişlemci ve makrolar | 9 |
| `-mthumb`, Thumb biti, `ldr`/`orr`/`str` | Cortex-M4 mimarisi ve komut seti | 10 |
| `make`, `-c`, `objcopy`, `size`, `nm`, `objdump` | Derleme süreci | 11 |
| `0x0800 0000`, `0x2000 0000`, `0x4002 xxxx` | Bellek haritası ve bus'lar | 12 |
| `linker.ld` | Linker script | 13 |
| `startup.c`, vektör tablosu | Açılış kodu | 14 |
| `RCC_AHB1ENR`, 16 MHz HSI | Saat ağacı | 15 |
| `GPIOD_MODER`, `GPIOD_ODR` | GPIO | 16 |
| `delay()` | SysTick ve zamanlayıcılar | 19, 20 |
| `make flash`, OpenOCD | Hata ayıklama altyapısı | 37 |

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
| Global bir değişkenin değeri saçma | En küçük startup `.data`'yı kopyalamıyor, `.bss`'i sıfırlamıyor | Bu bölümde global değişken kullanma; Bölüm 14'teki startup'a geç |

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

<b>Sık yapılan hata:</b> M7'nin önbelleğinin getirdiği DMA tutarlılık sorununu (Bölüm 29) bilmemek. Bunu eklemek seni öne çıkarır.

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
- `1 << 31` gibi işaretli kaydırma (tanımsız davranış; `1u` kullan, Bölüm 4).

<b>Ek puan:</b> "ODR yerine BSRR kullanırsam yazma atomik olur, kesme araya girse bile başka pinleri bozmam" demek (Bölüm 16).

---

<b>S8. Kart açıldığında ilk çalışan kod nedir?</b>

<b>İdeal cevap (kısa):</b> Cortex-M reset'ten çıkınca vektör tablosunun ilk kelimesini MSP'ye, ikinci kelimesini PC'ye yükler; yani ilk çalışan kod <b>reset handler</b>'dır, `main` değil. Reset handler `.data`'yı Flash'tan RAM'e kopyalar, `.bss`'i sıfırlar, saat gibi sistem ayarlarını yapar (`SystemInit`), C kütüphanesini başlatır ve `main`'i çağırır. (STM32'de vektör tablosunun hangi bellekte aranacağını BOOT0/BOOT1 pinleri belirler.) Uzun cevap Bölüm 14'te.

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
- [Interrupt (Memfault) blogu](https://interrupt.memfault.com/): "Zero to main()" yazı dizisi (Bölüm 14 ile birlikte okunmalı)
- [Arm Developer: Cortex-M karşılaştırma tablosu](https://developer.arm.com/Processors)

