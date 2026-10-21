# Embedded System

**ARM Cortex-M4 ve STM32F407 ile Register Seviyesinde Gömülü Yazılım**

## <a name="icindekiler"></a>İçindekiler

- [Önsöz](#c0-önsöz)

**Kısım I — Başlarken**

- [Bölüm 1 — Gömülü Sistemlere Giriş ve Geliştirme Ortamı](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)
- [Bölüm 2 — Datasheet ve Reference Manual Okumak](#c2-bölüm-2--datasheet-ve-reference-manual-okumak)

**Kısım II — Gömülü Sistemler için C**

- [Bölüm 3 — Veri Tipleri, Sayı Sistemleri ve Bellekte Gösterim](#c3-bölüm-3--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)
- [Bölüm 4 — Bit Düzeyinde İşlemler](#c4-bölüm-4--bit-düzeyinde-i̇şlemler)
- [Bölüm 5 — `volatile`, `const`, `static`, `extern`: Anahtar Kelimeler ve Bellek](#c5-bölüm-5--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)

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
| | [2. Datasheet ve Reference Manual Okumak](#c2-bölüm-2--datasheet-ve-reference-manual-okumak) | Datasheet, reference manual, errata ve şematikte aradığını bul |
| <b>II — Gömülü Sistemler için C</b> | [3. Veri Tipleri, Sayı Sistemleri ve Bellekte Gösterim](#c3-bölüm-3--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim) | İkilik/onaltılık sistem, `stdint.h`, taşma, endianness |
| | [4. Bit Düzeyinde İşlemler](#c4-bölüm-4--bit-düzeyinde-i̇şlemler) | SET, CLEAR, TOGGLE, CHECK; register alanlarını güvenle değiştir |
| | [5. `volatile`, `const`, `static`, `extern`](#c5-bölüm-5--volatile-const-static-extern-anahtar-kelimeler-ve-bellek) | Değişkenlerin bellekte nerede yaşadığını ve derleyicinin onlara ne yaptığını gör |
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
| 1. hafta | [Bölüm 3](#c3-bölüm-3--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)–9: gömülü C. Bütün mülakat sorularını kâğıtta çöz. |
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

Belgelerin nasıl okunacağı [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'de ilk kez, [Bölüm 2](#c2-bölüm-2--datasheet-ve-reference-manual-okumak)'de ayrıntılı olarak anlatılır.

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
> Aynı reference manual (`RM0090`) STM32F405/415/407/417/427/437/429/439 yongalarının hepsini anlatır. Bir çevre biriminin senin yongada olup olmadığını <b>datasheet</b> söyler. Örneğin `RM0090` Ethernet'i anlatır ama STM32F405'te Ethernet yoktur. Bu yüzden ikisini birlikte okursun; ayrıntısı [Bölüm 2](#c2-bölüm-2--datasheet-ve-reference-manual-okumak)'de.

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

Bu kitabın en önemli alışkanlığı şudur: <b>Her sayının belgede bir kaynağı vardır.</b> Kodu yazmadan önce adresleri reference manual'dan bulalım. Burada sadece yolu göreceksin; nasıl aranacağını [Bölüm 2](#c2-bölüm-2--datasheet-ve-reference-manual-okumak) adım adım anlatıyor.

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

- `#define RCC_AHB1ENR (*(volatile uint32_t *)0x40023830u)`: "`RCC_AHB1ENR` dediğim yer, `0x40023830` adresindeki 32 bitlik değerdir." Bu satırdan sonra register'ı bir değişken gibi okuyup yazabilirsin. Neden böyle yazıldığı Bölüm 6 (işaretçiler) ve [Bölüm 5](#c5-bölüm-5--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)'te (`volatile`) açıklanıyor.
- `|= (1u << 3)`: "Bit 3'ü 1 yap, diğer bitlere dokunma." `1u << 3` sayısı `0b1000`'dir.
- `&= ~(3u << 24)`: "Bit 25 ve 24'ü 0 yap, diğerlerine dokunma." İki adımlı bu temizle-yaz kalıbının adı <b>read-modify-write</b>'tır.
- `^= (1u << 12)`: "Bit 12'yi tersle." 1 ise 0, 0 ise 1 olur.
- `delay()`: İşlemciyi boş bir döngüde döndürerek bekletir. Kaba bir yöntemdir; doğrusunu Bölüm 19'da SysTick ile yapacağız.

Bit işlemleri [Bölüm 4](#c4-bölüm-4--bit-düzeyinde-i̇şlemler)'ün konusu. Şimdilik "belgede bit 3 diyorsa koddaki `1u << 3` ona karşılık gelir" demen yeterli.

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
3. Yonganın kimliğini okur (`device id = 0x101F6413`: STM32F40x/41x ailesi; ayrıntısı [Bölüm 2](#c2-bölüm-2--datasheet-ve-reference-manual-okumak)'de) ve programı Flash'a yazar.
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

Tek satırlık C kodu üç adımlı bir işlemdir: register'ı <b>oku</b> (`ldr`), bit 3'ü <b>değiştir</b> (`orr #8`), sonucu geri <b>yaz</b> (`str`). Bu read-modify-write dizisinin arasına bir kesme girerse ne olacağı, [Bölüm 4](#c4-bölüm-4--bit-düzeyinde-i̇şlemler) ve 17'de önemli bir mülakat konusu olarak karşına çıkacak.

---

## <a name="c1-19-bu-programda-neler-var"></a>1.9 Bu Programda Neler Var?

40 satırlık bu program, kitabın neredeyse bütün temel konularına dokunuyor. Hangi satırın hangi bölümde ayrıntılandığı:

| Programdaki yer | Konu | Bölüm |
|---|---|---|
| Adresleri ve bit numaralarını bulmak | Datasheet ve reference manual okumak | [2](#c2-bölüm-2--datasheet-ve-reference-manual-okumak) |
| `uint32_t`, `0x40023830u` | Veri tipleri, onaltılık sayılar | [3](#c3-bölüm-3--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim) |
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
- `1 << 31` gibi işaretli kaydırma (tanımsız davranış; `1u` kullan, [Bölüm 4](#c4-bölüm-4--bit-düzeyinde-i̇şlemler)).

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


<div class="page-break"></div>

# <a name="c2-bölüm-2--datasheet-ve-reference-manual-okumak"></a>Bölüm 2 — Datasheet ve Reference Manual Okumak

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

## <a name="c2-21-belge-ailesi-hangi-soru-hangi-belgede"></a>2.1 Belge Ailesi: Hangi Soru Hangi Belgede?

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

## <a name="c2-22-datasheetin-anatomisi"></a>2.2 Datasheet'in Anatomisi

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

### <a name="c2-kapak-sayfası"></a>Kapak sayfası

Datasheet'in ilk sayfası yonganın özgeçmişidir. Bir yongayı seçmeden önce ilk okunacak yer burasıdır:

![DS8626 kapak sayfası: Features listesinde 168 MHz, 1 MB Flash ve 192+4 KB SRAM vurgulu](../images/datasheet/ds_features.png)

<sub>Kaynak: DS8626 Rev 12, s. 1</sub>

İşaretli satırlar [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'de kullandığımız temel bilgileri doğrular: en yüksek saat 168 MHz, 1 MB Flash ve 192 + 4 KB SRAM (192 KB'ın 64 KB'ı CCM, ayrıca 4 KB yedek SRAM). Sayfanın sağında üretilen paketler, aşağısında sayılarıyla çevre birimleri listelenir.

### <a name="c2-blok-şeması"></a>Blok şeması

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

### <a name="c2-pin-çıkışı"></a>Pin çıkışı

Pin çıkışı (pinout), yonganın hangi fiziksel bacağının hangi işlevi taşıdığını gösterir:

![DS8626 Figure 13 LQFP100 pin çıkışı: pin 59 PD12 ve pin 23 PA0 işaretli](../images/datasheet/ds_pinout.png)

<sub>Kaynak: DS8626 Rev 12, Figure 13 "STM32F40xxx LQFP100 pinout", s. 44</sub>

① PD12 yonganın <b>59.</b> bacağı, ② PA0 ise <b>23.</b> bacağıdır. "Pin numarası" (fiziksel bacak, 1–100) ile "port pini" (PD12: D portunun 12. biti) farklı şeylerdir. Kodda her zaman port pinini kullanırsın; pin numarası PCB tasarımında ve şematikte işine yarar. Aynı yonganın 64 pinli paketinde (LQFP64) PD12 hiç yoktur; bu yüzden datasheet her paket için ayrı bir sütun tutar.

### <a name="c2-pin-tanım-tablosu"></a>Pin tanım tablosu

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

PA2'nin alternate function'ları arasında <b>USART2_TX</b> var. Ama hangi "AF numarası" ile seçildiğini bu tablo söylemez; onun için alternate function tablosuna geçeriz. Aynı sayfadaki PA0 satırında pin adının `PA0/WKUP (PA0)` olarak yazıldığına dikkat et: parantez içindeki ad reset sonrası işlevdir; WKUP ise ek işlev (Standby'dan uyandırma pini, Bölüm 31).

### <a name="c2-alternate-function-tablosu"></a>Alternate function tablosu

Bir pin aynı anda tek bir işlev taşıyabilir. Pinin hangi çevre birimine bağlanacağını `GPIOx_AFRL`/`GPIOx_AFRH` register'larına yazdığın 4 bitlik <b>AF numarası</b> (AF0–AF15) seçer. Numaraların anlamı datasheet'teki "Alternate function mapping" tablosundadır:

![DS8626 Table 9 alternate function tablosu: AF7 sütunu ve PA2 satırı işaretli, USART2_TX ve USART2_RX vurgulu](../images/datasheet/ds_af_table.png)

<sub>Kaynak: DS8626 Rev 12, Table 9 "Alternate function mapping", s. 64 (yatay sayfa; AF0–AF9 sütunları)</sub>

- ① <b>AF7</b> sütunu USART1/2/3'e ayrılmıştır.
- ② PA2 satırı AF7 sütunuyla <b>USART2_TX</b>'te kesişir; bir alt satırda PA3 → USART2_RX.

Yani PA2'yi USART2'nin TX pini yapmak için: `MODER2 = 10` (alternate function) ve `AFRL2 = 7`. Aynı tablodan PA5 → AF5 → SPI1_SCK (kart üzerindeki ivmeölçerin saati, Bölüm 25) ve PB6 → AF4 → I2C1_SCL (Bölüm 26) gibi eşleşmeleri de bulacaksın.

> [!TIP]
> Alternate function tablosu ilk bakışta korkutucudur: 16 sütun, 140 satır. Okumanın kısa yolu: <b>önce sütunu bul</b> (hangi çevre birimi?), sonra o sütunda aşağı inerek çevre biriminin sinyalini taşıyan pinleri listele. Böylece "USART2_TX hangi pinlere çıkabilir?" sorusunun cevabını (PA2, PD5) tek sütundan okursun.

---

## <a name="c2-23-elektriksel-karakteristikler"></a>2.3 Elektriksel Karakteristikler

Yazılımcılar bu bölümü çoğu zaman atlar, ama mülakatlarda ve sahada en pahalı hatalar buradan çıkar: 5 V'luk bir sensörü yanlış pine bağlamak, bir pinden fazla akım çekmek, saati sınırın üstüne çıkarmak.

Datasheet'teki değerler üç gruptadır:

| Grup | Anlamı | Aşılırsa |
|---|---|---|
| <b>Absolute maximum ratings</b> (mutlak maksimum) | Yonganın <b>hasar görmeden</b> dayanabileceği sınırlar | Kalıcı hasar. Bu değerlerde <b>çalışma garanti edilmez</b>, sadece hayatta kalma garanti edilir. |
| <b>Operating conditions</b> (çalışma koşulları) | Yonganın belgelendiği gibi <b>çalıştığı</b> aralık | Tanımsız davranış: bazen çalışır, bazen çalışmaz |
| <b>Characteristics</b> (min/typ/max) | Belirtilen çalışma koşullarında ölçülen değerler | — |

### <a name="c2-mutlak-maksimum-değerler"></a>Mutlak maksimum değerler

![DS8626 Table 11 gerilim karakteristikleri: 5 V toleranslı pinde VDD+4, diğer pinlerde 4,0 V sınırı işaretli](../images/datasheet/ds_abs_max.png)

<sub>Kaynak: DS8626 Rev 12, Bölüm 6.2, Table 11 "Voltage characteristics", s. 80</sub>

- ① FT (5 V toleranslı) bir pine en çok <b>V<sub>DD</sub> + 4 V</b> uygulanabilir. Kartımızda V<sub>DD</sub> ≈ 3 V olduğu için bu yaklaşık 7 V eder; 5 V'luk bir lojik sinyal güvenle bağlanabilir.
- ② FT olmayan pinlere (TTa gibi) en çok <b>4,0 V</b> uygulanabilir. 5 V bağlarsan pin hasar görebilir.

![DS8626 Table 12 akım karakteristikleri: toplam VDD akımı 240 mA ve pin başına 25 mA işaretli](../images/datasheet/ds_current.png)

<sub>Kaynak: DS8626 Rev 12, Table 12 "Current characteristics", s. 81</sub>

- ① Bütün V<sub>DD</sub> pinlerinden çekilebilecek toplam akım <b>240 mA</b>. Yonganın kendi tüketimi de buna dahildir.
- ② Tek bir pinin verebileceği (source) veya çekebileceği (sink) akım <b>25 mA</b>. Bu bir "hasar sınırı"dır, çalışma değeri değil.

### <a name="c2-çalışma-koşulları"></a>Çalışma koşulları

![DS8626 Table 14 genel çalışma koşulları: AHB 168 MHz, APB1 42 MHz, APB2 84 MHz ve VDD 1,8–3,6 V işaretli](../images/datasheet/ds_operating.png)

<sub>Kaynak: DS8626 Rev 12, Bölüm 6.3.1, Table 14 "General operating conditions", s. 81</sub>

- ① AHB saati (HCLK) en çok <b>168 MHz</b>, ama sadece `PWR_CR` register'ındaki VOS biti 1 iken; 0 iken sınır 144 MHz. 168 MHz'e çıkmak için saatten önce gerilim ölçeğini ayarlamak gerekir (Bölüm 15).
- ② APB1 en çok <b>42 MHz</b>, ③ APB2 en çok <b>84 MHz</b>. 168 MHz'lik sistem saatini APB1'e 4'e, APB2'ye 2'ye bölerek vermek zorundasın.
- ④ Besleme gerilimi V<sub>DD</sub> <b>1,8 – 3,6 V</b>.

### <a name="c2-io-karakteristikleri"></a>I/O karakteristikleri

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

### <a name="c2-5-v-toleransı-ft-ve-tta"></a>5 V toleransı: FT ve TTa

Her pin 5 V'a dayanmaz. Pin tablosundaki "I/O structure" sütununa bak:

![DS8626 Table 7: PA4 ve PA5 satırları; I/O yapısı TTa işaretli](../images/datasheet/ds_pin_pa4_tta.png)

<sub>Kaynak: DS8626 Rev 12, Table 7 "STM32F40xxx pin and ball definitions", s. 52</sub>

PA4 ve PA5 <b>TTa</b>'dır: DAC çıkışlarına ve ADC'ye doğrudan bağlı oldukları için 5 V toleransları yoktur. 5 V çıkış veren bir sensörü bu pinlere bağlarsan mutlak maksimum değeri (4,0 V) aşarsın. Ayrıca FT pinler de <b>analog modda</b> 5 V toleranslı değildir (Table 7'nin 5 numaralı notu).

---

## <a name="c2-24-reference-manualın-anatomisi"></a>2.4 Reference Manual'ın Anatomisi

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

### <a name="c2-i̇şlevsel-tanımdaki-şekiller"></a>İşlevsel tanımdaki şekiller

Functional description bölümünün şekilleri, register'ların donanımda neye karşılık geldiğini gösterir:

![RM0090 Figure 25: 5 V toleranslı bir GPIO pininin iç yapısı](../images/datasheet/rm_gpio_structure.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.3, Figure 25 "Basic structure of a 5 V-tolerant I/O port bit", s. 270</sub>

Şekli sağdan sola, pinden içeriye doğru oku:

- <b>I/O pin</b>: Yonganın bacağı. Yanındaki iki <b>koruma diyotu</b> pini V<sub>DD_FT</sub> ve V<sub>SS</sub>'e karşı korur.
- <b>Pull up / Pull down</b>: Açılıp kapatılabilen (on/off) iç dirençler; `GPIOx_PUPDR` ile seçilir.
- <b>Input driver</b>: <b>TTL Schmitt trigger</b> pindeki gerilimi 0/1'e çevirir; sonuç <b>Input data register</b>'a (`GPIOx_IDR`) ve alternate function girişine gider.
- <b>Output driver</b>: <b>P-MOS</b> pini V<sub>DD</sub>'ye, <b>N-MOS</b> V<sub>SS</sub>'e çeker. İkisi birlikte çalışırsa <b>push-pull</b>, sadece N-MOS çalışırsa <b>open-drain</b> çıkış elde edilir (`GPIOx_OTYPER`).
- <b>Output data register</b> (`GPIOx_ODR`) çıkış değerini tutar; <b>Bit set/reset registers</b> (`GPIOx_BSRR`) ODR'nin bitlerini tek tek kurar veya temizler.

Bu şekli bir kez anladığında `MODER`, `OTYPER`, `PUPDR`, `IDR`, `ODR`, `BSRR` register'larının her birinin hangi anahtarı kontrol ettiğini görürsün. Ayrıntısı Bölüm 16'da.

### <a name="c2-aynı-belgede-iki-rcc-bölümü"></a>Aynı belgede iki RCC bölümü

Reference manual birden fazla yonga ailesini anlattığı için bazen aynı çevre biriminin <b>iki ayrı bölümü</b> olur. RM0090'da RCC için iki bölüm var. Bir PDF okuyucuda `RCC_APB1ENR` diye aradığında ilk bulduğun yanlış olabilir:

![pdfgrep ile RM0090'da RCC_APB1ENR araması: sayfa 184 (Bölüm 6) ve sayfa 246 (Bölüm 7)](../images/datasheet/01_pdfgrep.png)

```bash
pdfgrep -n "RCC APB1 peripheral clock enable register" RM0090.pdf
```

![RM0090: Bölüm 6 ve Bölüm 7 sayfa başlıkları ve Bölüm 7.3.13 RCC_APB1ENR register'ı; USART2EN biti işaretli](../images/datasheet/rm_two_rcc.png)

<sub>Kaynak: RM0090 Rev 22, s. 184 (Bölüm 6.3.13) ve s. 246 (Bölüm 7.3.13)</sub>

- ① Sayfa başlığı: "Reset and clock control for <b>STM32F42xxx and STM32F43xxx</b>". Bu bölüm bizim yongamız için <b>değil</b>.
- ② Sayfa başlığı: "Reset and clock control for <b>STM32F405xx/07xx and STM32F415xx/17xx</b>". Bizim bölümümüz bu.
- ③ `USART2EN` iki bölümde de bit 17'de, ama iki register birebir aynı değil: F42x/43x'te bit 30–31'de UART7/UART8 saatleri varken F405/407'de bu bitler ayrılmıştır (reserved).

> [!WARNING]
> Bir register'a bakarken her zaman <b>sayfa başlığını</b> kontrol et. Reference manual'larda bölüm başlıkları, register tablolarının altındaki notlar ve "(only on STM32F42xxx)" gibi ifadeler hangi yongaya ait olduğunu söyler.

---

## <a name="c2-25-register-açıklamasını-okumak"></a>2.5 Register Açıklamasını Okumak

Her register açıklaması aynı parçalardan oluşur. [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'de `RCC_AHB1ENR` ve `GPIOx_MODER` üzerinde kısaca gördük; şimdi parçaları tek tek adlandıralım:

| Parça | Örnek | Anlamı |
|---|---|---|
| Başlık | "8.4.7 GPIO port bit set/reset register (GPIOx_BSRR) (x = A..I/J/K)" | Register'ın adı ve hangi portlarda bulunduğu |
| Address offset | `0x18` | Çevre biriminin taban adresine eklenecek değer |
| Reset value | `0x0000 0000` | Reset sonrası değer. Bazı register'larda porta göre farklıdır (`GPIOA_MODER` = `0xA800 0000`). |
| Erişim notu | "word, half-word or byte access" | Hangi genişlikte okunup yazılabileceği. Bazı register'lar sadece 32 bit erişim kabul eder. |
| Bit diyagramı | 31…0 kutuları | Her alanın adı ve konumu, altında erişim tipi (`rw`, `w`, `rc_w1`...) |
| Bit açıklamaları | "Bits 31:16 BRy: Port x reset bit y" | Her alanın değerlerinin anlamı |

### <a name="c2-erişim-tipleri-uygulamada"></a>Erişim tipleri uygulamada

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

`TC`, `RXNE`, `LBD`, `CTS` bayrakları donanım tarafından kurulur, yazılım tarafından <b>0 yazılarak</b> temizlenir; 1 yazmanın etkisi yoktur. `TXE`, `IDLE`, `ORE`... ise `r`'dir: yazılımla doğrudan temizlenemez, belirli bir okuma sırasıyla temizlenir (Bölüm 23). Sadece TC'yi temizlemek için:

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

`|=` önce register'ı okur; okunan değerde 1 olan bütün bitler (başka hatların bekleyen kesmeleri) geri yazılırken yine 1 olarak yazılır ve <b>hepsi temizlenir</b>. Başka hatlardan gelen kesmeler kaybolur. Bu, gömülü yazılım mülakatlarının klasik sorularından biridir ([2.17](#c2-217-mülakat-soruları-ve-cevapları)).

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

## <a name="c2-26-register-haritası-ve-adres-hesabı"></a>2.6 Register Haritası ve Adres Hesabı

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

## <a name="c2-27-uygulamalı-örnek-usart2yi-pa2pa3e-bağlamak"></a>2.7 Uygulamalı Örnek: USART2'yi PA2/PA3'e Bağlamak

Şimdi bütün belgeleri bir arada kullanalım. Görev: <b>Kartı bilgisayara seri porttan bağlamak için USART2'yi PA2 (TX) ve PA3 (RX) pinlerinde hazırla.</b> Bu, Bölüm 23'te yazacağımız UART sürücüsünün ilk adımı olacak.

### <a name="c2-adım-1--kart-hangi-pinler-nereye-bağlanacak"></a>Adım 1 — Kart: hangi pinler, nereye bağlanacak?

UM1472'un "ST-LINK/V2-A VCP configuration" bölümü (7.3.3), karttaki ST-LINK'in sanal seri portunun (VCP) STM32F407'ye <b>bağlı olmadığını</b> söyler ve iki çözüm önerir: bir USB-TTL dönüştürücüyü USART2'ye, yani <b>PA2 (P1 başlığı pin 14) ve PA3 (pin 13)</b>'e bağlamak, ya da ST-LINK'in VCP pinlerinden PA2/PA3'e kablo çekmek. Kitapta ilk yolu kullanacağız.

### <a name="c2-adım-2--datasheet-pinler-bu-işlevi-taşıyor-mu"></a>Adım 2 — Datasheet: pinler bu işlevi taşıyor mu?

Pin tablosunda PA2'nin alternate function'ları arasında USART2_TX, PA3'ünkiler arasında USART2_RX var; ikisi de FT ([2.2](#c2-22-datasheetin-anatomisi)). Alternate function tablosunda ikisi de <b>AF7</b>'de.

### <a name="c2-adım-3--reference-manual-usart2-nerede-saati-nereden-açılır"></a>Adım 3 — Reference manual: USART2 nerede, saati nereden açılır?

![RM0090 Table 1: USART2 adres aralığı 0x4000 4400 – 0x4000 47FF işaretli](../images/datasheet/rm0090_usart2_boundary.png)

<sub>Kaynak: RM0090 Rev 22, Table 1 "STM32F4xx register boundary addresses", s. 67</sub>

USART2 `0x4000 4400`'den başlar. "Bus" sütunundaki birleşik hücre birkaç satırı kapsar; aşağı indiğinde <b>APB1</b> yazdığını görürsün. Saati `RCC_APB1ENR`'nin <b>bit 17</b>'si `USART2EN` ile açılır ([2.4](#c2-24-reference-manualın-anatomisi)'teki ③). Pinlerin bulunduğu A portunun saati ise `RCC_AHB1ENR`'nin bit 0'ı `GPIOAEN`.

### <a name="c2-adım-4--reference-manual-pinleri-alternate-function-moduna-almak"></a>Adım 4 — Reference manual: pinleri alternate function moduna almak

- `GPIOA_MODER`: `MODER2` (bit 5:4) ve `MODER3` (bit 7:6) = `10` (alternate function).
- `GPIOA_AFRL` (ofset `0x20`): her pin 4 bit; `AFRL2` bit 11:8, `AFRL3` bit 15:12. İkisine de `7` (`0111`).

### <a name="c2-adım-5--errata-dikkat-edilecek-bir-şey-var-mı"></a>Adım 5 — Errata: dikkat edilecek bir şey var mı?

ES0182'de USART ile ilgili maddeleri ve saat açma gecikmesini ([2.9](#c2-29-errata-okumak)) kontrol et.

### <a name="c2-sonuç"></a>Sonuç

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

## <a name="c2-28-programming-manual-çekirdek-çevre-birimleri"></a>2.8 Programming Manual: Çekirdek Çevre Birimleri

Reference manual'da NVIC, SysTick ve SCB (System Control Block) register'larını bulamazsın: bunlar ST'nin değil <b>Arm'ın</b> tasarımıdır ve bütün Cortex-M4 yongalarında aynı adreslerdedir. Onları PM0214 anlatır:

![PM0214 Table 37 çekirdek çevre birimleri: SysTick, NVIC ve SCB adres aralıkları işaretli](../images/datasheet/pm_core_peripherals.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.1, Table 37 "STM32 core peripheral register regions", s. 193</sub>

| Çekirdek çevre birimi | Adres | Kitapta |
|---|---|---|
| SysTick zamanlayıcısı | `0xE000 E010` | Bölüm 19 |
| NVIC (kesme denetleyicisi) | `0xE000 E100` | Bölüm 17 |
| SCB (sistem kontrol bloğu: VTOR, fault register'ları...) | `0xE000 ED00` | Bölüm 14, 17, 30 |
| MPU, FPU | `0xE000 ED90`, `0xE000 EF30` | Bölüm 8, 10 |

Bu adresler `0xE000 0000`'dan başlayan <b>Private Peripheral Bus (PPB)</b> bölgesindedir; bu bölge Cortex-M mimarisinin bir parçasıdır (Bölüm 12). Bir NXP veya Nordic yongasında da SysTick `0xE000 E010`'dadır. Arm'ın kendi belgesi olan <i>Cortex-M4 Devices Generic User Guide</i> (DUI 0553) aynı içeriği verir; PM0214 buna STM32'ye özgü ayrıntıları ekler (ör. STM32F4'te kesme önceliği için 4 bit kullanıldığı).

---

## <a name="c2-29-errata-okumak"></a>2.9 Errata Okumak

Hiçbir yonga hatasız değildir. Üretici, üretimden sonra bulunan hataları <b>errata sheet</b>'te yayımlar. Bir şey belgede yazdığı gibi çalışmıyorsa ilk bakılacak yer burasıdır.

Errata'nın başında bütün maddelerin özeti ve hangi silikon revizyonunu etkilediği yer alır:

![ES0182 Table 3 özet tablosu: 2.2.13 Delay after an RCC peripheral clock enabling satırı ve revizyon sütunları](../images/datasheet/es_summary.png)

<sub>Kaynak: ES0182 Rev 19, Table 3 "Summary of device limitations", s. 2</sub>

Sütunlar silikon revizyonlarıdır (Rev. A, Z, 1, 2, Y, 4, 5, 6). <b>A</b> "sınırlama var, geçici çözüm var", <b>N</b> "sınırlama var, geçici çözüm yok", <b>P</b> "kısmi geçici çözüm", <b>-</b> "bu revizyonda düzeltilmiş" demektir. Kartındaki yonganın revizyonunu yonganın üzerindeki yazıdan veya `DBGMCU_IDCODE` register'ından okursun ([2.14](#c2-214-mini-proje)).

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
> Yeni bir çevre birimiyle çalışmaya başlarken errata'da o çevre biriminin adını ara. STM32F407 errata'sında I2C, SPI, USART, ADC ve DMA için önemli maddeler vardır; ilgili bölümlerde (Bölüm 23–29) tek tek ele alınacak.

---

## <a name="c2-210-şematik-okumak"></a>2.10 Şematik Okumak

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

### <a name="c2-mikrodenetleyici-sayfası"></a>Mikrodenetleyici sayfası

![MB997 şematiği: STM32F407VGT6 sembolü; PD12 pini (bacak 59) ve net etiketi işaretli](../images/datasheet/mb997_mcu.png)

<sub>Kaynak: MB997 E-01 şematiği (STM32F407G-DISC1), sayfa 7 "MCU"</sub>

Yonganın sembolü bir kutudur; her bacak kutunun kenarında adı (PD12) ve numarasıyla (59) gösterilir. Bacaktan çıkan hat bir <b>net etiketine</b> (sarı kutu, PD12) bağlanır. [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'deki LED devresi sayfa 4'te aynı `PD12` etiketiyle başlıyordu: iki sayfadaki aynı adlı etiketler aynı tel demektir. Şematikte bir sinyali izlemek, bu etiketleri sayfadan sayfaya takip etmektir.

### <a name="c2-kristal-devresi"></a>Kristal devresi

![MB997 şematiği: 8 MHz X2 kristali, 20 pF yük kondansatörleri ve takılı olmayan SB13/SB14 lehim köprüleri](../images/datasheet/mb997_crystal.png)

<sub>Kaynak: MB997 E-01 şematiği (STM32F407G-DISC1), sayfa 7 "MCU"</sub>

- <b>X2, 8 MHz</b>: Yonganın dış yüksek hızlı saat kaynağı (HSE). PH0-OSC_IN ve PH1-OSC_OUT pinlerine bağlı.
- <b>C14, C15 (20 pF)</b>: Kristalin yük kondansatörleri; değerleri kristalin datasheet'ine ve STM32'nin osilatör karakteristiklerine göre seçilir (AN2867).
- <b>SB13, SB14</b> üzerindeki kırmızı çarpı: Bu lehim köprüleri açık; yani PH0/PH1 kristale ayrılmış, başlıklara çıkmıyor.
- <b>MCO</b> etiketi: Alternatif olarak ST-LINK'in ürettiği 8 MHz saatin buraya verilebileceğini gösterir (UM1472 7.11.1); varsayılan durumda takılı değil.

Bölüm 15'te 168 MHz'e çıkarken kullanacağımız 8 MHz'lik HSE'nin kaynağı bu kristaldir.

---

## <a name="c2-211-belgede-kaybolmamak-çalışma-düzeni"></a>2.11 Belgede Kaybolmamak: Çalışma Düzeni

### <a name="c2-yeni-bir-çevre-birimine-başlarken-okuma-sırası"></a>Yeni bir çevre birimine başlarken okuma sırası

1. <b>Datasheet, blok şeması:</b> Çevre birimi hangi bus'ta? Kaç tane var?
2. <b>Datasheet, pin ve AF tabloları:</b> Sinyalleri hangi pinlere çıkabiliyor, hangi AF ile? Kartta bu pinler boş mu?
3. <b>Reference manual, "Main features" ve "Functional description":</b> Nasıl çalışıyor, hangi sırayla ayarlanıyor?
4. <b>Reference manual, register'lar:</b> Her bitin anlamı ve erişim tipi.
5. <b>Errata:</b> O çevre birimiyle ilgili bilinen hatalar.
6. <b>Application note:</b> Varsa, önerilen kullanım ve örnek kod.
7. <b>Şematik:</b> Kartta pinlere başka bir şey bağlı mı (LED, sensör, pull-up)?

### <a name="c2-pratik-ipuçları"></a>Pratik ipuçları

- <b>Tam register adıyla ara:</b> `GPIOx_MODER`, `RCC_APB1ENR`. Kısa adlar (`MODER`) yüzlerce sonuç verir.
- <b>Yer imleri (bookmarks):</b> PDF okuyucunun yan panelindeki içindekiler ağacını açık tut; RM0090'da 1741 sayfa arasında gezinmenin en hızlı yolu budur.
- <b>Metin olarak ara:</b> Linux'ta `pdfgrep` (veya `pdftotext` + `grep`) ile bir ifadenin geçtiği bütün sayfaları bir anda listelersin ([2.4](#c2-24-reference-manualın-anatomisi)'teki görüntü).
- <b>Revizyonu not et:</b> Kodunda bir register'ın davranışına dayanıyorsan yorumuna belgenin adını, revizyonunu ve bölümünü yaz (`/* RM0090 Rev 22, 7.3.10 */`). Bu kitaptaki kodlar böyle yazıldı.
- <b>Kendi özetini çıkar:</b> Sık kullandığın register'ların adres, bit ve anlamlarını bir sayfalık bir tabloda topla. Bölüm 7'de bu tabloyu bir C başlık dosyasına (`stm32f407xx.h`) çevireceğiz.

---

## <a name="c2-212-özet"></a>2.12 Özet

- Her sorunun bir belgesi vardır: <b>DS</b> "ne var, elektriksel olarak nasıl", <b>RM</b> "nasıl çalışır, register'lar", <b>PM</b> "çekirdek", <b>ES</b> "bilinen hatalar", <b>AN</b> "nasıl yapılır", <b>UM + şematik</b> "kartta ne nereye bağlı".
- Reference manual bir aileyi anlatır; özelliğin yongada olup olmadığını datasheet'ten doğrula. Aynı RM'de aynı çevre biriminin farklı yongalar için iki bölümü olabilir: sayfa başlığını kontrol et.
- Pin numarası (fiziksel bacak) ile port pini (PD12) farklıdır. Alternate function numarası datasheet'in AF tablosundadır.
- Mutlak maksimum değerler hasar sınırıdır, çalışma değeri değil. FT pinler 5 V'a dayanır, TTa pinler dayanmaz. Bir GPIO ±8 mA verir; toplam 240 mA.
- Register açıklaması: başlık, ofset, reset değeri, bit diyagramı, erişim tipi, bit açıklamaları. Adres = taban + ofset.
- `rc_w1` bitleri `REG = BİT` ile, `rc_w0` bitleri `REG = ~BİT` ile temizlenir; `|=` ve `&=` başka bayrakları silebilir.
- ES0182 2.2.13: saat açtıktan sonra register'ı bir kez geri oku.
- Şematikte net etiketleri sayfaları birbirine bağlar; "Not Fitted" parçalar kartta yoktur.

---

## <a name="c2-213-karşılaşılabilecek-problemler"></a>2.13 Karşılaşılabilecek Problemler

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

## <a name="c2-214-mini-proje"></a>2.14 Mini Proje

### <a name="c2-gereksinim"></a>Gereksinim

Kartındaki yonganın "kimlik kartını" çıkar: <b>aygıt kimliği (DEV_ID), silikon revizyonu (REV_ID), Flash boyutu ve 96 bitlik benzersiz kimlik (UID)</b>. Değerleri önce hiç kod yazmadan GDB ile oku, sonra bunları okuyup LED'lerle rapor eden bir program yaz. Silikon revizyonunu errata'nın sütunlarıyla eşleştir.

### <a name="c2-belgeden-bul"></a>Belgeden bul

<b>Aygıt kimliği:</b> RM0090'ın "Debug support" bölümünde:

![RM0090 DBGMCU_IDCODE: adres 0xE004 2000, REV_ID ve DEV_ID alanları; Revision 5 ve 6 kodu ile 0x413 aygıt kimliği vurgulu](../images/datasheet/rm_idcode.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 38.6.1 "MCU device ID code", s. 1676–1677</sub>

`DBGMCU_IDCODE` `0xE004 2000` adresinde, sadece 32 bit okunabilir. Bit 11:0 `DEV_ID` (STM32F405/407 için `0x413`), bit 31:16 `REV_ID` (ör. `0x101F` = Revision 5 veya 6).

<b>Flash boyutu ve benzersiz kimlik:</b> "Device electronic signature" bölümünde:

![RM0090 Bölüm 39: benzersiz kimlik taban adresi 0x1FFF 7A10 ve Flash boyutu adresi 0x1FFF 7A22](../images/datasheet/rm_uid_flash.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 39.1 ve 39.2, s. 1701–1702</sub>

UID `0x1FFF 7A10`'dan başlayan 3 word (96 bit); Flash boyutu `0x1FFF 7A22`'de 16 bitlik bir değer, birimi KB (`0x0400` = 1024 KB). Bu değerler fabrikada yazılır, değiştirilemez. UID, USB seri numarası veya cihaza özel şifreleme anahtarı üretmek için kullanılır.

### <a name="c2-bölüm-a--kod-yazmadan-gdb-ile"></a>Bölüm A — Kod yazmadan, GDB ile

GDB, çalışan bir yongadaki herhangi bir adresi okuyabilir. `make debug` OpenOCD'yi arka planda başlatır ve GDB'yi karta bağlar:

![GDB ile DBGMCU_IDCODE, Flash boyutu ve UID'nin okunması, ardından programdaki info değişkeninin yazdırılması](../images/datasheet/02_gdb_chip_id.png)

```text
(gdb) x/wx 0xE0042000
(gdb) x/hx 0x1FFF7A22
(gdb) x/3wx 0x1FFF7A10
```

`x/wx` "bu adresteki 1 word'ü (w) onaltılık (x) göster" demektir; `h` yarım word (16 bit). Kendi kartındaki değerler farklı olacak: özellikle UID her yongada farklıdır. GDB'nin ayrıntıları Bölüm 37'de.

### <a name="c2-bölüm-b--kod"></a>Bölüm B — Kod

Bölümün kodu: [`code/02_reading_datasheets/chip_id/main.c`](../code/02_reading_datasheets/chip_id/main.c).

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
- `UID_BASE` bir dizi gibi kullanılıyor: `UID_BASE[1]` = `0x1FFF 7A14`. İşaretçi aritmetiği Bölüm 6'da.
- `info` yerel bir değişken; çünkü [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'in en küçük startup kodu global değişkenleri hazırlamıyor.
- Saat açıldıktan sonraki geri okuma, [2.9](#c2-29-errata-okumak)'daki errata maddesinin uygulamasıdır.

### <a name="c2-test"></a>Test

```bash
cd ~/Embedded_System/code/02_reading_datasheets/chip_id
make flash
```

Beklenen: <b>yeşil</b> (DEV_ID = 0x413) ve <b>turuncu</b> (1024 KB) LED yanık, <b>mavi</b> yanıp sönüyor. Ardından `make debug` ile `print/x info` komutunu çalıştır, kendi yonganın `rev_id` değerini RM0090'daki listeyle eşleştir ve ES0182 özet tablosunda senin revizyonun için hangi maddelerin geçerli olduğunu bul.

---

## <a name="c2-215-teorik-değerlendirme-soruları"></a>2.15 Teorik Değerlendirme Soruları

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

### <a name="c2-cevap-anahtarı"></a>Cevap Anahtarı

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
13. Sayfa başlığına bakarak: "Reset and clock control for STM32F405xx/07xx and STM32F415xx/17xx" yazan Bölüm 7 bizimkidir; Bölüm 6 F42x/43x içindir.

---

## <a name="c2-216-uygulamalı-lab-ve-kodlama-soruları"></a>2.16 Uygulamalı Lab ve Kodlama Soruları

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

## <a name="c2-217-mülakat-soruları-ve-cevapları"></a>2.17 Mülakat Soruları ve Cevapları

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

<b>İdeal cevap:</b> [2.7](#c2-27-uygulamalı-örnek-usart2yi-pa2pa3e-bağlamak)'deki kod. Konuşurken: "GPIOA'nın saatini AHB1ENR bit 0'dan, USART2'yi APB1ENR bit 17'den açıyorum; errata yüzünden bir geri okuma yapıyorum. MODER'de her pin 2 bit, PA2'nin alanı bit 5:4, PA3'ünki 7:6, AF modu `10`. AFRL'de her pin 4 bit: PA2 bit 11:8, PA3 bit 15:12, değer 7. Her alanı önce temizleyip sonra yazıyorum."

<b>Sık yapılan hatalar:</b> GPIO portunun saatini unutmak (sadece USART saatini açmak), AFRL'de pin başına 4 bit olduğunu unutmak, pin 8 ve üstü için AFRH yerine AFRL kullanmak.

---

<b>S11. Reset sonrası kullanılmayan pinleri nasıl bırakırsın?</b>

<b>İdeal cevap:</b> Reset sonrası pinler floating giriştir. Floating girişin gerilimi tanımsız bölgede gezinebilir; giriş tamponunda ara akım çekilir ve gürültüye açık olur, bu da tüketimi artırır. Düşük güçlü tasarımlarda kullanılmayan pinler analog moda alınır (giriş tamponu kapanır) veya pull-up/pull-down ile sabitlenir. ST'nin AN4899 uygulama notu da analog modu önerir.

<b>Mülakatçı neyi ölçüyor?</b> Donanımla yazılım arasındaki ilişkiyi; düşük güç bilincini.

---

## <a name="c2-218-kaynakça"></a>2.18 Kaynakça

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

# <a name="c3-bölüm-3--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim"></a>Bölüm 3 — Veri Tipleri, Sayı Sistemleri ve Bellekte Gösterim

> <b>Bu bölümde:</b>
> - C programlarını önce bilgisayarında derleyip çalıştırarak denemeyi öğreneceksin.
> - İkilik, onaltılık ve onluk sayılar arasında hızlı dönüşüm yapacak, register değerlerini bit bit okuyacaksın.
> - İşaretsiz sayıların sarmasını (wrap-around), işaretli sayıların ikiye tümleyen gösterimini ve işaretli taşmanın neden <b>tanımsız davranış</b> olduğunu göreceksin.
> - C tiplerinin Cortex-M4'teki boyutlarını belgeden (AAPCS) ve derleyiciden öğrenecek, `char`'ın ARM'da işaretsiz olduğunu göreceksin.
> - `<stdint.h>` tiplerini, tamsayı terfisini ve olağan aritmetik dönüşümleri; mülakatlarda en çok sorulan tip tuzaklarını çözeceksin.
> - Endianness'ı, sensör ve ADC verisinin çözülmesini, `float` ile sabit noktalı sayıları öğreneceksin.
>
> <b>Ön koşul:</b> [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı) — ilk program ve register yazımı, [Bölüm 2](#c2-bölüm-2--datasheet-ve-reference-manual-okumak) — belgelerden alıntı okumak. C'yi hiç bilmiyorsan değişken, `if`, `for` ve fonksiyon kavramlarını bir giriş kaynağından (ör. K&R'nin ilk bölümü) bir akşamda gözden geçirmen yeterli.

---

## <a name="c3-31-cyi-önce-bilgisayarda-denemek"></a>3.1 C'yi Önce Bilgisayarda Denemek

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

Bölümün bütün kodları: [`code/03_data_types/`](../code/03_data_types/). `make` hepsini derler.

---

## <a name="c3-32-bit-byte-ve-sayı-sistemleri"></a>3.2 Bit, Byte ve Sayı Sistemleri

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

### <a name="c3-üç-sayı-sistemi"></a>Üç sayı sistemi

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

### <a name="c3-bir-register-değerini-okumak"></a>Bir register değerini okumak

[Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'in mini projesinde `GPIOD_MODER`'e `0x5500 0000` yazdık. Bunu bit bit açalım:

| Bitler | 31:30 | 29:28 | 27:26 | 25:24 | 23:0 |
|---|---|---|---|---|---|
| Alan | `MODER15` | `MODER14` | `MODER13` | `MODER12` | `MODER11` … `MODER0` |
| İkilik | `01` | `01` | `01` | `01` | hepsi `00` |
| Onaltılık hane | `5` (bit 31:28 = `0101`) | | `5` (bit 27:24 = `0101`) | | `00 0000` |

Dört pin de `01`, yani genel amaçlı çıkış.

`GPIOA_MODER`'in reset değeri `0xA800 0000` ([2.6](#c2-26-register-haritası-ve-adres-hesabı)): `A` = `1010`, `8` = `1000` → bit 31:26 = `10 10 10` → PA15, PA14, PA13 alternate function.

### <a name="c3-dönüşüm-yöntemleri"></a>Dönüşüm yöntemleri

<b>İkilikten onluğa:</b> Her 1 bitinin basamak değerini topla. `0b1011 0010` = 128 + 32 + 16 + 2 = <b>178</b>.

<b>Onluktan ikiliğe:</b> Sayıyı sırayla 2'ye böl, kalanları sondan başa yaz; ya da büyükten küçüğe 2'nin kuvvetlerini çıkar. 178 = 128 + 50 → 50 = 32 + 18 → 18 = 16 + 2 → bitler 7, 5, 4, 1 → `1011 0010`.

<b>İkilikle onaltılık arası:</b> Sağdan 4'erli grupla, her grubu tablodan oku. `1011 0010` = `B2`. Tersi de aynı: `0x3C` = `0011 1100`.

<b>Onaltılıktan onluğa:</b> `0xB2` = 11 × 16 + 2 = 178. Büyük sayılarda hesap makinesi kullan; mülakatta ise 2'nin kuvvetlerini bilmek yeter:

| 2<sup>n</sup> | Değer | Onaltılık | Akılda kalsın |
|---|---|---|---|
| 2<sup>8</sup> | 256 | `0x100` | 1 byte'ın değer sayısı |
| 2<sup>10</sup> | 1024 | `0x400` | 1 KB (Flash boyutu `0x0400` KB'tı, [2.14](#c2-214-mini-proje)) |
| 2<sup>12</sup> | 4096 | `0x1000` | 12 bitlik ADC'nin değer sayısı |
| 2<sup>16</sup> | 65 536 | `0x1 0000` | 16 bitlik zamanlayıcının sayma aralığı |
| 2<sup>20</sup> | 1 048 576 | `0x10 0000` | 1 MB |
| 2<sup>31</sup> | 2 147 483 648 | `0x8000 0000` | `INT32_MAX` + 1 |
| 2<sup>32</sup> | 4 294 967 296 | `0x1 0000 0000` | 32 bitin değer sayısı |

### <a name="c3-cde-sayı-yazımı-ve-sekizlik-tuzağı"></a>C'de sayı yazımı ve sekizlik tuzağı

```c
uint32_t a = 178;            /* onluk                              */
uint32_t b = 0xB2;           /* onaltılık                          */
uint32_t c = 0b10110010;     /* ikilik: GCC uzantısı, C23'te standart */
uint32_t d = 0262;           /* SEKİZLİK! 0 ile başlayan sayı = 178    */
uint32_t e = 010;            /* 8'dir, 10 değil                    */
```

0 ile başlayan bir sayı C'de <b>sekizlik</b> (octal) tabandır. Bir tabloyu hizalamak için `010`, `020` gibi yazan programcı 8 ve 16 elde eder. MISRA C bu yüzden sekizlik sabitleri yasaklar.

---

## <a name="c3-33-i̇şaretsiz-tamsayılar-ve-sarma"></a>3.3 İşaretsiz Tamsayılar ve Sarma

n bitlik işaretsiz (unsigned) bir tamsayı <b>0 … 2<sup>n</sup> − 1</b> aralığındadır: `uint8_t` 0…255, `uint16_t` 0…65 535, `uint32_t` 0…4 294 967 295.

Aralığın dışına çıkıldığında ne olur? C standardı işaretsiz aritmetiğin <b>hiçbir zaman taşmadığını</b>, sonucun 2<sup>n</sup>'e göre <b>modülo</b> alındığını söyler:

![C11 standardı 6.2.5p9: işaretsiz işlenenlerle yapılan bir hesap asla taşmaz, sonuç modülo alınır](../images/types/c11_unsigned_wrap.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.2.5 paragraf 9, s. 40</sub>

Yani `uint8_t` için 255 + 1 = 0, 0 − 1 = 255. Bu davranışa <b>sarma</b> (wrap-around) denir ve <b>tanımlıdır</b>: her derleyicide, her optimizasyon seviyesinde aynı sonucu verir.

```c
uint8_t  c = 255;  c++;        /* c = 0           */
uint32_t t = 0u - 1u;          /* t = 0xFFFFFFFF  */
```

Gömülü sistemde sarma sürekli karşına çıkar: 16 bitlik bir zamanlayıcı sayacı 65 535'ten 0'a döner, 32 bitlik milisaniye sayacı yaklaşık 49,7 günde bir başa döner. Bölüm 19'da sarmaya dayanıklı zaman karşılaştırmasının (`now - start >= timeout`) tam da bu modülo davranışı sayesinde çalıştığını göreceksin.

> [!WARNING]
> İşaretsiz çıkarma <b>asla negatif olmaz</b>: `now - start` (5 − 10), −5 değil 4 294 967 291'dir. `if (now - start < 0)` koşulu her zaman yanlıştır; derleyici `-Wextra` ile uyarır ([3.7](#c3-37-tamsayı-terfisi-ve-olağan-aritmetik-dönüşümler)).

---

## <a name="c3-34-negatif-sayılar-i̇kiye-tümleyen-gösterim"></a>3.4 Negatif Sayılar: İkiye Tümleyen Gösterim

Negatif sayıları bitlerle göstermenin birkaç yolu düşünülmüştür:

| Gösterim | −5 (8 bit) | Sorun |
|---|---|---|
| İşaret-büyüklük (sign-magnitude) | `1000 0101` | İki sıfır var (+0, −0); toplama devresi karmaşık |
| Bire tümleyen (ones' complement) | `1111 1010` | Yine iki sıfır |
| <b>İkiye tümleyen (two's complement)</b> | <b>`1111 1011`</b> | <b>Tek sıfır; toplama ve çıkarma işaretsizle aynı devre</b> |

Bütün modern işlemciler (Cortex-M dahil) <b>ikiye tümleyen</b> kullanır. C23 standardı da artık ikiye tümleyeni zorunlu kılar.

### <a name="c3-nasıl-hesaplanır"></a>Nasıl hesaplanır?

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

### <a name="c3-i̇şaretli-taşma-tanımsız-davranıştır"></a>İşaretli taşma tanımsız davranıştır

İşaretsiz sayıların aksine, işaretli bir hesabın sonucu tipin aralığına sığmazsa C standardı hiçbir şey garanti etmez:

![C11 standardı 6.5p5: bir ifadenin sonucu tipinin aralığında değilse davranış tanımsızdır](../images/types/c11_signed_ub.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.5 paragraf 5, s. 76</sub>

<b>Tanımsız davranış</b> (undefined behavior, UB) "sonuç rastgele olur" demek değildir; "derleyici bu durumun <b>hiç olmayacağını varsayabilir</b>" demektir. Optimizasyon yapan derleyici bu varsayımı kullanır. Şu fonksiyona bakalım ([`overflow.c`](../code/03_data_types/overflow.c)):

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

İşaretli taşmayı çalışırken yakalamanın yolu GCC ve Clang'in <b>UBSan</b> (Undefined Behavior Sanitizer) aracıdır. [3.7](#c3-37-tamsayı-terfisi-ve-olağan-aritmetik-dönüşümler)'de bir örneğini göreceksin.

---

## <a name="c3-35-cnin-tamsayı-tipleri-ve-boyutları"></a>3.5 C'nin Tamsayı Tipleri ve Boyutları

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

### <a name="c3-belgeden-aapcs"></a>Belgeden: AAPCS

Bir mimaride C tiplerinin boyutlarını o mimarinin <b>ABI</b>'si (Application Binary Interface) belirler. Arm için bu belge <b>AAPCS</b>'tir (Procedure Call Standard for the Arm Architecture):

![AAPCS32 Bölüm 5.1: temel veri tiplerinin byte boyutları ve hizalamaları; işaretçi satırları işaretli](../images/types/aapcs_fundamental.png)

<sub>Kaynak: Arm IHI 0042 AAPCS32 (Procedure Call Standard for the Arm Architecture), 2024Q3, Bölüm 5.1 "Fundamental Data Types", s. 13</sub>

Tablo makine tiplerini verir: word 4 byte ve 4 byte hizalı, işaretçiler 4 byte. "Bit 0 of a code pointer indicates the target instruction set type (0 Arm, 1 Thumb)" notu, [1.8](#c1-18-derle-yükle-çalıştır)'de vektör tablosunda gördüğümüz <b>+1 Thumb bitinin</b> kaynağıdır. C tiplerinin bu makine tiplerine eşlenmesi ise Bölüm 8'deki tablodadır:

![AAPCS32 Bölüm 8.1.1: C tiplerinin Arm makine tiplerine eşlenmesi; char satırı ve long satırları işaretli](../images/types/aapcs_c_types.png)

<sub>Kaynak: Arm IHI 0042 AAPCS32, 2024Q3, Bölüm 8.1.1 "Arithmetic Types", s. 30</sub>

İki önemli satır: <b>`char` işaretsiz bir byte'tır</b> (not sütunu: "LDRB is unsigned", yani byte'ı işaretsiz yükleyen komut kullanılır) ve <b>`long` bir word'dür</b> (4 byte).

### <a name="c3-derleyiciye-sormak"></a>Derleyiciye sormak

Belgeyi doğrulamanın en kesin yolu derleyiciye sormaktır. GCC, hedef için tanımladığı bütün makroları `-dM -E` ile listeler:

![arm-none-eabi-gcc'nin tanımladığı tip boyutu makroları: long 4 byte, char işaretsiz, int32_t long int](../images/types/01_arm_types.png)

```bash
echo | arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -dM -E - | grep -E "__SIZEOF_|__CHAR_UNSIGNED__|__INT32_TYPE__"
```

Bu yöntem kartı hiç bağlamadan, sadece derleyiciyle doğruluk kontrolü yapmanı sağlar. Bölüm 7'de aynı amaçla `_Static_assert` kullanacağız.

### <a name="c3-charın-işareti"></a>`char`'ın işareti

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

## <a name="c3-36--boyutu-belli-tipler"></a>3.6 `<stdint.h>`: Boyutu Belli Tipler

Gömülü yazılımda bir değişkenin boyutu çoğu zaman donanım tarafından belirlenir: 32 bitlik register, 16 bitlik sensör verisi, 8 bitlik UART karakteri. Bu yüzden C99'dan beri `<stdint.h>` başlığındaki tipler kullanılır:

| Tip ailesi | Örnek | Anlamı | Ne zaman? |
|---|---|---|---|
| Tam genişlik (exact-width) | `uint8_t`, `int16_t`, `uint32_t`, `int64_t` | Tam olarak n bit | Register'lar, protokol alanları, bellek düzeninin önemli olduğu her yer |
| En az (least) | `uint_least16_t` | En az n bit, en küçük tip | Tam genişliğin bulunmadığı egzotik mimariler |
| Hızlı (fast) | `uint_fast8_t` | En az n bit, en hızlı tip | Döngü sayaçları, yerel hesaplar |
| İşaretçi boyutunda | `uintptr_t`, `intptr_t` | Bir adresi tutabilecek tamsayı | Adresle aritmetik (Bölüm 6) |
| En büyük | `uintmax_t` | En geniş tamsayı | Nadiren |

Cortex-M4'te `uint_fast8_t` ve `uint_fast16_t` aslında 32 bittir ([3.5](#c3-35-cnin-tamsayı-tipleri-ve-boyutları)'teki derleyici çıktısı: `__INT_FAST8_TYPE__ int`). Çünkü 32 bitlik bir işlemci 8 bitlik değişkenle hesap yaparken sonucu her adımda 8 bite kırpmak için fazladan komut harcar. Sadece bir döngü sayacı için `uint8_t` yerine `uint32_t` (veya `uint_fast8_t`) kullanmak hem daha hızlı hem de [Lab 3.4](#c3-315-uygulamalı-lab-ve-kodlama-soruları)'teki tuzaktan uzak tutar.

<b>Diğer yararlı başlıklar ve tipler:</b>

- `<stdbool.h>`: `bool`, `true`, `false`. (C23'te anahtar kelime oldu.)
- `<stddef.h>`: `size_t` (nesne boyutu, `sizeof`'un tipi, işaretsiz), `ptrdiff_t`, `NULL`, `offsetof`.
- `<limits.h>`: `INT_MAX`, `CHAR_BIT`... ve `<stdint.h>` içinde `UINT32_MAX`, `INT16_MIN`...

### <a name="c3-int32_t-armda-long-inttir"></a>`int32_t` ARM'da `long int`'tir: `<inttypes.h>`

[3.5](#c3-35-cnin-tamsayı-tipleri-ve-boyutları)'teki derleyici çıktısında ilginç bir satır vardı: `__INT32_TYPE__ long int`. Arm GNU Toolchain'in C kütüphanesinde (newlib) `int32_t`, `int` değil `long` olarak tanımlıdır. İkisi de 32 bit olduğu için hesaplarda fark yoktur, ama `printf` biçimi farklıdır:

![arm-none-eabi-gcc'nin int32_t'yi %d ile yazdırırken verdiği -Wformat uyarısı](../images/types/02_stdint_warn.png)

```bash
make stdint_arm_warn
```

Bilgisayarda uyarısız derlenen `printf("%d", x)` kartta uyarı verir (ve 64 bitlik bir platformda `long` için yanlış sonuç da verebilir). Taşınabilir çözüm `<inttypes.h>`'deki biçim makrolarıdır ([`stdint_demo.c`](../code/03_data_types/stdint_demo.c)):

```c
#include <inttypes.h>

int32_t  temp = -40;
uint32_t tick = 4000000000u;
uint8_t  reg  = 0xA5;

printf("temp = %" PRId32 "\n", temp);    /* "%" "ld" "\n" gibi açılır     */
printf("tick = %" PRIu32 "\n", tick);
printf("reg  = 0x%02" PRIX8 "\n", reg);
```

### <a name="c3-sabitlerin-tipi-ve-sonekler"></a>Sabitlerin tipi ve sonekler

`1000` gibi bir sayı sabitinin tipi `int`'tir. Büyük hesapları baştan doğru tipte başlatmak için sonek kullan:

| Yazım | Tip (Cortex-M4) |
|---|---|
| `1000` | `int` |
| `1000u` | `unsigned int` |
| `1000ul` | `unsigned long` |
| `1000ull` | `unsigned long long` (64 bit) |
| `UINT32_C(1000)` | `uint32_t`'ye uygun sabit (`<stdint.h>`) |
| `UINT64_C(1000)` | `uint64_t`'ye uygun sabit |

Register maskelerinde `1u << 3` yazmamızın sebebi buydu: `1 << 31` işaretli `int`'te taşar (tanımsız), `1u << 31` ise tanımlıdır ([Bölüm 4](#c4-bölüm-4--bit-düzeyinde-i̇şlemler)).

---

## <a name="c3-37-tamsayı-terfisi-ve-olağan-aritmetik-dönüşümler"></a>3.7 Tamsayı Terfisi ve Olağan Aritmetik Dönüşümler

Mülakatlarda en çok sorulan tip soruları bu bölümden çıkar. İki kural her şeyi açıklar.

### <a name="c3-kural-1--tamsayı-terfisi-integer-promotion"></a>Kural 1 — Tamsayı terfisi (integer promotion)

`int`'ten küçük tipler (`char`, `short`, `uint8_t`, `int16_t`, `bool`...) bir ifadede kullanılmadan önce <b>`int`'e</b> çevrilir:

![C11 standardı 6.3.1.1p2: int tüm değerleri gösterebiliyorsa değer int'e çevrilir; bunlara tamsayı terfisi denir](../images/types/c11_promotion.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.3.1.1 paragraf 2–3, s. 51</sub>

Yani iki `uint8_t`'yi topladığında toplama 8 bitte değil, 32 bitlik `int`'te yapılır. Sonuç `uint8_t`'ye ancak geri atandığında kırpılır. İşaretli kutudaki cümle de önemli: `char`'ın işaretli mi olduğu uygulamaya bağlı olduğu için terfi sonucu da platforma göre değişir ([3.5](#c3-35-cnin-tamsayı-tipleri-ve-boyutları)).

### <a name="c3-kural-2--olağan-aritmetik-dönüşümler-usual-arithmetic-conversions"></a>Kural 2 — Olağan aritmetik dönüşümler (usual arithmetic conversions)

İki işlenen farklı tipteyse (terfiden sonra) ortak bir tipe çevrilir. Tamsayılar için en tehlikeli adım işaretlidir:

![C11 standardı 6.3.1.8: işaretsiz işlenenin rütbesi büyük veya eşitse işaretli işlenen işaretsiz tipe çevrilir](../images/types/c11_usual_conv.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.3.1.8 paragraf 1, s. 53</sub>

İşaretli bir `int` ile işaretsiz bir `unsigned int` karşılaşırsa (ikisinin "rütbesi" eşittir), <b>işaretli olan işaretsize çevrilir</b>. −1 işaretsize çevrilince 4 294 967 295 olur.

### <a name="c3-yedi-tuzak"></a>Yedi tuzak

[`promotions.c`](../code/03_data_types/promotions.c) programı bu kuralların sonuçlarını gösterir. Çalıştırmadan önce her satırın sonucunu tahmin etmeye çalış:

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

### <a name="c3-derleyici-bunları-görüyor"></a>Derleyici bunları görüyor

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

`-fsanitize=undefined` işaretli taşmaları, sıfıra bölmeleri, sınır dışı kaydırmaları çalışma sırasında kontrol eden kod ekler. `-fsanitize-undefined-trap-on-error` hatada ayrıntılı mesaj yerine işlemciyi durdurur; böylece çalışma zamanı kütüphanesi gerekmez ve aynı yöntem Cortex-M'de de kullanılabilir (hata bir HardFault'a dönüşür, Bölüm 30).

Doğru yazım, çarpmayı en baştan yeterince geniş işaretsiz tipte yapmaktır:

```c
uint32_t p = (uint32_t)m * m;      /* uint32_t * int -> uint32_t * uint32_t: tanımlı */
```

> [!TIP]
> Karışık tipli ifadelerde kural basit: <b>işlenenleri hesaplamadan önce açık dönüşümle (cast) hedef tipe getir</b> ve işaretli ile işaretsizi aynı ifadede karıştırma. MISRA C'nin "essential type" kuralları (Bölüm 36) tam olarak bu yaklaşımı zorunlu kılar.

---

## <a name="c3-38-endianness-byte-sırası"></a>3.8 Endianness: Byte Sırası

32 bitlik bir sayı belleğe 4 byte olarak yazılır. Peki hangi byte hangi adrese? İki yol var:

| | `0x12345678` belleğe | Kim kullanır? |
|---|---|---|
| <b>Little-endian</b> | adres+0: `78`, +1: `56`, +2: `34`, +3: `12` (en düşük anlamlı byte önce) | x86, Cortex-M (varsayılan), RISC-V |
| <b>Big-endian</b> | adres+0: `12`, +1: `34`, +2: `56`, +3: `78` (en yüksek anlamlı byte önce) | Ağ protokolleri (TCP/IP "network byte order"), bazı eski işlemciler, CAN'deki bazı protokoller |

### <a name="c3-belgeden-cortex-m4-little-endiandır"></a>Belgeden: Cortex-M4 little-endian'dır

![PM0214 Bölüm 2.1.5: işlemci bütün bellek erişimlerini little-endian olarak yönetir](../images/types/pm_data_types.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.1.5 "Data types", s. 26</sub>

![PM0214 Bölüm 2.2.6 Figure 10: little-endian örneği; A adresinde en düşük anlamlı byte B0](../images/types/pm_little_endian.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.2.6 "Memory endianness", Figure 10, s. 34</sub>

Şekil, register'daki B0 (bit 7:0) byte'ının A adresine, B3'ün (bit 31:24) A+3'e yazıldığını gösterir. [1.8](#c1-18-derle-yükle-çalıştır)'de `blink.bin`'in ilk byte'larını `00 00 02 20` görüp `0x2002 0000` diye okumamızın sebebi buydu.

### <a name="c3-bilgisayarda-görmek"></a>Bilgisayarda görmek

![endian programının çıktısı: 0x12345678'in byte'ları ve byte sırası çevirme fonksiyonları](../images/types/08_endian.png)

```bash
make endian
./endian
```

Program bir `uint32_t`'nin adresini `uint8_t` işaretçisine çevirip byte'ları tek tek okuyor ([`endian.c`](../code/03_data_types/endian.c)). x86 bilgisayar da little-endian olduğu için sonuç kartla aynıdır. Endianness'ı bulan fonksiyon:

```c
int is_little_endian(void)
{
    uint32_t one = 1;
    return *(const uint8_t *)&one == 1;    /* en düşük adresteki byte 1 mi? */
}
```

### <a name="c3-byte-sırasını-çevirmek"></a>Byte sırasını çevirmek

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
> Bir byte tamponunu doğrudan `uint32_t *`'a çevirip okumak (`*(uint32_t *)&buf[1]`) cazip gelir ama iki sorunu vardır: adres 4'ün katı değilse <b>hizasız erişim</b> olur (Cortex-M4'te bazı komutlarda fault, Bölüm 7) ve C'nin <b>strict aliasing</b> kuralını çiğner (Bölüm 6). `load_be32` gibi byte byte okuyan fonksiyonlar veya `memcpy` kullan.

---

## <a name="c3-39-sensör-ve-adc-verisini-çözmek"></a>3.9 Sensör ve ADC Verisini Çözmek

Datasheet'ler veri formatını hep aynı birkaç kalıpla anlatır: kaç bit, işaretli mi, hangi byte önce, nasıl hizalı, birim başına kaç LSB. Kartın ivmeölçeri LIS3DSH'yi örnek alalım (Bölüm 25'te SPI ile okuyacağız).

![LIS3DSH: OUT_T sıcaklık register'ı (ikiye tümleyen) ve OUT_X_L/OUT_X_H register'ları](../images/types/lis3dsh_out_x.png)

<sub>Kaynak: LIS3DSH Datasheet DocID022405 Rev 3, Bölüm 7.1 s. 32 ve Bölüm 7.27 s. 43</sub>

- X ekseni 16 bittir; düşük byte `OUT_X_L`'de (adres `0x28`), yüksek byte `OUT_X_H`'de (`0x29`). Yani <b>little-endian</b> sırayla iki register.
- Değer ikiye tümleyendir (sıcaklık register'ı için açıkça yazılmış; ivme register'ları da aynı formattadır).

![LIS3DSH Table 3: ölçüm aralığı ve hassasiyet; ±2 g için 0,06 mg/digit işaretli](../images/types/lis3dsh_sensitivity.png)

<sub>Kaynak: LIS3DSH Datasheet DocID022405 Rev 3, Bölüm 2.1, Table 3 "Mechanical characteristics", s. 12</sub>

±2 g aralığında her LSB <b>0,06 mg</b>'dır. Ham değeri birleştirip birime çevirmek ([`sensor.c`](../code/03_data_types/sensor.c)):

```c
int16_t combine_le16(uint8_t lo, uint8_t hi)
{
    return (int16_t)(((uint16_t)hi << 8) | lo);
}

/* OUT_X_L = 0x30, OUT_X_H = 0xFF  ->  0xFF30 = -208  ->  -208 x 0,06 = -12,48 mg */
```

`(uint16_t)hi << 8` işaretsiz yapılır, sonra bütün 16 bit `int16_t`'ye çevrilerek ikiye tümleyen olarak yorumlanır. `hi`'yi işaretli bir tipte kaydırmak veya `int16_t`'ye çevirmeyi unutmak, negatif ivmeleri 65 000 civarında pozitif sayılar olarak okumana yol açar.

### <a name="c3-tam-olmayan-genişlikler-işaret-genişletme"></a>Tam olmayan genişlikler: işaret genişletme

Birçok sensör 10, 12, 14 veya 20 bitlik ikiye tümleyen veri üretir. 12 bitlik `0xFFF` değeri −1'dir, ama bir `uint32_t`'ye konunca 4095 olur. İşaret bitini (bit 11) üst bitlere kopyalamaya <b>işaret genişletme</b> (sign extension) denir:

```c
int32_t sign_extend12(uint32_t raw)
{
    raw &= 0xFFFu;
    return (raw & 0x800u) ? (int32_t)raw - 4096 : (int32_t)raw;
}
```

Genel N bitlik sürümü [Lab 3.3](#c3-315-uygulamalı-lab-ve-kodlama-soruları)'te.

### <a name="c3-adc-verisi"></a>ADC verisi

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

## <a name="c3-310-kayan-nokta-ve-sabit-nokta-sayılar"></a>3.10 Kayan Nokta ve Sabit Nokta Sayılar

### <a name="c3-float-bellekte-nasıl-durur"></a>`float` bellekte nasıl durur?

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

### <a name="c3-cortex-m4fnin-fpusu-sadece-float-bilir"></a>Cortex-M4F'nin FPU'su sadece `float` bilir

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
> GCC'nin `-Wdouble-promotion` bayrağı, `float`'ın sessizce `double`'a terfi ettiği yerlerde uyarı verir. Cortex-M4F projelerinde açık tut (Bölüm 35). `printf("%f", x)` de `float`'ı `double`'a terfi ettirir; bu kaçınılmazdır.

### <a name="c3-sabit-nokta-fixed-point"></a>Sabit nokta (fixed-point)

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

`(int64_t)` dönüşümü olmasaydı çarpım 32 bitte taşardı. Cortex-M4 bu çarpımı tek bir `SMULL` (32 × 32 → 64 bit işaretli çarpma) komutuyla yapar: aynı listede `q16_mul` fonksiyonuna bak. Q15 aritmetiği ve doyma (saturation) [Lab 3.5](#c3-315-uygulamalı-lab-ve-kodlama-soruları)'te.

---

## <a name="c3-311-özet"></a>3.11 Özet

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

## <a name="c3-312-karşılaşılabilecek-problemler"></a>3.12 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Bilgisayarda doğru çalışan karakter/byte kodu kartta yanlış sonuç veriyor | Düz `char` x86'da işaretli, ARM'da işaretsiz | Sayılar için `int8_t`/`uint8_t`; `getchar()` dönüşünü `int`'te tut |
| Döngü hiç bitmiyor | `uint8_t` sayaç 255'ten 0'a sarıyor, koşul hep doğru | Sayaç tipini sınırı tutacak genişlikte seç (`uint32_t`) |
| Zaman aşımı kontrolü hiç tetiklenmiyor | `if (now - start < 0)` işaretsiz farkta hep yanlış | `if (now - start >= timeout)` (Bölüm 19) |
| `-O0`'da çalışan kod `-O2`'de farklı sonuç veriyor | İşaretli taşma veya başka bir tanımsız davranış | `-Wall -Wextra`, UBSan; sarma gerekiyorsa işaretsiz tip |
| Negatif ivme 65 000 civarında pozitif sayı olarak okunuyor | İki byte birleştirildi ama `int16_t`'ye çevrilmedi | <code>(int16_t)((hi &lt;&lt; 8) &#124; lo)</code> biçiminde birleştir |
| ADC gerilimi hep 0 çıkıyor | `raw / 4095 * 3000`: önce bölme 0'a yuvarlıyor | Önce çarp, sonra böl; ara sonucu `uint32_t`'de tut |
| Basit bir `float` hesabı beklenenden çok yavaş | `double` sabit veya `double` fonksiyon (`sin` yerine `sinf`) | Sabitlere `f`, `-Wdouble-promotion`, `sinf/sqrtf` |
| `printf` ile `int32_t` yazdırırken ARM'da uyarı | newlib'de `int32_t` = `long int` | `PRId32` makrosu |
| Bir tablodaki `010` gibi sabit 8 olarak davranıyor | 0 ile başlayan sayı sekizlik | Baştaki sıfırları kaldır |

---

## <a name="c3-313-mini-proje"></a>3.13 Mini Proje

### <a name="c3-gereksinim"></a>Gereksinim

Belleğin herhangi bir bölgesini `xxd` biçiminde döken bir `hexdump()` fonksiyonu yaz ve onunla bir `uint32_t`'nin, negatif bir `int16_t`'nin, iki `float`'ın ve bir dizginin (string) bellekteki gösterimini incele. Program sistemin endianness'ını da yazsın. Bu fonksiyonu Bölüm 23'te UART üzerinden kartın belleğini dökmek için yeniden kullanacağız.

### <a name="c3-tasarım"></a>Tasarım

```text
 0000: 78 56 34 12 00 00 80 3f  xV4....?
 ^^^^  ^^^^^^^^^^^^^^^^^^^^^^^  ^^^^^^^^
 ofset 8 byte, onaltılık        ASCII (yazdırılamayanlar '.')
```

- Girdi `const void *data, size_t len`: herhangi bir tipin adresi verilebilsin (`void *` Bölüm 6'da).
- İçeride `const uint8_t *`'a çevir ve byte byte oku. Byte byte okumak her zaman güvenlidir: `uint8_t` (char tipleri) her nesneyi okumaya izinlidir.
- Son satır 8 byte'tan kısaysa onaltılık sütunu boşlukla doldur ki ASCII sütunu hizalı kalsın.

### <a name="c3-kod"></a>Kod

Bölümün kodu: [`code/03_data_types/hexdump/hexdump.c`](../code/03_data_types/hexdump/hexdump.c).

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

### <a name="c3-test"></a>Test

![hexdump programının çıktısı: uint32_t, int16_t, float ve string'in bellekteki byte'ları](../images/types/12_hexdump.png)

```bash
cd ~/Embedded_System/code/03_data_types/hexdump
make run
```

Çıktıda kontrol et:

- `0x12345678` → `78 56 34 12`: little-endian.
- `int16_t -2` → `fe ff`: `0xFFFE`, ikiye tümleyen.
- `1.0f` → `00 00 80 3f` (`0x3F80 0000`), `0.1f` → `cd cc cc 3d` (`0x3DCC CCCD`): [3.10](#c3-310-kayan-nokta-ve-sabit-nokta-sayılar)'daki desenler.
- `"STM32F4"` 8 byte'tır: sondaki `00` dizginin bitiş işaretidir (Bölüm 6).

<b>Genişletme:</b> `hexdump()`'a bir başlangıç adresi parametresi ekle ve ofset yerine gerçek adresi yazdır (`0x2000 0000:` gibi). Bölüm 23'te kartın RAM'ini bu biçimde dökeceğiz.

---

## <a name="c3-314-teorik-değerlendirme-soruları"></a>3.14 Teorik Değerlendirme Soruları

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

### <a name="c3-cevap-anahtarı"></a>Cevap Anahtarı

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

## <a name="c3-315-uygulamalı-lab-ve-kodlama-soruları"></a>3.15 Uygulamalı Lab ve Kodlama Soruları

Çözümler: [`code/03_data_types/lab/`](../code/03_data_types/lab/). `make` hepsini derler, `make test` testli çözümleri çalıştırır.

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

<b>Lab 3.2 — Çıktıyı tahmin et.</b> [`predict.c`](../code/03_data_types/lab/predict.c) dosyasındaki 8 satırın çıktısını önce kâğıda yaz, sonra `make predict && ./predict` ile kontrol et.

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

<b>Çözüm</b> ([`sign_extend.c`](../code/03_data_types/lab/sign_extend.c)):

```c
int32_t sign_extend(uint32_t value, unsigned bits)
{
    uint32_t mask = (bits == 32u) ? 0xFFFFFFFFu : ((1u << bits) - 1u);
    uint32_t sign = 1u << (bits - 1u);

    value &= mask;
    return (int32_t)((value ^ sign) - sign);
}
```

`(value ^ sign) - sign` hilesi: işaret biti 0 ise XOR onu 1 yapar, çıkarma geri alır (değer aynı). İşaret biti 1 ise XOR onu 0 yapar, çıkarma 2<sup>N−1</sup> çıkarır; sonuç işaretsizde sarar ve `int32_t`'ye çevrilince doğru negatif sayı olur. `bits == 32` özel durumu, `1u << 32`'nin tanımsız olmasındandır ([Bölüm 4](#c4-bölüm-4--bit-düzeyinde-i̇şlemler)).

<b>Lab 3.4 — Hata bul.</b> [`bugs.c`](../code/03_data_types/lab/bugs.c)'deki üç fonksiyonun her biri yanlış sonuç veriyor. Derleyici uyarılarını ve çıktıyı oku, hataları bul.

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

<b>Çözüm</b> ([`bugs_fixed.c`](../code/03_data_types/lab/bugs_fixed.c)):

- (A) Sağ taraf `int` aritmetiğiyle hesaplanır ve `INT_MAX`'ı aşar; sonucun `uint64_t`'ye atanması çarpmanın tipini <b>değiştirmez</b>. Taşan −1 702 967 296 değeri 64 bite işaret genişletilerek atanır: 18 446 744 072 006 584 320. Düzeltme: `UINT64_C(1000) * 60u * 60u * 24u * 30u`.
- (B) `uint8_t i` en fazla 255 olur, `i < 300` hep doğrudur; `i` 255'ten 0'a sarar ve tamponun başını tekrar tekrar yazar (`count < 1000` olmasa sonsuz döngü). Düzeltme: `uint16_t i` veya `uint32_t i`.
- (C) `sum` işaretsiz: −10 eklemek 2<sup>32</sup> − 10 eklemektir ve bölme de işaretsiz yapılır. Düzeltme: `int32_t sum` ve `return (int16_t)(sum / n);`.

<b>Lab 3.5 — Q15 aritmetiği.</b> Q15 formatında `float`'tan dönüşüm (yuvarlamalı ve doymalı), çarpma ve doymalı toplama fonksiyonlarını yaz. −1 × −1 sonucunun neden özel bir durum olduğunu açıkla.

<b>Çözüm</b> ([`q15.c`](../code/03_data_types/lab/q15.c)):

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

## <a name="c3-316-mülakat-soruları-ve-cevapları"></a>3.16 Mülakat Soruları ve Cevapları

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

<b>İdeal cevap:</b> Cortex-M4F'nin FPU'su sadece tek hassasiyetlidir; `double` işlemleri yazılım kütüphanesiyle, çok daha yavaş yapılır. Zaman kritik kodda `float` kullanır, sabitlere `f` sonekini ekler, `sinf`/`sqrtf` gibi `float` fonksiyonlarını seçer, `-Wdouble-promotion` ile istemeden olan terfileri yakalarım. Kesme içinde FPU kullanmak mümkündür ama istisna girişinde FPU register'larının da stack'e yazılması gerekir (lazy stacking ile gecikme ve stack kullanımı artar; Bölüm 10). Kesin ve deterministik hesap gerekiyorsa veya FPU yoksa sabit noktalı aritmetik kullanırım.

---

<b>S11. `#define SECONDS_PER_YEAR (60 * 60 * 24 * 365)` ifadesinde bir sorun var mı? (Michael Barr / Nigel Jones klasiği)</b>

<b>İdeal cevap:</b> Değer 31 536 000'dir ve 32 bitlik `int`'e sığar, ama 16 bitlik `int`'li bir platformda taşar (tanımsız davranış). Taşınabilir yazım: `#define SECONDS_PER_YEAR (60UL * 60UL * 24UL * 365UL)`; `UL` ile hesap en az 32 bitlik `unsigned long`'da yapılır. Aynı tuzağın 32 bitte gerçekleşen hali: 30 günün milisaniyesi (`1000 * 60 * 60 * 24 * 30`) `INT_MAX`'ı aşar ([Lab 3.4](#c3-315-uygulamalı-lab-ve-kodlama-soruları)).

<b>Mülakatçı neyi ölçüyor?</b> Sabitlerin tipini ve önişlemcinin sadece metin değiştirdiğini bilmeni (makrolar Bölüm 9'da).

---

<b>S12. Bir sensörden 12 bitlik ikiye tümleyen değer geliyor. `int32_t`'ye nasıl çevirirsin?</b>

<b>İdeal cevap:</b> Önce 12 biti maskelerim, sonra işaret biti (bit 11) 1 ise 4096 çıkarırım: `v = raw & 0xFFF; if (v & 0x800) v -= 4096;`. Genel çözüm `(v ^ sign) - sign`. Alternatif olarak değeri 32 bitlik alanın en üstüne kaydırıp işaretli sağa kaydırmak (`((int32_t)(raw << 20)) >> 20`) da kullanılır, ama negatif sayıyı sağa kaydırmak C'de "implementation-defined"dır (GCC'de aritmetik kaydırma); bu yüzden ilk yöntemi tercih ederim.

---

## <a name="c3-317-kaynakça"></a>3.17 Kaynakça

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

# <a name="c4-bölüm-4--bit-düzeyinde-i̇şlemler"></a>Bölüm 4 — Bit Düzeyinde İşlemler

> <b>Bu bölümde:</b>
> - C'nin altı bit işlecini (`&`, `|`, `^`, `~`, `<<`, `>>`) ve mantıksal işleçlerden farkını öğreneceksin.
> - Register'larda bir biti kurmak, temizlemek, terslemek ve okumak için dört temel kalıbı (SET, CLEAR, TOGGLE, CHECK) yazacaksın.
> - Çok bitli alanları (MODER, AFR, PLLCFGR) diğer bitlere dokunmadan değiştirecek, ayrılmış bitleri koruyacaksın.
> - CMSIS tarzı `_Pos`/`_Msk` adlandırmasıyla kendi bit yardımcı başlığını yazacak, bu kodun Cortex-M4'te hangi tek komutlara dönüştüğünü göreceksin.
> - Kaydırma işlemlerinin tanımsız davranışlarını ve oku-değiştir-yaz'ın atomik olmamasından doğan hatayı, çözümleriyle (BSRR, bit-banding) öğreneceksin.
> - Mülakatların klasik bit bulmacalarını çözeceksin.
>
> <b>Ön koşul:</b> [Bölüm 3](#c3-bölüm-3--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim) — ikilik/onaltılık sayılar, işaretsiz tipler ve tamsayı terfisi.

---

## <a name="c4-41-bit-i̇şleçleri"></a>4.1 Bit İşleçleri

C'de bit düzeyinde çalışan altı işleç vardır. Hepsi işlenenlerini önce terfi ettirir ([3.7](#c3-37-tamsayı-terfisi-ve-olağan-aritmetik-dönüşümler)); bu yüzden register işlerinde <b>her zaman işaretsiz tiplerle</b> çalışılır.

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

### <a name="c4-bit-işleçleri-ile-mantıksal-işleçler"></a>Bit işleçleri ile mantıksal işleçler

| | Bit işleci | Mantıksal işleç |
|---|---|---|
| İşleçler | `&`, <code>&#124;</code>, `~` | `&&`, <code>&#124;&#124;</code>, `!` |
| Ne yapar? | Her bit çiftine ayrı ayrı uygular | Değerin tamamını doğru (≠ 0) / yanlış (= 0) olarak yorumlar |
| Sonuç | Bit deseni | 0 veya 1 |
| Kısa devre | Hayır, iki taraf da hesaplanır | Evet: `a && f()`'de a yanlışsa `f()` çağrılmaz |
| `0x2` ile `0x1` | `0x2 & 0x1` = 0 | `0x2 && 0x1` = 1 |
| `0x2`'nin tersi | `~0x2` = `0xFFFF FFFD` | `!0x2` = 0 |

`&` yerine `&&` yazmak derleyicinin genellikle fark etmediği, ama programın mantığını tamamen değiştiren bir hatadır.

### <a name="c4-i̇şleç-önceliği-tuzağı"></a>İşleç önceliği tuzağı

Karşılaştırma işleçleri (`==`, `!=`, `<`...) bit işleçlerinden (`&`, `^`, <code>&#124;</code>) <b>daha önceliklidir</b>:

```c
if (reg & MASK == MASK)       /* aslında: reg & (MASK == MASK)  ->  reg & 1  */
if ((reg & MASK) == MASK)     /* doğru                                       */

x = a << 2 + 1;               /* aslında: a << (2 + 1)  ->  a << 3           */
x = (a << 2) + 1;             /* doğru                                       */
```

<b>Kural:</b> Bit işlemlerini her zaman parantezle. `-Wall` bu tür ifadelerde `-Wparentheses` uyarısı verir ([Lab 4.2](#c4-412-uygulamalı-lab-ve-kodlama-soruları)).

---

## <a name="c4-42-maske-ve-dört-temel-i̇şlem"></a>4.2 Maske ve Dört Temel İşlem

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

[`bitops_demo.c`](../code/04_bitwise/bitops_demo.c) programı dört işlemi `GPIOA_MODER`'in reset değeriyle başlayan bir değişken üzerinde adım adım uygulayıp her sonucu ikilik olarak yazdırır:

![bitops_demo çıktısı: SET, CLEAR, TOGGLE, CHECK ve MODER5 alanı işlemlerinin ikilik gösterimi](../images/bitwise/01_bitops_demo.png)

```bash
cd ~/Embedded_System/code/04_bitwise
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

## <a name="c4-43-çok-bitli-alanlar-okudeğiştiryaz"></a>4.3 Çok Bitli Alanlar: Oku–Değiştir–Yaz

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

### <a name="c4-alan-formülleri"></a>Alan formülleri

| Register | Alan | Genişlik | Pin/numara y için konum | Maske |
|---|---|---|---|---|
| `GPIOx_MODER` | `MODERy` | 2 | `2y` | `3u << (2 * y)` |
| `GPIOx_OSPEEDR`, `PUPDR` | aynı | 2 | `2y` | `3u << (2 * y)` |
| `GPIOx_AFRL` (y = 0–7) | `AFRLy` | 4 | `4y` | `0xFu << (4 * y)` |
| `GPIOx_AFRH` (y = 8–15) | `AFRHy` | 4 | `4(y − 8)` | `0xFu << (4 * (y - 8))` |
| `RCC_PLLCFGR` | `PLLN` | 9 | 6 | `0x1FFu << 6` |

### <a name="c4-ayrılmış-bitlerin-reset-değeri-0-olmayabilir"></a>Ayrılmış bitlerin reset değeri 0 olmayabilir

Okuma-değiştirme-yazmanın bir faydası da ayrılmış bitleri korumasıdır. `RCC_PLLCFGR` bunun öğretici bir örneğidir:

![RM0090 RCC_PLLCFGR: reset değeri 0x2400 3010, bit 31:28 ayrılmış alanı ve "reset değerinde tutulmalı" cümlesi işaretli](../images/bitwise/rm_pllcfgr.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.2 "RCC PLL configuration register (RCC_PLLCFGR)", s. 227</sub>

- ① Reset değeri `0x2400 3010`.
- ② Bit 31:28 ayrılmış (Reserved).
- ③ "Reserved, must be kept at reset value."

Ama `0x2400 3010`'un en üst hanesi `2` = `0010`: ayrılmış <b>bit 29 reset'te 1'dir</b>. Bu register'a doğrudan `0x0740 2A04` gibi bir değer yazan kod bit 29'u sıfırlar ve belgenin kuralını çiğner. Doğru yol mevcut değeri okuyup sadece kendi alanlarını değiştirmektir; sonuç `0x2740 2A04` olur ([Lab 4.3](#c4-412-uygulamalı-lab-ve-kodlama-soruları)). Bu hata çoğu zaman hiçbir belirti vermez; ama ileride aynı yonganın yeni bir revizyonunda o bit bir anlam kazanırsa sahadaki cihaz değişen davranışla karşılaşır.

---

## <a name="c4-44-yardımcı-makrolar-ve-adlandırma"></a>4.4 Yardımcı Makrolar ve Adlandırma

Aynı kalıpları her seferinde elle yazmak hem yorucu hem hataya açıktır. Bu yüzden her projede küçük bir bit yardımcıları başlığı bulunur. Kitabın başlığı: [`bitops.h`](../code/04_bitwise/bitops.h).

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

Makrolardaki her argümanın parantez içinde olduğuna dikkat et: `BIT(n + 1)` yazıldığında `1u << (n + 1)` açılır, `1u << n + 1` değil. Makro yazmanın kuralları ve tuzakları Bölüm 9'da. Aynı işlemleri tip denetimli `static inline` fonksiyonlarla da yazabilirsin; ikisinin karşılaştırması da orada.

### <a name="c4-cmsis-adlandırması-_pos-ve-_msk"></a>CMSIS adlandırması: `_Pos` ve `_Msk`

Arm'ın CMSIS standardı ve ST'nin aygıt başlıkları her alan için iki sabit tanımlar. Kitap boyunca aynı adlandırmayı kullanacağız (kendi `stm32f407xx.h` başlığımız Bölüm 7'de):

```c
#define RCC_PLLCFGR_PLLN_Pos    6u                               /* en düşük bit  */
#define RCC_PLLCFGR_PLLN_Msk    (0x1FFu << RCC_PLLCFGR_PLLN_Pos)  /* 0x0000 7FC0   */
#define RCC_PLLCFGR_PLLSRC      (1u << 22)                       /* tek bitlik alan */

/* Kullanım */
reg = (reg & ~RCC_PLLCFGR_PLLN_Msk) | (168u << RCC_PLLCFGR_PLLN_Pos);
n   = (reg & RCC_PLLCFGR_PLLN_Msk) >> RCC_PLLCFGR_PLLN_Pos;
```

Adlar doğrudan reference manual'daki register ve alan adlarıdır; kodu okuyan kişi belgeyi açıp aynı adı arayabilir. `0x7FC0` gibi "sihirli sayılar" yerine adlı sabitler kullanmak hem okunurluğu hem de hata yakalamayı kolaylaştırır.

### <a name="c4-derleyici-bu-kalıpları-tanır"></a>Derleyici bu kalıpları tanır

Bu C kalıpları Cortex-M4'te çoğu zaman <b>tek bir komuta</b> dönüşür ([`bitops_arm.c`](../code/04_bitwise/bitops_arm.c)):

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

## <a name="c4-45-kaydırma-tuzakları"></a>4.5 Kaydırma Tuzakları

Kaydırma işleçleri C'nin tanımsız davranış barındıran köşelerinden biridir. Standardın kuralları:

![C11 standardı 6.5.7: sağ işlenen negatif veya genişliğe eşit/büyükse tanımsız; işaretli sola kaydırmada taşma tanımsız; negatif sayıyı sağa kaydırmak uygulamaya bağlı](../images/bitwise/c11_shift.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.5.7 paragraf 3–5, s. 94–95</sub>

| # | Kural | Örnek | Sonuç |
|---|---|---|---|
| ① | Kaydırma miktarı negatif ya da (terfi etmiş) sol işlenenin genişliğine eşit/büyükse <b>tanımsız</b> | `x << 32` (x 32 bit) | Tanımsız. Cortex-M'de genellikle 0, x86'da genellikle x (işlemci miktarın sadece alt 5 bitini kullanır) |
| ② | İşaretli bir değerin sola kaydırılmış sonucu tipe sığmazsa <b>tanımsız</b> | `1 << 31` | Tanımsız; doğrusu `1u << 31` |
| ③ | Negatif işaretli değeri sağa kaydırmak <b>uygulamaya bağlı</b> | `-16 >> 2` | GCC/Arm: aritmetik kaydırma, −4 |

İki tuzak daha bu kurallardan doğar:

<b>Küçük tipler önce `int`'e terfi eder.</b> `uint8_t b = 0x80;` iken `b << 24` ifadesinde b önce işaretli `int`'e çevrilir; `0x80 << 24` = `0x8000 0000` `int`'e sığmaz ve ② gereği tanımsızdır. Bir byte dizisinden 32 bitlik değer oluştururken bu yüzden önce işaretsiz geniş tipe çeviririz ([3.8](#c3-38-endianness-byte-sırası)'teki `load_be32`):

```c
uint32_t v = (uint32_t)p[0] << 24;   /* doğru */
uint32_t w = p[0] << 24;             /* p[0] >= 0x80 ise tanımsız */
```

<b>Döndürmede (rotate) 0 kaydırma.</b> `(x << n) | (x >> (32 - n))` kalıbında n = 0 iken `x >> 32` olur ve ① gereği tanımsızdır. Doğru yazım için [4.7](#c4-47-klasik-bit-bulmacaları)'deki `rotate_left`'e bak.

![shifts programı: tanımlı kaydırmaların sonuçları ve UBSan ile derlenmiş sürümün 1 << 31'de durması](../images/bitwise/04_shifts.png)

```bash
make shifts shifts-san
./shifts
./shifts-san
```

> [!TIP]
> Bit işlemlerinde kural basit: <b>işaretsiz tipler kullan</b>, sabitlere `u` ekle, küçük tipleri kaydırmadan önce `uint32_t`'ye çevir. BARR-C:2018 ve MISRA C bit işleçlerinin işaretli tiplerle kullanılmasını yasaklar.

---

## <a name="c4-46-okudeğiştiryaz-atomik-değildir"></a>4.6 Oku–Değiştir–Yaz Atomik Değildir

[1.8](#c1-18-derle-yükle-çalıştır)'de `RCC_AHB1ENR |= (1u << 3);` satırının üç komuta (oku, değiştir, yaz) dönüştüğünü gördük. Bu üç komutun arasına bir <b>kesme</b> girerse ne olur?

### <a name="c4-hata-senaryosu"></a>Hata senaryosu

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

### <a name="c4-çözüm-1--donanımın-atomik-registerları-bsrr"></a>Çözüm 1 — Donanımın atomik register'ları: BSRR

ST bu sorunu GPIO için donanımda çözmüştür:

![RM0090 Bölüm 8.3: GPIOx_BSRR'nin amacı, GPIO register'larına atomik oku/değiştir erişimi sağlamak ve okuma ile değiştirme arasında IRQ riskini ortadan kaldırmaktır](../images/bitwise/rm_gpio_atomic.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.3 "GPIO functional description", s. 270</sub>

`BSRR`'ye yazmak için önce okumak gerekmez ([2.5](#c2-25-register-açıklamasını-okumak)): 0 yazılan bitler etkisizdir. Tek bir `STR` komutu sadece istenen pini değiştirir; arada kesme girecek "boşluk" yoktur.

### <a name="c4-çözüm-2--bit-banding"></a>Çözüm 2 — Bit-banding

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

### <a name="c4-üç-yolu-karşılaştırmak"></a>Üç yolu karşılaştırmak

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

- <b>Kesmeleri kısa süre kapatmak</b> (kritik bölge): `__disable_irq(); reg |= m; __enable_irq();` (Bölüm 17).
- <b>Bit-banding</b>: sadece Cortex-M3/M4'te ve sadece ilk 1 MB'lık bölgelerde vardır; Cortex-M0, M7 ve M33'te yoktur.
- <b>LDREX/STREX</b> (özel yükle/sakla) komutlarıyla kilitsiz güncelleme (Bölüm 32).
- Register'a sadece tek bir yerden (ya sadece ana döngüden ya sadece kesmeden) yazacak şekilde tasarım yapmak.

> [!IMPORTANT]
> `volatile` bu sorunu <b>çözmez</b>. `volatile` derleyicinin okuma ve yazmaları silmesini veya birleştirmesini engeller ([Bölüm 5](#c5-bölüm-5--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)); ama oku-değiştir-yaz yine üç ayrı komuttur. Mülakatlarda "volatile atomikliği garanti eder mi?" sorusunun cevabı <b>hayır</b>dır.

---

## <a name="c4-47-klasik-bit-bulmacaları"></a>4.7 Klasik Bit Bulmacaları

Gömülü yazılım mülakatlarının canlı kodlama bölümünde en sık sorulan problemler bit bulmacalarıdır: kısa sürede yazılır, kenar durumları vardır ve adayın bit düşüncesini doğrudan gösterir. Hepsi testleriyle birlikte [`puzzles.c`](../code/04_bitwise/puzzles.c) dosyasında.

### <a name="c4-kurulu-bitleri-saymak-popcount"></a>Kurulu bitleri saymak (popcount)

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

Cortex-M4'te bir "popcount" komutu yoktur; GCC'nin `__builtin_popcount()` fonksiyonu bir kütüphane çağrısına (`__popcountsi2`) dönüşür. Çok sık kullanılıyorsa tablo yöntemi ([Lab 4.5](#c4-412-uygulamalı-lab-ve-kodlama-soruları)) daha hızlıdır.

### <a name="c4-2nin-kuvveti-mi"></a>2'nin kuvveti mi?

2'nin kuvvetlerinin tek bir 1 biti vardır; o biti silince sıfır kalır. Sıfırı ayrıca dışarıda bırakmak gerekir:

```c
int is_power_of_two(uint32_t x)
{
    return x != 0u && (x & (x - 1u)) == 0u;
}
```

### <a name="c4-en-düşük-kurulu-bit"></a>En düşük kurulu bit

İkiye tümleyende `-x = ~x + 1` olduğu için `x & -x` sadece en düşük 1 bitini bırakır: `0x58 & -0x58` = `0x08`. İşaretsiz tipte `-x` yazmak tanımlıdır ve aynı sonucu verir (2<sup>32</sup> − x).

### <a name="c4-bitleri-ters-çevirmek"></a>Bitleri ters çevirmek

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

GCC bu döngüyü tanımaz; ama Cortex-M3/M4/M7'de bu işi yapan tek bir komut vardır: <b>`RBIT`</b> ([3.8](#c3-38-endianness-byte-sırası)'teki PM0214 alıntısının son satırı). Kitabın kodu ARM için derlendiğinde inline assembly ile bu komutu kullanır (CMSIS'te `__RBIT()`; inline assembly Bölüm 10'da):

```c
#if defined(__arm__)
    uint32_t r;
    __asm__("rbit %0, %1" : "=r"(r) : "r"(x));
    return r;
#endif
```

### <a name="c4-döndürme-eşlik-en-yüksek-bit"></a>Döndürme, eşlik, en yüksek bit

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

`parity`, her adımda 32 biti ikiye katlayıp XOR'lar; sonunda bütün bitlerin XOR'u (yani 1 sayısının tek/çift olduğu) bit 0'da kalır. UART'ın parite biti (Bölüm 23) tam olarak budur. `__builtin_clz` baştaki sıfırları sayar (count leading zeros); `x = 0` için tanımsız olduğu için bu durum ayrıca kontrol edilir.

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

## <a name="c4-48-özet"></a>4.8 Özet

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

## <a name="c4-49-karşılaşılabilecek-problemler"></a>4.9 Karşılaşılabilecek Problemler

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

## <a name="c4-410-mini-proje"></a>4.10 Mini Proje

### <a name="c4-gereksinim"></a>Gereksinim

Bir register değerini reference manual'daki alanlarına ayırıp her alanın değerini ve anlamını yazan <b>`regdecode`</b> komut satırı aracını yaz:

```bash
./regdecode RCC_PLLCFGR 0x24003010
```

Hata ayıklarken GDB'den okuduğun bir register değerini (`x/wx` ile, [2.14](#c2-214-mini-proje)) bu araçla anında çözebileceksin. Yeni bir register eklemek <b>kodu değiştirmeden</b>, sadece bir tabloya satır ekleyerek yapılabilmeli.

### <a name="c4-tasarım"></a>Tasarım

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

`GPIOx_MODER` gibi her pin için aynı alanın tekrarlandığı register'lar için `repeat` alanı kullanılır: 16 pin × 2 bit. (`struct` ve diziler Bölüm 6 ve 7'de ayrıntılı anlatılıyor; burada sadece veri tutmak için kullanılıyorlar.)

### <a name="c4-kod"></a>Kod

Bölümün kodu: [`code/04_bitwise/regdecode/regdecode.c`](../code/04_bitwise/regdecode/regdecode.c). İşin kalbi tek bir fonksiyon:

```c
static uint32_t extract(uint32_t value, unsigned hi, unsigned lo)
{
    unsigned width = hi - lo + 1u;
    uint32_t mask = (width == 32u) ? 0xFFFFFFFFu : ((1u << width) - 1u);
    return (value >> lo) & mask;
}
```

32 bitlik alan özel durumu yine `1u << 32`'nin tanımsız olmasından ([4.5](#c4-45-kaydırma-tuzakları)).

### <a name="c4-test"></a>Test

![regdecode çıktısı: RCC_PLLCFGR'nin reset değeri ve 168 MHz değeri, USART_SR'nin reset değeri](../images/bitwise/07_regdecode.png)

```bash
cd ~/Embedded_System/code/04_bitwise/regdecode
make
./regdecode RCC_PLLCFGR 0x24003010
./regdecode RCC_PLLCFGR 0x27402A04
./regdecode USART_SR 0xC0
```

Sonuçları belgeyle karşılaştır:

- Reset değeri: PLL girişi HSI (16 MHz), M = 16 → 1 MHz, N = 192 → 192 MHz VCO, P = 2 → 96 MHz.
- `0x2740 2A04`: HSE (8 MHz), M = 4, N = 168, P = 2, Q = 7 → Bölüm 15'te kuracağımız 168 MHz ayarı ([Lab 4.3](#c4-412-uygulamalı-lab-ve-kodlama-soruları)).
- `USART_SR` reset değeri `0xC0`: TXE ve TC 1, yani gönderme tamponu boş ve iletim tamamlanmış durumda.

![regdecode ile GPIOA_MODER reset değerinin pin pin çözülmesi](../images/bitwise/08_regdecode_moder.png)

<b>Genişletme:</b> `GPIOx_AFRL` ve `RCC_CFGR` register'larını tabloya ekle. Bölüm 2'de öğrendiğin erişim tiplerini (`rw`, `rc_w1`...) de alan tanımına ekleyip çıktıda göster.

---

## <a name="c4-411-teorik-değerlendirme-soruları"></a>4.11 Teorik Değerlendirme Soruları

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

### <a name="c4-cevap-anahtarı"></a>Cevap Anahtarı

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

## <a name="c4-412-uygulamalı-lab-ve-kodlama-soruları"></a>4.12 Uygulamalı Lab ve Kodlama Soruları

Çözümler: [`code/04_bitwise/lab/`](../code/04_bitwise/lab/). `make` hepsini derler, `make test` testli çözümleri çalıştırır.

<b>Lab 4.1 — Kâğıt üzerinde.</b> `reg = 0x0000 F0F0` iken her satırın sonucunu (birbirinden bağımsız olarak) onaltılık yaz.

```c
reg |= (1u << 0) | (1u << 31);           /* (a) */
reg &= ~0x00F0u;                         /* (b) */
reg ^= 0xFFFFu;                          /* (c) */
reg = (reg & ~(0xFu << 8)) | (0x5u << 8);/* (d) */
(reg >> 12) & 0xFu;                      /* (e) okunan değer */
```

<b>Çözüm:</b> (a) `0x8000 F0F1`, (b) `0x0000 F000`, (c) `0x0000 0F0F`, (d) `0x0000 F5F0`, (e) `0xF`.

<b>Lab 4.2 — Maskeleme hatalarını düzelt.</b> [`mask_bugs.c`](../code/04_bitwise/lab/mask_bugs.c)'deki beş yardımcı fonksiyonun hepsi testten geçemiyor. Derleyici uyarısını ve test çıktısını kullanarak hataları bul.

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

<b>Çözüm</b> ([`mask_fixed.c`](../code/04_bitwise/lab/mask_fixed.c)):

- (A) Temizlemek AND ister: `reg & ~(1u << n)`.
- (B) Alan önce temizlenmeli ve değer maskelenmeli: <code>(reg & ~(0xFu &lt;&lt; 8)) &#124; ((v & 0xFu) &lt;&lt; 8)</code>.
- (C) `==` önce hesaplanır: `1u << 4 == 1u << 4` = 1, ifade `reg & 1` olur. Doğrusu `(reg & (1u << 4)) != 0`.
- (D) Sonuç 0 veya 2<sup>n</sup>'dir: `(reg >> n) & 1u`.
- (E) Terslemek XOR'dur: `reg ^ (1u << n)`.

<b>Lab 4.3 — `RCC_PLLCFGR` makroları.</b> [4.3](#c4-43-çok-bitli-alanlar-okudeğiştiryaz)'teki register açıklamasını kullanarak `PLLM`, `PLLN`, `PLLP`, `PLLSRC`, `PLLQ` için `_Pos`/`_Msk` makrolarını yaz. Ardından:

1. Mevcut register değerini, M, N, P, Q ve kaynak bilgisini alıp yeni değeri döndüren `pllcfgr_make()` fonksiyonunu yaz. `PLLP` alanının kodlamasına dikkat et (00 = /2, 01 = /4...). Ayrılmış bitler korunmalı.
2. Register değerinden VCO giriş, VCO, sistem ve USB frekanslarını hesaplayan `pllcfgr_decode()` fonksiyonunu yaz.
3. HSE = 8 MHz ile 168 MHz sistem saati ve 48 MHz USB saati veren değerleri bul. VCO girişi 1–2 MHz, VCO 100–432 MHz aralığında olmalı.

<b>Çözüm</b> ([`pllcfgr.c`](../code/04_bitwise/lab/pllcfgr.c)): M = 4 (8 / 4 = 2 MHz, ST'nin önerdiği değer), N = 168 (VCO 336 MHz), P = 2 (168 MHz), Q = 7 (48 MHz).

```c
reg |= ((uint32_t)(p / 2u - 1u) << RCC_PLLCFGR_PLLP_Pos) & RCC_PLLCFGR_PLLP_Msk;  /* 2,4,6,8 -> 0..3 */
```

![pllcfgr programının çıktısı: reset değerinden ve 168 MHz değerinden hesaplanan frekanslar](../images/bitwise/10_lab_pllcfgr.png)

Hesapta önce bölüp (`in / m`, 2 MHz) sonra çarpmak (`× n`) 32 bitlik taşmayı önler: 8 000 000 × 168 = 1,3 milyar, sığar ama sınırda; 16 MHz × 432 sığmaz.

<b>Lab 4.4 — Genel alan fonksiyonları.</b> Herhangi bir `[hi:lo]` aralığı için `bits_mask()`, `field_extract()` ve `field_insert()` fonksiyonlarını yaz. Tek bitlik (`[5:5]`), tam genişlikli (`[31:0]`) alanlarda ve alana sığmayan değerlerde doğru çalışmalı.

<b>Çözüm</b> ([`fields.c`](../code/04_bitwise/lab/fields.c)):

```c
uint32_t bits_mask(unsigned hi, unsigned lo)
{
    unsigned width = hi - lo + 1u;
    uint32_t ones = (width >= 32u) ? 0xFFFFFFFFu : ((1u << width) - 1u);
    return ones << lo;
}
```

<b>Lab 4.5 — Tablo ile hızlandırma.</b> 16 elemanlı (nibble) tablolarla `popcount` ve `reverse_byte` fonksiyonlarını yaz; `reverse_byte` ile 32 bitlik ters çevirme yap. Tablo yöntemiyle döngü yöntemini bellek ve hız açısından karşılaştır.

<b>Çözüm</b> ([`lookup.c`](../code/04_bitwise/lab/lookup.c)): 16 byte'lık tablo her nibble'ı tek erişimle işler; 32 bit için popcount en çok 8, ters çevirme 8 tablo erişimi gerektirir. 256 elemanlı tablo erişim sayısını yarıya indirir ama 256 byte Flash harcar. Cortex-M4'te ters çevirme için `RBIT` her ikisinden de iyidir; tablo yöntemi Cortex-M0 gibi bu komutun olmadığı çekirdeklerde anlamlıdır.

---

## <a name="c4-413-mülakat-soruları-ve-cevapları"></a>4.13 Mülakat Soruları ve Cevapları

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

<b>İdeal cevap:</b> Döngü yöntemi ([4.7](#c4-47-klasik-bit-bulmacaları)). Ardından iyileştirmeleri söylemek: "Böl ve yönet" yöntemi 5 adımda yapar (`x = ((x >> 1) & 0x55555555) | ((x & 0x55555555) << 1)`, sonra 2'şer, 4'er, 8'er, 16'şar bit takası); tablo yöntemi byte başına bir erişim; Cortex-M3/M4/M7'de tek `RBIT` komutu (CMSIS `__RBIT()`).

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

<b>İdeal cevap:</b> Maske makroları. Bit-field'ların bellekteki sırası, hizalaması ve erişim genişliği C standardında derleyiciye bırakılmıştır; derleyiciden derleyiciye değişebilir. Ayrıca her bit-field ataması derleyicinin ürettiği bir oku-değiştir-yaz'dır ve birden fazla alanı tek yazmada değiştirmek (bazı register'lar bunu gerektirir) mümkün olmaz. CMSIS ve ST başlıkları da bu yüzden struct + `_Pos`/`_Msk` makrosu kullanır. Bit-field'ları sadece taşınabilirliğin önemli olmadığı, yazılım içi veri yapılarında kullanırım (ayrıntısı Bölüm 7).

---

<b>S10. Bir sayının tek mi çift mi olduğunu, 8'e bölümünü ve 8'e göre kalanını bit işlemleriyle bul.</b>

<b>İdeal cevap:</b> Tek/çift: `x & 1u`. 8'e bölüm: `x >> 3`. Kalan: `x & 7u`. Bunlar sadece <b>işaretsiz</b> sayılar ve 2'nin kuvvetleri için geçerlidir; negatif işaretli sayılarda `-7 >> 3` = −1 iken `-7 / 8` = 0 ve `-7 & 7` = 1 iken `-7 % 8` = −7'dir. Modern derleyiciler `x / 8`'i zaten kaydırmaya çevirir; okunur olan `/` ve `%`'yi yazmak, işaretli sayılarda doğru sonucu da garanti eder. Ring buffer'larda (Bölüm 24) boyutu 2'nin kuvveti seçip `index & (SIZE - 1)` kullanmak bu yüzden yaygındır.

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

## <a name="c4-414-kaynakça"></a>4.14 Kaynakça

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

# <a name="c5-bölüm-5--volatile-const-static-extern-anahtar-kelimeler-ve-bellek"></a>Bölüm 5 — `volatile`, `const`, `static`, `extern`: Anahtar Kelimeler ve Bellek

> <b>Bu bölümde:</b>
> - Bir değişkenin Flash'ta mı RAM'de mi, `.text`, `.rodata`, `.data`, `.bss` bölümlerinden hangisinde yaşadığını `nm`, `size` ve `objdump` ile göreceksin.
> - `volatile` olmadan derleyicinin -O2'de bir bekleme döngüsünü sonsuz döngüye çevirdiğini, bir register yazmasını sildiğini gerçek Cortex-M4 koduyla göreceksin.
> - `volatile`'ın üç kullanım yerini ve <b>çözmediği</b> sorunları (atomiklik, sıralama) öğreneceksin.
> - `const`'un Flash'a yerleşimini, işaretçilerle birlikte okunmasını ve `const volatile`'ı çözeceksin.
> - `static`'in üç farklı anlamını, `extern` ile değişken paylaşmayı ve linker'ın "undefined reference", "multiple definition" hatalarını öğreneceksin.
> - SysTick kesmesiyle çalışan bir LED programını önce `volatile`'sız (donuyor), sonra `volatile`'lı (çalışıyor) yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı) — ilk program ve vektör tablosu, [Bölüm 3](#c3-bölüm-3--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim) — tipler, [Bölüm 4](#c4-bölüm-4--bit-düzeyinde-i̇şlemler) — oku-değiştir-yaz'ın atomik olmaması.

---

## <a name="c5-51-bir-değişken-bellekte-nerede-yaşar"></a>5.1 Bir Değişken Bellekte Nerede Yaşar?

Masaüstü programlarında değişkenlerin nerede durduğu pek düşünülmez. Mikrodenetleyicide ise iki çok farklı bellek vardır: kalıcı ama yazması zahmetli <b>Flash</b> (1 MB) ve hızlı ama sınırlı, elektrik kesilince silinen <b>SRAM</b> (192 KB). Derleyici her değişkeni ve fonksiyonu bir <b>bölüme</b> (section) koyar, linker bu bölümleri belleğe yerleştirir:

| Bölüm | İçinde ne var? | Nerede? | Örnek |
|---|---|---|---|
| `.text` | Makine kodu (fonksiyonlar) | Flash | `int main(void) { ... }` |
| `.rodata` | Salt okunur veri: `const` global diziler, metin sabitleri | Flash | `const uint8_t table[256]`, `"STM32F407"` |
| `.data` | İlk değeri sıfırdan farklı global ve `static` değişkenler | RAM'de çalışır, ilk değerleri Flash'ta saklanır | `uint32_t boot_count = 7;` |
| `.bss` | İlk değeri olmayan veya 0 olan global ve `static` değişkenler | RAM, açılışta sıfırlanır | `uint32_t error_count;` |
| stack | Fonksiyonların yerel değişkenleri, dönüş adresleri | RAM'in sonundan aşağı büyür | `uint32_t local[4];` |
| heap | `malloc` ile ayrılan bellek | RAM (varsa) | Bölüm 8 |

Teori yerine doğrudan bakalım. [`sections.c`](../code/05_keywords/sections/sections.c) farklı türde değişkenler tanımlıyor:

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

Bu programı derleyip linker'ın hangi adresi verdiğine bakıyoruz. Bu bölümden itibaren kodlar, `.data`'yı kopyalayıp `.bss`'i sıfırlayan biraz daha gelişmiş bir startup ve linker script kullanıyor ([`code/05_keywords/common/`](../code/05_keywords/common/)); ikisinin ayrıntısı Bölüm 13 ve 14'te.

![sections programının boyutu ve nm çıktısı: her sembolün adresi, boyutu ve bölümü](../images/keywords/01_sections.png)

```bash
cd ~/Embedded_System/code/05_keywords/sections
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
- `banner` (bir işaretçi) `.data`'da, RAM'de; gösterdiği `"STM32F407"` metni ise `.rodata`'da, Flash'ta. `const char *` "gösterilen karakterler const" demektir, işaretçinin kendisi değil ([5.4](#c5-54-const-salt-okunur)).
- `file_local` listede <b>hiç yok</b>. `static` olduğu için başka dosya onu göremez; bu dosyada da hiç değiştirilmiyor. Derleyici bunu fark edip değişkeni tamamen silmiş, yerine doğrudan 3 sabitini kullanmış. `static`, derleyiciye optimizasyon için çok değerli bir bilgi verir ([5.5](#c5-55-static-üç-farklı-anlam)).

### <a name="c5-size-ve-bölüm-başlıkları"></a>`size` ve bölüm başlıkları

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

[Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'deki en küçük startup bu iki döngüyü içermediği için global değişken kullanmamıştık. C standardı, statik ömürlü bir değişkenin değerinin programın başında hazır olmasını şart koşar ([5.7](#c5-57-kapsam-ömür-ve-bağlantı)); işletim sistemsiz bir sistemde bu vaadi yerine getiren <b>senin startup kodundur</b>.

> [!TIP]
> RAM kıt bir kaynaktır. Değişmeyecek her tabloyu `const` yap: `.data`'dan `.rodata`'ya geçer, RAM kullanımı düşer ve startup'ın kopyalama süresi kısalır. 256 byte'lık `crc_table` `const` olmasaydı 256 byte Flash <b>ve</b> 256 byte RAM harcardı.

---

## <a name="c5-52-volatile-derleyiciye-bu-değer-senin-bilmediğin-yollarla-değişir-demek"></a>5.2 `volatile`: Derleyiciye "Bu Değer Senin Bilmediğin Yollarla Değişir" Demek

### <a name="c5-derleyicinin-hakkı-as-if-kuralı"></a>Derleyicinin hakkı: "as-if" kuralı

C standardı derleyiciye büyük bir serbestlik tanır: Program, <b>gözlemlenebilir davranışı</b> aynı kaldığı sürece istediği gibi dönüştürülebilir ("as-if" kuralı). Optimizasyon yapan bir derleyici bu yüzden:

- Bir değişkeni bir kez okuyup değerini register'da tutar, tekrar tekrar bellekten okumaz.
- Sonucu hiç kullanılmayan hesapları ve "boş" döngüleri siler.
- Art arda iki yazmanın ilkini, ikincisi onu ezeceği için siler.
- Bellek erişimlerinin sırasını değiştirir.

Masaüstü programında bunların hepsi zararsız ve faydalıdır. Ama derleyici sadece <b>kendi gördüğü kodu</b> bilir. Bir değişkeni bir kesme fonksiyonu, bir DMA denetleyicisi veya donanımın kendisi değiştiriyorsa (bir durum register'ı gibi), derleyicinin varsayımları yanlış olur.

<b>`volatile`</b> bu varsayımları kaldırır. C standardı şöyle der:

![C11 standardı 6.7.3p6-7, örnek ve dipnot 134: const nesneyi değiştirmek tanımsızdır; volatile nesneye her erişim soyut makinenin kurallarına göre yapılmalıdır; volatile bellek eşlemeli giriş/çıkış portu veya kesme fonksiyonunun eriştiği nesne için kullanılır](../images/keywords/c11_volatile.png)

<sub>Kaynak: ISO/IEC 9899:201x (C11) taslağı N1570, §6.7.3 paragraf 6–7, örnek 1 ve dipnot 134, s. 122</sub>

- ① `const` bir nesneyi `const` olmayan bir yoldan değiştirmeye çalışmak tanımsız davranıştır ([5.4](#c5-54-const-salt-okunur)).
- ② `volatile` bir nesne "uygulamanın bilmediği yollarla değiştirilebilir"; ona yapılan her erişim kaynak koddaki gibi, <b>tam olarak yazıldığı kadar ve yazıldığı sırada</b> değerlendirilmelidir.
- ③ Standardın kendi örneği: `extern const volatile int real_time_clock;` (sadece okunan ama donanımın sürekli değiştirdiği bir saat).
- ④ Dipnot: `volatile`, <b>bellek eşlemeli bir giriş/çıkış portu</b> veya <b>asenkron bir kesme fonksiyonunun eriştiği nesne</b> için kullanılır; böyle nesnelere yapılan işlemler "optimize edilip atılamaz".

### <a name="c5-dört-örnek-gerçek-cortex-m4-kodu"></a>Dört örnek, gerçek Cortex-M4 kodu

[`volatile_demo.c`](../code/05_keywords/volatile/volatile_demo.c) aynı işi `volatile`'lı ve `volatile`'sız iki sürümle yazıyor; `-O2` ile derleyip karşılaştıralım.

<b>1. Bir bayrağı beklemek.</b> Bir kesmenin veya donanımın 1 yapacağı bayrağı bekleyen döngü:

```c
uint32_t ready_plain;
volatile uint32_t ready_vol;

void wait_plain(void) { while (ready_plain == 0u) { } }
void wait_vol(void)   { while (ready_vol == 0u) { } }
```

![wait_plain bayrağı bir kez okuyup kendine dallanan sonsuz döngüye dönüşür; wait_vol bayrağı her turda yeniden okur](../images/keywords/03_wait_flag.png)

```bash
cd ~/Embedded_System/code/05_keywords/volatile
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

<b>4. Bir durum register'ını iki kez okumak.</b> `read_twice_plain` register'ı bir kez okuyup sonucu ikiyle çarpıyor (`lsls r0, r0, #1`). Donanım register'larında <b>her okumanın bir anlamı vardır</b>: bir sonraki okumada değer değişmiş olabilir ve bazı register'larda okumanın kendisi bir etki yaratır (USART'ın `SR`'den sonra `DR`'yi okuyarak bayrak temizleme sırası, Bölüm 23). `volatile`'lı sürüm iki ayrı `ldr` yapıyor.

> [!NOTE]
> `-O0` ile derlediğinde dört örneğin hepsi `volatile`'sız da "doğru" çalışır, çünkü optimizasyon yapılmaz. Bu, `volatile` hatalarının en sinsi yanıdır: debug derlemede (`-O0`) her şey çalışır, release derlemede (`-O2`) cihaz kilitlenir. `make O=0` ile kendin dene.

---

## <a name="c5-53-volatile-ne-zaman-kullanılır-neyi-çözmez"></a>5.3 `volatile` Ne Zaman Kullanılır, Neyi Çözmez?

### <a name="c5-üç-kullanım-yeri"></a>Üç kullanım yeri

| Durum | Neden? | Örnek |
|---|---|---|
| <b>Donanım register'ları</b> | Değeri donanım değiştirir; yazmaların ve okumaların her birinin bir etkisi vardır | `#define GPIOD_ODR (*(volatile uint32_t *)0x40020C14u)` |
| <b>Kesme ile ana kod arasında paylaşılan değişkenler</b> | Kesme, derleyicinin "görmediği" bir anda değeri değiştirir | `static volatile uint32_t g_ticks;` |
| <b>Birden fazla görev (RTOS) veya DMA ile paylaşılan bellek</b> | Başka bir yürütme bağlamı veya bus master değeri değiştirir | DMA'nın doldurduğu tampon, görevler arası bayrak (Bölüm 29, 33) |

Bir de daha nadir bir kullanım: `setjmp`/`longjmp` arasında değeri korunması gereken yerel değişkenler.

### <a name="c5-volatile-ile-işaretçiler"></a>`volatile` ile işaretçiler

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
| `*( ... )` | O adresteki değeri al: okunabilir ve yazılabilir bir nesne (Bölüm 6) |

### <a name="c5-volatile-atomiklik-sağlamaz"></a>`volatile` atomiklik sağlamaz

[4.6](#c4-46-okudeğiştiryaz-atomik-değildir)'da gördüğümüz yarış durumu `volatile` ile düzelmez. `volatile`'ın garantisi şudur: her erişim <b>yapılır</b> ve kaynak koddaki sıradadır. Ama `g_counter++` yine üç komuttur (oku, artır, yaz) ve arasına kesme girebilir:

```c
static volatile uint32_t g_counter;

void TIM2_IRQHandler(void) { g_counter++; }   /* kesme */
void main_loop(void)       { g_counter++; }   /* ana kod: oku-artır-yaz, kesilebilir */
```

Ana kod `g_counter`'ı okuduktan sonra kesme gelir ve onu artırırsa, ana kod eski değerin bir fazlasını yazar; kesmenin artırması kaybolur. Çözüm: kritik bölge (kesmeleri kısa süre kapatmak), `LDREX/STREX` ile atomik işlem, C11 `_Atomic` ([5.8](#c5-58-kısaca-register-restrict-inline-_atomic)) veya tasarımı "her değişkene tek bir yer yazar" kuralıyla yapmak.

Daha da sinsi bir durum: 32 bitlik işlemcide 64 bitlik bir değişkeni okumak <b>tek bir işlem değildir</b>. Bu durum [Lab 5.4](#c5-513-uygulamalı-lab-ve-kodlama-soruları)'te gerçek derleyici çıktısıyla inceleniyor.

### <a name="c5-volatile-sıralamayı-da-tam-garanti-etmez"></a>`volatile` sıralamayı da tam garanti etmez

`volatile` erişimler kendi aralarında yeniden sıralanmaz. Ama derleyici <b>volatile olmayan</b> erişimleri volatile olanların önüne veya arkasına taşıyabilir. Tipik hata, bir DMA tamponunu doldurup DMA'yı başlatan koddur:

```c
uint8_t buf[64];                     /* volatile değil */
fill(buf);                           /* tampona yaz */
DMA_S0CR |= DMA_SxCR_EN;             /* volatile: DMA'yı başlat */
```

Derleyici `buf`'a yazmaları `EN` bitinin yazılmasından sonraya taşıyabilir (veya bir kısmını register'da bekletebilir); DMA eksik veriyi gönderir. Çözüm bir <b>bellek bariyeri</b>dir: derleyici için `__asm__ volatile("" ::: "memory")`, işlemci ve bus için `DMB`/`DSB` komutları (CMSIS'te `__DMB()`, `__DSB()`). Ayrıntısı Bölüm 17 ve 29'da.

> [!IMPORTANT]
> Mülakat cümlesi: <b>"`volatile` görünürlük (visibility) sağlar, atomiklik (atomicity) ve sıralama (ordering) sağlamaz."</b> Derleyiciye "bu değişkeni önbelleğe alma, her erişimi yap" der; eşzamanlı erişimi güvenli hale getirmez.

### <a name="c5-her-şeyi-volatile-yapmak-çözüm-değildir"></a>Her şeyi `volatile` yapmak çözüm değildir

`volatile`, derleyicinin optimizasyonlarını o değişken için kapatır; gereksiz yere kullanmak kodu yavaşlatır ve büyütür. Mini projede `volatile`'lı program 308, `volatile`'sız program 264 byte çıkacak. Bir kural olarak: `volatile`'ı sadece derleyicinin bilmediği bir değiştiricisi olan nesnelere koy, kesme ile paylaşılan değişkeni ise fonksiyon içinde yerel bir kopyaya alıp onunla çalış ([Lab 5.3](#c5-513-uygulamalı-lab-ve-kodlama-soruları)).

---

## <a name="c5-54-const-salt-okunur"></a>5.4 `const`: Salt Okunur

`const` "bu nesneyi değiştirmeyeceğim" sözüdür. İki faydası vardır: derleyici yanlışlıkla değiştirme girişimini derleme anında yakalar ve statik ömürlü `const` nesneler <b>Flash'a</b> yerleştirilir.

### <a name="c5-flasha-yerleşim"></a>Flash'a yerleşim

```c
const uint8_t crc_table[256] = { ... };   /* .rodata, Flash, 0 byte RAM          */
uint8_t       crc_table[256] = { ... };   /* .data, 256 byte Flash + 256 byte RAM */
```

Konfigürasyon tabloları, font bitmap'leri, sinüs tabloları, metinler... hepsi `const` olmalı. [5.1](#c5-51-bir-değişken-bellekte-nerede-yaşar)'deki `nm` çıktısında `crc_table`'ın `0x0800 0104` adresinde, Flash'ta olduğunu gördük.

> [!WARNING]
> `const` bir nesneyi işaretçi dönüşümüyle (`*(uint8_t *)&crc_table[0] = 5;`) değiştirmeye çalışmak tanımsız davranıştır ([5.2](#c5-52-volatile-derleyiciye-bu-değer-senin-bilmediğin-yollarla-değişir-demek)'deki alıntıda ①). Bilgisayarda bu genellikle "segmentation fault" ile biter; Cortex-M4'te Flash'a sıradan bir `STR` komutuyla yazmak sessizce etkisiz kalır veya bir BusFault üretir (Bölüm 30). Aynı durum metin sabitleri için de geçerlidir: `char *s = "abc"; s[0] = 'x';` tanımsızdır; `const char *s` yaz.

### <a name="c5-const-ile-işaretçiler"></a>`const` ile işaretçiler

[5.3](#c5-53-volatile-ne-zaman-kullanılır-neyi-çözmez)'teki sağdan sola okuma kuralı `const` için de geçerli:

| Bildirim | Okuma | İşaretçiyi değiştirebilir miyim? | Gösterilen değeri değiştirebilir miyim? |
|---|---|---|---|
| `const uint32_t *p` | const uint32_t'ye işaretçi | Evet | Hayır |
| `uint32_t const *p` | (aynısı) | Evet | Hayır |
| `uint32_t *const p` | uint32_t'ye const işaretçi | Hayır | Evet |
| `const uint32_t *const p` | const uint32_t'ye const işaretçi | Hayır | Hayır |

En sık kullanılan biçim fonksiyon parametrelerindedir: `void uart_send(const uint8_t *data, size_t len);` imzası, fonksiyonun tamponu değiştirmeyeceğini hem okura hem derleyiciye söyler. Bu yüzden `const` bir dizi de güvenle verilebilir. Buna <b>const-correctness</b> denir ve iyi bir sürücü API'sinin işaretidir.

Hangi satırın derlenmeyeceğini [Lab 5.2](#c5-513-uygulamalı-lab-ve-kodlama-soruları)'de derleyicinin hata mesajlarıyla göreceksin.

### <a name="c5-const-volatile-çelişki-değil"></a>`const volatile`: Çelişki değil

İkisi bir arada kullanılabilir mi? Evet; anlamları farklı eksenlerdedir:

- `const`: <b>Benim kodum</b> bu nesneyi değiştirmeyecek.
- `volatile`: <b>Başka biri</b> (donanım) bu nesneyi değiştirebilir.

Salt okunur bir donanım register'ı tam olarak budur. Örneğin `USART_SR`'nin `TXE` biti `r` (salt okunur) erişim tipindedir ([2.5](#c2-25-register-açıklamasını-okumak)), ama değeri donanım tarafından sürekli değişir:

```c
volatile const uint32_t *const USART2_SR = (volatile const uint32_t *)0x40004400u;

while ((*USART2_SR & (1u << 7)) == 0u) { }   /* TXE'yi bekle: her turda okunur */
*USART2_SR = 0;                              /* derleme hatası: salt okunur */
```

[5.2](#c5-52-volatile-derleyiciye-bu-değer-senin-bilmediğin-yollarla-değişir-demek)'teki C11 örneği de aynı fikirdir: `extern const volatile int real_time_clock;`. CMSIS başlıkları bunun için `__I` (`volatile const`), `__O` (`volatile`, sadece yazılır), `__IO` (`volatile`) makrolarını tanımlar; Bölüm 7'de kendi başlığımızda kullanacağız.

### <a name="c5-const-cde-sabit-ifade-değildir"></a>`const` C'de "sabit ifade" değildir

C'de (C++'ın aksine) `const int N = 10;` bir <b>derleme anı sabiti</b> sayılmaz: statik ömürlü bir dizinin boyutu, `case` etiketi veya bit-field genişliği olarak kullanılamaz. Bunlar için `#define`, `enum` veya C23'teki `constexpr` kullanılır:

| Yöntem | Tip denetimi | Hata ayıklayıcıda görünür mü? | Dizi boyutu olabilir mi? | Bellek |
|---|---|---|---|---|
| `#define N 10` | Yok (metin değiştirme) | Hayır | Evet | Yok |
| `enum { N = 10 };` | `int` | Evet | Evet | Yok |
| `static const int N = 10;` | Var | Evet | Hayır (C'de) | Optimizasyonla genellikle yok |

---

## <a name="c5-55-static-üç-farklı-anlam"></a>5.5 `static`: Üç Farklı Anlam

`static` C'nin en çok anlam yüklenmiş anahtar kelimesidir. Nerede kullanıldığına göre üç farklı iş yapar:

| Nerede? | Anlamı | Ne değişir? |
|---|---|---|
| <b>Fonksiyon içindeki değişken</b> | Statik saklama süresi | Değişken stack'te değil `.data`/`.bss`'te yaşar; değeri çağrılar arasında korunur; <b>ilk değeri programın başında bir kez</b> verilir |
| <b>Dosya kapsamındaki değişken</b> | İç bağlantı (internal linkage) | Değişken sadece bu `.c` dosyasından görülebilir; başka dosyalardaki aynı adlı değişkenlerle çakışmaz |
| <b>Fonksiyon</b> | İç bağlantı | Fonksiyon sadece bu dosyadan çağrılabilir |

### <a name="c5-fonksiyon-içi-static"></a>Fonksiyon içi `static`

```c
uint32_t next_id(void)
{
    static uint32_t id;       /* programın başında 0, sonra her çağrıda korunur */
    uint32_t step = 1;        /* her çağrıda yeniden 1 */
    id += step;
    return id;
}
```

`static uint32_t id = 0;` satırı fonksiyon her çağrıldığında çalışmaz: `id` programın başında startup tarafından ilklendirilir ([5.1](#c5-51-bir-değişken-bellekte-nerede-yaşar)'de `.bss`'te `id.0` olarak görmüştük). Fonksiyon içi `static` değişkenler, durumunu hatırlaması gereken fonksiyonlar için kullanılır: bir debounce sayacı, bir durum makinesinin durumu, ilk çağrıyı algılayan bir bayrak.

> [!WARNING]
> Fonksiyon içi `static` değişken kullanan bir fonksiyon <b>yeniden girilebilir (reentrant) değildir</b>: Hem ana koddan hem bir kesmeden (veya iki RTOS görevinden) çağrılırsa ikisi aynı değişkeni paylaşır ve birbirinin durumunu bozar. Bölüm 34'te bu konuya geri döneceğiz.

### <a name="c5-dosya-kapsamında-static-kapsülleme"></a>Dosya kapsamında `static`: Kapsülleme

C'de sınıf veya `private` yoktur; bir modülün iç durumunu gizlemenin yolu `static`'tir. Bir sürücünün bütün iç değişkenleri ve yardımcı fonksiyonları `static` olmalı, dışarıya sadece başlık dosyasındaki arayüz açılmalıdır. Bu kuralın üç faydası var:

1. <b>Ad çakışması olmaz:</b> `uart.c` ve `spi.c` dosyalarında ikisi de `static uint8_t s_buffer[64];` tanımlayabilir.
2. <b>Değişikliği kim yapıyor?</b> sorusunun cevabı tek dosyadadır; hata ayıklama kolaylaşır.
3. <b>Derleyici daha iyi optimize eder:</b> [5.1](#c5-51-bir-değişken-bellekte-nerede-yaşar)'deki `file_local` gibi hiç değişmeyen `static` değişkenler sabitlere dönüşür, tek yerden çağrılan `static` fonksiyonlar çağıranın içine gömülür (inline).

Bu kitabın kod stili (BARR-C ile uyumlu): dosyaya özel değişkenler `s_` önekiyle (`s_peak`), global değişkenler `g_` önekiyle (`g_event_count`) adlandırılır; global değişkenlerden mümkün olduğunca kaçınılır.

---

## <a name="c5-56-extern-ve-bağlantı-birden-fazla-dosyada-çalışmak"></a>5.6 `extern` ve Bağlantı: Birden Fazla Dosyada Çalışmak

Gerçek projeler onlarca `.c` dosyasından oluşur. Her dosya ayrı ayrı derlenir (bir "çeviri birimi", translation unit) ve linker bunları birleştirir (Bölüm 11). Bir dosyadaki değişkeni başka bir dosyada kullanmak için iki kavramı ayırt etmek gerekir:

| | Tanım (definition) | Bildirim (declaration) |
|---|---|---|
| Ne yapar? | Nesneyi <b>oluşturur</b>, bellek ayırır | Derleyiciye nesnenin <b>var olduğunu ve tipini</b> söyler |
| Kaç tane olabilir? | Programda <b>tam bir tane</b> | İstediğin kadar |
| Nerede? | Tek bir `.c` dosyasında | Başlık dosyasında |
| Değişken | `uint32_t g_event_count;` | `extern uint32_t g_event_count;` |
| Fonksiyon | `void counter_add(uint32_t n) { ... }` | `void counter_add(uint32_t n);` |

Doğru düzen ([`code/05_keywords/linkage/`](../code/05_keywords/linkage/)):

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

### <a name="c5-linkerın-gözünden"></a>Linker'ın gözünden

`nm`, her sembolün bağlantı türünü büyük/küçük harfle gösterir:

![nm çıktısı: global semboller büyük, static semboller küçük harfli; başka dosyanın static değişkenine erişim "undefined reference", başlıkta tanım "multiple definition" hatası veriyor](../images/keywords/07_linkage.png)

```bash
cd ~/Embedded_System/code/05_keywords/linkage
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

### <a name="c5-extern-fonksiyonlarda"></a>`extern` fonksiyonlarda

Fonksiyonlar varsayılan olarak dış bağlantılıdır; `extern void f(void);` ile `void f(void);` aynı şeydir. Fonksiyon bildirimlerinde `extern` yazmak gereksizdir ama bazı kod standartları okunurluk için ister.

---

## <a name="c5-57-kapsam-ömür-ve-bağlantı"></a>5.7 Kapsam, Ömür ve Bağlantı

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

## <a name="c5-58-kısaca-register-restrict-inline-_atomic"></a>5.8 Kısaca: `register`, `restrict`, `inline`, `_Atomic`

| Anahtar kelime | Anlamı | Gömülüde |
|---|---|---|
| `register` | "Bu değişkeni register'da tut" önerisi; adresi alınamaz | Modern derleyiciler yok sayar; kullanma (C++17'de kaldırıldı) |
| `restrict` (C99) | Bu işaretçinin gösterdiği belleğe başka bir işaretçiden erişilmeyecek sözü | DSP ve `memcpy` gibi fonksiyonlarda derleyicinin daha agresif optimize etmesini sağlar. Söz tutulmazsa tanımsız davranış. `memcpy`'nin parametreleri `restrict`'tir; çakışan bölgeler için `memmove` gerekir (Bölüm 6). |
| `inline` (C99) | Fonksiyonun çağrı yerine gömülmesi önerisi | Başlıklarda `static inline` olarak kullanılır; makrolara tip denetimli alternatif (Bölüm 9) |
| `_Atomic` (C11) | Atomik nesne: işlemleri kesintisiz yapılır | Cortex-M3/M4'te 32 bitlik işlemler `LDREX/STREX` ile yapılır; 64 bit ve Cortex-M0'da kütüphane çağrısı gerekir. `<stdatomic.h>`. Bölüm 32. |

---

## <a name="c5-59-özet"></a>5.9 Özet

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

## <a name="c5-510-karşılaşılabilecek-problemler"></a>5.10 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Debug (`-O0`) derlemede çalışan program release (`-O2`) derlemede donuyor | ISR veya donanımın değiştirdiği değişken `volatile` değil | Paylaşılan değişkenleri `volatile` yap; register erişimlerinde `volatile` işaretçi kullan |
| Bekleme (`delay`) fonksiyonu hiç beklemiyor | Boş döngü optimizasyonla silindi | Sayaç `volatile` veya doğru araç: SysTick/timer |
| Bir kilit açma veya komut dizisi çalışmıyor | Art arda yazmaların ilki silindi (register `volatile` değil) | Register'a `volatile` ile eriş |
| Sayaç ara sıra bir değer kaybediyor | `volatile` değişkende oku-değiştir-yaz yarışı | Kritik bölge, tek yazar veya `_Atomic` |
| 64 bitlik zaman damgası ara sıra büyük sıçrama yapıyor | 32 bitlik çekirdekte 64 bitlik okuma iki parça | Tekrar okuma veya kritik bölge ([Lab 5.4](#c5-513-uygulamalı-lab-ve-kodlama-soruları)) |
| Global değişken açılışta rastgele değerli | Startup `.data`'yı kopyalamıyor veya `.bss`'i sıfırlamıyor | Startup kodunu kontrol et (Bölüm 14) |
| RAM yetmiyor, `.data` büyük | Değişmeyen tablolar `const` değil | Tabloları `const` yap: `.rodata`'ya geçer |
| `multiple definition of 'x'` | Başlıkta değişken tanımı | Başlıkta `extern`, tanım tek `.c`'de |
| `undefined reference to 'x'` | Tanım yok, `static` değişkene erişim veya `.c` dosyası derlemeye eklenmemiş | Tanımı ve bağlantıyı kontrol et; Makefile'daki kaynak listesini kontrol et |
| Eski proje yeni GCC'de link hatası veriyor | GCC 10+ varsayılan `-fno-common` | Başlıklardaki tanımları `extern` bildirime çevir |

---

## <a name="c5-511-mini-proje"></a>5.11 Mini Proje

### <a name="c5-gereksinim"></a>Gereksinim

SysTick kesmesi her 1 ms'de bir sayacı artırsın. Ana döngü bu sayaca bakarak yarım saniyede bir yeşil ve kırmızı LED'i dönüşümlü yaksın. Aynı programı sayaç `volatile` olmadan da derle ve farkı hem kartta hem derleyici çıktısında göster.

### <a name="c5-belgeden-systick"></a>Belgeden: SysTick

SysTick, Cortex-M çekirdeğinin içindeki 24 bitlik, aşağı sayan bir zamanlayıcıdır; register'ları çekirdek çevre birimi olduğu için PM0214'dadır ([2.8](#c2-28-programming-manual-çekirdek-çevre-birimleri)). Ayrıntısı Bölüm 19'da; burada sadece üç register yeterli:

![PM0214 STK_CTRL: CLKSOURCE, TICKINT ve ENABLE bitleri işaretli](../images/keywords/pm_stk_ctrl.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.5.1 "SysTick control and status register (STK_CTRL)", s. 247</sub>

① `CTRL`'nin üç biti: `CLKSOURCE` = 1 işlemci saati (AHB), `TICKINT` = 1 sıfıra ulaşınca kesme üret, `ENABLE` = 1 sayacı başlat.

![PM0214 STK_LOAD: RELOAD alanı ve N çevrimlik periyot için RELOAD = N − 1 kuralı vurgulu](../images/keywords/pm_stk_load.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.5.2 "SysTick reload value register (STK_LOAD)", s. 248</sub>

N saat çevriminde bir kesme için `RELOAD = N − 1`. Reset sonrası işlemci 16 MHz HSI ile çalıştığı için 1 ms = 16 000 çevrim, `RELOAD = 15 999`.

Kesme fonksiyonunun adı `SysTick_Handler`'dır; startup kodundaki vektör tablosunun 15. girişi bu adı gösterir. Startup'ta bu ad `weak` olarak `Default_Handler`'a bağlı; bizim yazdığımız aynı adlı fonksiyon onun yerini alır (Bölüm 9 ve 14).

### <a name="c5-kod"></a>Kod

Bölümün kodu: [`code/05_keywords/systick_blink/main.c`](../code/05_keywords/systick_blink/main.c).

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
- LED'ler `BSRR` ile sürülüyor ([4.6](#c4-46-okudeğiştiryaz-atomik-değildir)); oku-değiştir-yaz yok.
- `(g_ticks - start) < ms` karşılaştırması, sayaç 2<sup>32</sup>'de sarsa bile doğru çalışır; çünkü işaretsiz çıkarma modülo 2<sup>32</sup>'dir ([Bölüm 3](#c3-bölüm-3--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim), 3.3). Bölüm 19'da ayrıntısıyla.
- `g_ticks` 32 bit olduğu için Cortex-M4'te tek `LDR` ile okunur; okuma atomiktir.

### <a name="c5-derleme-ve-karşılaştırma"></a>Derleme ve karşılaştırma

![make ile blink_ok ve blink_bug programlarının derlenmesi ve boyutları](../images/keywords/05_blink_build.png)

```bash
cd ~/Embedded_System/code/05_keywords/systick_blink
make
make lst
```

`volatile`'sız program 44 byte daha küçük. Nedenini `wait_ms` fonksiyonunda görüyoruz (derleyici fonksiyonu `ms = 500` için özelleştirip adını `wait_ms.constprop.0` yapmış):

![blink_ok'ta wait_ms her turda g_ticks'i okuyor; blink_bug'da wait_ms tek bir b.n komutuyla kendine dallanan sonsuz döngü](../images/keywords/06_blink_wait.png)

- `blink_ok`: `start` için bir kez, döngüde her turda bir kez `g_ticks` okunuyor; fark 500'den küçükse (`bcc.n`) tekrar.
- `blink_bug`: fonksiyonun tamamı <b>tek komut</b>: `b.n 8000040`, yani kendi adresine dallan. Derleyici "döngüde `g_ticks`'i değiştiren bir şey yok; o halde `g_ticks - start` her zaman 0'dır ve 0 < 500 her zaman doğrudur" diye düşündü. `g_ticks`'i okumaya bile gerek görmedi.

### <a name="c5-kartta-test"></a>Kartta test

```bash
make flash P=blink_ok
make flash P=blink_bug
```

- `blink_ok`: Yeşil ve kırmızı LED yarım saniyede bir yer değiştirir.
- `blink_bug`: <b>Yeşil LED yanar ve öyle kalır.</b> Program ilk `wait_ms(500)` çağrısında takılır.

İlginç olan şu: `blink_bug` takılıyken SysTick kesmesi <b>çalışmaya devam eder</b>. GDB ile bağlanıp (`make debug` benzeri bir hedefle veya Bölüm 37'deki yöntemle) `print g_ticks` komutunu birkaç saniye arayla çalıştırırsan değerin arttığını görürsün. Sayaç artıyor, ama ana kod ona bakmıyor. Bu deney "`volatile`'ı unuttum" hatasının kartta nasıl göründüğünü bir kez görmen için tasarlandı: belirti genellikle "program donuyor" veya "bir yerde takılıyor"dur ve kesme fonksiyonu kusursuz çalışıyormuş gibi görünür.

<b>Genişletme:</b> `g_ticks`'i `volatile` bırak ama `wait_ms`'te `g_ticks`'i yerel bir değişkene <b>bir kez</b> kopyalayıp döngüde o kopyayı karşılaştır. Ne olur? Neden?

---

## <a name="c5-512-teorik-değerlendirme-soruları"></a>5.12 Teorik Değerlendirme Soruları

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

### <a name="c5-cevap-anahtarı"></a>Cevap Anahtarı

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

## <a name="c5-513-uygulamalı-lab-ve-kodlama-soruları"></a>5.13 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/05_keywords/lab/`](../code/05_keywords/lab/). Hepsi sadece ARM derleyicisiyle derlenir; kart gerekmez.

<b>Lab 5.1 — Bölüm tahmini.</b> Aşağıdaki her nesne için bölümü (`.text`, `.rodata`, `.data`, `.bss`, stack) tahmin et. Sonra [`sections.c`](../code/05_keywords/sections/sections.c)'ye ekleyip `make nm` ile doğrula.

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

<b>Lab 5.2 — Niteleyicileri oku.</b> [`qualifiers.c`](../code/05_keywords/lab/qualifiers.c)'deki `illegal()` fonksiyonunun altı satırından hangileri derlenir? Önce tahmin et, sonra derleyiciye sor:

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
cd ~/Embedded_System/code/05_keywords/lab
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

<b>Çözüm</b> ([`square.c`](../code/05_keywords/lab/square.c)): `*ptr` `volatile` olduğu için derleyici iki ayrı okuma yapmak zorundadır (listede iki `ldr`). İki okuma arasında değer değişirse fonksiyon bir sayının karesi olmayan bir sonuç döndürür (3 × 4 = 12 gibi). Düzeltme: değeri bir kez yerel değişkene oku.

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

<b>Çözüm</b> ([`ticks64.c`](../code/05_keywords/lab/ticks64.c)): 32 bitlik bir çekirdek 64 bitlik değeri iki 32 bitlik parça halinde okur. Cortex-M0 için derlenen kod bunu açıkça gösteriyor: önce alt yarı (`[r3, #0]`), sonra üst yarı (`[r3, #4]`). Alt yarı `0xFFFF FFFF` iken okunup araya giren kesme sayacı `0x1 0000 0000` yaparsa, üst yarı 1 okunur ve sonuç `0x1 FFFF FFFF` olur: gerçeğinden yaklaşık 49,7 gün ileride bir zaman. Cortex-M4 için GCC bu derlemede tek bir `LDRD` komutu üretti; ama ne C standardı ne de Armv7-M mimarisi 64 bitlik okumanın kesmeye karşı tek parça olduğunu garanti eder. Derleyici sürümü, optimizasyon seviyesi veya çekirdek değiştiğinde kod bozulur. Taşınabilir iki çözüm:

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

Birinci yöntemde kesmeler hiç kapanmaz; ikinci yöntem daha basittir ama kesme gecikmesini birkaç çevrim artırır. PRIMASK'ı "kapat-aç" yerine "sakla-geri yükle" şeklinde kullanmak, fonksiyonun zaten kesmelerin kapalı olduğu bir yerden çağrılması durumunda yanlışlıkla kesmeleri açmasını önler (Bölüm 17).

<b>Lab 5.5 — Başlık dosyasını düzelt.</b> [`linkage/bad/`](../code/05_keywords/linkage/bad/) klasöründeki proje "multiple definition of 'g_mode'" hatası veriyor ([5.6](#c5-56-extern-ve-bağlantı-birden-fazla-dosyada-çalışmak)). Hatayı düzelt; `g_mode`'u sadece `uart.c` değiştirebilsin, `main.c` sadece okuyabilsin.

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

## <a name="c5-514-mülakat-soruları-ve-cevapları"></a>5.14 Mülakat Soruları ve Cevapları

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

<b>İdeal cevap:</b> `*ptr` volatile olduğu için iki ayrı okuma yapılır; arada değer değişirse sonuç iki farklı sayının çarpımı olur, kare değil. Değer bir kez yerel değişkene okunmalı: `int v = *ptr; return v * v;`. Ayrıca `int` çarpımı taşabilir; gerçek bir sürücüde dönüş tipi `long long` veya `uint32_t` değer için `uint64_t` olmalıdır ([Bölüm 3](#c3-bölüm-3--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)).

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

<b>İdeal cevap:</b> (1) Paylaşılan değişken `volatile` olmalı. (2) Erişim atomik olmalı: tek bir hizalı 32 bitlik okuma/yazma Cortex-M'de atomiktir, ama oku-değiştir-yaz ve 32 bitten geniş tipler değildir; gerekirse kısa kritik bölge veya atomik komut. (3) Mümkünse her değişkenin tek yazarı olsun (ör. ISR yazar, ana kod okur; ya da ring buffer'da ISR sadece `head`'i, ana kod sadece `tail`'i yazar, Bölüm 24). (4) ISR kısa olsun; ağır işi ana döngüye bırak. (5) Ana kodda volatile değişkeni bir kez yerel kopyaya alıp onunla çalış ki tutarlı bir değer üzerinde işlem yapılsın.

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

Sayaç 32 bit ve hizalı olduğu için okuma atomik; ISR'ın `++`'ı ana kod tarafından kesilemez (ana kod ISR'ı kesemez). Hiçbir basış kaybolmaz ve kesmeleri kapatmaya gerek kalmaz. Gerçek bir sistemde buton için debounce da gerekir (Bölüm 16, 18).

---

<b>S12. Kodun debug derlemesi çalışıyor, release derlemesi çalışmıyor. Aklına ilk gelen sebepler neler?</b>

<b>İdeal cevap:</b> (1) Eksik `volatile`: ISR veya donanımın değiştirdiği bir değişken ya da register. (2) Tanımsız davranış: işaretli taşma, ilklendirilmemiş yerel değişken, dizi sınırı dışına yazma, strict aliasing ihlali; optimizasyon bunları farklı sonuçlara dönüştürür ([Bölüm 3](#c3-bölüm-3--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)). (3) Zamanlama: optimize kod daha hızlı çalıştığı için bir çevre birimine çok erken erişiliyor (ör. saat açma gecikmesi, [2.9](#c2-29-errata-okumak)) veya boş bekleme döngüleri silinmiş. (4) Stack kullanımının değişmesi ve taşma. Teşhis için: `-Wall -Wextra`, UBSan (bilgisayarda), `-O2 -g` ile GDB, sorunlu fonksiyonu `-O0` ile derleyip daraltmak.

---

## <a name="c5-515-kaynakça"></a>5.15 Kaynakça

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

