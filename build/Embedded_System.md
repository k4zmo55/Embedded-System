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
- [Bölüm 12 — Derleme Süreci ve Bellek Haritası](#c12-bölüm-12--derleme-süreci-ve-bellek-haritası)
- [Bölüm 13 — Linker Script ve Startup: İleri Konular](#c13-bölüm-13--linker-script-ve-startup-i̇leri-konular)

**Kısım IV — Temel Çevre Birimleri**

- [Bölüm 14 — RCC: Saat Ağacı ve Çevre Birimi Saatleri](#c14-bölüm-14--rcc-saat-ağacı-ve-çevre-birimi-saatleri)
- [Bölüm 15 — GPIO Sürücüsü ve Sürücü Tasarımı](#c15-bölüm-15--gpio-sürücüsü-ve-sürücü-tasarımı)
- [Bölüm 16 — İstisnalar, Kesmeler ve NVIC](#c16-bölüm-16--i̇stisnalar-kesmeler-ve-nvic)
- [Bölüm 17 — EXTI: Harici Kesmeler](#c17-bölüm-17--exti-harici-kesmeler)
- [Bölüm 18 — SysTick ile Zaman Tabanı](#c18-bölüm-18--systick-ile-zaman-tabanı)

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
| | [12. Derleme Süreci ve Bellek Haritası](#c12-bölüm-12--derleme-süreci-ve-bellek-haritası) | `-E`, `-S`, `-c`, link; ELF, `objcopy`, GCC bayrakları; adres uzayı, bus matrisi |
| | [13. Linker Script ve Startup: İleri Konular](#c13-bölüm-13--linker-script-ve-startup-i̇leri-konular) | Map dosyası, CCM ve `.noinit`, bütün kesmeleriyle vektör tablosu, C kütüphanesi |
| <b>IV — Temel Çevre Birimleri</b> | [14. RCC: Saat Ağacı ve Çevre Birimi Saatleri](#c14-bölüm-14--rcc-saat-ağacı-ve-çevre-birimi-saatleri) | HSE + PLL ile 168 MHz, Flash bekleme durumları |
| | [15. GPIO Sürücüsü ve Sürücü Tasarımı](#c15-bölüm-15--gpio-sürücüsü-ve-sürücü-tasarımı) | Struct tabanlı genel sürücüler (RCC, GPIO), buton ve debounce |
| | [16. İstisnalar, Kesmeler ve NVIC](#c16-bölüm-16--i̇stisnalar-kesmeler-ve-nvic) | Öncelikler, pending/active, kritik bölge |
| | [17. EXTI: Harici Kesmeler](#c17-bölüm-17--exti-harici-kesmeler) | Kesmeyle buton okuma |
| | [18. SysTick ile Zaman Tabanı](#c18-bölüm-18--systick-ile-zaman-tabanı) | `delay_ms`, `millis`, bloklamayan zamanlama |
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
| 3. hafta | [Bölüm 15](#c15-bölüm-15--gpio-sürücüsü-ve-sürücü-tasarımı), 19 ve 22–25: GPIO, zamanlayıcı, UART (ring buffer!), SPI, I2C. Hesap sorularını tekrar et. |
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
| X2 kristali | PH0, PH1 | 8 MHz HSE saat kaynağı ([Bölüm 14](#c14-bölüm-14--rcc-saat-ağacı-ve-çevre-birimi-saatleri)) |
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
- `delay()`: İşlemciyi boş bir döngüde döndürerek bekletir. Kaba bir yöntemdir; doğrusunu [Bölüm 18](#c18-bölüm-18--systick-ile-zaman-tabanı)'de SysTick ile yapacağız.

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
| `-Wl,-Map=blink.map` | Neyin nereye yerleştiğini gösteren map dosyasını üret ([Bölüm 13](#c13-bölüm-13--linker-script-ve-startup-i̇leri-konular)) |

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
> LED yaklaşık 0,25 saniyede bir durum değiştirir. Hesap kabaca şöyle: reset sonrası işlemci 16 MHz HSI saatiyle çalışır; `delay` döngüsünün her turu yaklaşık 8 saat çevrimi sürer; 500 000 × 8 / 16 000 000 ≈ 0,25 s. Bu sadece bir tahmindir: optimizasyon seviyesini değiştirirsen süre de değişir. Kesin zamanlama [Bölüm 18](#c18-bölüm-18--systick-ile-zaman-tabanı)'in konusu.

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

<b>Ek puan:</b> "ODR yerine BSRR kullanırsam yazma atomik olur, kesme araya girse bile başka pinleri bozmam" demek ([Bölüm 15](#c15-bölüm-15--gpio-sürücüsü-ve-sürücü-tasarımı)).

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
- [Interrupt (Memfault) blogu](https://interrupt.memfault.com/): "Zero to main()" yazı dizisi ([Bölüm 13](#c13-bölüm-13--linker-script-ve-startup-i̇leri-konular) ile birlikte okunmalı)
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

`-mcpu`, `-O` seviyeleri ve diğer bayraklar [Bölüm 12](#c12-bölüm-12--derleme-süreci-ve-bellek-haritası)'de ayrıntılı ele alınacak. Şimdilik bu Makefile'ı her projede kullanabilirsin.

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

- ① <b>Cortex-M4 çekirdeği</b> (168 MHz, FPU, MPU, NVIC, debug birimleri). Sağındaki dikey blok, çekirdeği ve DMA'ları belleklere ve çevre birimlerine bağlayan <b>bus matrisidir</b> ([Bölüm 12](#c12-bölüm-12--derleme-süreci-ve-bellek-haritası)).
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

- ① AHB saati (HCLK) en çok <b>168 MHz</b>, ama sadece `PWR_CR` register'ındaki VOS biti 1 iken; 0 iken sınır 144 MHz. VOS'un reset değeri 1'dir; [Bölüm 14](#c14-bölüm-14--rcc-saat-ağacı-ve-çevre-birimi-saatleri)'te 168 MHz'e çıkarken buna dokunmayacağız.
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

Bu şekli bir kez anladığında `MODER`, `OTYPER`, `PUPDR`, `IDR`, `ODR`, `BSRR` register'larının her birinin hangi anahtarı kontrol ettiğini görürsün. Ayrıntısı [Bölüm 15](#c15-bölüm-15--gpio-sürücüsü-ve-sürücü-tasarımı)'te.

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
| SysTick zamanlayıcısı | `0xE000 E010` | [Bölüm 18](#c18-bölüm-18--systick-ile-zaman-tabanı) |
| NVIC (kesme denetleyicisi) | `0xE000 E100` | [Bölüm 16](#c16-bölüm-16--i̇stisnalar-kesmeler-ve-nvic) |
| SCB (sistem kontrol bloğu: VTOR, fault register'ları...) | `0xE000 ED00` | [Bölüm 13](#c13-bölüm-13--linker-script-ve-startup-i̇leri-konular), 16 ve 29 |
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

[Bölüm 14](#c14-bölüm-14--rcc-saat-ağacı-ve-çevre-birimi-saatleri)'te 168 MHz'e çıkarken kullanacağımız 8 MHz'lik HSE'nin kaynağı bu kristaldir.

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
> - Onaltılık sayılarla rahat çalışacak, bir register değerini bit bit okuyacaksın.
> - İşaretsiz sayıların sarmasını ve negatif sayıların ikiye tümleyen gösterimini öğreneceksin.
> - Cortex-M4'te tiplerin kaç byte olduğunu ve neden `<stdint.h>` tiplerini kullandığımızı göreceksin.
> - Mülakatlarda en çok sorulan tip tuzaklarını, endianness'ı ve `float` kullanırken dikkat edilecekleri öğreneceksin.
>
> <b>Ön koşul:</b> [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı) — ilk program ve register yazımı. C'yi hiç bilmiyorsan değişken, `if`, `for` ve fonksiyon kavramlarını bir giriş kaynağından (ör. K&R'nin ilk bölümü) bir akşamda gözden geçirmen yeterli.

---

## <a name="c4-41-cyi-önce-bilgisayarda-denemek"></a>4.1 C'yi Önce Bilgisayarda Denemek

Kısım II'nin konuları (tipler, bit işlemleri, işaretçiler, bellek) donanımdan bağımsızdır. Bunları her seferinde karta yüklemek yerine <b>bilgisayarında</b> derleyip çalıştırmak çok daha hızlıdır: sonucu `printf` ile anında görürsün. Kartta farklı olan şeyleri (tip boyutları gibi) ARM derleyicisinin çıktısından okuruz.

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
    printf("sayac    = 0x%08X\n", sayac);    /* %08X: onaltılık, 8 haneye sıfırla doldur */
    return 0;
}
```

```bash
gcc -std=c11 -Wall -Wextra merhaba.c -o merhaba
./merhaba
```

> [!IMPORTANT]
> Her zaman <b>`-Wall -Wextra`</b> ile derle ve uyarıları hata gibi ciddiye al. Bu bölümdeki tuzakların çoğunu derleyici zaten görür.

Bölümün bütün kodları: [`code/04_data_types/`](../code/04_data_types/). `make` hepsini derler.

---

## <a name="c4-42-bit-byte-ve-onaltılık-sayılar"></a>4.2 Bit, Byte ve Onaltılık Sayılar

Bilgisayar her şeyi <b>bit</b> (0 veya 1) olarak tutar. Gömülü yazılımda kullanılan gruplar:

| Ad | Bit | Cortex-M'de |
|---|---|---|
| byte | 8 | Belleğin adreslenebilen en küçük birimi, `uint8_t` |
| halfword | 16 | `uint16_t` |
| <b>word</b> | <b>32</b> | Register genişliği, `uint32_t` |

Aynı sayı üç tabanda yazılabilir:

| Onluk | İkilik | Onaltılık |
|---|---|---|
| 5 | `0101` | `0x5` |
| 10 | `1010` | `0xA` |
| 15 | `1111` | `0xF` |
| 255 | `1111 1111` | `0xFF` |
| 4096 | `0001 0000 0000 0000` | `0x1000` |

<b>Onaltılık</b> (hexadecimal) gömülü yazılımın ana dilidir, çünkü <b>her onaltılık hane tam olarak 4 bittir</b>. 32 bitlik bir register 8 haneyle yazılır ve her hane doğrudan 4 biti gösterir. Bu tabloyu ezberlemek işini çok hızlandırır:

| Hane | Bitler | Hane | Bitler | Hane | Bitler | Hane | Bitler |
|---|---|---|---|---|---|---|---|
| `0` | `0000` | `4` | `0100` | `8` | `1000` | `C` | `1100` |
| `1` | `0001` | `5` | `0101` | `9` | `1001` | `D` | `1101` |
| `2` | `0010` | `6` | `0110` | `A` | `1010` | `E` | `1110` |
| `3` | `0011` | `7` | `0111` | `B` | `1011` | `F` | `1111` |

### <a name="c4-bir-register-değerini-okumak"></a>Bir register değerini okumak

[Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'in mini projesinde `GPIOD_MODER`'e `0x5500 0000` yazdık. Her haneyi 4 bite açalım:

```text
  hane :    5    5    0    0    0    0    0    0
  bit  : 0101 0101 0000 0000 0000 0000 0000 0000
         31          23                          0
```

En üstteki 8 bit `01 01 01 01`: MODER15, MODER14, MODER13 ve MODER12 alanlarının her biri `01`, yani dört LED pini de çıkış. Gerisi `00`.

### <a name="c4-dönüşümler"></a>Dönüşümler

- <b>İkilikten onaltılığa:</b> Sağdan 4'erli grupla, her grubu tablodan oku. `1011 0010` = `0xB2`.
- <b>Onaltılıktan onluğa:</b> Her haneyi basamak değeriyle çarp. `0xB2` = 11 × 16 + 2 = 178.
- <b>İkilikten onluğa:</b> 1 olan bitlerin değerlerini topla. `1011 0010` = 128 + 32 + 16 + 2 = 178.

Mülakatta birkaç 2'nin kuvvetini bilmek yeter: 2<sup>8</sup> = 256 (`0x100`), 2<sup>10</sup> = 1024 (1 KB), 2<sup>12</sup> = 4096 (12 bitlik ADC), 2<sup>16</sup> = 65 536 (16 bitlik zamanlayıcı), 2<sup>32</sup> ≈ 4,29 milyar.

> [!WARNING]
> C'de <b>0 ile başlayan sayı sekizliktir</b> (octal): `010` 8'dir, 10 değil. Bir tabloyu hizalamak için sayının başına sıfır koyma.

---

## <a name="c4-43-sarma-wrap-around"></a>4.3 Sarma (Wrap-around)

n bitlik <b>işaretsiz</b> (unsigned) bir sayı 0 … 2<sup>n</sup> − 1 aralığındadır: `uint8_t` 0…255, `uint16_t` 0…65 535, `uint32_t` 0…4 294 967 295.

Aralığın dışına çıkılırsa sayı başa döner: `uint8_t` için 255 + 1 = 0, 0 − 1 = 255. Buna <b>sarma</b> denir. C standardı bunu açıkça tanımlar: Her derleyicide, her optimizasyon seviyesinde aynı sonuç çıkar.

```c
uint8_t  c = 255;  c++;        /* c = 0           */
uint32_t t = 0u - 1u;          /* t = 0xFFFFFFFF  */
```

Gömülü sistemde sarma her yerdedir: 16 bitlik bir zamanlayıcı sayacı 65 535'ten 0'a döner; 32 bitlik milisaniye sayacı yaklaşık 49,7 günde bir başa döner. [Bölüm 18](#c18-bölüm-18--systick-ile-zaman-tabanı)'de `now - start >= timeout` karşılaştırmasının, sayaç sarsa bile tam bu sayede doğru çalıştığını göreceksin.

> [!WARNING]
> İşaretsiz çıkarma <b>asla negatif olmaz</b>: 5 − 10 sonucu −5 değil 4 294 967 291'dir. `if (now - start < 0)` koşulu her zaman yanlıştır.

---

## <a name="c4-44-negatif-sayılar-i̇kiye-tümleyen"></a>4.4 Negatif Sayılar: İkiye Tümleyen

Bütün modern işlemciler negatif sayıları <b>ikiye tümleyen</b> (two's complement) ile tutar. Kural: <b>Bütün bitleri ters çevir, 1 ekle.</b> Yani `-x == ~x + 1`.

```text
  +5 = 0000 0101
  ~5 = 1111 1010     (bitleri ters çevir)
 + 1 = 1111 1011     = -5
```

En üst bit işaret bitidir: 0 ise sayı pozitif (veya sıfır), 1 ise negatif.

| Tip | En küçük | En büyük |
|---|---|---|
| `int8_t` | −128 (`0x80`) | 127 (`0x7F`) |
| `int16_t` | −32 768 (`0x8000`) | 32 767 (`0x7FFF`) |
| `int32_t` | −2 147 483 648 (`0x8000 0000`) | 2 147 483 647 (`0x7FFF FFFF`) |

Aynı bitler hangi tiple okunduğuna göre farklı sayıdır: `0xFF` `uint8_t` olarak 255, `int8_t` olarak −1. Register'lar sadece bit tutar; o bitlere anlamı <b>senin seçtiğin tip</b> verir.

### <a name="c4-i̇şaretli-taşma-tanımsızdır"></a>İşaretli taşma tanımsızdır

İşaretsiz sayılar sarar. <b>İşaretli</b> bir hesap sığmazsa ise C standardı hiçbir şey garanti etmez: Buna <b>tanımsız davranış</b> (undefined behavior) denir. Bu "sonuç rastgele olur" demek değildir; "derleyici bu durumun hiç olmayacağını varsayabilir" demektir. [`overflow.c`](../code/04_data_types/overflow.c):

```c
int will_grow(int x)
{
    int next = x + 1;              /* x = INT_MAX iken taşar */
    return next > x;
}
```

`x = INT_MAX` ile iki optimizasyon seviyesinde çalıştıralım:

![overflow programının -O0 ve -O2 ile derlenmiş iki sürümünün farklı sonuç vermesi](../images/types/03_overflow.png)

```bash
make overflow-O0 overflow-O2
./overflow-O0
./overflow-O2
```

`-O0`'da toplama gerçekten yapılır, sonuç sarar ve fonksiyon 0 döner. `-O2`'de derleyici "işaretli taşma olamaz, o halde `x + 1 > x` hep doğrudur" der ve fonksiyonu `return 1;` yapar. Aynı kod, iki farklı sonuç.

> [!CAUTION]
> Tanımsız davranış içeren kod bugün çalışıyor olabilir; derleyici sürümü veya optimizasyon seviyesi değişince sessizce bozulur. Sarma istiyorsan <b>işaretsiz</b> tip kullan.

---

## <a name="c4-45-tip-boyutları-ve-stdinth"></a>4.5 Tip Boyutları ve `stdint.h`

C standardı `int`, `long` gibi tiplerin boyutunu sabitlemez. Boyutu platform belirler:

| Tip | Cortex-M4 | Bilgisayar (x86-64 Linux) |
|---|---|---|
| `char` | 8 bit, <b>işaretsiz</b> | 8 bit, işaretli |
| `short` | 16 | 16 |
| `int` | 32 | 32 |
| `long` | <b>32</b> | <b>64</b> |
| `long long` | 64 | 64 |
| işaretçi | 32 | 64 |

8 bitlik AVR'de `int` 16 bittir. Yani "`int` 4 byte'tır" diye yazılan kod taşınabilir değildir.

Kartı bağlamadan bunu derleyiciye sorabilirsin. GCC, hedef için tanımladığı makroları `-dM -E` ile listeler:

![arm-none-eabi-gcc'nin tanımladığı tip boyutu makroları: long 4 byte, char işaretsiz, int32_t long int](../images/types/01_arm_types.png)

```bash
echo | arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -dM -E - | grep -E "__SIZEOF_|__CHAR_UNSIGNED__|__INT32_TYPE__"
```

Bu değerlerin resmî kaynağı Arm'ın çağrı standardı AAPCS'tir:

![AAPCS32 Bölüm 8.1.1: C tiplerinin Arm makine tiplerine eşlenmesi; char satırı ve long satırları işaretli](../images/types/aapcs_c_types.png)

<sub>Kaynak: Arm IHI 0042 AAPCS32, 2024Q3, Bölüm 8.1.1 "Arithmetic Types", s. 30</sub>

İki önemli satır: <b>`char` işaretsiz bir byte'tır</b> ve <b>`long` bir word'dür</b> (4 byte).

`char`'ın işaretsiz olması bilgisayarda çalışan kodu kartta bozabilir:

```c
char c = 0xFF;
if (c == -1) {          /* bilgisayarda doğru (c = -1), ARM'da yanlış (c = 255) */
    ...
}
```

<b>Kural:</b> Düz `char`'ı sadece metin için kullan. Sayı ve byte için `uint8_t` veya `int8_t` yaz.

### <a name="c4--boyutu-belli-tipler"></a>`<stdint.h>`: boyutu belli tipler

Gömülü yazılımda bir değişkenin boyutunu çoğu zaman donanım belirler: 32 bitlik register, 16 bitlik sensör verisi, 8 bitlik UART karakteri. Bu yüzden `<stdint.h>`'deki tam genişlikli tipleri kullanırız:

| İşaretsiz | İşaretli | Boyut |
|---|---|---|
| `uint8_t` | `int8_t` | 8 bit |
| `uint16_t` | `int16_t` | 16 bit |
| `uint32_t` | `int32_t` | 32 bit |
| `uint64_t` | `int64_t` | 64 bit |

Adı her yerde aynı boyutu söyler. Kitabın bütün kodu bu tipleri kullanır. Yanında iki başlık daha sık geçer: `<stdbool.h>` (`bool`, `true`, `false`) ve `<stddef.h>` (`size_t`: `sizeof`'un döndürdüğü işaretsiz tip).

> [!TIP]
> Sadece bir döngü sayacı için `uint8_t` seçmek yer kazandırmaz: 32 bitlik işlemci 8 bitlik değişkenle hesap yaparken sonucu her adımda kırpmak için fazladan komut harcar. Yerel sayaçlarda `uint32_t` kullan.

### <a name="c4-sabitlerin-tipi-u-soneki"></a>Sabitlerin tipi: `u` soneki

`1000` gibi bir sabitin tipi `int`'tir (işaretli). Sonuna `u` eklersen `unsigned int` olur. Register maskelerinde hep `1u << 3` yazmamızın sebebi bu: `1 << 31` işaretli `int`'te taşar (tanımsız), `1u << 31` ise tanımlıdır ([Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler)). 64 bitlik bir hesabı baştan 64 bitte yapmak için `1000ull` veya `UINT64_C(1000)` yazılır.

---

## <a name="c4-46-tamsayı-terfisi-gizli-dönüşümler"></a>4.6 Tamsayı Terfisi: Gizli Dönüşümler

Mülakatlarda en çok sorulan tip soruları iki kuraldan çıkar:

1. <b>Terfi:</b> `int`'ten küçük tipler (`uint8_t`, `int16_t`, `char`...) bir ifadede kullanılmadan önce <b>`int`'e</b> çevrilir. İki `uint8_t`'yi topladığında toplama 32 bitte yapılır; sonuç ancak geri atandığında 8 bite kırpılır.
2. <b>İşaretli ile işaretsiz:</b> Bir `int` ile bir `unsigned int` aynı işlemde karşılaşırsa <b>işaretli olan işaretsize çevrilir</b>. −1 işaretsize çevrilince 4 294 967 295 olur.

[`promotions.c`](../code/04_data_types/promotions.c) bu kuralların sonuçlarını yazdırır. Çalıştırmadan önce her satırı tahmin etmeye çalış:

![promotions programının çıktısı: yedi tip dönüşümü tuzağının sonuçları](../images/types/06_promotions.png)

```bash
make promotions
./promotions
```

| # | Kod | Sonuç | Neden? |
|---|---|---|---|
| 1 | `uint8_t a = 200, b = 100; uint8_t s = a + b;` | `a + b` = 300, `s` = 44 | Toplama `int`'te; 300 `uint8_t`'ye atanırken 300 − 256 = 44 |
| 2 | `uint8_t x = 0xF0; ~x == 0x0F` | <b>yanlış</b> | `x` önce `int` olur (`0x0000 00F0`); `~x` = `0xFFFF FF0F` |
| 3 | `int i = -1; unsigned u = 1; i < u` | <b>yanlış</b> | `i` işaretsize çevrilir: 4 294 967 295 < 1 yanlış |
| 4 | `-1 < sizeof(int)` | <b>yanlış</b> | `sizeof` işaretsizdir; −1 dev bir sayıya dönüşür |
| 5 | `unsigned now = 5, start = 10; now - start < 0` | <b>hep yanlış</b> | İşaretsiz fark negatif olamaz |
| 6 | `unsigned six = 6; int m = -20; six + m > 6` | <b>doğru</b> | `m` işaretsize çevrilir: 6 + 4 294 967 276 |
| 7 | `uint16_t m = 0xFFFF; uint32_t p = m * m;` | Doğru görünür ama <b>tanımsız</b> | İki `uint16_t` `int` olur; 65535 × 65535 `int`'e sığmaz |

`-Wall -Wextra` bunların çoğunda uyarı verir. 7. satırın doğrusu çarpmayı baştan işaretsiz 32 bitte yapmaktır:

```c
uint32_t p = (uint32_t)m * m;      /* tanımlı */
```

> [!TIP]
> Basit kural: <b>İşaretli ile işaretsizi aynı ifadede karıştırma</b>; gerekiyorsa hesaplamadan önce açık dönüşümle (cast) hedef tipe getir.

---

## <a name="c4-47-endianness-byte-sırası"></a>4.7 Endianness: Byte Sırası

32 bitlik bir sayı belleğe 4 byte olarak yazılır. Hangi byte hangi adrese?

| | `0x12345678` belleğe | Kim kullanır? |
|---|---|---|
| <b>Little-endian</b> | `78 56 34 12` (en düşük byte önce) | Cortex-M, x86, RISC-V |
| <b>Big-endian</b> | `12 34 56 78` (en yüksek byte önce) | Ağ protokolleri (TCP/IP), bazı sensörler ve protokoller |

Cortex-M4 little-endian'dır:

![PM0214 Bölüm 2.2.6 Figure 10: little-endian örneği; A adresinde en düşük anlamlı byte B0](../images/types/pm_little_endian.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.2.6 "Memory endianness", Figure 10, s. 34</sub>

Register'daki en düşük byte (B0, bit 7:0) en düşük adrese (A), en yüksek byte (B3) A+3'e yazılır. [1.8](#c1-18-derle-yükle-çalıştır)'de `blink.bin`'in ilk byte'larını `00 00 02 20` görüp `0x2002 0000` diye okumamızın sebebi buydu.

![endian programının çıktısı: 0x12345678'in byte'ları ve byte sırası çevirme fonksiyonları](../images/types/08_endian.png)

```bash
make endian
./endian
```

[`endian.c`](../code/04_data_types/endian.c) sistemin byte sırasını şöyle bulur:

```c
int is_little_endian(void)
{
    uint32_t one = 1;
    return *(const uint8_t *)&one == 1;    /* en düşük adresteki byte 1 mi? */
}
```

`&one` değişkenin adresi; `(const uint8_t *)` onu "byte adresi" olarak gösterir; baştaki `*` o adresteki ilk byte'ı okur. İşaretçiler [Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri)'nin konusu.

Big-endian bir kaynaktan (ağ paketi, sensör) gelen 4 byte'ı okumanın en güvenli yolu, byte'ları kendin birleştirmektir:

```c
uint32_t load_be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8)  |  (uint32_t)p[3];
}
```

Bu fonksiyon işlemci little da olsa big da olsa doğru çalışır. Cortex-M4'te GCC onu tek bir `REV` (byte sırasını ters çevir) komutuna derler; taşınabilir yazmak yavaş olmak demek değil.

---

## <a name="c4-48-sensör-verisini-birleştirmek"></a>4.8 Sensör Verisini Birleştirmek

Sensörler 16 bitlik bir değeri genellikle iki 8 bitlik register'da verir: düşük byte (`_L`) ve yüksek byte (`_H`). Değer çoğu zaman ikiye tümleyendir. Birleştirmek ([`sensor.c`](../code/04_data_types/sensor.c)):

```c
int16_t combine_le16(uint8_t lo, uint8_t hi)
{
    return (int16_t)(((uint16_t)hi << 8) | lo);
}

/* lo = 0x30, hi = 0xFF  ->  0xFF30 = -208 */
```

Byte'lar önce işaretsiz birleştirilir, sonra bütün 16 bit `int16_t`'ye çevrilerek ikiye tümleyen okunur. `int16_t`'ye çevirmeyi unutursan negatif değerler 65 000 civarında pozitif sayılar olarak görünür. Datasheet "1 LSB = 0,06 mg" diyorsa gerçek değer −208 × 0,06 = −12,48 mg'dır.

Bazı sensörler 12 veya 14 bitlik ikiye tümleyen veri verir. 12 bitlik `0xFFF` aslında −1'dir; işaret biti (bit 11) 1 ise 2<sup>12</sup> çıkarırız:

```c
int32_t sign_extend12(uint32_t raw)
{
    raw &= 0xFFFu;
    return (raw & 0x800u) ? (int32_t)raw - 4096 : (int32_t)raw;
}
```

Bir ölçüm değerini birime çevirirken <b>önce çarp, sonra böl</b>. 12 bitlik ADC değerini milivolta çevirmek:

```c
uint32_t adc_to_mv(uint16_t raw)
{
    return ((uint32_t)raw * 3000u) / 4095u;
}
```

`raw / 4095 * 3000` yazsaydın tamsayı bölmesi sonucu hep 0'a yuvarlardı.

![sensor programının çıktısı: ham ivme değeri, işaret genişletme ve ADC dönüşümü](../images/types/11_sensor.png)

```bash
make sensor
./sensor
```

Kartın ivmeölçerinin veri formatını SPI bölümünde (Bölüm 24), ADC'nin veri hizalamasını ADC bölümünde (Bölüm 21) belgelerinden okuyacağız.

---

## <a name="c4-49-kayan-nokta-float"></a>4.9 Kayan Nokta: `float`

`float` 32 bitlik bir kayan nokta sayıdır. İki şeyi bilmek yeter:

<b>1. Çoğu ondalık sayı tam gösterilemez.</b> 0,1 ikilik sistemde tam yazılamaz (onlukta 1/3'ün yazılamadığı gibi); `0.1f` aslında 0,100000001...'dır. Bu yüzden kayan nokta sayıları `==` ile karşılaştırma, bir tolerans kullan: `fabsf(a - b) < 1e-6f`.

<b>2. Kartın FPU'su sadece `float` bilir.</b> Cortex-M4F'nin kayan nokta birimi tek hassasiyetlidir. `double` işlemleri yazılımla, çok daha yavaş yapılır. Tuzak: C'de `0.1` gibi bir sabit `double`'dır.

```c
float scale_slow(float x) { return x * 0.1;  }   /* 0.1 double: hesap double'da */
float scale_fast(float x) { return x * 0.1f; }   /* 0.1f float: tek FPU komutu  */
```

![fpu.c'nin Cortex-M4F için derlenmesi: scale_slow üç kütüphane çağrısı, scale_fast tek vmul.f32 komutu](../images/types/10_fpu_arm.png)

```bash
make fpu_arm.lst
```

`scale_slow` üç kütüphane fonksiyonu çağırıyor (çevir, yazılımla çarp, geri çevir); `scale_fast` tek bir `vmul.f32` komutu. Sabitlerin sonuna `f` eklemek ve `sin` yerine `sinf` kullanmak, kesme gibi zamana duyarlı kodda büyük fark yaratır.

FPU'su olmayan çekirdeklerde kesirli sayılar tamsayıyla (sabit nokta, Q formatı) tutulur; bu yöntemi ADC ve filtrelerle birlikte Bölüm 21'de göreceğiz.

---

## <a name="c4-410-özet"></a>4.10 Özet

- Her onaltılık hane 4 bittir; register değerlerini hane hane oku. 0 ile başlayan sayı sekizliktir.
- İşaretsiz sayılar sarar ve bu tanımlıdır. İşaretli taşma <b>tanımsızdır</b>; derleyici onun olmayacağını varsayar.
- İkiye tümleyen: `-x == ~x + 1`, en üst bit işaret biti.
- Cortex-M4'te `int` ve `long` 32 bit, işaretçi 32 bit, <b>`char` işaretsiz</b>. Boyutu önemli her yerde `uint8_t`, `uint32_t` gibi `<stdint.h>` tiplerini kullan.
- Küçük tipler ifadede `int`'e terfi eder; işaretli ile işaretsiz karşılaşınca işaretli olan işaretsize çevrilir.
- Cortex-M4 little-endian'dır. Dışarıdan gelen veriyi byte byte birleştir; sensör verisini birleştirip işaretli tipe çevir; önce çarp, sonra böl.
- Kartın FPU'su sadece `float` içindir; sabitlere `f` ekle.

| Akılda kalsın | |
|---|---|
| `uint8_t` 255 + 1 | 0 (tanımlı) |
| `INT_MAX + 1` | Tanımsız davranış |
| `-1 < 1u` | Yanlış |
| ARM `sizeof(long)` / `char` | 4 / işaretsiz |
| `0x12345678` bellekte (Cortex-M) | `78 56 34 12` |
| `x * 0.1` (x `float`) | Yazılımla `double` çarpma |

---

## <a name="c4-411-karşılaşılabilecek-problemler"></a>4.11 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Bilgisayarda doğru çalışan byte kodu kartta yanlış sonuç veriyor | Düz `char` bilgisayarda işaretli, ARM'da işaretsiz | Sayılar için `int8_t`/`uint8_t` |
| Döngü hiç bitmiyor | `uint8_t` sayaç 255'ten 0'a sarıyor, koşul hep doğru | Sayacı `uint32_t` yap |
| Zaman aşımı kontrolü hiç tetiklenmiyor | `if (now - start < 0)` işaretsiz farkta hep yanlış | `if (now - start >= timeout)` |
| `-O0`'da çalışan kod `-O2`'de farklı sonuç veriyor | İşaretli taşma veya başka bir tanımsız davranış | `-Wall -Wextra`; sarma gerekiyorsa işaretsiz tip |
| Negatif ivme 65 000 civarında pozitif okunuyor | İki byte birleştirildi ama `int16_t`'ye çevrilmedi | <code>(int16_t)((hi &lt;&lt; 8) &#124; lo)</code> |
| ADC gerilimi hep 0 çıkıyor | `raw / 4095 * 3000`: önce bölme 0'a yuvarlıyor | Önce çarp, sonra böl |
| `float` hesabı beklenenden çok yavaş | `double` sabit veya fonksiyon | Sabitlere `f`, `sinf`/`sqrtf` |

---

## <a name="c4-412-mini-proje"></a>4.12 Mini Proje

### <a name="c4-gereksinim"></a>Gereksinim

Belleğin herhangi bir bölgesini `xxd` biçiminde döken bir `hexdump()` fonksiyonu yaz. Onunla bir `uint32_t`'nin, negatif bir `int16_t`'nin, iki `float`'ın ve bir metnin (string) bellekteki byte'larına bak. Bu fonksiyonu Bölüm 22'de UART üzerinden kartın belleğini dökmek için tekrar kullanacağız.

### <a name="c4-tasarım"></a>Tasarım

```text
 0000: 78 56 34 12 00 00 80 3f  xV4....?
 ^^^^  ^^^^^^^^^^^^^^^^^^^^^^^  ^^^^^^^^
 ofset 8 byte, onaltılık        ASCII (yazdırılamayanlar '.')
```

- Girdi `const void *data, size_t len`: Her tipin adresi verilebilsin.
- İçeride `const uint8_t *`'a çevirip byte byte oku. Her nesneyi byte byte okumak C'de her zaman güvenlidir.

### <a name="c4-kod"></a>Kod

[`code/04_data_types/hexdump/hexdump.c`](../code/04_data_types/hexdump/hexdump.c):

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

### <a name="c4-test"></a>Test

![hexdump programının çıktısı: uint32_t, int16_t, float ve string'in bellekteki byte'ları](../images/types/12_hexdump.png)

```bash
cd ~/Embedded_System/code/04_data_types/hexdump
make run
```

Çıktıda kontrol et:

- `0x12345678` → `78 56 34 12`: little-endian.
- `int16_t -2` → `fe ff`: `0xFFFE`, ikiye tümleyen.
- `1.0f` → `00 00 80 3f`: bir `float`'ın bitleri bir tamsayınınkinden tamamen farklıdır.
- `"STM32F4"` 8 byte'tır: sondaki `00` metnin bitiş işaretidir ([Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri)).

---

## <a name="c4-413-teorik-değerlendirme-soruları"></a>4.13 Teorik Değerlendirme Soruları

1. `0x5A` sayısını ikilik ve onluk tabanda yaz. `0b1110 0011` onaltılık tabanda nedir?
2. 8 bitlik ikiye tümleyende −37'yi yaz. `0xC8` `int8_t` olarak hangi sayıdır?
3. İşaretsiz taşma ile işaretli taşma arasındaki fark nedir?
4. Cortex-M4'te `sizeof(long)` ve `sizeof(void *)` kaçtır? `char c = 200; if (c > 100)` koşulu bilgisayarda ve ARM'da nasıl sonuçlanır?
5. `uint8_t a = 0x0F;` iken `if (~a == 0xF0)` neden hiç doğru olmaz?
6. `uint32_t x = 0xAABBCCDD;` Cortex-M4'te belleğe hangi sırayla yazılır?

### <a name="c4-cevap-anahtarı"></a>Cevap Anahtarı

1. `0x5A` = `0101 1010` = 90. `1110 0011` = `0xE3`.
2. 37 = `0010 0101` → ters `1101 1010` → +1 = `1101 1011` = `0xDB`. `0xC8` = `1100 1000` → ters `0011 0111` + 1 = `0011 1000` = 56 → −56.
3. İşaretsiz aritmetik sarar (2<sup>n</sup>'e göre modülo) ve bu tanımlıdır. İşaretli taşma tanımsız davranıştır; derleyici olmayacağını varsayarak kodu değiştirebilir.
4. 4 ve 4. 200 bir `char`'a atanıyor: bilgisayarda `char` işaretli, c = −56, koşul yanlış; ARM'da işaretsiz, c = 200, koşul doğru.
5. `a` önce `int`'e terfi eder; `~a` = `0xFFFF FFF0`, bu `0xF0`'a eşit değildir.
6. Adres+0: `DD`, +1: `CC`, +2: `BB`, +3: `AA`.

---

## <a name="c4-414-uygulamalı-lab-ve-kodlama-soruları"></a>4.14 Uygulamalı Lab ve Kodlama Soruları

Çözümler: [`code/04_data_types/lab/`](../code/04_data_types/lab/).

<b>Lab 4.1 — Dönüşüm tablosu.</b> Hesap makinesi kullanmadan tabloyu doldur.

| Onluk | İkilik | Onaltılık | `int8_t`/`int16_t` olarak |
|---|---|---|---|
| 100 | ? | ? | ? |
| ? | `1000 0000` | ? | ? |
| ? | ? | `0xF6` | ? |
| ? | ? | `0x8001` | ? |

<b>Çözüm:</b>

| Onluk | İkilik | Onaltılık | İşaretli olarak |
|---|---|---|---|
| 100 | `0110 0100` | `0x64` | 100 |
| 128 | `1000 0000` | `0x80` | −128 |
| 246 | `1111 0110` | `0xF6` | −10 |
| 32769 | `1000 0000 0000 0001` | `0x8001` | −32767 |

<b>Lab 4.2 — Çıktıyı tahmin et.</b> [`predict.c`](../code/04_data_types/lab/predict.c)'deki satırların çıktısını önce kâğıda yaz, sonra `make predict && ./predict` ile kontrol et.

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
| 1 | −128 | `0x80` işaretli 8 bitte −128 |
| 2 | −25536 | 40000 − 65536 |
| 3 | −10 | İkisi de `int`'e terfi eder; çıkarma `int`'te |
| 4 | evet | `h` işaretsize çevrilir: 3 + 4 294 967 291 > 0 |
| 5 | 3, −3, −1 | Bölme sıfıra doğru keser; kalan bölünenin işaretini alır |
| 6 | −128 | 128 → `int8_t` |
| 7 | 4 | C'de karakter sabiti `int`'tir |
| 8 | 44 | 300 − 256 |

<b>Lab 4.3 — Hata bul.</b> [`bugs.c`](../code/04_data_types/lab/bugs.c)'deki üç fonksiyon yanlış sonuç veriyor. Derleyici uyarılarını ve çıktıyı oku, hataları bul.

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

- (A) Sağ taraf `int`'te hesaplanır ve taşar; sonucun `uint64_t`'ye atanması çarpmanın tipini değiştirmez. Düzeltme: `UINT64_C(1000) * 60u * 60u * 24u * 30u`.
- (B) `uint8_t i` en fazla 255 olur, `i < 300` hep doğrudur; `i` 255'ten 0'a sarar. Düzeltme: `uint32_t i`.
- (C) `sum` işaretsiz: −10 eklemek 2<sup>32</sup> − 10 eklemektir ve bölme de işaretsiz yapılır. Düzeltme: `int32_t sum` ve `return (int16_t)(sum / n);`.

---

## <a name="c4-415-mülakat-soruları-ve-cevapları"></a>4.15 Mülakat Soruları ve Cevapları

<b>S1. (Canlı kodlama) Çalıştığı sistemin little-endian mı big-endian mı olduğunu bulan bir fonksiyon yaz.</b>

<b>İdeal cevap:</b>

```c
int is_little_endian(void)
{
    uint32_t value = 1;
    return *(const uint8_t *)&value == 1;
}
```

Konuşarak: "1'i 32 bitlik bir değişkene koyuyorum. Little-endian'da en düşük byte en düşük adrestedir, yani ilk byte 1 olur. Adresi `uint8_t` işaretçisine çevirip ilk byte'ı okuyorum."

<b>Ek puan:</b> Gerçek kodda çalışma anında kontrol etmek yerine `load_be32` gibi byte sırasından bağımsız okuma fonksiyonları kullanıldığını söylemek.

---

<b>S2. Aşağıdaki kod ne yazdırır?</b>

```c
unsigned int a = 6;
int b = -20;
(a + b > 6) ? puts("> 6") : puts("<= 6");
```

<b>İdeal cevap:</b> `"> 6"`. `a + b`'de `b` işaretsize çevrilir: −20 → 4 294 967 276. Toplam 6'dan büyüktür. İşaretli ile işaretsizi aynı ifadede karıştırmak bu yüzden tehlikelidir; `-Wsign-compare` uyarır.

<b>Mülakatçı neyi ölçüyor?</b> C'nin dönüşüm kurallarını bilip bilmediğini. Yanlış cevaplayanların çoğu "−14, 6'dan küçük" diye düşünür.

---

<b>S3. Cortex-M4'te `sizeof(int)` kaçtır? Düz `char` işaretli midir?</b>

<b>İdeal cevap:</b> Cortex-M4'te `int` 4 byte'tır, ama standart sadece en az 16 bit garanti eder; 8 bitlik AVR'de 2 byte'tır. `char`'ın işaretini de standart platforma bırakır: x86'da işaretli, ARM'da işaretsizdir. Bu yüzden boyutun önemli olduğu her yerde `<stdint.h>` tiplerini kullanırım, `char`'ı sadece metin için.

<b>Sık yapılan hata:</b> "int her zaman 4 byte'tır" demek.

---

<b>S4. İşaretsiz ve işaretli taşma arasındaki fark nedir? Neden önemlidir?</b>

<b>İdeal cevap:</b> İşaretsiz aritmetik sarar ve bu tanımlıdır; zamanlayıcı sayaçlarında ve `now - start >= timeout` gibi karşılaştırmalarda güvenle kullanılır. İşaretli taşma tanımsız davranıştır: Derleyici taşmanın olmayacağını varsayarak kodu optimize eder; örneğin `x + 1 > x` `-O2`'de sabit `1`'e dönüşür. Sarma istiyorsam işaretsiz tip kullanırım; işaretli hesaplarda taşmayı önceden kontrol ederim (`if (a > INT_MAX - b)`).

---

<b>S5. (Canlı kodlama) 32 bitlik bir sayının byte sırasını ters çeviren fonksiyonu yaz.</b>

<b>İdeal cevap:</b>

```c
uint32_t swap32(uint32_t v)
{
    return ((v & 0x000000FFu) << 24) |
           ((v & 0x0000FF00u) << 8)  |
           ((v & 0x00FF0000u) >> 8)  |
           ((v & 0xFF000000u) >> 24);
}
```

Konuşarak: "Her byte'ı maskeyle ayırıp yeni yerine kaydırıyorum. İşaretsiz tip kullanıyorum ki sağa kaydırmada işaret biti kopyalanmasın. Cortex-M'de GCC bunu tek bir `REV` komutuna çevirir."

<b>Sık yapılan hata:</b> İşaretli tip kullanmak.

---

<b>S6. `#define SECONDS_PER_YEAR (60 * 60 * 24 * 365)` ifadesinde bir sorun var mı?</b>

<b>İdeal cevap:</b> Değer 31 536 000'dir; 32 bitlik `int`'e sığar ama 16 bitlik `int`'li bir platformda taşar. Taşınabilir yazım: `(60UL * 60UL * 24UL * 365UL)`; `UL` ile hesap en az 32 bitlik `unsigned long`'da yapılır. Aynı tuzağın 32 bitte görülen hali: 30 günün milisaniyesi `INT_MAX`'ı aşar ([Lab 4.3](#c4-414-uygulamalı-lab-ve-kodlama-soruları)).

<b>Mülakatçı neyi ölçüyor?</b> Sabitlerin de bir tipi olduğunu bilmeni.

---

## <a name="c4-416-kaynakça"></a>4.16 Kaynakça

- ISO/IEC 9899:2011 (C11), ücretsiz son taslak <i>N1570</i> ([open-std.org](https://www.open-std.org/jtc1/sc22/wg14/www/docs/n1570.pdf)). §6.2.5 (tipler), §6.3.1 (dönüşümler), §7.20 (`<stdint.h>`).
- Arm, <i>IHI 0042: Procedure Call Standard for the Arm Architecture (AAPCS32)</i>, 2024Q3. Bölüm 8.1.
- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.2.6 (endianness).
- Brian W. Kernighan, Dennis M. Ritchie, <i>The C Programming Language</i>, 2. baskı, Prentice Hall, 1988. Bölüm 2.
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions for Would-be Embedded Programmers"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/).
- John Regehr, ["A Guide to Undefined Behavior in C and C++"](https://blog.regehr.org/archives/213).


<div class="page-break"></div>

# <a name="c5-bölüm-5--bit-düzeyinde-i̇şlemler"></a>Bölüm 5 — Bit Düzeyinde İşlemler

> <b>Bu bölümde:</b>
> - C'nin altı bit işlecini (`&`, `|`, `^`, `~`, `<<`, `>>`) öğreneceksin.
> - Register'larda bir biti kurmak, temizlemek, terslemek ve okumak için dört temel kalıbı (SET, CLEAR, TOGGLE, CHECK) yazacaksın.
> - Çok bitli alanları (MODER, AFR) diğer bitlere dokunmadan değiştireceksin.
> - Kaydırmanın tuzaklarını ve oku-değiştir-yaz'ın neden atomik olmadığını öğreneceksin.
> - Mülakatların klasik bit bulmacalarını çözeceksin.
>
> <b>Ön koşul:</b> [Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim) — onaltılık sayılar, işaretsiz tipler ve tamsayı terfisi.

---

## <a name="c5-51-bit-i̇şleçleri"></a>5.1 Bit İşleçleri

C'de bit düzeyinde çalışan altı işleç vardır. Küçük tipler önce `int`'e terfi ettiği için ([4.6](#c4-46-tamsayı-terfisi-gizli-dönüşümler)) register işlerinde <b>her zaman işaretsiz tiplerle</b> çalışılır.

| İşleç | Adı | Kural | `a = 0b1100`, `b = 0b1010` |
|---|---|---|---|
| `a & b` | VE (AND) | İkisi de 1 ise 1 | `0b1000` |
| <code>a &#124; b</code> | VEYA (OR) | En az biri 1 ise 1 | `0b1110` |
| `a ^ b` | ÖZEL VEYA (XOR) | Farklıysa 1 | `0b0110` |
| `~a` | DEĞİL (NOT) | Her biti tersle | `0b...11110011` (32 bit) |
| `a << n` | Sola kaydırma | Bitleri n sola it, sağdan 0 gir | `a << 1` = `0b11000` |
| `a >> n` | Sağa kaydırma | Bitleri n sağa it | `a >> 2` = `0b0011` |

Üç işlecin "kişiliği" register işlerinin temelidir:

- <b>AND, 0'larla temizler</b>, 1'lerle korur: `x & 0 = 0`, `x & 1 = x`.
- <b>OR, 1'lerle kurar</b>, 0'larla korur: <code>x &#124; 1 = 1</code>, <code>x &#124; 0 = x</code>.
- <b>XOR, 1'lerle tersler</b>, 0'larla korur: `x ^ 1 = ~x`, `x ^ 0 = x`.

Sola 1 kaydırmak 2 ile çarpmak, sağa 1 kaydırmak (işaretsiz sayıda) 2'ye bölmektir: `x << 3` = x × 8.

> [!WARNING]
> `&` ile `&&` farklıdır. `&` her bit çiftine ayrı uygulanır; `&&` değerlerin tamamını doğru/yanlış olarak yorumlar ve 0 ya da 1 döndürür. `0x2 & 0x1` = 0 ama `0x2 && 0x1` = 1.

### <a name="c5-i̇şleç-önceliği-tuzağı"></a>İşleç önceliği tuzağı

Karşılaştırma işleçleri (`==`, `!=`, `<`) bit işleçlerinden <b>önce</b> hesaplanır:

```c
if (reg & MASK == MASK)       /* aslında: reg & (MASK == MASK)  ->  reg & 1  */
if ((reg & MASK) == MASK)     /* doğru                                       */
```

<b>Kural:</b> Bit işlemlerini her zaman parantezle. `-Wall` bu tür ifadelerde uyarı verir.

---

## <a name="c5-52-maske-ve-dört-temel-i̇şlem"></a>5.2 Maske ve Dört Temel İşlem

<b>Maske</b> (mask), üzerinde işlem yapılacak bitlerin 1, diğerlerinin 0 olduğu bir sayıdır. Tek bir bit için maske `1u << n`'dir: bit 3 için `1u << 3` = `0x8`, bit 12 için `0x1000`, bit 31 için `0x8000 0000`.

Gömülü yazılımın neredeyse her satırında bu dört kalıbı görürsün:

| İşlem | Kalıp | Ne yapar? | [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'deki örnek |
|---|---|---|---|
| <b>SET</b> | <code>reg &#124;= mask;</code> | Maskedeki bitleri 1 yapar, diğerlerine dokunmaz | <code>RCC_AHB1ENR &#124;= (1u &lt;&lt; 3);</code> |
| <b>CLEAR</b> | `reg &= ~mask;` | Maskedeki bitleri 0 yapar, diğerlerine dokunmaz | `GPIOD_MODER &= ~(3u << 24);` |
| <b>TOGGLE</b> | `reg ^= mask;` | Maskedeki bitleri tersler | `GPIOD_ODR ^= (1u << 12);` |
| <b>CHECK</b> | `if (reg & mask)` | Maskedeki bitlerden biri 1 mi? | `if (GPIOA_IDR & (1u << 0))` |

CLEAR'deki `~mask` hedef bitte 0, diğer bütün bitlerde 1'dir. AND ile birleşince 0 hedefi temizler, 1'ler geri kalanı korur:

```text
 reg          = 1010 1000 0000 0000 0000 0000 0000 0000   (0xA800 0000)
 mask         = 1000 0000 0000 0000 0000 0000 0000 0000   (1u << 31)
 ~mask        = 0111 1111 1111 1111 1111 1111 1111 1111
 reg & ~mask  = 0010 1000 0000 0000 0000 0000 0000 0000   (0x2800 0000)
```

[`bitops_demo.c`](../code/05_bitwise/bitops_demo.c) dört işlemi `GPIOA_MODER`'in reset değeriyle başlayan bir değişkene uygulayıp her sonucu ikilik olarak yazdırır:

![bitops_demo çıktısı: SET, CLEAR, TOGGLE, CHECK ve MODER5 alanı işlemlerinin ikilik gösterimi](../images/bitwise/01_bitops_demo.png)

```bash
cd ~/Embedded_System/code/05_bitwise
make bitops_demo
./bitops_demo
```

<b>CHECK'in sonucu 0 ya da maskedir, 1 değil.</b> Bit 4 kuruluysa `reg & (1u << 4)` 16 döndürür:

```c
if ((reg & (1u << 4)) == 1)   /* YANLIŞ: hiçbir zaman doğru değil */
if ((reg & (1u << 4)) != 0)   /* doğru */
if ((reg >> 4) & 1u)          /* doğru: sonuç 0 veya 1 */
```

---

## <a name="c5-53-çok-bitli-alanlar-okudeğiştiryaz"></a>5.3 Çok Bitli Alanlar: Oku–Değiştir–Yaz

Register'ların çoğu birkaç bitlik <b>alanlardan</b> (field) oluşur: `GPIOx_MODER`'de her pin için 2 bit, `GPIOx_AFRL`'de 4 bit. Bir alana değer yazmak iki adımdır:

1. <b>Temizle:</b> Alanın bütün bitlerini 0 yap.
2. <b>Yaz:</b> Yeni değeri alanın yerine kaydırıp OR'la.

```c
reg = (reg & ~mask) | ((value << pos) & mask);
```

Neden önce temizliyoruz? Çünkü OR sadece 1 yapabilir, 0 yapamaz. `MODER5` (bit 11:10) şu an `11` iken `10` yazmak istediğini düşün:

```text
 Yanlış: reg |= (2u << 10)
   alan önce 11, OR 10  ->  11   (değişmedi!)

 Doğru:  reg = (reg & ~(3u << 10)) | (2u << 10)
   alan önce 11, temizle -> 00, OR 10 -> 10
```

Değeri `& mask` ile kırpmak, alana sığmayan bir değerin komşu alanı bozmasını önler.

Sık kullanacağın alanların konumu:

| Register | Pin y için alan | Maske |
|---|---|---|
| `GPIOx_MODER`, `OSPEEDR`, `PUPDR` | 2 bit, `2y`'den başlar | `3u << (2 * y)` |
| `GPIOx_AFRL` (y = 0–7) | 4 bit, `4y`'den başlar | `0xFu << (4 * y)` |
| `GPIOx_AFRH` (y = 8–15) | 4 bit, `4(y − 8)`'den başlar | `0xFu << (4 * (y - 8))` |

### <a name="c5-ayrılmış-bitleri-korumak"></a>Ayrılmış bitleri korumak

Oku-değiştir-yaz'ın bir faydası da dokunmadığın bitleri korumasıdır. Bazı register'larda "ayrılmış" (reserved) bitlerin reset değeri 0 değildir:

![RM0090 RCC_PLLCFGR: reset değeri 0x2400 3010, bit 31:28 ayrılmış alanı ve "reset değerinde tutulmalı" cümlesi işaretli](../images/bitwise/rm_pllcfgr.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.2 "RCC PLL configuration register (RCC_PLLCFGR)", s. 227</sub>

- ① Reset değeri `0x2400 3010`.
- ② Bit 31:28 ayrılmış.
- ③ "Reserved, must be kept at reset value": reset değerinde tutulmalı.

`0x2400 3010`'un en üst hanesi `2` = `0010`: ayrılmış bit 29 reset'te <b>1</b>'dir. Bu register'a `reg = 0x0740 2A04;` gibi doğrudan bir değer yazan kod bit 29'u sıfırlar ve kuralı çiğner. Doğrusu mevcut değeri okuyup sadece kendi alanlarını değiştirmektir.

---

## <a name="c5-54-yardımcı-makrolar-ve-adlandırma"></a>5.4 Yardımcı Makrolar ve Adlandırma

`0x7FC0` gibi "sihirli sayılar" yerine adlı sabitler kullanmak hem okunurluğu artırır hem hatayı azaltır. Arm'ın CMSIS standardı ve ST'nin başlıkları her alan için iki sabit tanımlar: <b>`_Pos`</b> (alanın en düşük biti) ve <b>`_Msk`</b> (alanın maskesi). Kitap boyunca aynı adlandırmayı kullanacağız:

```c
#define GPIO_MODER_MODER5_Pos   10u                               /* bit 11:10 */
#define GPIO_MODER_MODER5_Msk   (3u << GPIO_MODER_MODER5_Pos)     /* 0x0000 0C00 */
#define RCC_AHB1ENR_GPIODEN     (1u << 3)                         /* tek bitlik alan */

/* Kullanım */
reg = (reg & ~GPIO_MODER_MODER5_Msk) | (2u << GPIO_MODER_MODER5_Pos);   /* yaz */
v   = (reg & GPIO_MODER_MODER5_Msk) >> GPIO_MODER_MODER5_Pos;           /* oku */
```

Adlar doğrudan reference manual'daki register ve alan adlarıdır: Kodu okuyan kişi belgeyi açıp aynı adı arayabilir. Kendi `stm32f407xx.h` başlığımızı [Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)'de yazacağız.

Tekrar eden kalıplar için küçük makrolar da yazılır ([`bitops.h`](../code/05_bitwise/bitops.h)):

```c
#define BIT(n)                  (1u << (n))
#define SET_BITS(reg, mask)     ((reg) |= (mask))
#define CLEAR_BITS(reg, mask)   ((reg) &= ~(mask))
```

Argümanların parantez içinde olduğuna dikkat et: `BIT(n + 1)`, `1u << (n + 1)` diye açılır. Makroların kuralları [Bölüm 10](#c10-bölüm-10--önişlemci-makrolar-ve-inline-fonksiyonlar)'da.

Bu kalıpları okunur yazmak performanstan bir şey kaybettirmez: Cortex-M4'te derleyici "temizle, kaydır, OR'la" ifadesini çoğu zaman tek bir komuta (`BFI`, bit alanı ekle) çevirir.

---

## <a name="c5-55-kaydırma-tuzakları"></a>5.5 Kaydırma Tuzakları

Kaydırmanın üç kuralı vardır:

| # | Kural | Örnek | Sonuç |
|---|---|---|---|
| ① | Tipin genişliği kadar veya daha fazla kaydırmak <b>tanımsız</b> | `x << 32` (x 32 bit) | Tanımsız |
| ② | İşaretli bir değeri, sonuç sığmayacak şekilde sola kaydırmak <b>tanımsız</b> | `1 << 31` | Tanımsız; doğrusu `1u << 31` |
| ③ | Negatif bir sayıyı sağa kaydırmanın sonucu derleyiciye bağlı | `-16 >> 2` | GCC'de −4 |

② yüzünden ortaya çıkan gizli bir tuzak: Küçük tipler önce işaretli `int`'e terfi eder. `uint8_t b = 0x80;` iken `b << 24` = `0x8000 0000` işaretli `int`'e sığmaz. Bir byte dizisinden 32 bitlik değer oluştururken bu yüzden önce işaretsiz geniş tipe çeviririz ([4.7](#c4-47-endianness-byte-sırası)'teki `load_be32`):

```c
uint32_t v = (uint32_t)p[0] << 24;   /* doğru */
uint32_t w = p[0] << 24;             /* p[0] >= 0x80 ise tanımsız */
```

> [!TIP]
> Bit işlemlerinde kural basit: <b>işaretsiz tipler kullan</b>, sabitlere `u` ekle, küçük tipleri kaydırmadan önce `uint32_t`'ye çevir.

---

## <a name="c5-56-okudeğiştiryaz-atomik-değildir"></a>5.6 Oku–Değiştir–Yaz Atomik Değildir

[1.8](#c1-18-derle-yükle-çalıştır)'de `RCC_AHB1ENR |= (1u << 3);` satırının üç komuta (oku, değiştir, yaz) dönüştüğünü gördük. Bu üç komutun arasına bir <b>kesme</b> girerse ne olur?

Ana döngü yeşil LED'i (PD12) yakıyor, bir kesme de kırmızı LED'i (PD14) yakıyor. İkisi de `GPIOD_ODR |= ...` kullanıyor:

```text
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

Ana döngü ODR'yi kesmeden <b>önce</b> okudu, kesmeden <b>sonra</b> eski değerin üzerine yazdı; kesmenin yaptığı değişiklik kayboldu. Bu hata nadiren, rastgele zamanlarda ortaya çıkar. Bu tür hatalara <b>yarış durumu</b> (race condition) denir.

ST bu sorunu GPIO için donanımda çözmüştür:

![RM0090 Bölüm 8.3: GPIOx_BSRR'nin amacı, GPIO register'larına atomik oku/değiştir erişimi sağlamak ve okuma ile değiştirme arasında IRQ riskini ortadan kaldırmaktır](../images/bitwise/rm_gpio_atomic.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.3 "GPIO functional description", s. 270</sub>

`GPIOx_BSRR`'ye yazmak için önce okumak gerekmez: 1 yazılan bit pini değiştirir, 0 yazılan bitlerin etkisi yoktur. Tek bir yazma komutu, araya kesme girecek boşluk yok:

| Yöntem | Kod | Komutlar | Atomik mi? |
|---|---|---|---|
| ODR oku-değiştir-yaz | <code>GPIOD_ODR &#124;= (1u &lt;&lt; 12);</code> | `LDR` + `ORR` + `STR` | Hayır |
| BSRR | `GPIOD_BSRR = (1u << 12);` | `STR` | Evet |

Her register'ın BSRR gibi bir karşılığı yoktur. O durumlarda kesmeler kısa süre kapatılır (kritik bölge, [Bölüm 16](#c16-bölüm-16--i̇stisnalar-kesmeler-ve-nvic)) veya register'a sadece tek bir yerden yazılacak şekilde tasarım yapılır.

> [!IMPORTANT]
> `volatile` bu sorunu <b>çözmez</b> ([Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)): Oku-değiştir-yaz yine üç ayrı komuttur. Mülakatlarda "volatile atomikliği garanti eder mi?" sorusunun cevabı <b>hayır</b>dır.

---

## <a name="c5-57-klasik-bit-bulmacaları"></a>5.7 Klasik Bit Bulmacaları

Gömülü mülakatların canlı kodlama kısmında en sık sorulan problemler bit bulmacalarıdır. Hepsi testleriyle birlikte [`puzzles.c`](../code/05_bitwise/puzzles.c) dosyasında.

### <a name="c5-kurulu-bitleri-saymak"></a>Kurulu bitleri saymak

Saf yöntem 32 bitin her birine bakar. Daha iyisi şu gözleme dayanır: <b>`x & (x - 1)` en düşük 1 bitini siler.</b> Döngü sadece 1 sayısı kadar döner:

```c
unsigned popcount(uint32_t x)
{
    unsigned count = 0;
    while (x) {
        x &= x - 1u;           /* en düşük 1'i sil */
        count++;
    }
    return count;
}
```

Neden çalışır? `x - 1`, en düşük 1 bitini 0 yapar, sağındaki 0'ları 1 yapar. AND ikisini birleştirince sadece o bit silinir:

```text
 x       = 0101 1000
 x - 1   = 0101 0111
 x & ... = 0101 0000      (en düşük 1 silindi)
```

### <a name="c5-2nin-kuvveti-mi"></a>2'nin kuvveti mi?

2'nin kuvvetlerinde tek bir 1 biti vardır; onu silince sıfır kalır. 0 ayrıca dışarıda bırakılır:

```c
int is_power_of_two(uint32_t x)
{
    return x != 0u && (x & (x - 1u)) == 0u;
}
```

Benzer bir kalıp: `x & -x` sadece en düşük 1 bitini bırakır (`0x58 & -0x58` = `0x08`).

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

![puzzles programının çıktısı: bütün bulmacaların sonuçları ve testlerin geçmesi](../images/bitwise/05_puzzles.png)

```bash
make puzzles
./puzzles
```

`puzzles.c`'de döndürme (rotate), eşlik (parity) ve en yüksek bit fonksiyonları da var; aynı fikirlerle yazılmıştır.

---

## <a name="c5-58-özet"></a>5.8 Özet

- AND 0'larla temizler, OR 1'lerle kurar, XOR 1'lerle tersler. Bit işlemlerini işaretsiz tiplerle ve parantezle yaz.
- Dört kalıp: SET <code>&#124;=</code>, CLEAR `&= ~`, TOGGLE `^=`, CHECK `&`. CHECK'in sonucu 0 veya maskedir.
- Çok bitli alan: önce temizle, sonra kaydırılmış ve maskelenmiş değeri OR'la. Oku-değiştir-yaz ayrılmış bitleri de korur.
- `_Pos`/`_Msk` adları belgedeki adlarla birebir eşleşir.
- `x << 32` ve `1 << 31` tanımsızdır; sabitlere `u` ekle.
- Oku-değiştir-yaz atomik değildir; kesmelerle yarış durumu oluşturur. GPIO'da çözüm BSRR. `volatile` atomiklik sağlamaz.
- `x & (x - 1)` en düşük 1'i siler.

| Akılda kalsın | |
|---|---|
| n. biti kur | <code>r &#124;= 1u &lt;&lt; n</code> |
| n. biti temizle | `r &= ~(1u << n)` |
| n. biti tersle | `r ^= 1u << n` |
| n. bit kurulu mu | `(r >> n) & 1u` |
| Alana yaz | <code>r = (r & ~msk) &#124; ((v &lt;&lt; pos) & msk)</code> |

---

## <a name="c5-59-karşılaşılabilecek-problemler"></a>5.9 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Bir alana yazılan değer "tutmuyor" | Alan temizlenmeden OR'landı | Önce `&= ~mask`, sonra OR |
| Bir alana yazınca komşu pin bozuluyor | Değer maskelenmedi ya da `=` ile bütün register yazıldı | `(v << pos) & msk`; oku-değiştir-yaz |
| `if (reg & MASK == MASK)` hiç doğru olmuyor | `==` önce hesaplanıyor | <code>if ((reg & MASK) == MASK)</code> |
| Bit kontrolü `== 1` ile hep yanlış | `reg & (1u << n)` sonucu 0 veya 2<sup>n</sup> | `!= 0` veya `(reg >> n) & 1u` |
| 31. bitle çalışan kod tuhaf davranıyor | `1 << 31` işaretli taşma | `1u << 31` |
| Bir LED ara sıra, rastgele sönüyor | Ana döngü ve kesme aynı register'a oku-değiştir-yaz yapıyor | BSRR veya kritik bölge |

---

## <a name="c5-510-mini-proje"></a>5.10 Mini Proje

### <a name="c5-gereksinim"></a>Gereksinim

Bir register değerini alanlarına ayırıp her alanın değerini ve anlamını yazan <b>`regdecode`</b> komut satırı aracını yaz:

```bash
./regdecode GPIOx_MODER 0xA8000000
```

Hata ayıklarken GDB'den okuduğun bir register değerini bu araçla anında çözebileceksin. Yeni bir register eklemek <b>kodu değiştirmeden</b>, sadece bir tabloya satır ekleyerek yapılabilmeli.

### <a name="c5-tasarım"></a>Tasarım

Bilgiyi koddan ayırırız: Her register bir alan listesidir; her alanın adı, bit aralığı ve (varsa) değer adları vardır. Buna <b>tablo güdümlü</b> (table-driven) tasarım denir:

```c
struct field {
    const char *name;
    unsigned hi, lo;                 /* bit aralığı [hi:lo] */
    const char *const *values;       /* değer adları; NULL ise sayı olarak yaz */
    unsigned nvalues;
};

static const char *const pllsrc_values[] = { "HSI", "HSE" };
static const struct field pllcfgr_fields[] = {
    { "PLLQ",   27, 24, NULL, 0 },
    { "PLLSRC", 22, 22, pllsrc_values, 2 },
    { "PLLN",   14,  6, NULL, 0 },
    { "PLLM",    5,  0, NULL, 0 },
};
```

`struct` burada sadece birkaç bilgiyi bir arada tutmak için kullanılıyor; ayrıntısı [Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)'de.

### <a name="c5-kod"></a>Kod

[`code/05_bitwise/regdecode/regdecode.c`](../code/05_bitwise/regdecode/regdecode.c). İşin kalbi bir alanı çıkaran fonksiyon:

```c
static uint32_t extract(uint32_t value, unsigned hi, unsigned lo)
{
    unsigned width = hi - lo + 1u;
    uint32_t mask = (width == 32u) ? 0xFFFFFFFFu : ((1u << width) - 1u);
    return (value >> lo) & mask;
}
```

32 bitlik alan ayrıca ele alınır, çünkü `1u << 32` tanımsızdır ([5.5](#c5-55-kaydırma-tuzakları)).

### <a name="c5-test"></a>Test

![regdecode çıktısı: RCC_PLLCFGR'nin reset değeri ve 168 MHz değeri, USART_SR'nin reset değeri](../images/bitwise/07_regdecode.png)

![regdecode ile GPIOA_MODER reset değerinin pin pin çözülmesi](../images/bitwise/08_regdecode_moder.png)

```bash
cd ~/Embedded_System/code/05_bitwise/regdecode
make
./regdecode GPIOx_MODER 0xA8000000
./regdecode RCC_PLLCFGR 0x24003010
./regdecode USART_SR 0xC0
```

- `0xA800 0000` (`GPIOA_MODER`'in reset değeri): PA13, PA14, PA15 alternate function (hata ayıklama pinleri), diğerleri giriş.
- `USART_SR` reset değeri `0xC0`: TXE ve TC 1, yani gönderme tamponu boş.
- `RCC_PLLCFGR` alanlarının anlamını saat bölümünde ([Bölüm 14](#c14-bölüm-14--rcc-saat-ağacı-ve-çevre-birimi-saatleri)) göreceksin.

<b>Genişletme:</b> `GPIOx_AFRL` register'ını tabloya ekle.

---

## <a name="c5-511-teorik-değerlendirme-soruları"></a>5.11 Teorik Değerlendirme Soruları

1. `0x5A & 0x0F`, <code>0x5A &#124; 0x0F</code>, `0x5A ^ 0x0F` sonuçları nedir?
2. `flags & 0x04` ile `flags && 0x04` arasındaki fark nedir? `flags = 0x03` için sonuçları nedir?
3. `reg &= ~(1u << 7);` satırı ne yapar? `~` olmasaydı ne olurdu?
4. Çok bitli bir alana yazmadan önce neden alanı temizlemek gerekir?
5. `if ((reg & (1u << 5)) == 1)` neden hatalıdır?
6. Oku-değiştir-yaz neden atomik değildir? STM32F4'te bir GPIO pinini atomik olarak nasıl 1 yaparsın?

### <a name="c5-cevap-anahtarı"></a>Cevap Anahtarı

1. `0x5A` = `0101 1010`, `0x0F` = `0000 1111`. AND = `0x0A`, OR = `0x5F`, XOR = `0x55`.
2. `&` bit bit AND'dir: `0x03 & 0x04` = 0. `&&` mantıksal VE'dir: iki taraf da sıfırdan farklı, sonuç 1.
3. `1u << 7` = `0x80`; `~` ile `0xFFFF FF7F` olur; AND bit 7'yi temizler, diğerlerini korur. `~` olmasaydı `reg &= 0x80` bit 7 dışındaki her şeyi silerdi.
4. OR sadece 1 yapabilir. Alan `11` iken `10` yazmak için OR'larsan sonuç `11` kalır.
5. Bit kuruluysa sonuç 32'dir, 1 değil; koşul hiç doğru olmaz.
6. Okuma, değiştirme, yazma üç ayrı komuttur; arada gelen bir kesme aynı register'ı değiştirirse ana kod eski değerin üzerine yazar. Atomik yol: `GPIOx_BSRR`'nin ilgili bitine 1 yazmak.

---

## <a name="c5-512-uygulamalı-lab-ve-kodlama-soruları"></a>5.12 Uygulamalı Lab ve Kodlama Soruları

Çözümler: [`code/05_bitwise/lab/`](../code/05_bitwise/lab/). `make test` testli çözümleri çalıştırır.

<b>Lab 5.1 — Kâğıt üzerinde.</b> `reg = 0x0000 F0F0` iken her satırın sonucunu (birbirinden bağımsız) onaltılık yaz.

```c
reg |= (1u << 0) | (1u << 31);           /* (a) */
reg &= ~0x00F0u;                         /* (b) */
reg ^= 0xFFFFu;                          /* (c) */
reg = (reg & ~(0xFu << 8)) | (0x5u << 8);/* (d) */
(reg >> 12) & 0xFu;                      /* (e) okunan değer */
```

<b>Çözüm:</b> (a) `0x8000 F0F1`, (b) `0x0000 F000`, (c) `0x0000 0F0F`, (d) `0x0000 F5F0`, (e) `0xF`.

<b>Lab 5.2 — Maskeleme hatalarını düzelt.</b> [`mask_bugs.c`](../code/05_bitwise/lab/mask_bugs.c)'deki beş fonksiyonun hepsi testten geçemiyor. Derleyici uyarısını ve test çıktısını kullanarak hataları bul.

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
- (C) `==` önce hesaplanır, ifade `reg & 1` olur. Doğrusu `(reg & (1u << 4)) != 0`.
- (D) Sonuç 0 veya 2<sup>n</sup>'dir: `(reg >> n) & 1u`.
- (E) Terslemek XOR'dur: `reg ^ (1u << n)`.

<b>Lab 5.3 — Genel alan fonksiyonları.</b> Herhangi bir `[hi:lo]` aralığı için `bits_mask()`, `field_extract()` ve `field_insert()` fonksiyonlarını yaz. Tek bitlik (`[5:5]`) ve tam genişlikli (`[31:0]`) alanlarda da doğru çalışmalı.

<b>Çözüm</b> ([`fields.c`](../code/05_bitwise/lab/fields.c)):

```c
uint32_t bits_mask(unsigned hi, unsigned lo)
{
    unsigned width = hi - lo + 1u;
    uint32_t ones = (width >= 32u) ? 0xFFFFFFFFu : ((1u << width) - 1u);
    return ones << lo;
}

uint32_t field_insert(uint32_t reg, unsigned hi, unsigned lo, uint32_t v)
{
    uint32_t m = bits_mask(hi, lo);
    return (reg & ~m) | ((v << lo) & m);
}
```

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

Konuşarak: "`1u` kullanıyorum ki n = 31'de işaretli taşma olmasın. Argümanları parantez içine alıyorum ki `BIT_SET(a, i + 1)` doğru açılsın. CHECK'in sonucu her zaman 0 veya 1."

<b>Sık yapılan hatalar:</b> `1 << n` (işaretli), parantezsiz argümanlar.

---

<b>S2. (Canlı kodlama) 32 bitlik bir sayıdaki 1 bitlerini say.</b>

<b>İdeal cevap:</b> [5.7](#c5-57-klasik-bit-bulmacaları)'deki `x &= x - 1` döngüsü: tur sayısı 1 bitlerinin sayısı kadardır (en kötü 32). Daha hızlısı için 16 veya 256 elemanlı tablo kullanılabilir; seçim bellek ile hız arasındaki dengeye bağlıdır.

<b>Mülakatçı neyi ölçüyor?</b> `x & (x - 1)`'i bilip bilmediğini.

---

<b>S3. Bir sayının 2'nin kuvveti olup olmadığını tek satırda kontrol et.</b>

<b>İdeal cevap:</b> `return x && !(x & (x - 1));` 2'nin kuvvetinde tek bir 1 biti vardır; `x & (x - 1)` onu siler ve sıfır kalır. `x = 0` ayrıca dışarıda bırakılır.

<b>Sık yapılan hata:</b> 0 durumunu unutmak.

---

<b>S4. (Canlı kodlama) Bir register'ın bit 11:8 alanına 5 değerini yaz; diğer bitlere dokunma.</b>

<b>İdeal cevap:</b>

```c
reg = (reg & ~(0xFu << 8)) | ((5u & 0xFu) << 8);
```

"Maske `0xF << 8` = `0xF00`. Tersiyle AND'leyip alanı temizliyorum, sonra değeri yerine kaydırıp OR'luyorum. Değeri de maskeliyorum ki komşu alana taşmasın."

---

<b>S5. `GPIOD->ODR |= (1 << 12);` satırında ne sorun olabilir?</b>

<b>İdeal cevap:</b> İki sorun var. `1 << 12` işaretlidir; 12 için zararsız ama 31 için tanımsız olurdu, `1u` kullanırım. Daha önemlisi satır oku-değiştir-yaz'dır, atomik değildir: Aynı porta bir kesme de yazıyorsa değişiklik kaybolabilir. STM32'de `GPIOD->BSRR = (1u << 12);` tek yazmayla atomik olarak kurar, `(1u << (12 + 16))` temizler. `volatile` bu sorunu çözmez.

<b>Mülakatçı neyi ölçüyor?</b> Kesmelerle ortaya çıkan eşzamanlılık hatalarının farkında olup olmadığını.

---

<b>S6. Geçici değişken kullanmadan iki değişkenin değerini değiştir. Gerçek kodda kullanır mısın?</b>

<b>İdeal cevap:</b> `a ^= b; b ^= a; a ^= b;` Ama kullanmam: İki işaretçi aynı değişkeni gösteriyorsa (`swap(&x, &x)`) değer sıfırlanır, okunurluk düşer ve derleyicinin geçici değişkenli takası zaten daha hızlıdır.

<b>Mülakatçı neyi ölçüyor?</b> Hileyi bilmenin yanında neden kullanılmaması gerektiğini söyleyebilmeni.

---

## <a name="c5-514-kaynakça"></a>5.14 Kaynakça

- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 7.3.2 (`RCC_PLLCFGR`), 8.3 ve 8.4.7 (`GPIOx_BSRR`).
- Arm, [CMSIS-Core (Cortex-M)](https://arm-software.github.io/CMSIS_6/latest/Core/index.html): `_Pos`/`_Msk` adlandırması.
- ISO/IEC 9899:2011 (C11), taslak N1570. §6.5.7 (kaydırma işleçleri).
- Henry S. Warren Jr., <i>Hacker's Delight</i>, 2. baskı, Addison-Wesley, 2012. Bölüm 2 ve 5: bit bulmacalarının ana kaynağı.
- Sean Eron Anderson, ["Bit Twiddling Hacks"](https://graphics.stanford.edu/~seander/bithacks.html), Stanford Üniversitesi.
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/) (soru 7: bit kurma/temizleme).


<div class="page-break"></div>

# <a name="c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek"></a>Bölüm 6 — `volatile`, `const`, `static`, `extern`: Anahtar Kelimeler ve Bellek

> <b>Bu bölümde:</b>
> - Farklı türdeki değişkenlerin Flash'ta mı RAM'de mi yaşadığını `nm` ile göreceksin.
> - `volatile` olmadan derleyicinin bir bekleme döngüsünü sonsuz döngüye çevirdiğini gerçek Cortex-M4 koduyla göreceksin.
> - `volatile`'ın ne zaman gerektiğini ve neyi <b>çözmediğini</b> öğreneceksin.
> - `const` ile tabloları Flash'a koymayı, `static` ile bir modülün iç durumunu gizlemeyi, `extern` ile değişkeni dosyalar arasında paylaşmayı öğreneceksin.
> - SysTick kesmesiyle çalışan bir LED programını önce `volatile`'sız (donuyor), sonra `volatile`'lı (çalışıyor) yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup) — section'lar ve startup, [Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler) — oku-değiştir-yaz'ın atomik olmaması.

---

## <a name="c6-61-bir-değişken-bellekte-nerede-yaşar"></a>6.1 Bir Değişken Bellekte Nerede Yaşar?

[2.6](#c2-26-linkerld-neyi-nereye-koyacağını-söylemek)'da gördüğümüz section'ları hatırlayalım: kod `.text`'te ve `const` veri `.rodata`'da (Flash), ilk değerli değişkenler `.data`'da, ilk değersizler `.bss`'te (RAM), yerel değişkenler stack'te. Bu bölümün anahtar kelimeleri bir değişkenin hangi kutuya gideceğini değiştirir. [`sections.c`](../code/06_keywords/sections/sections.c):

```c
uint32_t        boot_count = 7;              /* .data   : ilk değerli global      */
uint32_t        error_count;                 /* .bss    : ilk değersiz global     */
uint32_t        zero_init = 0;               /* .bss    : 0 ile başlayan global   */
const uint8_t   crc_table[256] = { 1, 2 };   /* .rodata : const dizi (Flash)      */
static uint16_t file_local = 3;              /* .data   : static global           */

uint32_t next_id(void)                       /* .text   : kod                     */
{
    static uint32_t id;                      /* .bss    : fonksiyon içi static     */
    uint32_t step = 1;                       /* stack (veya register)              */
    id += step;
    return id + file_local;
}
```

Bu bölümün kodları, [Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup)'deki gibi `.data`'yı kopyalayıp `.bss`'i sıfırlayan bir startup kullanır ([`code/06_keywords/common/`](../code/06_keywords/common/)).

![sections programının boyutu ve nm çıktısı: her sembolün adresi, boyutu ve bölümü](../images/keywords/01_sections.png)

```bash
cd ~/Embedded_System/code/06_keywords/sections
make
make nm
```

`nm`'in harf sütunu: `T` kod, `R` `.rodata`, `D` `.data`, `B` `.bss` (küçük harf: sadece o dosyaya ait). Adres `0x0800 xxxx` ise Flash, `0x2000 xxxx` ise RAM. Gözlemler:

- `zero_init = 0` açıkça ilklendirilmiş olsa da `.bss`'te: 0'ı Flash'ta saklamaya gerek yok.
- Fonksiyon içindeki `static uint32_t id;` bir global gibi `.bss`'te, sabit bir RAM adresinde yaşıyor (adı `id.0`). <b>Fonksiyon içi `static` değişken stack'te değildir.</b>
- `crc_table` Flash'ta: `const` olduğu için RAM harcamıyor.
- `file_local` listede <b>yok</b>. `static` olduğu için başka dosya onu göremez ve bu dosyada hiç değişmiyor; derleyici onu silip yerine 3 sabitini kullanmış.

> [!TIP]
> RAM kıttır. Değişmeyecek her tabloyu `const` yap: `.data`'dan `.rodata`'ya geçer. 256 byte'lık `crc_table` `const` olmasaydı 256 byte Flash <b>ve</b> 256 byte RAM harcardı.

---

## <a name="c6-62-volatile-derleyicinin-göremediği-değişiklikler"></a>6.2 `volatile`: Derleyicinin Göremediği Değişiklikler

Optimizasyon yapan bir derleyici, programın sonucu değişmediği sürece kodu istediği gibi dönüştürebilir:

- Bir değişkeni bir kez okuyup değerini register'da tutar, tekrar bellekten okumaz.
- Sonucu kullanılmayan hesapları ve "boş" döngüleri siler.
- Art arda iki yazmanın ilkini, ikincisi onu ezeceği için siler.

Ama derleyici sadece <b>kendi gördüğü kodu</b> bilir. Bir değişkeni bir kesme fonksiyonu veya donanımın kendisi değiştiriyorsa bu varsayımlar yanlış olur. <b>`volatile`</b> derleyiciye şunu söyler: "Bu değer senin bilmediğin yollarla değişebilir. Her okumayı ve her yazmayı, tam yazıldığı gibi ve yazıldığı sırada yap."

[`volatile_demo.c`](../code/06_keywords/volatile/volatile_demo.c) aynı işi `volatile`'lı ve `volatile`'sız yazıyor; `-O2` ile derleyip karşılaştıralım.

<b>1. Bir bayrağı beklemek.</b> Bir kesmenin 1 yapacağı bayrağı bekleyen döngü:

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

`wait_plain` bayrağı <b>bir kez</b> okuyor; değer 0 ise `b.n 8` ile kendine dallanan bir sonsuz döngüye giriyor. Derleyiciye göre döngüde bayrağı değiştiren bir şey yok, o halde 0 ise sonsuza kadar 0 kalır. Kesmenin bayrağı 1 yapması hiçbir şeyi değiştirmez, çünkü bayrak bir daha okunmaz. `wait_vol` ise her turda `ldr` ile bayrağı yeniden okuyor.

<b>2. Register'a art arda iki yazma, boş döngü, çift okuma.</b>

```c
#define REG_PLAIN  (*(uint32_t *)0x40023C04u)          /* FLASH_KEYR */
#define REG_VOL    (*(volatile uint32_t *)0x40023C04u)

void unlock_plain(void) { REG_PLAIN = 0x45670123u; REG_PLAIN = 0xCDEF89ABu; }
void unlock_vol(void)   { REG_VOL   = 0x45670123u; REG_VOL   = 0xCDEF89ABu; }
```

![unlock_plain'de birinci yazma silinmiş, sadece ikinci kalmış; delay_plain boş fonksiyon olmuş; read_twice_plain tek okuma yapıyor](../images/keywords/04_dead_store.png)

- `unlock_plain`: Flash kilidini açmak için bu register'a sırayla iki anahtar yazılmalı. Derleyici ilk yazmayı "nasılsa üzerine yazılıyor" diye silmiş; kilit hiç açılmaz.
- `delay_plain`: Boş bekleme döngüsü tamamen silinmiş, geriye sadece `bx lr` (dön) kalmış. [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'deki `delay()`'in parametresini bu yüzden `volatile` yapmıştık.
- `read_twice_plain`: İki okuma bire inmiş. Donanım register'larında her okumanın bir anlamı vardır; değer iki okuma arasında değişmiş olabilir.

> [!NOTE]
> `-O0` ile derlediğinde hepsi `volatile`'sız da "doğru" çalışır, çünkü optimizasyon yapılmaz. `volatile` hatalarının en sinsi yanı budur: debug derlemede (`-O0`) her şey çalışır, release derlemede (`-O2`) cihaz kilitlenir.

---

## <a name="c6-63-volatile-ne-zaman-kullanılır-neyi-çözmez"></a>6.3 `volatile` Ne Zaman Kullanılır, Neyi Çözmez?

Üç kullanım yeri vardır:

| Durum | Neden? | Örnek |
|---|---|---|
| <b>Donanım register'ları</b> | Değeri donanım değiştirir; her okumanın ve yazmanın bir etkisi vardır | `#define GPIOD_ODR (*(volatile uint32_t *)0x40020C14u)` |
| <b>Kesme ile ana kodun paylaştığı değişkenler</b> | Kesme, derleyicinin "görmediği" bir anda değeri değiştirir | `static volatile uint32_t g_ticks;` |
| <b>RTOS görevleri veya DMA ile paylaşılan bellek</b> | Başka bir görev veya donanım değeri değiştirir | Bölüm 28 ve 32 |

[Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'den beri kullandığımız register makrosunu artık okuyabiliriz:

```c
#define GPIOD_ODR   (*(volatile uint32_t *)0x40020C14u)
```

`0x40020C14u` bir sayıdır. `(volatile uint32_t *)` onu "volatile bir 32 bitlik değerin adresi" yapar. Baştaki `*` o adresteki değeri alır; sonuç bir değişken gibi okunup yazılabilir. İşaretçilerin ayrıntısı [Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri)'de.

### <a name="c6-volatile-atomiklik-sağlamaz"></a>`volatile` atomiklik sağlamaz

[5.6](#c5-56-okudeğiştiryaz-atomik-değildir)'daki yarış durumu `volatile` ile düzelmez. `volatile`'ın garantisi her erişimin <b>yapılmasıdır</b>. Ama `g_counter++` yine üç komuttur (oku, artır, yaz) ve arasına kesme girebilir:

```c
static volatile uint32_t g_counter;

void TIM2_IRQHandler(void) { g_counter++; }   /* kesme */
void main_loop(void)       { g_counter++; }   /* ana kod: oku-artır-yaz, kesilebilir */
```

Ana kod değeri okuduktan sonra kesme gelip artırırsa, ana kod eski değerin bir fazlasını yazar; kesmenin artırması kaybolur. Çözümler: kesmeleri kısa süre kapatmak (kritik bölge, [Bölüm 16](#c16-bölüm-16--i̇stisnalar-kesmeler-ve-nvic)) veya her değişkene sadece tek bir yerin yazmasını sağlamak.

> [!IMPORTANT]
> Mülakat cümlesi: <b>"`volatile` her erişimin yapılmasını sağlar; atomiklik sağlamaz."</b> Derleyiciye "bu değişkeni önbelleğe alma" der, eşzamanlı erişimi güvenli hale getirmez.

`volatile`'ı gereksiz yere her yere koymak da çözüm değildir: Derleyicinin optimizasyonlarını o değişken için kapatır, kodu yavaşlatır ve büyütür. Sadece derleyicinin göremediği bir değiştiricisi olan nesnelere koy.

---

## <a name="c6-64-const-salt-okunur"></a>6.4 `const`: Salt Okunur

`const` "bu nesneyi değiştirmeyeceğim" sözüdür. İki faydası vardır: Derleyici değiştirme girişimini derleme anında yakalar ve global `const` nesneler <b>Flash'a</b> yerleşir:

```c
const uint8_t crc_table[256] = { ... };   /* .rodata: Flash, 0 byte RAM          */
uint8_t       crc_table[256] = { ... };   /* .data:  256 byte Flash + 256 byte RAM */
```

Konfigürasyon tabloları, font bitmap'leri, sinüs tabloları, metinler... hepsi `const` olmalı.

Fonksiyon parametrelerinde `const`, fonksiyonun veriyi değiştirmeyeceğini hem okura hem derleyiciye söyler:

```c
void uart_send(const uint8_t *data, size_t len);   /* tamponu değiştirmez */
```

`const`'un işaretçilerle birlikte nasıl okunduğu [Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri)'de.

### <a name="c6-const-volatile-çelişki-değil"></a>`const volatile`: Çelişki değil

İkisi bir arada kullanılabilir; anlamları farklıdır:

- `const`: <b>Benim kodum</b> bu nesneyi değiştirmeyecek.
- `volatile`: <b>Başka biri</b> (donanım) bu nesneyi değiştirebilir.

Salt okunur bir donanım durum register'ı tam olarak budur: Kod ona yazmaz ama değeri donanım tarafından sürekli değişir. Arm'ın CMSIS başlıkları bunun için `__I` (`volatile const`, sadece okunur) ve `__IO` (`volatile`, okunur-yazılır) makrolarını tanımlar; [Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)'de kendi başlığımızda kullanacağız.

---

## <a name="c6-65-static-üç-farklı-anlam"></a>6.5 `static`: Üç Farklı Anlam

`static` nerede kullanıldığına göre farklı iş yapar:

| Nerede? | Anlamı |
|---|---|
| <b>Fonksiyon içindeki değişken</b> | Değişken stack'te değil `.data`/`.bss`'te yaşar; değeri çağrılar arasında korunur; ilk değeri programın başında <b>bir kez</b> verilir |
| <b>Dosya kapsamındaki değişken</b> | Sadece bu `.c` dosyasından görülebilir; başka dosyadaki aynı adlı değişkenle çakışmaz |
| <b>Fonksiyon</b> | Sadece bu dosyadan çağrılabilir |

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

Durumunu hatırlaması gereken fonksiyonlar için kullanılır: bir debounce sayacı, bir durum makinesinin durumu.

> [!WARNING]
> Fonksiyon içi `static` değişken kullanan bir fonksiyon hem ana koddan hem bir kesmeden çağrılırsa, ikisi aynı değişkeni paylaşır ve birbirinin durumunu bozar.

### <a name="c6-dosya-kapsamında-static-gizleme"></a>Dosya kapsamında `static`: Gizleme

C'de `private` yoktur; bir modülün iç durumunu gizlemenin yolu `static`'tir. Bir sürücünün iç değişkenleri ve yardımcı fonksiyonları `static` olmalı, dışarıya sadece başlık dosyasındaki fonksiyonlar açılmalıdır. Böylece:

1. `uart.c` ve `spi.c`'nin ikisi de `static uint8_t s_buffer[64];` tanımlayabilir, çakışmaz.
2. Değişkeni kimin değiştirdiği tek dosyaya bakarak bulunur.
3. Derleyici daha iyi optimize eder (`file_local` örneği).

Kitabın kod stilinde dosyaya özel değişkenler `s_` önekiyle (`s_peak`), global değişkenler `g_` önekiyle (`g_ticks`) adlandırılır.

---

## <a name="c6-66-extern-ve-bağlantı-birden-fazla-dosyada-çalışmak"></a>6.6 `extern` ve Bağlantı: Birden Fazla Dosyada Çalışmak

Her `.c` dosyası ayrı derlenir, linker hepsini birleştirir ([Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup)). Bir dosyadaki değişkeni başka dosyada kullanmak için iki kavramı ayırt etmek gerekir:

| | Tanım (definition) | Bildirim (declaration) |
|---|---|---|
| Ne yapar? | Nesneyi <b>oluşturur</b>, bellek ayırır | Derleyiciye nesnenin <b>var olduğunu ve tipini</b> söyler |
| Kaç tane? | Programda <b>tam bir tane</b> | İstediğin kadar |
| Nerede? | Tek bir `.c` dosyasında | Başlık dosyasında |
| Örnek | `uint32_t g_event_count;` | `extern uint32_t g_event_count;` |

Doğru düzen ([`code/06_keywords/linkage/`](../code/06_keywords/linkage/)):

```c
/* counter.h — arayüz: sadece bildirimler */
extern uint32_t g_event_count;
void     counter_add(uint32_t n);

/* counter.c — tanımlar */
#include "counter.h"
uint32_t g_event_count;               /* TANIM: bellek burada ayrılır */
static uint32_t s_peak;               /* dosyaya özel */

/* main.c — kullanan */
#include "counter.h"
uint32_t total = g_event_count;       /* extern bildirim sayesinde erişilebilir */
```

Fonksiyon bildirimlerinde `extern` yazmaya gerek yoktur; fonksiyonlar zaten dışarıdan görülebilir.

İki tipik linker hatası:

![nm çıktısı: global semboller büyük, static semboller küçük harfli; başka dosyanın static değişkenine erişim "undefined reference", başlıkta tanım "multiple definition" hatası veriyor](../images/keywords/07_linkage.png)

```bash
cd ~/Embedded_System/code/06_keywords/linkage
make nm
make try_private
make bad
```

- <b>"undefined reference to 's_peak'"</b>: `main.c`, `counter.c`'deki `static` değişkene ulaşmaya çalıştı. `static` değişkenler linker'a görünmez. Aynı hata, bir `.c` dosyasını derlemeye (Makefile'daki `SRCS`'e) eklemeyi unuttuğunda da çıkar.
- <b>"multiple definition of 'g_mode'"</b>: Başlık dosyası bir değişken <b>tanımı</b> içeriyor (`uint8_t g_mode;`). İki `.c` dosyası bu başlığı ekleyince iki tanım oluşuyor. Başlıkta `extern uint8_t g_mode;` olmalı, tanım tek bir `.c`'de.

---

## <a name="c6-67-kapsam-ömür-ve-bağlantı"></a>6.7 Kapsam, Ömür ve Bağlantı

Bir değişkenin üç ayrı özelliği vardır:

- <b>Kapsam</b> (scope): Adının kaynak kodda <b>nereden görülebildiği</b>.
- <b>Ömür</b> (lifetime): Belleğin <b>ne zamandan ne zamana</b> ayrıldığı.
- <b>Bağlantı</b> (linkage): Aynı adın farklı dosyalarda <b>aynı nesneyi gösterip göstermediği</b>.

| Bildirim | Kapsam | Ömür | Bağlantı | Section | İlk değeri yoksa |
|---|---|---|---|---|---|
| Dosyada `uint32_t x;` | Dosya | Program boyunca | Dış | `.bss` | 0 |
| Dosyada `uint32_t x = 5;` | Dosya | Program boyunca | Dış | `.data` | — |
| Dosyada `static uint32_t x;` | Dosya | Program boyunca | İç | `.bss` | 0 |
| Fonksiyonda `uint32_t x;` | Blok | Blok boyunca | Yok | stack / register | <b>Belirsiz</b> |
| Fonksiyonda `static uint32_t x;` | Blok | Program boyunca | Yok | `.bss` | 0 |
| Dosyada `const uint8_t t[] = {...};` | Dosya | Program boyunca | Dış | `.rodata` | — |

Son sütun önemlidir: Global ve `static` değişkenler ilk değer verilmezse 0'dır (startup `.bss`'i sıfırladığı için). İlk değeri verilmemiş bir <b>yerel</b> değişkeni okumak ise stack'te o adreste ne kaldıysa onu okumak demektir.

---

## <a name="c6-68-özet"></a>6.8 Özet

- Kod ve `const` veri Flash'ta; ilk değerli globaller `.data`, ilk değersizler `.bss` (RAM); yereller stack'te. Fonksiyon içi `static` değişken stack'te değil, `.data`/`.bss`'tedir.
- `volatile`: Her erişim kaynak koddaki gibi yapılır. Olmazsa derleyici okumaları birleştirir, yazmaları ve boş döngüleri siler. Hatalar `-O0`'da görünmez, `-O2`'de çıkar.
- `volatile`'ın yeri: donanım register'ları, kesme ile paylaşılan değişkenler, görevler/DMA ile paylaşılan bellek. Atomiklik sağlamaz.
- `const`: Derleme anında koruma ve Flash'a yerleşim. `const volatile` = salt okunur donanım register'ı.
- `static`: fonksiyon içinde kalıcı değişken; dosya kapsamında ve fonksiyonlarda gizleme.
- Başlıkta bildirim (`extern`), tek bir `.c`'de tanım.

| Akılda kalsın | |
|---|---|
| Register makrosu | `(*(volatile uint32_t *)ADRES)` |
| Kesmeyle paylaşılan sayaç | `static volatile uint32_t g_ticks;` |
| Flash'ta tablo | `static const uint8_t table[] = {...};` |
| Paylaşılan global | başlıkta `extern T x;`, bir `.c`'de `T x;` |

---

## <a name="c6-69-karşılaşılabilecek-problemler"></a>6.9 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| `-O0`'da çalışan program `-O2`'de donuyor | Kesmenin veya donanımın değiştirdiği değişken `volatile` değil | Paylaşılan değişkeni `volatile` yap |
| `delay` fonksiyonu hiç beklemiyor | Boş döngü optimizasyonla silindi | Sayaç `volatile`; daha iyisi SysTick |
| Bir kilit açma veya komut dizisi çalışmıyor | Art arda yazmaların ilki silindi | Register'a `volatile` ile eriş |
| Sayaç ara sıra bir değer kaybediyor | `volatile` değişkende oku-artır-yaz yarışı | Kritik bölge veya tek yazar |
| RAM yetmiyor | Değişmeyen tablolar `const` değil | Tabloları `const` yap |
| `multiple definition of 'x'` | Başlıkta değişken tanımı | Başlıkta `extern`, tanım tek `.c`'de |
| `undefined reference to 'x'` | Tanım yok, `static` değişkene erişim veya `.c` derlemeye eklenmemiş | Tanımı ve Makefile'daki kaynak listesini kontrol et |

---

## <a name="c6-610-mini-proje"></a>6.10 Mini Proje

### <a name="c6-gereksinim"></a>Gereksinim

SysTick kesmesi her 1 ms'de bir sayacı artırsın. Ana döngü bu sayaca bakarak yarım saniyede bir yeşil ve kırmızı LED'i dönüşümlü yaksın. Aynı programı sayaç `volatile` olmadan da derle; farkı kartta ve derleyici çıktısında göster.

### <a name="c6-belgeden-systick"></a>Belgeden: SysTick

SysTick, Cortex-M çekirdeğinin içindeki 24 bitlik, aşağı sayan bir zamanlayıcıdır; register'ları PM0214'dadır. Ayrıntısı Bölüm 18'de; burada iki register yeter:

![PM0214 STK_CTRL: CLKSOURCE, TICKINT ve ENABLE bitleri işaretli](../images/keywords/pm_stk_ctrl.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.5.1 "SysTick control and status register (STK_CTRL)", s. 247</sub>

① `CTRL`'nin üç biti: `CLKSOURCE` = 1 işlemci saati, `TICKINT` = 1 sıfıra ulaşınca kesme üret, `ENABLE` = 1 sayacı başlat.

![PM0214 STK_LOAD: RELOAD alanı ve N çevrimlik periyot için RELOAD = N − 1 kuralı vurgulu](../images/keywords/pm_stk_load.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.5.2 "SysTick reload value register (STK_LOAD)", s. 248</sub>

N saat çevriminde bir kesme için `RELOAD = N − 1`. Reset sonrası işlemci 16 MHz ile çalışır: 1 ms = 16 000 çevrim, `RELOAD = 15 999`.

Kesme fonksiyonunun adı `SysTick_Handler`'dır. Startup'ta bu ad `weak` olarak tanımlı; bizim yazdığımız aynı adlı fonksiyon onun yerini alır ([2.7](#c2-27-startupc-resetten-maine)).

### <a name="c6-kod"></a>Kod

[`code/06_keywords/systick_blink/main.c`](../code/06_keywords/systick_blink/main.c):

```c
#ifdef NO_VOLATILE
static uint32_t g_ticks;                    /* HATALI: derleyici değişmez sanar */
#else
static volatile uint32_t g_ticks;           /* kesme tarafından değiştiriliyor */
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
    STK_LOAD = HSI_HZ / 1000u - 1u;          /* 15999 */
    STK_VAL  = 0u;                           /* sayacı sıfırla */
    STK_CTRL = STK_CTRL_CLKSOURCE | STK_CTRL_TICKINT | STK_CTRL_ENABLE;
}

int main(void)
{
    /* GPIOD saati, PD12 ve PD14 çıkış ... */
    GPIOD_BSRR = (1u << LED_GREEN);          /* yeşil yanık başla */
    systick_init_1ms();

    for (;;) {
        wait_ms(500);
        GPIOD_BSRR = (1u << (LED_GREEN + 16)) | (1u << LED_RED);
        wait_ms(500);
        GPIOD_BSRR = (1u << LED_GREEN) | (1u << (LED_RED + 16));
    }
}
```

- `g_ticks`: `static` (başka dosya dokunamaz) ve `volatile` (ana kod onu her turda bellekten okumak zorunda).
- LED'ler `BSRR` ile sürülüyor; oku-değiştir-yaz yok.
- `(g_ticks - start) < ms`, sayaç sarsa bile doğru çalışır ([4.3](#c4-43-sarma-wrap-around)).

### <a name="c6-derleme-ve-karşılaştırma"></a>Derleme ve karşılaştırma

![make ile blink_ok ve blink_bug programlarının derlenmesi ve boyutları](../images/keywords/05_blink_build.png)

```bash
cd ~/Embedded_System/code/06_keywords/systick_blink
make
make lst
```

![blink_ok'ta wait_ms her turda g_ticks'i okuyor; blink_bug'da wait_ms tek bir b.n komutuyla kendine dallanan sonsuz döngü](../images/keywords/06_blink_wait.png)

- `blink_ok`: Döngüde her turda `g_ticks` okunuyor; fark 500'den küçükse tekrar.
- `blink_bug`: Fonksiyonun tamamı <b>tek komut</b>: `b.n`, kendi adresine dallan. Derleyici "döngüde `g_ticks`'i değiştiren bir şey yok, o halde fark hep 0, 0 < 500 hep doğru" diye düşündü.

### <a name="c6-kartta-test"></a>Kartta test

```bash
make flash P=blink_ok
make flash P=blink_bug
```

- `blink_ok`: Yeşil ve kırmızı LED yarım saniyede bir yer değiştirir.
- `blink_bug`: <b>Yeşil LED yanar ve öyle kalır.</b> Program ilk `wait_ms(500)`'de takılır.

`blink_bug` takılıyken SysTick kesmesi çalışmaya devam eder; sayaç artar ama ana kod ona bakmaz. "`volatile`'ı unuttum" hatasının kartta görüntüsü budur: Program donmuş gibidir, kesme ise kusursuz çalışıyordur.

---

## <a name="c6-611-teorik-değerlendirme-soruları"></a>6.11 Teorik Değerlendirme Soruları

1. `uint32_t x = 0;` hangi section'a gider? Fonksiyon içindeki `static uint32_t n = 5;` bellekte nerededir ve satır her çağrıda çalışır mı?
2. Derleyici `while (flag == 0) {}` döngüsünü (`flag` `volatile` değil) nasıl dönüştürebilir?
3. `volatile`'ın üç tipik kullanım yerini say.
4. `volatile` bir değişkende `x++` atomik midir? Neden?
5. `const volatile` bir değişken mantıklı mıdır? Bir örnek ver.
6. "undefined reference" ve "multiple definition" hatalarının birer sebebini yaz.

### <a name="c6-cevap-anahtarı"></a>Cevap Anahtarı

1. `.bss`'e (0 değerini saklamaya gerek yok). `n` `.data`'dadır, stack'te değil; ilk değeri programın başında bir kez verilir, satır her çağrıda çalışmaz.
2. Bayrağı bir kez okuyup sonsuz döngüye çevirebilir: Döngüde bayrağı değiştiren bir şey göremediği için değerin değişmeyeceğini varsayar.
3. Donanım register'ları; kesme ile ana kodun paylaştığı değişkenler; RTOS görevleri veya DMA ile paylaşılan bellek.
4. Hayır. `x++` oku-artır-yaz dizisidir; `volatile` her erişimin yapılmasını sağlar ama araya kesme girmesini engellemez.
5. Evet. `const` "benim kodum değiştirmez", `volatile` "başkası değiştirebilir" demektir. Örnek: salt okunur bir donanım durum register'ı.
6. "undefined reference": sembolün tanımı yok (`.c` dosyası derlemeye eklenmemiş, başka dosyanın `static` değişkenine erişim). "multiple definition": başlık dosyasında değişken tanımı, iki `.c` onu ekleyince iki tanım.

---

## <a name="c6-612-uygulamalı-lab-ve-kodlama-soruları"></a>6.12 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/06_keywords/lab/`](../code/06_keywords/lab/). Hepsi ARM derleyicisiyle derlenir; kart gerekmez.

<b>Lab 6.1 — Section tahmini.</b> Her nesne için section'ı (`.text`, `.rodata`, `.data`, `.bss`, stack) tahmin et. Sonra [`sections.c`](../code/06_keywords/sections/sections.c)'ye ekleyip `make nm` ile doğrula.

```c
int16_t       calib_offset = -12;          /* (a) */
static char   rx_line[80];                 /* (b) */
const float   gain = 1.25f;                /* (c) */
void handler(void)
{
    static uint8_t state = 1;              /* (d) */
    uint8_t tmp[16];                       /* (e) */
    ...
}
```

<b>Çözüm:</b> (a) `.data`, (b) `.bss`, (c) `.rodata`, (d) `.data`, (e) stack.

<b>Lab 6.2 — `square()` hatası.</b> Bu fonksiyonun bir donanım register'ının (veya kesmenin değiştirdiği bir değişkenin) karesini alması isteniyor. Ne yanlış? Düzelt.

```c
int square(volatile int *ptr)
{
    return *ptr * *ptr;
}
```

![square iki ayrı okuma yapıyor; square_fixed tek okuma](../images/keywords/08_lab_square.png)

<b>Çözüm</b> ([`square.c`](../code/06_keywords/lab/square.c)): `*ptr` `volatile` olduğu için iki ayrı okuma yapılır (listede iki `ldr`). Arada değer değişirse sonuç bir sayının karesi olmaz (3 × 4 = 12 gibi). Değeri bir kez yerel değişkene oku:

```c
int square_fixed(volatile int *ptr)
{
    int value = *ptr;
    return value * value;
}
```

<b>Lab 6.3 — Başlık dosyasını düzelt.</b> [`linkage/bad/`](../code/06_keywords/linkage/bad/) klasöründeki proje "multiple definition of 'g_mode'" hatası veriyor. Düzelt; `g_mode`'u sadece `uart.c` değiştirebilsin, `main.c` sadece okuyabilsin.

<b>Çözüm:</b> Değişkeni hiç dışarı açmayıp okuma ve yazma fonksiyonları vermek en temiz yoldur:

```c
/* config.h */
uint8_t uart_get_mode(void);
void    uart_set_mode(uint8_t m);

/* uart.c */
static uint8_t s_mode;
uint8_t uart_get_mode(void)      { return s_mode; }
void    uart_set_mode(uint8_t m) { s_mode = m; }
```

---

## <a name="c6-613-mülakat-soruları-ve-cevapları"></a>6.13 Mülakat Soruları ve Cevapları

<b>S1. `volatile` ne işe yarar? Ne zaman kullanırsın?</b>

<b>İdeal cevap:</b> Derleyiciye bir nesnenin programın kendi kodu dışında (donanım, kesme, başka bir görev, DMA) değişebileceğini söyler. Derleyici her okumayı ve yazmayı kaynak koddaki gibi yapmak zorunda kalır; değeri register'da tutamaz, okumaları birleştiremez, "gereksiz" yazmaları silemez. Kullanım yerleri: donanım register'ları, kesme ile ana kodun paylaştığı değişkenler, görevler veya DMA ile paylaşılan bellek. Örnek: `volatile` olmayan bir bayrağı bekleyen döngü `-O2`'de sonsuz döngüye dönüşür.

<b>Sık yapılan hata:</b> "volatile thread-safe yapar" demek.

<b>Mülakatçı neyi ölçüyor?</b> Derleyici optimizasyonunu ve donanımla ilişkiyi anlamanı. En iyi cevaplar somut bir örnekle biter.

---

<b>S2. `volatile int counter; counter++;` atomik midir?</b>

<b>İdeal cevap:</b> Hayır. `counter++` oku-artır-yaz dizisidir; arasına kesme girerse artırmalardan biri kaybolur. Çözümler: kısa kritik bölge (kesmeleri kapatmak), atomik komutlar veya her değişkenin tek bir yazarı olacak tasarım. Ayrıca 32 bitlik işlemcide 64 bitlik bir değişkeni okumak bile tek işlem değildir.

---

<b>S3. `static` anahtar kelimesinin anlamları nelerdir?</b>

<b>İdeal cevap:</b> (1) Fonksiyon içindeki değişken: stack yerine `.data`/`.bss`'te yaşar, değeri çağrılar arasında korunur, ilk değeri bir kez verilir. (2) Dosya kapsamındaki değişken: sadece o dosyadan görülür. (3) Fonksiyon: sadece o dosyadan çağrılabilir. (2) ve (3) modülün iç durumunu gizlemek ve ad çakışmalarını önlemek için kullanılır.

<b>Sık yapılan hata:</b> Fonksiyon içi `static` değişkenin stack'te olduğunu söylemek.

---

<b>S4. Bir global değişkeni birden fazla dosyada nasıl paylaşırsın?</b>

<b>İdeal cevap:</b> Başlık dosyasında `extern uint32_t g_x;` bildirimi, tek bir `.c` dosyasında `uint32_t g_x;` tanımı; kullanan dosyalar başlığı ekler. Başlıkta tanım yapmak "multiple definition" hatası verir. Mümkünse global değişken yerine `static` değişken ve erişim fonksiyonları kullanırım; değişikliği kimin yaptığı kontrol altında olur.

---

<b>S5. (Canlı kodlama) Bir buton kesmesi her basışta bir bayrak kuruyor. Ana döngü her basışı işleyip bayrağı temizliyor. Kodu yaz; olası hataları tartış.</b>

<b>İdeal cevap:</b> İlk akla gelen:

```c
static volatile bool s_pressed;

void EXTI0_IRQHandler(void) { s_pressed = true; }

void loop(void)
{
    if (s_pressed) {
        s_pressed = false;
        handle_press();
    }
}
```

Sorun: `if` ile `s_pressed = false` arasında ikinci bir basış gelirse bayrak tekrar `true` olur ve hemen ardından silinir; <b>bir basış kaybolur</b>. Daha sağlamı, kesmenin sadece artırdığı, ana kodun sadece okuduğu bir sayaçtır:

```c
static volatile uint32_t s_press_count;      /* sadece kesme yazar */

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

Her değişkenin tek yazarı var; 32 bitlik okuma atomik. Hiçbir basış kaybolmaz ve kesmeleri kapatmaya gerek kalmaz.

<b>Mülakatçı neyi ölçüyor?</b> Kesme ile ana kod arasındaki veri paylaşımını bütün olarak düşünmeni. Sadece "volatile kullanırım" eksik cevaptır.

---

<b>S6. Kodun debug derlemesi çalışıyor, release derlemesi çalışmıyor. Aklına ilk gelen sebepler neler?</b>

<b>İdeal cevap:</b> (1) Eksik `volatile`: kesmenin veya donanımın değiştirdiği bir değişken ya da register. (2) Tanımsız davranış: işaretli taşma, ilklendirilmemiş yerel değişken, dizi sınırı dışına yazma; optimizasyon bunları farklı sonuçlara dönüştürür ([Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)). (3) Zamanlama: Optimize kod daha hızlıdır, boş bekleme döngüleri silinmiş olabilir. Teşhis için `-Wall -Wextra` ve `-O2 -g` ile GDB.

---

## <a name="c6-614-kaynakça"></a>6.14 Kaynakça

- ISO/IEC 9899:2011 (C11), taslak N1570. §6.2.2 (bağlantı), §6.2.4 (saklama süreleri), §6.7.3 (`const`, `volatile`).
- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 4.5 (SysTick).
- Arm, <i>CMSIS-Core</i>: `__I`, `__O`, `__IO` niteleyici makroları.
- Michael Barr, <i>Embedded C Coding Standard (BARR-C:2018)</i>: `volatile` kullanımı, `g_`/`s_` önekleri.
- Nigel Jones, ["Introduction to the volatile keyword"](https://barrgroup.com/), Embedded Systems Programming, 2001.
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions for Would-be Embedded Programmers"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/) (sorular 8–12).
- John Regehr, ["Nine ways to break your systems code using volatile"](https://blog.regehr.org/archives/28).


<div class="page-break"></div>

# <a name="c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri"></a>Bölüm 7 — İşaretçiler ve Fonksiyon İşaretçileri

> <b>Bu bölümde:</b>
> - Adres, işaretçi, `*` ve `&` kavramlarını bellek şemasıyla öğreneceksin.
> - İşaretçi aritmetiğini, dizilerle ilişkisini ve dizinin fonksiyona geçerken neden işaretçiye dönüştüğünü göreceksin.
> - Mülakatların bir numaralı canlı kodlama sorularını (`strlen`, `strcpy`, `memcpy`, `memmove`) yazacaksın.
> - Reference manual'dan bir register adresini okuyup işaretçiyle erişecek, adrese ofset eklerken yapılan klasik hatayı yakalayacaksın.
> - Fonksiyon işaretçileriyle callback ve atlama tablosu kuracak, bunlarla bir komut yorumlayıcı yazacaksın.
> - NULL, sarkan ve hizasız işaretçilerin tehlikelerini öğreneceksin.
>
> <b>Ön koşul:</b> [Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim) — tip boyutları ve endianness, [Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek) — `volatile` ve `const`.

---

## <a name="c7-71-adres-i̇şaretçi--ve-"></a>7.1 Adres, İşaretçi, `*` ve `&`

Bellek, her byte'ının bir numarası (<b>adresi</b>) olan uzun bir dizidir. STM32F407'de SRAM `0x2000 0000`'dan, Flash `0x0800 0000`'dan başlar; çevre birimlerinin register'ları da `0x4000 0000` civarında birer adrestir. <b>İşaretçi</b> (pointer), değeri bir adres olan değişkendir.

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

İki işleç birbirinin tersidir:

| İfade | Okunuşu | Değeri (yukarıdaki örnekte) |
|---|---|---|
| `&x` | x'in adresi | `0x2000 0100` |
| `p` | p'nin değeri | `0x2000 0100` |
| `*p` | p'nin gösterdiği nesne | `10`; `*p = 20` yazınca `x` 20 olur |

`*` iki yerde görünür: Bildirimde (`int *p`) "p bir işaretçidir" demektir; ifadede (`*p = 20`) "p'nin gösterdiği yere eriş" demektir.

C'de fonksiyon argümanları <b>her zaman kopyalanarak</b> geçer. Bir fonksiyonun çağıranın değişkenini değiştirebilmesinin tek yolu, o değişkenin adresini almasıdır:

```c
static void set_to_42(int *p)
{
    *p = 42;                 /* p'nin gösterdiği yere yaz */
}

set_to_42(&x);               /* x artık 42 */
```

[`basics.c`](../code/07_pointers/basics.c) bunları ve sonraki başlıkların konularını sırayla deniyor:

![basics programının çıktısı: işaretçiyle değer değiştirme, p + 1'in tipe göre kaç byte ilerlediği, dizi ve işaretçi eşdeğerliği ve *p++ ile (*p)++ farkı](../images/pointers/01_basics.png)

```bash
cd ~/Embedded_System/code/07_pointers
make basics
./basics
```

Bir işaretçinin boyutu, gösterdiği tipten bağımsızdır; adres genişliğidir. Cortex-M4'te her işaretçi <b>4 byte</b>'tır. Görüntüdeki `sizeof(q) = 8` 64 bitlik bilgisayara aittir.

---

## <a name="c7-72-adres-aritmetiği-ve-diziler"></a>7.2 Adres Aritmetiği ve Diziler

Bir işaretçiye 1 eklemek adresi 1 byte değil, <b>gösterilen tipin boyutu kadar</b> ilerletir: `char *` 1, `uint16_t *` 2, `uint32_t *` 4 byte. Yani `p + n`, `n` <b>eleman</b> ileridir.

Bir dizinin adı, çoğu ifadede <b>ilk elemanının adresine</b> dönüşür. Köşeli parantez de işaretçi aritmetiğinin kısaltmasıdır:

```c
int  a[5] = { 10, 20, 30, 40, 50 };
int *q = a;               /* q = &a[0] */

a[2]  ==  *(a + 2)  ==  q[2]  ==  *(q + 2)    /* hepsi 30 */
```

Ama dizi ile işaretçi aynı şey değildir:

| | `int a[5];` | `int *q = a;` |
|---|---|---|
| Bellekte ne var? | 5 tane `int` (20 byte) | Bir adres (4 byte) |
| `sizeof` | 20 | 4 |
| Atanabilir mi? | Hayır: `a = q;` derlenmez | Evet: `q = &a[2];` |

Eleman sayısını bulmanın klasik yolu `sizeof(a) / sizeof(a[0])`'dır. Bu sadece dizinin <b>kendisi</b> görünürken çalışır.

### <a name="c7-fonksiyon-parametresindeki-dizi"></a>Fonksiyon parametresindeki dizi

Bir fonksiyon parametresini dizi gibi yazsan da derleyici onu işaretçi olarak okur. `void print_size(int arr[10])` aslında `void print_size(int *arr)`'dır:

![decay programı: GCC sizeof on array function parameter uyarısı veriyor; main içinde sizeof 40, fonksiyon içinde 8](../images/pointers/02_decay.png)

```bash
make decay
./decay
```

Fonksiyon içindeki `sizeof(arr)` işaretçinin boyutudur. Bu yüzden C'de dizi alan her fonksiyon <b>uzunluğu ayrı bir parametre</b> olarak alır: `memcpy(dst, src, n)`, `sum(const int *arr, size_t n)`.

### <a name="c7-p-ve-p"></a>`*p++` ve `(*p)++`

Tampon doldururken ve metin işlerken sürekli geçer:

| İfade | Ne yapar? |
|---|---|
| `v = *p++` | `*p`'yi oku, sonra `p`'yi bir eleman ilerlet |
| `(*p)++` | Gösterilen değeri artır, `p` yerinde kalır |

---

## <a name="c7-73-dizgiler-ve-kendi-string-fonksiyonlarımız"></a>7.3 Dizgiler ve Kendi String Fonksiyonlarımız

C'de metin (string), sonu `'\0'` (değeri 0 olan byte) ile işaretlenmiş bir `char` dizisidir. `"LED"` bellekte 4 byte kaplar: `'L' 'E' 'D' '\0'`. Uzunluk hiçbir yerde saklanmaz; `'\0'`'a kadar sayılarak bulunur.

İki bildirim benzer görünür ama bellekte farklıdır:

```c
char        buf[] = "LED";   /* 4 byte'lık dizi: RAM'de, değiştirilebilir */
const char *msg   = "LED";   /* işaretçi: metin Flash'ta, DEĞİŞTİRİLEMEZ */
```

`msg[0] = 'l';` tanımsız davranıştır: Kartta metin Flash'tadır ve yazma etkisiz kalır.

### <a name="c7-dört-fonksiyon"></a>Dört fonksiyon

Mülakatlarda en sık istenen canlı kodlama soruları. [`mystring.c`](../code/07_pointers/mystring.c)'deki çözümler (kütüphanedekilerle karışmasın diye `my_` önekli):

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
        /* kopyala, '\0'a kadar */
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

Mülakatçının soracağı noktalar:

- Okunan taraf `const`: Fonksiyon kaynağı değiştirmez.
- `strcpy` hedefin yeterince büyük olduğunu <b>kontrol etmez</b>; gömülü kodda tampon taşmasının bir numaralı sebebidir.
- `memcpy` ve `memset` `void *` alır, her tiple çalışır; içeride `uint8_t *`'a çevrilir ([7.6](#c7-76-void--ve-genel-fonksiyonlar)).

### <a name="c7-çakışan-bölgeler-memmove"></a>Çakışan bölgeler: `memmove`

`memcpy`'de kaynak ile hedef çakışırsa davranış tanımsızdır. `memmove` ise çakışmada da doğru çalışır. Fikir: Hedef kaynaktan <b>önde</b> ise baştan sona, <b>arkada</b> ise sondan başa kopyala; böylece henüz okunmamış byte'lar ezilmez:

```c
void *my_memmove(void *dst, const void *src, size_t n)
{
    uint8_t *d = dst;
    const uint8_t *s = src;
    if (d < s) {                      /* hedef önde: baştan sona güvenli */
        while (n--) {
            *d++ = *s++;
        }
    } else if (d > s) {               /* hedef arkada: sondan başa */
        d += n;
        s += n;
        while (n--) {
            *--d = *--s;
        }
    }
    return dst;
}
```

`"123456789"` metnini 2 byte sağa kaydırınca fark açıkça görünüyor:

![mystring programı: my_memmove doğru sonuç verirken aynı kaydırmayı my_memcpy ile yapmak metni bozuyor; bütün testler OK](../images/pointers/03_mystring.png)

```bash
make mystring
./mystring
```

`my_memcpy` baştan kopyaladığı için `'1'`'i 3. byte'a yazarken oradaki `'3'`'ü okumadan ezer ve desen `"1212..."` diye tekrarlanır.

> [!WARNING]
> Kendi `memset`/`memcpy`'ni yazdığın kütüphanesiz projelerde bir tuzak var: `-O2`'de GCC "byte byte doldur" döngüsünü tanıyıp yerine `memset` çağrısı koyar. Fonksiyonun adı zaten `memset` ise kendini çağırır ve stack taşar. [Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup)'nin şablonundaki `-ffreestanding` bayrağı bunu önler.

---

## <a name="c7-74-const-ile-i̇şaretçiler-dört-kombinasyon"></a>7.4 `const` ile İşaretçiler: Dört Kombinasyon

Bir işaretçili bildirimde iki şey sabit olabilir: <b>gösterilen değer</b> ve <b>işaretçinin kendisi</b>. Bildirimi değişken adından başlayıp sağdan sola oku:

| Bildirim | Okunuşu | `*p = 5` | `p = &b` | Tipik kullanım |
|---|---|---|---|---|
| `int *p` | int'e işaretçi | ✓ | ✓ | Değiştirilecek çıktı parametresi |
| `const int *p` | const int'e işaretçi | ✗ | ✓ | Salt okunan girdi: `strlen(const char *s)` |
| `int *const p` | int'e const işaretçi | ✓ | ✗ | Sabit adresli register |
| `const int *const p` | const int'e const işaretçi | ✗ | ✗ | Flash'taki sabit tablo |

Kısa kural: `const`, `*`'ın solundaysa gösterilen değere, sağındaysa işaretçiye aittir.

---

## <a name="c7-75-i̇şaretçinin-i̇şaretçisi"></a>7.5 İşaretçinin İşaretçisi

`int **pp` "int'e işaretçiye işaretçi"dir. En sık kullanımı: Bir fonksiyonun, çağıranın <b>işaretçisini</b> değiştirmesi. Bir ayrıştırıcının okuduğu kadar ilerlemesi gibi:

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

Kural genel: <b>Bir şeyi değiştirmek için onun adresini ver.</b> O şey bir işaretçiyse, işaretçinin adresini.

---

## <a name="c7-76-void--ve-genel-fonksiyonlar"></a>7.6 `void *` ve Genel Fonksiyonlar

`void *` "tipi belirtilmemiş bir şeye işaretçi"dir. Her nesne işaretçisi `void *`'a ve geri çevrilebilir; C'de bu dönüşüm otomatiktir. `void *` ile iki şey yapılamaz:

- <b>`*` ile erişilemez</b>: Derleyici kaç byte okuyacağını bilmez. Önce gerçek tipe çevrilir.
- <b>Aritmetik yapılamaz</b>: Byte byte ilerlemek için `uint8_t *` kullan.

`void *`'ın değeri, <b>her tiple çalışan</b> fonksiyonlar yazmaktır: `memcpy`, `memset`. Sürücülerde de sık görülür: Bir callback'e `void *ctx` (bağlam) verilir; aynı fonksiyon iki UART veya üç buton için kullanılabilir:

```c
typedef void (*uart_rx_cb_t)(void *ctx, uint8_t byte);
void uart_set_rx_callback(uart_rx_cb_t cb, void *ctx);
```

---

## <a name="c7-77-tamsayıdan-adrese-registera-doğrudan-erişim"></a>7.7 Tamsayıdan Adrese: Register'a Doğrudan Erişim

Gömülü C'nin masaüstü C'den en belirgin farkı: bir sayıyı adrese çevirip o adrese yazmak. Akış her zaman aynı: <b>belgeden oku → hesapla → kodla → doğrula</b>.

### <a name="c7-belgeden-oku"></a>Belgeden oku

Yeşil LED PD12'ye bağlı. `GPIOD_ODR`'nin adresi iki yerden gelir:

![RM0090 Tablo 1'de GPIOD satırı (0x4002 0C00 - 0x4002 0FFF) ve 8.4.6'da GPIOx_ODR'nin adres ofseti 0x14](../images/pointers/rm_gpiod_odr.png)

<sub>Kaynak: RM0090 Rev 22, Tablo 1 "STM32F4xx register boundary addresses", s. 65 ve Bölüm 8.4.6 "GPIO port output data register (GPIOx_ODR)", s. 285</sub>

① GPIOD bloğunun taban adresi `0x4002 0C00`. ② `ODR`'nin bu bloğun içindeki ofseti `0x14`; bit 12 = PD12.

### <a name="c7-hesapla"></a>Hesapla

```text
GPIOD_ODR = 0x4002 0C00 + 0x14 = 0x4002 0C14
PD12 için maske = 1 << 12 = 0x0000 1000
```

### <a name="c7-kodla"></a>Kodla

Adres bir tamsayıdır; önce "volatile 32 bitlik nesneye işaretçi" tipine çevrilir, sonra `*` ile o nesneye erişilir:

```c
#define GPIOD_BASE      0x40020C00u
#define GPIOD_ODR_OFS   0x14u
#define GPIOD_ODR       (*(volatile uint32_t *)(GPIOD_BASE + GPIOD_ODR_OFS))

GPIOD_ODR |= (1u << 12);                 /* PD12 = 1: yeşil LED yanar */
```

### <a name="c7-doğrula"></a>Doğrula

Derleyicinin ne ürettiğine bak ([`regaccess.c`](../code/07_pointers/regaccess.c)):

![regaccess.lst: led_on_macro 0x40020000 tabanına 0xC14 ofsetiyle erişiyor, led_on_wrong 0xC50'ye erişiyor, write_aa55 STRH ile 16 bit yazıyor](../images/pointers/05_regaccess.png)

```bash
make regaccess.lst
```

`led_on_macro`: GCC adresi `0x40020000` tabanı ve `0xC14` ofseti olarak ikiye bölmüş; toplamı `0x40020C14`, doğru register. Ardından oku (`ldr`), bit 12'yi kur (`orr`), yaz (`str`).

### <a name="c7-klasik-hata-ofseti-işaretçiye-eklemek"></a>Klasik hata: ofseti işaretçiye eklemek

`led_on_wrong`'daki tek fark parantezin yeri:

```c
volatile uint32_t *odr = (volatile uint32_t *)GPIOD_BASE + GPIOD_ODR_OFS;   /* HATA */
```

Önce işaretçiye çevirip <b>sonra</b> `0x14` eklemek, [7.2](#c7-72-adres-aritmetiği-ve-diziler)'deki kural yüzünden 0x14 <b>eleman</b> ilerler: 0x14 × 4 = 0x50 byte. Listede ofset `0xc50`: kod `0x4002 0C50`'ye yazıyor. LED yanmaz, derleyici uyarı vermez. Doğrusu: önce byte adresini topla, sonra çevir: `(volatile uint32_t *)(GPIOD_BASE + GPIOD_ODR_OFS)`.

[Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)'de bu hesapları ortadan kaldıran yöntemi, register'ları bir `struct` ile haritalamayı göreceksin.

---

## <a name="c7-78-fonksiyon-adresleri-ve-callbackler"></a>7.8 Fonksiyon Adresleri ve Callback'ler

Bir fonksiyon da Flash'ta bir adreste durur; fonksiyonun adı o adrese dönüşür. Bu adresi tutan değişkene <b>fonksiyon işaretçisi</b> denir.

### <a name="c7-söz-dizimi"></a>Söz dizimi

```c
int add(int a, int b);

int (*fp)(int, int) = add;    /* fp: iki int alıp int döndüren fonksiyona işaretçi */
int r = fp(7, 2);             /* çağrı: add(7, 2) */
```

`(*fp)`'deki parantez şarttır: `int *fp(int, int);` "int işaretçisi döndüren fonksiyon" bildirimidir. Bu söz dizimi zor okunduğu için hemen her zaman `typedef` kullanılır:

```c
typedef int (*binop_t)(int, int);    /* tip adı: binop_t */
binop_t op = add;
```

### <a name="c7-i̇ki-temel-kullanım"></a>İki temel kullanım

[`fnptr.c`](../code/07_pointers/fnptr.c):

<b>1. Callback.</b> Sürücü bir olay olduğunda ne yapılacağını bilmez; uygulama bir fonksiyon kaydeder, sürücü olay anında onu çağırır. Böylece buton sürücüsü uygulamayı tanımak zorunda kalmaz:

```c
typedef void (*button_cb_t)(uint32_t press_count);
static button_cb_t s_on_press;               /* NULL: kayıtlı fonksiyon yok */

void button_register(button_cb_t cb) { s_on_press = cb; }

/* Kesme fonksiyonunun içinde: */
if (s_on_press != NULL) {                    /* çağırmadan önce NULL kontrolü */
    s_on_press(count);
}
```

<b>2. Atlama tablosu.</b> Bir sayıya göre farklı fonksiyon çağırmak için uzun bir `switch` yerine fonksiyon işaretçisi dizisi:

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

Tablo `static const`: Flash'ta durur ve çalışma anında bozulamaz. Sınır kontrolü hayatidir: Dışarıdan (UART'tan) gelen bir sayı tablonun dışına taşarsa işlemci, tablonun arkasında ne varsa onu adres sanıp oraya atlar.

![fnptr programının çıktısı: fonksiyon işaretçisiyle çağrı, callback, qsort ile sıralanmış ADC değerleri, atlama tablosu ve trafik lambası durum makinesi](../images/pointers/06_fnptr.png)

```bash
make fnptr
./fnptr
```

`fnptr.c`'de ayrıca `qsort`'a karşılaştırma fonksiyonu vermek ve tabloyla çalışan bir trafik lambası durum makinesi var; ikisi de aynı fikrin uygulamasıdır.

### <a name="c7-vektör-tablosu-bir-fonksiyon-işaretçisi-dizisidir"></a>Vektör tablosu bir fonksiyon işaretçisi dizisidir

[2.7](#c2-27-startupc-resetten-maine)'de yazdığımız vektör tablosu (`const vector_t vector_table[16]`) tam olarak bir fonksiyon işaretçisi dizisidir. Bir kesme geldiğinde işlemci ilgili girişi okuyup oraya atlar: Her kesme, donanımın yaptığı bir "fonksiyon işaretçisi üzerinden çağrı"dır. Tablodaki adreslerin en düşük biti 1'dir (Thumb biti); derleyici ve linker bunu senin yerine yapar. Bu yüzden bir fonksiyon adresini elle bir sayıdan üretme: En düşük bit 0 kalırsa işlemci fault'a düşer.

---

## <a name="c7-79-tehlikeli-adresler-null-sarkan-hizasız"></a>7.9 Tehlikeli Adresler: NULL, Sarkan, Hizasız

İşaretçi hataları gömülü sistemde daha tehlikelidir: Çoğu zaman hata mesajı yoktur ve hata, bozulan bellekten çok uzakta ortaya çıkar.

### <a name="c7-null-işaretçi"></a>NULL işaretçi

`NULL`, hiçbir nesneyi göstermediği garanti edilen işaretçi değeridir (0). Bir fonksiyon "bulamadım" demek için NULL döndürür; çağıran kontrol etmelidir.

Bilgisayarda NULL'a erişmek programı anında durdurur. STM32F4'te ise 0 adresi geçerlidir: [2.6](#c2-26-linkerld-neyi-nereye-koyacağını-söylemek)'da gördüğümüz gibi orada Flash'ın görüntüsü durur. Sonuç:

- `*(uint32_t *)NULL` okuması <b>hata vermez</b>; vektör tablosunun ilk kelimesi (`0x2002 0000`) döner.
- NULL bir fonksiyon işaretçisini çağırmak, en düşük biti 0 olan bir adrese atlamaktır: İşlemci anında fault'a düşer.

Yani MCU'da NULL hatası seni durdurmaz; program sessizce yanlış veriyle çalışmaya devam eder. NULL kontrolü bu yüzden daha önemlidir.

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

Fonksiyon dönünce `label`'ın stack'teki yeri bir sonraki çağrıda başka verilerle ezilir.

![dangers.c: GCC -Wall sarkan işaretçiyi ve free sonrası kullanımı yakalıyor, programda make_label NULL döndürüyor; -fanalyzer ilk değersiz işaretçiyi de buluyor](../images/pointers/08_dangers.png)

```bash
make dangers
./dangers
```

GCC `-Wall` ile bunu yakalıyor. Korunma kuralları: İşaretçiyi tanımlarken ilk değer ver (bilmiyorsan `NULL`); yerel değişkenin adresini ömründen uzun yaşayacak bir yere koyma; tamponu çağıran versin.

### <a name="c7-hizasız-erişim"></a>Hizasız erişim

Bir `uint32_t`'nin adresi 4'e, `uint16_t`'nin adresi 2'ye bölünebiliyorsa erişim <b>hizalıdır</b>. Bir byte tamponunun ortasındaki 4 byte'ı doğrudan `uint32_t` olarak okumak hizasız olabilir:

```c
uint8_t  rx[8];                                  /* UART'tan gelen paket */
uint32_t ts = *(uint32_t *)&rx[1];               /* TEHLİKELİ: adres 4'e bölünmüyor */
```

Cortex-M4 bazı komutlarda hizasız erişimi yavaşça yapar, bazılarında ise fault üretir; hangi komutun üretileceğine derleyici karar verir. Ayrıca bir değişkene başka bir tipin işaretçisiyle bakmak C'nin kurallarına aykırıdır ve optimizasyonda bozulabilir. Doğru ve güvenli yol `memcpy`'dir; GCC küçük `memcpy`'leri tek komuta çevirir, bedeli yoktur:

```c
uint32_t ts;
memcpy(&ts, &rx[1], sizeof(ts));                 /* hizadan bağımsız, doğru */
```

---

## <a name="c7-710-özet"></a>7.10 Özet

- İşaretçi bir adres tutar; `&x` adres alır, `*p` gösterilen nesneye erişir. Cortex-M4'te her işaretçi 4 byte'tır.
- `p + n`, `n` eleman ilerler. `a[i]` ≡ `*(a + i)`. Fonksiyon parametresindeki dizi bir işaretçidir: `sizeof` işe yaramaz, uzunluğu ayrıca ver.
- Metin sabiti Flash'tadır, değiştirilemez. `strcpy` sınır kontrolü yapmaz. Bölgeler çakışıyorsa `memmove`.
- `const` `*`'ın solundaysa veri, sağındaysa işaretçi sabittir.
- Bir şeyi değiştirmek için adresini ver; o şey işaretçiyse işaretçinin adresini (`**`).
- Register erişimi: `(*(volatile uint32_t *)(TABAN + OFSET))`. Ofseti işaretçiye eklemek onu 4 ile çarpar.
- Fonksiyon işaretçileri: callback, atlama tablosu, vektör tablosu. Tablolar `static const`, indeks sınır kontrollü, callback çağırmadan önce NULL kontrolü.
- STM32F4'te NULL okuması hata vermez. Hizasız veya farklı tipte okuma için `memcpy`.

| Akılda kalsın | |
|---|---|
| Register'a erişim | `(*(volatile uint32_t *)(BASE + OFS))` |
| Eleman sayısı | `sizeof(a) / sizeof(a[0])` (sadece dizinin kendisinde) |
| Salt okunan parametre | `const uint8_t *data, size_t len` |
| Fonksiyon işaretçisi tipi | `typedef void (*cb_t)(void);` |
| Hizasız okuma | `memcpy(&v, buf + k, sizeof v);` |

---

## <a name="c7-711-karşılaşılabilecek-problemler"></a>7.11 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Register'a yazılıyor ama hiçbir şey değişmiyor | Ofset işaretçiye eklenmiş (×4) veya taban yanlış | `(tip *)(TABAN + OFSET)`; listede adresi kontrol et |
| Fonksiyon içinde dizinin sadece ilk 4 byte'ı işleniyor | Parametrede `sizeof(dizi)` | Uzunluğu parametre olarak ver |
| Metin sonunda çöp karakterler | `'\0'` eksik | Tampon boyutunu `size - 1` ile sınırla, sona `'\0'` koy |
| Kopyalanan veri tekrar eden bir desene dönüşüyor | Çakışan bölgelerde `memcpy` | `memmove` |
| Fonksiyonun döndürdüğü metin bir süre sonra bozuluyor | Yerel dizinin adresi döndürülmüş | Tamponu çağıran versin |
| Callback çağrısında fault | NULL callback çağrıldı | Çağırmadan önce `!= NULL` kontrolü |
| Dışarıdan gelen komut numarasıyla program çöküyor | Atlama tablosunda sınır kontrolü yok | `if (idx >= COUNT) return;` |

---

## <a name="c7-712-mini-proje"></a>7.12 Mini Proje

### <a name="c7-gereksinim"></a>Gereksinim

Metin olarak gelen komutları (`led green on`, `blink red 3`, `status`, `help`) çalıştıran bir komut yorumlayıcı yaz. Komutlar <b>fonksiyon işaretçisi tablosuyla</b> seçilsin; yeni komut eklemek tabloya bir satır eklemek olsun. Aynı `cmd.c` hem bilgisayarda (LED'ler ekrana yazılır) hem kartta (LED'ler PD12–PD15) derlensin.

UART sürücüsü Bölüm 22'de yazılacak; o zamana kadar kart sürümü komutları Flash'taki bir listeden okur.

### <a name="c7-tasarım"></a>Tasarım

```text
           main_host.c (klavye)             main_stm32.c (Flash'taki komut listesi)
                     \                         /
                      v                       v
                  cmd_execute(char *line)            cmd.c
                  split_args -> find_command -> handler(argc, argv)
                                    |
                                    v
                port_led_set / port_delay_ms / port_puts                port.h
                     /                                  \
              port_host.c (printf)               port_stm32.c (GPIOD_BSRR, SysTick)
```

Yorumlayıcı donanımı bilmez; donanıma ait işler `port.h`'deki birkaç fonksiyonun arkasında. Dosyalar: [`code/07_pointers/cmd_shell/`](../code/07_pointers/cmd_shell/).

### <a name="c7-komut-tablosu"></a>Komut tablosu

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
    if (argc <= 0) {
        return CMD_EMPTY;
    }

    const struct command *cmd = find_command(argv[0]);
    if (cmd == NULL) {
        port_puts("hata: bilinmeyen komut (help yaz)\n");
        return CMD_UNKNOWN;
    }
    return cmd->handler(argc, argv);         /* fonksiyon işaretçisi üzerinden çağrı */
}
```

`split_args` yeni bellek ayırmadan satırın kendisini böler: Boşlukların yerine `'\0'` yazar ve her kelimenin başının adresini `argv`'ye koyar:

```text
line:  l e d \0 g r e e n \0 o n \0
       ^        ^            ^
    argv[0]  argv[1]      argv[2]          argc = 3
```

Satır değiştirildiği için parametre `const char *` değil `char *`'dır. Kart sürümünde komutlar Flash'taki `const` metinlerdir; bu yüzden `main_stm32.c` her komutu önce RAM'deki bir tampona kopyalar.

### <a name="c7-bilgisayarda-çalıştırma"></a>Bilgisayarda çalıştırma

![cmd_shell: make ile bilgisayar ve kart sürümünün derlenmesi, ./shell < demo.txt ile komutların çalışması; led, blink, status çıktıları ve hatalı komutlara verilen kullanım mesajları](../images/pointers/09_shell.png)

```bash
cd ~/Embedded_System/code/07_pointers/cmd_shell
make
./shell < demo.txt
./shell                 # elle komut yaz; çıkmak için Ctrl+D
```

### <a name="c7-tablo-flashta-mı"></a>Tablo Flash'ta mı?

![shell.elf: nm ile cmd_ fonksiyonlarının ve commands tablosunun adresleri; objdump ile tablonun ilk 48 byte'ı](../images/pointers/10_shell_table.png)

`commands` `0x0800 0678`'de, `r` harfi: `.rodata`, Flash. Her satır 12 byte (üç işaretçi). İlk satırın `handler` alanı `0x0800 0091`: `cmd_help`'in adresi (`0x0800 0090`) + 1, yani Thumb biti. Tablo RAM'de olsaydı bir tampon taşması `handler` alanını ezip işlemciyi rastgele bir adrese gönderebilirdi; Flash'taki tablo bozulamaz.

### <a name="c7-kartta-test"></a>Kartta test

```bash
make flash
```

Kartta komut listesi sırayla çalışır: yeşil LED yanar, kırmızı 3 kez yanıp söner, turuncu yanar, mavi 2 kez yanıp söner, turuncu ve yeşil söner; yarım saniye sonra baştan başlar.

<b>Genişletme:</b> `led all on|off` komutunu ekle. Kaç dosyayı değiştirmen gerekti?

---

## <a name="c7-713-teorik-değerlendirme-soruları"></a>7.13 Teorik Değerlendirme Soruları

1. `int x = 5; int *p = &x;` sonrası `p`, `*p` ve `&x` neyi verir?
2. `uint32_t *p` `0x2000 0000`'ı gösteriyorsa `p + 3` hangi adrestir? `(uint8_t *)p + 3` nedir?
3. `void f(char s[100])` fonksiyonunun içinde `sizeof(s)` kaçtır (Cortex-M4)? Neden?
4. `memcpy` ile `memmove` arasındaki fark nedir?
5. `const int *p` ve `int *const p` için hangi atamalar yasaktır?
6. `(volatile uint32_t *)0x40020C00 + 0x14` hangi adresi gösterir? Doğrusu nedir?

### <a name="c7-cevap-anahtarı"></a>Cevap Anahtarı

1. `p`: x'in adresi; `*p`: 5; `&x`: x'in adresi (`p` ile aynı).
2. `p + 3` = `0x2000 000C` (3 × 4 byte). `(uint8_t *)p + 3` = `0x2000 0003`.
3. 4. Parametrede dizi bir işaretçiye dönüşür; `100` yok sayılır.
4. `memcpy`'de bölgeler çakışırsa davranış tanımsızdır; `memmove` çakışmada da doğrudur (kopyalama yönünü seçer).
5. `const int *p`: `*p = ...` yasak. `int *const p`: `p = ...` yasak.
6. `0x4002 0C00 + 0x14 × 4 = 0x4002 0C50`. Doğrusu `(volatile uint32_t *)(0x40020C00u + 0x14u)` = `0x4002 0C14`.

---

## <a name="c7-714-uygulamalı-lab-ve-kodlama-soruları"></a>7.14 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/07_pointers/lab/`](../code/07_pointers/lab/). Hepsi bilgisayarda derlenip çalışır.

<b>Lab 7.1 — Çıktıyı tahmin et.</b> [`predict.c`](../code/07_pointers/lab/predict.c)'deki satırların çıktısını önce kâğıda yaz, sonra çalıştır.

```c
uint32_t w[4] = { 0x11223344u, 0x55667788u, 0x99AABBCCu, 0xDDEEFF00u };
uint32_t *pw = w;
uint8_t  *pb = (uint8_t *)w;

(a) *(pw + 2)    (b) *(pb + 2)    (c) pb[4]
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

<b>Çözüm:</b> (a) `0x99AABBCC`: 2 eleman ileri. (b) `0x22`: little-endian; `w[0]`'ın byte'ları bellekte `44 33 22 11`. (c) `0x88`: 4. byte, `w[1]`'in en düşük byte'ı. (f) 3 (eleman), (g) 12 (byte). (h) `G`, sonra `p` `P`'ye ilerler. (i) `p` önce `I`'ya ilerler: `I`. (j) `I` bir artar: `J`. (k) `GPJO`. (l) 5. Dosyada ayrıca bir `uint32_t` dizisini `uint16_t *` ile okuyan iki satır (d, e) var; derleyicinin uyarısı, bir değişkene başka tipte işaretçiyle bakmanın neden güvensiz olduğunu gösteriyor ([7.9](#c7-79-tehlikeli-adresler-null-sarkan-hizasız)).

<b>Lab 7.2 — Bağlı listeyi ters çevir.</b> Tek yönlü bir bağlı listeyi yeni düğüm ayırmadan, yerinde ters çeviren `struct node *reverse(struct node *head)` fonksiyonunu yaz.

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

O(n) zaman, O(1) ek bellek. Boş listede `NULL`, tek düğümde kendisi döner. Özyinelemeli çözüm her düğüm için bir stack çerçevesi harcar; küçük bir MCU stack'ini taşırabilir.

<b>Lab 7.3 — Hata avı.</b> [`ptr_bugs.c`](../code/07_pointers/lab/ptr_bugs.c)'deki beş fonksiyonun her birinde bir işaretçi hatası var. Hataları bul; GCC'nin hangilerini yakaladığına bak.

```c
char *to_upper_copy(const char *s)        /* (1) yerel char out[32] döndürüyor */
void swap(int a, int b)                   /* (2) */
uint32_t checksum(const uint8_t buf[64])  /* (3) sizeof(buf) kullanıyor */
void make_msg(char *dst)                  /* (4) char *msg = "LED ON"; msg[0] = 'l'; */
int average(const int *p, int n)          /* (5) for (i = 0; i <= n; i++) */
```

![make ptr_bugs: GCC yerel değişken adresini döndürmeyi, parametrede sizeof'u ve -Wwrite-strings ile metin sabitine const'suz işaretçiyi yakalıyor](../images/pointers/13_lab_bugs.png)

<b>Çözüm</b> ([`ptr_fixed.c`](../code/07_pointers/lab/ptr_fixed.c)):

1. Sarkan işaretçi: Tamponu çağıran versin. GCC yakaladı.
2. `swap` kopyaları takas ediyor: `void swap(int *a, int *b)`. GCC yakalayamaz; kod geçerli ama yanlış.
3. `sizeof(buf)` işaretçinin boyutu: uzunluğu parametre olarak al. GCC yakaladı.
4. Metin sabitine yazma: `char msg[] = "LED ON";`. GCC `-Wwrite-strings` ile uyardı.
5. `i <= n` bir eleman fazla okuyor: `i < n`. GCC yakalayamaz.

Ders: Derleyici uyarıları hataların bir kısmını bulur, hepsini değil.

<b>Lab 7.4 — Register adresi.</b> RM0090'den `GPIOA_IDR`'nin adresini bul ve mavi butonun (PA0) durumunu okuyan bir makro yaz. Sonra şu satırdaki hatayı bul:

```c
#define GPIOA_IDR   (*(volatile uint32_t *)0x40020000u + 0x10u)
```

<b>Çözüm:</b> GPIOA tabanı `0x4002 0000`, `IDR` ofseti `0x10` → `0x4002 0010`.

```c
#define GPIOA_IDR   (*(volatile uint32_t *)(0x40020000u + 0x10u))
#define BUTTON_PRESSED()   ((GPIOA_IDR & (1u << 0)) != 0u)      /* IDR0: PA0 */
```

Hatalı makroda parantez yanlış yerde: `*` önce `0x40020000`'daki register'ı (`GPIOA_MODER`) okuyor, sonra okunan <b>değere</b> 0x10 ekliyor.

---

## <a name="c7-715-mülakat-soruları-ve-cevapları"></a>7.15 Mülakat Soruları ve Cevapları

<b>S1. İşaretçi nedir? `sizeof(int *)` ve `sizeof(char *)` kaçtır?</b>

<b>İdeal cevap:</b> Değeri bir bellek adresi olan değişkendir; tipi, o adreste ne tür bir nesne olduğunu ve işaretçi aritmetiğinin kaç byte ilerleyeceğini belirler. Boyutu gösterilen tipten bağımsızdır: Cortex-M gibi 32 bitlik bir sistemde 4, 64 bitlik bir bilgisayarda 8 byte.

<b>Sık yapılan hata:</b> `sizeof(char *)`'ın 1 olduğunu söylemek.

---

<b>S2. Dizi ile işaretçi aynı şey midir?</b>

<b>İdeal cevap:</b> Hayır. Dizi elemanları kendisinde tutan bir bellek bloğudur; işaretçi başka yerdeki veriyi gösteren bir adrestir. Karışmalarının sebebi, dizinin adının çoğu ifadede ilk elemanın adresine dönüşmesi ve `a[i]`'nin `*(a + i)` demek olmasıdır. Farklar: `sizeof` (dizi bütün blok, işaretçi 4 byte), dizinin adı atanamaz. Fonksiyon parametresinde dizi gerçekten işaretçiye dönüşür; bu yüzden `sizeof` orada işe yaramaz.

<b>Mülakatçı neyi ölçüyor?</b> Bu dönüşümü ve `sizeof`'a etkisini bilip bilmediğini.

---

<b>S3. (Canlı kodlama) `memcpy` yaz. Sonra çakışan bölgelerde de çalışacak şekilde değiştir.</b>

<b>İdeal cevap:</b> [7.3](#c7-73-dizgiler-ve-kendi-string-fonksiyonlarımız)'teki `my_memcpy`: `void *` parametreler içeride `uint8_t *`'a çevrilir, kaynak `const`, hedef döndürülür. Çakışma için `memmove`: Hedef kaynaktan sonraysa sondan başa kopyala. İyileştirme olarak adresler hizalıysa 4'er byte kopyalamaktan söz etmek artı puandır.

<b>Sık yapılan hata:</b> `void *` üzerinde doğrudan `*d++ = *s++` yazmak (derlenmez); `memmove`'da yönü ters seçmek.

---

<b>S4. (Canlı kodlama) Tek yönlü bağlı listeyi ters çevir.</b>

<b>İdeal cevap:</b> Üç işaretçiyle yerinde, O(n) zaman ve O(1) bellek ([Lab 7.2](#c7-714-uygulamalı-lab-ve-kodlama-soruları)). Önce `next`'i sakla, sonra bağı `prev`'e çevir, sonra ikisini ilerlet; döngü bitince yeni baş `prev`'dir. Boş ve tek elemanlı listeyi test et.

<b>Mülakatçı neyi ölçüyor?</b> İşaretçileri kaybetmeden sırayla güncelleyebilmeni ve kenar durumları kendiliğinden düşünmeni.

---

<b>S5. 0x20000000 adresine 16 bitlik 0xAA55 değerini yaz.</b>

<b>İdeal cevap:</b>

```c
*(volatile uint16_t *)0x20000000u = 0xAA55u;
```

Tamsayı önce `volatile uint16_t *`'a çevrilir, sonra `*` ile yazılır. `uint16_t` çünkü değer 16 bit; `volatile` çünkü adres genellikle donanımdır ve derleyici yazmayı silmemelidir; adres 2'ye bölündüğü için erişim hizalıdır. Derleyici bunu tek bir `STRH` komutuna çevirir.

---

<b>S6. Fonksiyon işaretçilerini gömülü sistemde nerede kullanırsın?</b>

<b>İdeal cevap:</b> (1) Vektör tablosu: kesme işleyicilerinin adresleri. (2) Callback'ler: Sürücü olay olunca uygulamanın kaydettiği fonksiyonu çağırır; katmanlar birbirinden ayrılır. (3) Atlama tabloları: komut/mesaj koduna göre işleyici seçmek. (4) Durum makineleri. Dikkat edilecekler: çağırmadan önce NULL kontrolü, tablo indeksinin sınır kontrolü, tabloların `const` (Flash'ta) olması.

---

## <a name="c7-716-kaynakça"></a>7.16 Kaynakça

- STMicroelectronics, <i>RM0090</i>, Rev 22. Tablo 1 (register sınır adresleri), 8.4.5–8.4.6 (`GPIOx_IDR`, `GPIOx_ODR`).
- ISO/IEC 9899:2011 (C11), taslak N1570. §6.5.6 (işaretçi aritmetiği), §7.24.2 (`memcpy`, `memmove`).
- Brian W. Kernighan, Dennis M. Ritchie, <i>The C Programming Language</i>, 2. baskı, Bölüm 5 ("Pointers and Arrays").
- Peter van der Linden, <i>Expert C Programming: Deep C Secrets</i>, Bölüm 3 (bildirimleri okumak) ve 4 ("arrays and pointers are not the same").
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions for Would-be Embedded Programmers"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/) (soru 12: mutlak adrese yazmak).
- Nigel Jones, "Jump tables via function pointer arrays in C/C++", Embedded Systems Programming, 1999.


<div class="page-break"></div>

# <a name="c8-bölüm-8--struct-union-bit-field-ve-register-haritalama"></a>Bölüm 8 — Struct, Union, Bit-field ve Register Haritalama

> <b>Bu bölümde:</b>
> - Yapıları (struct) tanımlamayı, ilk değer vermeyi ve fonksiyonlara geçirmeyi öğreneceksin.
> - `sizeof`'un neden alanların toplamından büyük çıktığını (hizalama ve dolgu) ve alanları sıralayarak nasıl küçültüleceğini göreceksin.
> - Birlikleri (union) ve bit-field'ları, bit-field'ların register'lar için neden tehlikeli olduğunu öğreneceksin.
> - Register'lara bir struct ile erişmeyi (struct overlay) öğrenecek ve kendi `stm32f407xx.h` başlığını yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler) — maskeler, [Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri) — işaretçiler ve register erişimi.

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

`typedef` yapıya kısa bir ad verir; her yerde `sample_t` yazılır. [`structs.c`](../code/08_structs/structs.c) temel işlemleri gösteriyor:

```c
sample_t a = { .channel = 2, .timestamp = 1000, .value = -5 };   /* adlı ilk değer */
sample_t b = a;                                                  /* bütün yapı kopyalanır */
sample_t *p = &b;
p->channel = 3;                                                  /* (*p).channel ile aynı */
```

- <b>Adlı ilk değer</b> (`.channel = 2`) alanları sırasından bağımsız ve okunur kılar; belirtilmeyen alanlar 0 olur.
- Yapılar `=` ile kopyalanabilir.
- `p->alan`, işaretçinin gösterdiği yapının alanıdır.

Bir yapıyı fonksiyona doğrudan vermek bütün yapıyı stack'e kopyalar. Gömülü kodda yapılar neredeyse her zaman `const` işaretçiyle geçirilir: Sadece 4 byte'lık adres taşınır.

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

Sebep <b>hizalama</b>dır: İşlemci 4 byte'lık bir değeri 4'ün katı olan bir adreste en hızlı okur. Derleyici bu yüzden her alanı kendi hizasına oturtur (`uint16_t` 2'nin katına, `uint32_t` 4'ün katına) ve arada boşluk kalırsa <b>dolgu</b> (padding) byte'ları ekler. İki kural yeter:

1. Alanlar bildirildikleri sırayla yerleşir; derleyici sırayı değiştirmez.
2. Yapının boyutu, en büyük hizalı alanının hizasının katıdır; gerekirse sona da dolgu eklenir.

`sample_t` için:

```text
ofset 0      channel     (uint8_t)
ofset 1..3   dolgu       timestamp 4'ün katında başlamalı
ofset 4..7   timestamp   (uint32_t)
ofset 8..9   value       (int16_t)
ofset 10..11 dolgu       boyut 4'ün katı olmalı: 12
```

Neden sonda da dolgu var? Bir `sample_t` dizisi düşün: İkinci eleman 12. byte'ta başlar. Boyut 10 olsaydı ikinci elemanın `timestamp`'i 14. byte'a, hizasız bir adrese düşerdi.

### <a name="c8-alanları-sırala"></a>Alanları sırala

Aynı alanları <b>büyükten küçüğe</b> (4, 2, 1) sıralarsan dolgu azalır. Derleyiciye yerleşimi sordurabilirsin; GDB'nin `ptype /o` komutu her alanın ofsetini ve boşlukları gösterir (kart gerekmez):

![make layout: GDB ptype /o ile sample_bad (3 byte boşluk, 3 byte sondaki dolgu, 12 byte), sample_good (8 byte), with_double (7 byte boşluk, 16 byte) ve sample_packed (6 byte) yapılarının yerleşimi](../images/structs/02_layout.png)

```bash
make layout
```

`sample_bad` 12 byte, aynı alanları büyükten küçüğe sıralayan `sample_good` 8 byte. 1000 elemanlık bir tamponda bu 4 KB demektir.

Bir alanın yapının başından kaç byte uzakta olduğunu `<stddef.h>`'deki `offsetof(tip, alan)` makrosu verir. Register haritalamada ofsetleri doğrulamak için kullanacağız ([8.6](#c8-86-kendi-stm32f407xxh-başlığımız)).

> [!WARNING]
> Dolgu byte'larının değeri belirsizdir. `structs` çıktısında alanları aynı iki yapı, dolgularındaki farklı byte'lar yüzünden `memcmp` ile "FARKLI" çıkıyor. Yapıları `memcmp` ile karşılaştırma; alan alan karşılaştır.

---

## <a name="c8-83-paketleme"></a>8.3 Paketleme

GCC'nin `__attribute__((packed))` özniteliği dolguyu tamamen kaldırır: Alanlar art arda dizilir. Bir haberleşme protokolünün byte'larını birebir tarif etmek için caziptir:

```c
struct __attribute__((packed)) payload_accel {
    int16_t  x, y, z;
    uint32_t time_ms;          /* ofset 6: hizasız */
};
```

Bedeli, alanlara hizasız erişimdir: Cortex-M4'te yavaştır, Cortex-M0'da derleyici her byte'ı ayrı okumak zorunda kalır, paketli bir alanın adresini bir işaretçiye vermek ise fault riski taşır. Paketli yapıları sadece <b>sınırda</b> kullan (dışarıdan gelen byte'ları tarif ederken); programın içinde veriyi normal yapılarda tut.

> [!WARNING]
> `packed` dolguyu kaldırır, <b>byte sırasını</b> değiştirmez. Big-endian bir protokolün üzerine oturtulan paketli yapı çok byte'lı alanları yanlış okur ([4.7](#c4-47-endianness-byte-sırası)).

---

## <a name="c8-84-birlikler-aynı-belleğe-farklı-bakış"></a>8.4 Birlikler: Aynı Belleğe Farklı Bakış

Birlik (union), yapıya benzer ama bütün üyeleri <b>aynı adreste</b> başlar; boyutu en büyük üyesinin boyutudur. Aynı anda sadece bir üyenin değeri anlamlıdır. [`unions.c`](../code/08_structs/unions.c):

![unions programı: 1.0f'nin bitleri 0x3F800000, -2.5f'nin işaret, üs ve kesir alanları; 0x11223344'ün byte'ları 44 33 22 11; etiketli birlikle sıcaklık, ivme ve metin mesajları](../images/structs/05_unions.png)

```bash
make unions
./unions
```

<b>1. Aynı byte'lara iki tipte bakmak.</b> Bir `float`'ın bit desenini veya 32 bitlik bir değerin byte'larını görmek:

```c
typedef union {
    uint32_t word;
    uint8_t  bytes[4];
} word_bytes_t;

word_bytes_t w = { .word = 0x11223344u };   /* w.bytes: 44 33 22 11 (little-endian) */
```

Bir üyeye yazıp başka bir üyeden okumak C'de tanımlıdır. Ama sonuç işlemcinin byte sırasına bağlıdır.

<b>2. Etiketli birlik (tagged union).</b> Birlik hangi üyenin geçerli olduğunu bilmez; bu bilgiyi yanında bir `enum` taşır:

```c
typedef enum { MSG_TEMP, MSG_ACCEL } msg_kind_t;

typedef struct {
    msg_kind_t kind;                           /* hangi üye geçerli? */
    union {
        int16_t temp_centi;
        struct { int16_t x, y, z; } accel;
    };
} msg_t;
```

Farklı türde mesajları tek bir tiple taşımak için kullanılır (ör. bir RTOS kuyruğunda).

---

## <a name="c8-85-bit-fieldlar-ve-registerlar"></a>8.5 Bit-field'lar ve Register'lar

Bit-field, bir yapı alanının kaç bit kaplayacağını belirtir:

```c
typedef struct {
    uint32_t MODER0 : 2;     /* bit 1:0 ? */
    uint32_t MODER1 : 2;     /* bit 3:2 ? */
    uint32_t        : 28;    /* kalan bitler */
} moder_bits_t;
```

`MODER_BITS.MODER1 = 1;` maskelerden daha okunur görünür. Ama register'lar için neredeyse hiç kullanılmaz; iki sebebi var:

<b>1. Yerleşim derleyiciye bağlıdır.</b> C standardı bitlerin hangi uçtan başlayarak yerleşeceğini belirlemez. GCC ARM'da beklendiği gibi bit 0'dan başlar, ama başka bir derleyicide veya mimaride aynı başlık başka bitlere yazar.

<b>2. Her alan ayrı bir oku-değiştir-yaz'dır.</b> Aynı işi bit-field ile ve maskeyle yapan iki fonksiyona bak ([`bitfield.c`](../code/08_structs/bitfield.c)):

![bitfield.lst: bit-field ile iki alan yazmak iki ayrı oku-BFI-yaz dizisine derleniyor; maskeyle aynı iş tek okuma, BIC, ORR ve tek yazma](../images/structs/06_bitfield.png)

```bash
make bitfield.lst
```

Bit-field'lı sürüm iki alanı iki ayrı okuma-yazma ile değiştiriyor: Register bir an için ara bir değer görüyor. Maskeli sürüm tek okuma, tek yazma. Yazınca temizlenen (`rc_w1`) bitleri olan bir durum register'ında bit-field'a yazmak daha da kötüdür: Okunan 1'ler geri yazılır ve başka bayraklar da temizlenir.

Sonuç: Register'lar için <b>struct (32 bitlik alanlar) + maske makroları</b>. Bit-field'ları sadece program içi veriler (bayrak kümeleri) için kullan. CMSIS ve ST başlıkları da bit-field kullanmaz.

---

## <a name="c8-86-kendi-stm32f407xxh-başlığımız"></a>8.6 Kendi `stm32f407xx.h` Başlığımız

### <a name="c8-struct-overlay"></a>Struct overlay

Bir çevre biriminin register'ları bellekte art arda dizilir. GPIO register haritası:

![RM0090 Tablo 40 (devamı): GPIO register haritası; ofset sütunu 0x0C'den 0x24'e ve 0x14'teki GPIOx_ODR satırı işaretli](../images/structs/rm_gpio_map.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.4.11, Tablo 40 "GPIO register map and reset values", s. 290</sub>

① Ofsetler 4'er artıyor: `0x00 MODER`, `0x04 OTYPER`, ... `0x20 AFRL`, `0x24 AFRH`. ② `ODR` ofset `0x14`'te ([7.7](#c7-77-tamsayıdan-adrese-registera-doğrudan-erişim)'de elle hesapladığımız değer).

Bu düzen, 32 bitlik alanlardan oluşan bir C yapısının düzeniyle birebir aynıdır (32 bitlik alanlar arasında dolgu olmaz). O halde bir yapı tanımlayıp onu çevre biriminin taban adresine "oturtabiliriz" (struct overlay):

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

GPIOD->ODR |= (1u << 12);     /* derleyici: 0x40020C00 + 0x14 = 0x40020C14 */
```

`__IO` = `volatile`, `__I` = `volatile const` (salt okunur), `__O` = `volatile` (salt yazılır); adlar CMSIS'ten geliyor ([6.4](#c6-64-const-salt-okunur)). Ofsetlerin hiçbir yerde yazılmadığına dikkat et: Derleyici `ODR`'nin 0x14'te olduğunu öncesindeki alanların boyutundan çıkarıyor. Bu yüzden alanların sırası ve boyutu <b>tam olarak</b> belgeyle aynı olmalı.

[`overlay.c`](../code/08_structs/overlay.c) makrolu erişimle struct'lı erişimi karşılaştırıyor:

![overlay.lst: led_on_macro 0x40020000 + 0xC14 ile 32 bitlik ldr.w/str.w kullanıyor, led_on_struct GPIOD tabanı + 20 ile 16 bitlik ldr/str kullanıyor; pin_set port + 0x18'e yazıyor; overlay_errors: salt okunur IDR'ye yazma ve olmayan ODRR alanı derleme hatası veriyor](../images/structs/07_overlay.png)

```bash
make overlay.lst overlay_errors
```

- Struct'lı erişim aynı makine kodunu üretiyor; çalışma anında bedeli yok.
- `pin_set(GPIO_TypeDef *port, uint32_t pin)`: Aynı fonksiyon her port için çalışıyor; port bir işaretçi parametresi.
- Salt okunur `IDR`'ye yazmak ve yanlış yazılmış bir register adı (`ODRR`) derleme hatası. Makrolarla yanlış adres sessizce derlenirdi.

### <a name="c8-boşluklu-bir-harita-rcc"></a>Boşluklu bir harita: RCC

Bu bölümden itibaren register'lara kendi başlığımızla erişeceğiz: [`code/drivers/stm32f407xx.h`](../code/drivers/stm32f407xx.h). GPIO'nun register'ları arasında boşluk yoktu. RCC'ninkinde var:

![RM0090 Tablo 35: RCC register haritası; 0x1C ayrılmış satırı, 0x28-0x2C ayrılmış satırları ve 0x30 RCC_AHB1ENR satırı ile GPIODEN biti işaretli](../images/structs/rm_rcc_map_full.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.24, Tablo 35 "RCC register map and reset values", s. 266</sub>

① `0x1C` ayrılmış: 4 byte boşluk. ② `0x28` ve `0x2C` ayrılmış: 8 byte boşluk. ③ `0x30` `RCC_AHB1ENR`; bit 3 `GPIODEN`.

Boşluklar yapıda <b>adı olan</b> doldurma alanlarıyla temsil edilir:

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
} RCC_TypeDef;
```

Bir `RESERVED` alanını unutmak, ondan sonraki <b>bütün</b> register'ların 4 byte kaymasına yol açar: `RCC->AHB1ENR`'ye yazdığını sanırken ayrılmış bir adrese yazarsın, GPIO saati hiç açılmaz ve hiçbir uyarı çıkmaz.

### <a name="c8-ofsetleri-derleme-anında-doğrulamak"></a>Ofsetleri derleme anında doğrulamak

Bu hatayı yakalamak için her register'ın ofsetini belgeyle karşılaştırırız. `_Static_assert` koşul yanlışsa derlemeyi durdurur:

```c
_Static_assert(offsetof(RCC_TypeDef, AHB1ENR) == 0x30u, "RCC AHB1ENR");
_Static_assert(sizeof(GPIO_TypeDef)           == 0x28u, "GPIO boyut");
```

Çalışma anında hiçbir maliyeti yoktur. Başlıktaki her register için böyle bir satır var: Bir `RESERVED` alanı silinirse başlık derlenmez.

### <a name="c8-başlığın-düzeni"></a>Başlığın düzeni

```c
/* 1) Taban adresleri (RM0090 Tablo 1) */
#define PERIPH_BASE       0x40000000u
#define AHB1PERIPH_BASE   (PERIPH_BASE + 0x00020000u)
#define GPIOD_BASE        (AHB1PERIPH_BASE + 0x0C00u)
#define RCC_BASE          (AHB1PERIPH_BASE + 0x3800u)

/* 2) Register yapıları + _Static_assert'ler */

/* 3) Çevre birimi işaretçileri */
#define GPIOD   ((GPIO_TypeDef *)GPIOD_BASE)
#define RCC     ((RCC_TypeDef *)RCC_BASE)

/* 4) Bit alanları: <ÇEVRE>_<REGISTER>_<ALAN>_Pos / _Msk */
#define RCC_AHB1ENR_GPIODEN_Pos   3u
#define RCC_AHB1ENR_GPIODEN_Msk   (1u << RCC_AHB1ENR_GPIODEN_Pos)
```

Artık GPIOD'nin saatini açmak:

```c
RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN_Msk;
```

Bölüm 1'deki `*(volatile uint32_t *)0x40023830 |= (1u << 3);` ile aynı makine kodu; ama ne yaptığını kendisi söylüyor.

ST de her mikrodenetleyici için aynı adları ve düzeni kullanan bir CMSIS aygıt başlığı yayımlar (`stm32f407xx.h`, STM32CubeF4 paketinde). Gerçek projelerde onu kullanmak doğru tercihtir: Bütün çevre birimlerini ve bitleri içerir. Kitapta kendi başlığımızı yazmamızın sebebi, her satırın hangi tablodan, hangi ofsetten geldiğini bilmendir. Aynı adları kullandığımız için yazdığın sürücüler küçük değişikliklerle ST'nin başlığıyla da derlenir.

---

## <a name="c8-87-özet"></a>8.7 Özet

- Yapı alanları bildirim sırasıyla yerleşir; derleyici her alanı hizasına oturtur, araya ve sona dolgu ekler.
- Alanları büyükten küçüğe sırala. Yerleşimi `sizeof`, `offsetof` ve GDB'nin `ptype /o` komutuyla doğrula. Yapıları `memcmp` ile karşılaştırma.
- `packed` dolguyu kaldırır ama hizasız erişim getirir ve byte sırasını çözmez; sadece sınırda kullan.
- Union'da üyeler aynı adreste başlar. Etiketli birlik, geçerli üyeyi bir `enum` ile taşır.
- Bit-field'ların yerleşimi derleyiciye bağlıdır ve her alan ayrı oku-değiştir-yaz üretir: Register'lar için kullanma.
- Register haritalama: 32 bitlik `volatile` alanlardan oluşan struct, ayrılmış alanlar `RESERVEDn`, taban adresine çevrilmiş işaretçi, her ofset için `_Static_assert`.

| Akılda kalsın | |
|---|---|
| Sıralama | Büyükten küçüğe: 8, 4, 2, 1 |
| Register yapısı | `typedef struct { __IO uint32_t A; uint32_t RESERVED0; ... } X_TypeDef;` |
| Çevre birimi işaretçisi | `#define GPIOD ((GPIO_TypeDef *)GPIOD_BASE)` |
| Ofset kontrolü | `_Static_assert(offsetof(T, REG) == 0x30u, "...");` |

---

## <a name="c8-88-karşılaşılabilecek-problemler"></a>8.8 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| `sizeof` beklenenden büyük, RAM yetmiyor | Dolgu | Alanları büyükten küçüğe sırala |
| İçeriği aynı iki yapı `memcmp`'de farklı | Dolgu byte'ları farklı | Alan alan karşılaştır |
| Karşı tarafa gönderilen yapı yanlış okunuyor | Dolgu, farklı hizalama veya byte sırası | Paketi byte byte kur |
| Register yapısında bir alandan sonraki her şey yanlış adreste | `RESERVED` alanı eksik veya fazla | Her register için `_Static_assert(offsetof(...))` |
| Bit-field ile register'a yazınca başka bir ayar da değişiyor | Her bit-field ayrı oku-değiştir-yaz | Maske ile tek yazma |

---

## <a name="c8-89-mini-proje"></a>8.9 Mini Proje

### <a name="c8-gereksinim"></a>Gereksinim

Kendi `stm32f407xx.h` başlığımızla, kodda tek bir sayısal adres olmadan dört LED'i sırayla yakan bir program yaz. Her LED bir port ve pin çifti olsun; bir LED'i başka bir pine taşımak tek satırı değiştirmek olsun.

### <a name="c8-kod"></a>Kod

[`led_overlay/main.c`](../code/08_structs/led_overlay/main.c):

```c
typedef struct {
    GPIO_TypeDef *port;
    uint8_t       pin;
} led_t;

static const led_t leds[] = {                      /* Flash'ta */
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
    (void)RCC->AHB1ENR;                           /* saat açıldıktan sonra kısa bekleme (ES0182 2.2.13) */
    ...
}
```

### <a name="c8-test"></a>Test

![make: led_overlay.elf 304 byte](../images/structs/10_led_overlay.png)

```bash
cd ~/Embedded_System/code/08_structs/led_overlay
make
make flash
```

Kartta yeşil, turuncu, kırmızı ve mavi LED yaklaşık 0,15 saniye arayla sırayla yanar. Kodda tek bir sayısal adres yok; her şey başlıktan geliyor. Harici bir LED'i PA5'e bağlamak tablodaki bir satırı değiştirmek ve GPIOA'nın saatini açmaktır.

---

## <a name="c8-810-teorik-değerlendirme-soruları"></a>8.10 Teorik Değerlendirme Soruları

1. `struct { uint8_t a; uint32_t b; uint16_t c; }` Cortex-M4'te kaç byte'tır? En küçük sıralama hangisidir?
2. Bir yapının sonunda neden dolgu olur?
3. İki yapıyı `memcmp` ile karşılaştırmak neden hatalı olabilir?
4. Union ile struct arasındaki fark nedir? Union'ın boyutu nasıl belirlenir?
5. Bit-field'ların register haritalamada kullanılmamasının iki sebebini yaz.
6. RCC yapısında `RESERVED0` alanı unutulursa ne olur? Bu hatayı derleme anında nasıl yakalarsın?

### <a name="c8-cevap-anahtarı"></a>Cevap Anahtarı

1. `a` 0, dolgu 1–3, `b` 4–7, `c` 8–9, sondaki dolgu 10–11: 12 byte. En küçüğü `b, c, a`: 4 + 2 + 1 = 7, sondaki dolguyla 8 byte.
2. Yapı dizisinde her elemanın alanları da hizalı olmalıdır; boyut hizanın katı olmazsa ikinci elemanın alanları hizasız adreslere düşer.
3. Dolgu byte'larının değeri belirsizdir; alanlar aynı olsa da dolgular farklı olabilir.
4. Struct'ta her üyenin kendi yeri var, union'da hepsi aynı adreste başlar ve aynı anda biri anlamlıdır. Boyut: en büyük üye (hizaya yuvarlanmış).
5. (1) Bitlerin yerleşimi derleyiciye bağlı. (2) Her alan ayrı oku-değiştir-yaz üretir; donanım ara değerleri görür, `rc_w1` bayrakları istemeden temizlenir.
6. Sonraki bütün alanlar 4 byte kayar; `RCC->AHB1ENR` aslında başka bir adrese yazar. Her register için `_Static_assert(offsetof(RCC_TypeDef, AHB1ENR) == 0x30u, ...)`.

---

## <a name="c8-811-uygulamalı-lab-ve-kodlama-soruları"></a>8.11 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/08_structs/lab/`](../code/08_structs/lab/).

<b>Lab 8.1 — sizeof bilmecesi.</b> Cortex-M4 için her yapının boyutunu tahmin et. [`sizes.c`](../code/08_structs/lab/sizes.c)'deki `ANSWER_x` değerlerini kendi cevaplarınla değiştir ve `make sizes` ile derleyiciye kontrol ettir.

```c
struct a { char a; int b; char c; };
struct b { char a; char c; int b; };
struct c { char a; double d; };
struct d { short s; char c; };
struct e { int i; char c[5]; };
union  g { char c[5]; int i; };
struct __attribute__((packed)) h { char a; int b; };
```

![make sizes doğru cevaplarla sessizce geçiyor; make sizes_wrong (a) için 6 cevabıyla static assertion failed hatası veriyor](../images/structs/11_lab_sizes.png)

```bash
cd ~/Embedded_System/code/08_structs/lab
make sizes
```

<b>Çözüm:</b> (a) 12: 1 + 3 dolgu + 4 + 1 + 3 dolgu. (b) 8: iki `char` yan yana, 2 dolgu, `int`. (c) 16: `double`'ın hizası 8. (d) 4: 2 + 1 + 1 dolgu. (e) 12: 4 + 5 = 9, 4'ün katına 12. (g) 8: en büyük üye 5 byte, hiza 4 → 8. (h) 5: dolgu yok. (`sizes.c`'de bit-field'lı ve iç içe yapılı birkaç soru daha var.)

<b>Lab 8.2 — Yeniden sırala.</b> [`reorder.c`](../code/08_structs/lab/reorder.c)'deki 9 alanlı `config_bad` 28 byte. Alan eklemeden, silmeden ve `packed` kullanmadan en küçük hale getir.

<b>Çözüm:</b> Büyükten küçüğe sırala: iki `uint32_t`, iki `uint16_t`, beş 1 byte'lık alan: 4 + 4 + 2 + 2 + 5 = 17, 4'ün katına 20 byte. `make reorder` ile dosyadaki `_Static_assert`'ler iki boyutu doğrular.

<b>Lab 8.3 — USART register yapısı.</b> RM0090 Bölüm 30.6'daki USART register'larından (`SR`, `DR`, `BRR`, `CR1`, `CR2`, `CR3`, `GTPR`) bir `USART_TypeDef` yaz, ofsetleri `_Static_assert` ile doğrula ve USART2'nin taban adresini Tablo 1'den bularak `USART2` işaretçisini tanımla.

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

_Static_assert(offsetof(USART_TypeDef, GTPR) == 0x18u, "USART GTPR");

#define USART2_BASE   (APB1PERIPH_BASE + 0x4400u)
#define USART2        ((USART_TypeDef *)USART2_BASE)
```

Bölüm 22'de bu yapı `stm32f407xx.h`'ye taşınacak.

---

## <a name="c8-812-mülakat-soruları-ve-cevapları"></a>8.12 Mülakat Soruları ve Cevapları

<b>S1. Şu yapının `sizeof`'u kaçtır? Nasıl küçültürsün? `struct { char c; int i; short s; };`</b>

<b>İdeal cevap:</b> 32 bitlik ARM'da 12: `c` 0'da, 3 byte dolgu, `i` 4–7, `s` 8–9, yapının hizası 4 olduğu için 2 byte sondaki dolgu. Alanları büyükten küçüğe sıralarsam (`i`, `s`, `c`) 8 byte. `packed` ile 7 olur ama hizasız erişim getirir. Doğrulamak için `sizeof`, `offsetof` veya GDB'de `ptype /o`.

<b>Mülakatçı neyi ölçüyor?</b> Kuralı sebebiyle (hizalı erişim, dizi elemanları) bilmeni.

---

<b>S2. Dolgu neden var? Derleyici neden alanları kendisi yeniden sıralamıyor?</b>

<b>İdeal cevap:</b> İşlemciler hizalı adreslere tek erişimle ulaşır; hizasız erişim ya yavaştır ya da (Cortex-M0 gibi) hiç desteklenmez. Derleyici her alanı hizasına oturtmak için boşluk bırakır; sondaki dolgu dizide her elemanın hizalı kalması içindir. C standardı alanların bildirim sırasıyla yerleşmesini zorunlu kılar; böylece aynı yapı her yerde aynı düzendedir. Sıralamayı programcı yapar.

---

<b>S3. Register haritalamada bit-field kullanır mısın?</b>

<b>İdeal cevap:</b> Hayır. (1) Bitlerin yerleşimi standartta derleyiciye bırakılmıştır. (2) Her alan ataması ayrı bir oku-değiştir-yaz üretir: Donanım ara değeri görür; yazınca temizlenen bayraklı register'larda başka bayraklar da temizlenir. Bunun yerine 32 bitlik `volatile` alanlı struct ve `_Pos`/`_Msk` makroları kullanırım; CMSIS de böyle yapar.

<b>Sık yapılan hata:</b> "Bit-field daha okunur, kullanırım" deyip yerleşim ve erişim sorunlarından habersiz olmak.

---

<b>S4. Bir struct'ı olduğu gibi UART'tan göndermenin sakıncaları nelerdir?</b>

<b>İdeal cevap:</b> (1) Dolgu: Karşı taraf farklı derleyiciyle farklı düzen bekleyebilir; dolgu byte'ları belirsiz veri taşır. (2) Byte sırası: Little-endian bir MCU ile big-endian bir cihaz arasında çok byte'lı alanlar ters okunur. (3) Tip boyutları (`int`, `enum`) platforma göre değişir. Çözüm: Açıkça tanımlanmış bir paket formatı (alan sırası, boyut, byte sırası) ve byte byte paketleme/ayrıştırma.

<b>Mülakatçı neyi ölçüyor?</b> Bellek düzeninin sadece bir derleyici ve bir mimari için geçerli olduğunu bilmeni.

---

<b>S5. Union nedir? Gömülü sistemde nerede kullanırsın?</b>

<b>İdeal cevap:</b> Bütün üyeleri aynı adreste başlayan, boyutu en büyük üyesi kadar olan bir tiptir; aynı anda bir üye anlamlıdır. Kullanımlar: (1) Etiketli birlik: Bir `enum` ile farklı tipte mesajları tek bir tiple taşımak. (2) Aynı byte'lara farklı tipte bakmak (32 bitlik değerin byte'ları); sonuç byte sırasına bağlıdır. (3) Aynı anda kullanılmayan büyük tamponları paylaşarak bellek kazanmak.

---

<b>S6. HAL kullanmadan bir çevre biriminin register'larına C'de nasıl erişirsin?</b>

<b>İdeal cevap:</b> Reference manual'daki register haritasından bir struct tanımlarım: Her register `volatile uint32_t` bir alan, belgedeki sırayla; ayrılmış aralıklar `RESERVEDn` alanlarıyla doldurulur. Taban adresi bir işaretçiye çevrilir: `#define GPIOD ((GPIO_TypeDef *)0x40020C00u)`, erişim `GPIOD->ODR`. Her ofseti `_Static_assert(offsetof(...) == ...)` ile doğrularım. Bitler için `_Pos`/`_Msk` makroları. Avantajları: tip denetimi ve aynı sürücü fonksiyonunun port işaretçisi parametresiyle bütün portlarda çalışması.

---

## <a name="c8-813-kaynakça"></a>8.13 Kaynakça

- STMicroelectronics, <i>RM0090</i>, Rev 22. Tablo 1 (taban adresleri), 7.3.24 Tablo 35 (RCC register haritası), 8.4.11 Tablo 40 (GPIO register haritası), 30.6 (USART register'ları).
- STMicroelectronics, [cmsis_device_f4](https://github.com/STMicroelectronics/cmsis_device_f4), `Include/stm32f407xx.h` (Apache-2.0).
- Arm, <i>AAPCS32</i>, IHI 0042, 2024Q3. Bölüm 5.3 (yapıların hizası ve boyutu).
- Eric S. Raymond, ["The Lost Art of Structure Packing"](http://www.catb.org/esr/structure-packing/).
- Michael Barr, <i>Embedded C Coding Standard (BARR-C:2018)</i>: bit-field ve union kullanımı.
- Jacob Beningo, <i>Reusable Firmware Development</i>, Apress, 2017. Bölüm 4–5 (register haritalama).


<div class="page-break"></div>

# <a name="c9-bölüm-9--bellek-yönetimi-stack-heap-ve-statik-bellek"></a>Bölüm 9 — Bellek Yönetimi: Stack, Heap ve Statik Bellek

> <b>Bu bölümde:</b>
> - RAM'in `.data`, `.bss`, heap ve stack arasında nasıl paylaştırıldığını göreceksin.
> - Bir fonksiyonun ne kadar stack kullandığını GCC'ye hesaplatacak, stack taşmasının belirtilerini ve stack'i "boyayarak" ölçmeyi öğreneceksin.
> - `malloc`/`free`'nin bare-metal'de nasıl çalıştığını ve parçalanmayı (fragmentation) bir simülasyonda göreceksin.
> - Gömülü sistemlerde dinamik bellekten neden kaçınıldığını öğrenecek, yerine kullanılan sabit boyutlu blok havuzunu (memory pool) yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup) — linker script, [Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri) — işaretçiler.

---

## <a name="c9-91-bir-programın-bellek-düzeni"></a>9.1 Bir Programın Bellek Düzeni

Masaüstünde işletim sistemi stack'i büyütür, heap'e bellek ekler, geçersiz bir erişimde programı durdurur. Mikrodenetleyicide bunların hiçbiri yoktur: Nereye ne konacağına <b>sen</b>, linker script ile karar verirsin.

[2.6](#c2-26-linkerld-neyi-nereye-koyacağını-söylemek)'da gördüğümüz gibi SRAM `0x2000 0000`'da başlar ve 128 KB'tır. Kartın "192 KB RAM"inin geri kalanı ayrı bir yerdedir:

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

Linker script'teki bir `ASSERT` ([Lab 2.4](#c2-213-uygulamalı-lab-ve-kodlama-soruları)'teki gibi) hepsi RAM'e sığmazsa bağlamayı durdurur. Ama bu, stack'in gerçekte 4 KB'ı aşmayacağını garanti etmez; onu [9.3](#c9-93-stack-taşması)'te ölçeceğiz.

---

## <a name="c9-92-stack-fonksiyon-çağrısı-ve-stack-çerçevesi"></a>9.2 Stack: Fonksiyon Çağrısı ve Stack Çerçevesi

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

### <a name="c9-gccye-stack-kullanımını-sormak"></a>GCC'ye stack kullanımını sormak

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

## <a name="c9-93-stack-taşması"></a>9.3 Stack Taşması

Stack ayrılan alanı aşarsa altındaki belleğe yazar. MCU'da genellikle <b>hemen hiçbir şey olmaz</b>: Taşan stack önce heap'i, sonra global değişkenleri sessizce ezer. Belirtiler:

- Global bir değişken, kimse yazmadığı halde değişiyor.
- Program bazı girdilerde rastgele çöküyor; çöküş yeri her seferinde farklı.
- HardFault: ezilen bir dönüş adresi işlemciyi geçersiz bir yere atlatıyor.

### <a name="c9-derleme-anında-uyarı"></a>Derleme anında uyarı

GCC'ye bir sınır verip onu aşan fonksiyonlar için uyarı istemek en ucuz önlemdir:

![make stack_warn: big_local için stack usage is 1032 bytes, vla için stack usage might be unbounded uyarısı](../images/memory/03_stack_warn.png)

```bash
make stack_warn
```

`-Wstack-usage=256` her fonksiyonu tek tek kontrol eder. Büyük bir tampon gerçekten gerekiyorsa onu `static` yap (`.bss`'e taşınır, boyutu `size` çıktısında görünür).

### <a name="c9-stacki-boyayarak-ölçmek"></a>Stack'i boyayarak ölçmek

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

Kart sürümü ([`watermark_main.c`](../code/09_memory/watermark_main.c)) aynı fonksiyonları linker script'in `_sstack` ve `_estack` sınırlarıyla kullanıyor: 200 düğümlük bir listeyi özyinelemeyle topluyor, en yüksek kullanımı ölçüyor; ayrılan alanın %75'inin altındaysa yeşil, üstündeyse kırmızı LED'i yakıyor (`make watermark.elf`; karta [1.8](#c1-18-derle-yükle-çalıştır)'deki OpenOCD komutuyla yüklenir). Beklenen kullanım 1,6–1,7 KB, yani yeşil LED.

> [!TIP]
> Profesyonel projelerde bu ölçüm sürekli yapılır. FreeRTOS'un `uxTaskGetStackHighWaterMark()` fonksiyonu tam olarak bu tekniği kullanır (Bölüm 32). Taşmayı anında yakalamak için ise MPU kullanılır (Bölüm 29).

---

## <a name="c9-94-heap-malloc-ve-free-nasıl-çalışır"></a>9.4 Heap: `malloc` ve `free` Nasıl Çalışır?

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

### <a name="c9-parçalanma-fragmentation"></a>Parçalanma (fragmentation)

Uzun süre çalışan bir sistemde toplam boş bellek yeterli olduğu halde, istenen boyutta <b>bitişik</b> bir boş alan kalmayabilir. [`heap_sim.c`](../code/09_memory/heap_sim.c) 512 byte'lık bir dizi üzerinde basit bir ayırıcıyla bunu gösteriyor:

![heap_sim: 7 x malloc(64) heap'i dolduruyor; B, D, F serbest bırakılınca 192 byte boş ama en büyük blok 64 byte ve malloc(128) NULL dönüyor; C de serbest kalınca bloklar birleşip 208 byte oluyor ve malloc(128) başarılı](../images/memory/06_heap_sim.png)

```bash
make heap_sim && ./heap_sim
```

- 7 tane 64 byte'lık blok heap'i dolduruyor.
- B, D ve F serbest bırakılınca 192 byte boş, ama en büyük boş parça 64 byte. `malloc(128)` <b>NULL</b> dönüyor.
- C de serbest bırakılınca B, C ve D birleşiyor ve istek karşılanıyor.

Gerçek bir cihazda bu durum günler sonra, belirli bir mesaj sırasından sonra ortaya çıkar; laboratuvarda tekrar üretmek neredeyse imkânsızdır.

<b>Sızıntı (memory leak).</b> `free` edilmeyen her blok kayıptır; gömülü bir cihazda program hiç bitmediği için sızıntı sonunda belleği tüketir. Sızıntılar genellikle hata yollarında olur: Fonksiyon erken döner ve ayırdığı belleği bırakmayı unutur ([Lab 9.2](#c9-912-uygulamalı-lab-ve-kodlama-soruları)).

---

## <a name="c9-95-gömülü-sistemde-neden-dinamik-bellekten-kaçınılır"></a>9.5 Gömülü Sistemde Neden Dinamik Bellekten Kaçınılır?

| Sorun | Neden önemli? |
|---|---|
| Parçalanma | Uzun süre çalışan sistemde zamanla `malloc` başarısız olur; test sırasında görülmez |
| Belirsiz süre | `malloc`'un süresi heap'in durumuna bağlıdır; zamana duyarlı kodda kabul edilemez |
| Hata yönetimi | Her `malloc` NULL dönebilir; bir kesme içinde "bellek yok" durumunda ne yapılacak? |
| Sızıntı | Hata yollarındaki eksik `free`'ler cihazı günler sonra çökertir |
| Doğrulama | Toplam RAM ihtiyacı derleme anında bilinemez |

Bu yüzden güvenlik kritik standartlar (MISRA C, otomotiv, havacılık) dinamik belleği kısıtlar veya yasaklar. Yaygın bir uzlaşma: <b>Sadece açılışta ayır, hiç serbest bırakma.</b> Parçalanma ve sızıntı olamaz; açılışta yetmezse hemen fark edilir.

---

## <a name="c9-96-alternatifler-statik-ayırma-blok-havuzu-ve-arena"></a>9.6 Alternatifler: Statik Ayırma, Blok Havuzu ve Arena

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

## <a name="c9-97-segmentation-fault-mcuda-neye-karşılık-gelir"></a>9.7 "Segmentation Fault" MCU'da Neye Karşılık Gelir?

MCU'da işletim sistemi olmadığı için "segmentation fault" mesajı da yoktur. Geçersiz bir erişimin sonucu adrese bağlıdır:

| Erişim | Ne olur? |
|---|---|
| Geçerli RAM'de ama başka bir değişkenin üzerinde (taşma, sarkan işaretçi) | <b>Hiçbir şey</b>: sessiz bozulma. En tehlikelisi |
| `0x0000 0000` (NULL) | Okuma Flash'tan değer döndürür ([7.9](#c7-79-tehlikeli-adresler-null-sarkan-hizasız)) |
| Bellek haritasında boş (ayrılmış) bir bölge | Fault (BusFault, açılmadıysa HardFault) |
| Saati kapalı bir çevre biriminin register'ı | Okuma 0 döner, yazma etkisizdir |

Fault işleyicisi yazılmadıysa hepsi startup'taki `Default_Handler`'ın sonsuz döngüsünde biter: Program "donmuş" görünür. Bölüm 29'da hatanın hangi adresten ve hangi komuttan kaynaklandığını bulan bir fault işleyicisi yazacağız.

---

## <a name="c9-98-özet"></a>9.8 Özet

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

## <a name="c9-99-karşılaşılabilecek-problemler"></a>9.9 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Global değişkenler kendiliğinden değişiyor | Stack taşması `.bss`'i eziyor | Stack'i boyayarak ölç; büyük yerelleri `static` yap; `STACK_SIZE`'ı artır |
| Rastgele HardFault, yeri her seferinde farklı | Stack taşması dönüş adresini ezdi | Su seviyesini ölç |
| Sadece belirli girdilerde çökme | Özyineleme veya büyük değişken boyutlu dizi | Döngüye çevir; `-Wstack-usage` |
| `malloc` günler sonra NULL dönüyor | Parçalanma veya sızıntı | Havuz veya statik ayırma |
| `undefined reference to '_sbrk'` | `malloc` kullanılıyor ama `_sbrk` yazılmamış | `_sbrk`'i yaz veya `malloc`'tan kurtul (`printf` de `malloc` çekebilir) |
| DMA, stack'teki tampona yazmıyor | Stack CCM'de; DMA CCM'ye erişemez | DMA tamponlarını SRAM'de `static` tanımla |

---

## <a name="c9-910-mini-proje"></a>9.10 Mini Proje

### <a name="c9-gereksinim"></a>Gereksinim

Sabit boyutlu bloklardan oluşan bir bellek havuzu yaz:

- Bellek statik bir diziden gelsin; heap kullanılmasın.
- `pool_alloc` ve `pool_free` sabit sürede çalışsın (blok sayısından bağımsız).
- Bloklar 8 byte hizalı olsun.
- `pool_free` havuza ait olmayan işaretçileri ve iki kez serbest bırakmayı reddetsin.
- Birim testleri bilgisayarda çalışsın; aynı kod kart için derlensin.

Dosyalar: [`code/09_memory/mempool/`](../code/09_memory/mempool/).

### <a name="c9-tasarım-boş-blokların-içinden-geçen-liste"></a>Tasarım: boş blokların içinden geçen liste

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

### <a name="c9-ayırma-ve-serbest-bırakma"></a>Ayırma ve serbest bırakma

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

### <a name="c9-test"></a>Test

[`test_pool.c`](../code/09_memory/mempool/test_pool.c) havuzu sınıyor: başlatma, havuz boşalana kadar ayırma (blokların hizalı ve çakışmasız olduğu), serbest bırakıp yeniden ayırma, geçersiz ve çift serbest bırakma.

![test_pool: init, alloc_until_empty, free_and_reuse ve invalid_free testleri geçti; 31 kontrol, 0 hata](../images/memory/08_pool_test.png)

```bash
cd ~/Embedded_System/code/09_memory/mempool
make && ./test_pool
```

Kart için derlenen sürümde (`make pool_arm.lst`) bütün havuz 212 byte; `pool_alloc` döngüsüz 10 komut, süresi blok sayısından bağımsız. Kesme ile ana kod aynı havuzu kullanacaksa çağrılar kısa bir kritik bölgeye alınır ([Bölüm 16](#c16-bölüm-16--i̇stisnalar-kesmeler-ve-nvic)).

---

## <a name="c9-911-teorik-değerlendirme-soruları"></a>9.11 Teorik Değerlendirme Soruları

1. STM32F407'nin 192 KB RAM'i hangi bloklardan oluşur? CCM'nin farkı nedir?
2. Bir fonksiyonun stack çerçevesinde neler bulunabilir?
3. 16 byte çerçeveli özyinelemeli bir fonksiyon 500 elemanlı bir liste için kaç byte stack kullanır?
4. Stack boyama yöntemini anlat.
5. Parçalanma nedir? Bir örnekle açıkla.
6. Sabit boyutlu blok havuzu neden parçalanmaz?

### <a name="c9-cevap-anahtarı"></a>Cevap Anahtarı

1. 128 KB SRAM (`0x2000 0000`) ve 64 KB CCM (`0x1000 0000`). CCM'ye sadece işlemci erişebilir; DMA erişemez.
2. Dönüş adresi (LR), saklanması gereken register'lar, register'lara sığmayan yerel değişkenler ve diziler, hiza dolgusu.
3. 500 × 16 = 8000 byte: 4 KB'lık stack'i taşırır.
4. Stack bölgesi bilinen bir desenle doldurulur, program çalıştırılır, en alttan yukarı taranarak desenin bozulduğu ilk yer bulunur. Bu, o ana kadarki en yüksek kullanımdır.
5. Boş bellek küçük, bitişik olmayan parçalara bölünür: B, D, F serbestken 192 byte boş ama en büyük parça 64 byte; 128 byte'lık istek başarısız.
6. Bütün bloklar aynı boyutta; boşalan her blok, istenen her bloğun yerini tam olarak doldurur.

---

## <a name="c9-912-uygulamalı-lab-ve-kodlama-soruları"></a>9.12 Uygulamalı Lab ve Kodlama Soruları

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

## <a name="c9-913-mülakat-soruları-ve-cevapları"></a>9.13 Mülakat Soruları ve Cevapları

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

<b>İdeal cevap:</b> Bloklar statik bir diziden; boş bloklar, her boş bloğun ilk kelimesinde bir sonrakinin adresini tutan bir listeye bağlı. `alloc` listenin başını alır, `free` bloğu başa ekler: ikisi de sabit süre. Konuşulması gerekenler: blok boyutunun bir işaretçiyi tutacak kadar büyük ve hizalı olması; `free`'de işaretçinin havuza ait olduğunun kontrolü; çift `free`'nin tespiti; kesme ile paylaşılıyorsa kritik bölge. Çözüm [9.10](#c9-910-mini-proje)'da.

<b>Mülakatçı neyi ölçüyor?</b> İşaretçilerle rahat çalışmanı ve kenar durumları (boş havuz, geçersiz `free`) kendiliğinden düşünmeni.

---

<b>S5. Bellek parçalanması nedir?</b>

<b>İdeal cevap:</b> Farklı boyutlarda ayırıp serbest bırakmak, boş belleği küçük, bitişik olmayan parçalara böler; toplam boş bellek yeterli olsa da büyük bir istek karşılanamaz. Sabit boyutlu havuz bunu tamamen ortadan kaldırır; karşılığında küçük nesneye büyük blok vermenin israfını kabul eder.

---

<b>S6. Gömülü sistemde özyineleme kullanır mısın?</b>

<b>İdeal cevap:</b> Genellikle hayır. Her çağrı yeni bir stack çerçevesi açar; derinlik veriye bağlıysa stack ihtiyacı derleme anında sınırlanamaz ve taşma riski oluşur. MISRA C özyinelemeyi yasaklar. Derinliği küçük ve kesin sınırlı bir durumda kabul edilebilir; diğer durumlarda döngüyle yazarım.

---

## <a name="c9-914-kaynakça"></a>9.14 Kaynakça

- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 2.3.1 (gömülü SRAM, CCM).
- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.1.2 (stack'ler), 2.3.7 (kesme girişinde stack çerçevesi).
- GCC belgeleri: [`-fstack-usage`](https://gcc.gnu.org/onlinedocs/gcc/Developer-Options.html), [`-Wstack-usage`](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html).
- MISRA C:2023, Rule 17.2 (özyineleme), Rule 21.3 (dinamik bellek).
- Gerard J. Holzmann, ["The Power of 10: Rules for Developing Safety-Critical Code"](https://spinroot.com/gerard/pdf/P10.pdf), IEEE Computer, 2006.
- Interrupt (Memfault), ["Measuring Stack Usage the Hard Way"](https://interrupt.memfault.com/blog/measuring-stack-usage).
- FreeRTOS belgeleri: [Memory Management](https://www.freertos.org/a00111.html), [Stack Usage and Stack Overflow Checking](https://www.freertos.org/Stacks-and-stack-overflow-checking.html).


<div class="page-break"></div>

# <a name="c10-bölüm-10--önişlemci-makrolar-ve-inline-fonksiyonlar"></a>Bölüm 10 — Önişlemci, Makrolar ve Inline Fonksiyonlar

> <b>Bu bölümde:</b>
> - Önişlemcinin derleyiciden önce ne yaptığını `gcc -E` çıktısında göreceksin.
> - Makro yazmanın üç klasik tuzağını ve çok satırlı makroların neden `do { } while (0)` ile yazıldığını öğreneceksin.
> - `#` ve `##` operatörlerini ve tek bir listeden enum ile tablo üreten X-macro tekniğini öğreneceksin.
> - Koşullu derlemeyi, include guard'ı ve makro yerine ne zaman `static inline` fonksiyon yazılacağını göreceksin.
> - Gömülü yazılımda sık kullanılan GCC özniteliklerini (`weak`, `section`, `aligned`, `used`) tanıyacaksın.
> - Hata kodları ve derleme anında filtrelenen bir log sistemi yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler) — bit makroları, [Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek) — `static`.

---

## <a name="c10-101-önişlemcinin-i̇şi"></a>10.1 Önişlemcinin İşi

[Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup)'de her `.c` dosyasının ayrı derlendiğini gördük. Derlemeden hemen önce bir adım daha vardır: <b>önişlemci</b> (preprocessor) dosyayı bir metin olarak işler. `#include` edilen dosyaları içeri kopyalar, makroları açar, `#if` bloklarından seçilmeyenleri siler. Derleyicinin gördüğü şey bu işlemin sonucudur. Önişlemci C'yi bilmez: Tipleri, değişkenleri tanımaz, sadece metni değiştirir.

Bu çıktıyı `gcc -E` ile görürsün (`-P` satır işaretlerini gizler). [`pre_demo.c`](../code/10_preprocessor/pre_demo.c):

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

- Derleyiciye giden metinde `LED_MASK`, `CPU_HZ` gibi adlar <b>yok</b>; yerlerinde değerleri var.
- `#if DEBUG_BUILD` derleme anında değerlendirilir; seçilmeyen dal derleyiciye hiç ulaşmaz. `-DDEBUG_BUILD=1` komut satırından bir makro tanımlar.
- `board.h`'deki `#error` kart seçilmediğinde derlemeyi anlaşılır bir mesajla durdurur.

`#include "board.h"` (tırnak) önce dosyanın kendi klasöründe, sonra `-I` klasörlerinde arar; `#include <stdint.h>` (köşeli parantez) sadece `-I` ve sistem klasörlerinde. Projenin başlıkları için tırnak, kütüphane başlıkları için köşeli parantez.

---

## <a name="c10-102-nesne-ve-fonksiyon-benzeri-makrolar"></a>10.2 Nesne ve Fonksiyon Benzeri Makrolar

İki tür makro vardır:

```c
#define LED_PIN      12u               /* nesne benzeri: bir değerin adı */
#define SQUARE(x)    ((x) * (x))       /* fonksiyon benzeri: parametreli metin şablonu */
```

Fonksiyon benzeri makro bir fonksiyon <b>değildir</b>: Argümanlar hesaplanıp aktarılmaz, metin olarak yerine konur. Bu basit kural üç tuzak doğurur ([`macro_traps.c`](../code/10_preprocessor/macro_traps.c)):

![macro_traps: SQUARE_BAD(1 + 2) açılımı 1 + 2 * 1 + 2 ve sonucu 5, 10 * DOUBLE_BAD(3) açılımı 10 * 3 + 3 ve sonucu 33; MIN(read_sensor(), 25) read_sensor'ı iki kez çağırıyor; SQUARE(i++) açılımı ((i++) * (i++))](../images/preproc/02_macro_traps.png)

```bash
make macro_traps.i
make macro_traps && ./macro_traps
```

<b>1. Parantez.</b> `#define SQUARE_BAD(x) x * x` için `SQUARE_BAD(1 + 2)`, `1 + 2 * 1 + 2` olur: 5. Kural: <b>her parametre ve bütün gövde parantez içinde</b>: `#define SQUARE(x) ((x) * (x))`.

<b>2. Çift değerlendirme.</b> `MIN(a, b)` makrosu kazanan argümanı <b>iki kez</b> yazar: `((read_sensor()) < (25) ? (read_sensor()) : (25))`. Sensör iki kez okunur; ilk okuma 10, ikincisi 20 döndürdüğü için sonuç 20 olur. Bir register okuması da aynı şekilde iki kez yapılır.

<b>3. Yan etkili argüman.</b> `SQUARE(i++)`, `((i++) * (i++))` olur: aynı değişken iki kez değiştiriliyor; tanımsız davranış.

Son iki sorunun makro içinde genel bir çözümü yoktur: Ya argüman olarak yan etkisiz bir ifade verirsin (`int v = read_sensor(); MIN(v, 25)`), ya da makro yerine bir `static inline` fonksiyon yazarsın ([10.6](#c10-106-static-inline-fonksiyonlar-ve-makrolar)).

Yazım kuralları: Makro adları BÜYÜK HARF; fonksiyon benzeri makroda ad ile `(` arasında boşluk olmaz; makronun sonunda `;` olmaz, çağıran koyar.

---

## <a name="c10-103-çok-satırlı-makrolar-do---while-0"></a>10.3 Çok Satırlı Makrolar: `do { } while (0)`

Bir makro birden fazla deyim içeriyorsa basit bir `{ }` bloğu yetmez ([`dowhile.c`](../code/10_preprocessor/dowhile.c)):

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

Açılımda `if (error) { ... };` oluşur: Bloğun arkasındaki `;` ayrı bir boş deyimdir ve `if`'i bitirir; ardından gelen `else`'in bağlanacağı `if` kalmaz. Çözüm, makroyu sonunda `;` bekleyen <b>tek bir deyime</b> çevirmektir:

```c
#define LED_TOGGLE(pin)                                               \
    do {                                                              \
        s_odr ^= (1u << (pin));                                       \
        printf("PD%u -> %u\n", (pin), (unsigned)((s_odr >> (pin)) & 1u)); \
    } while (0)
```

`do { ... } while (0)` gövdeyi bir kez çalıştırır; derleyici döngüyü tamamen kaldırır. Satır sonlarındaki `\` makronun bir sonraki satırda devam ettiğini söyler.

---

## <a name="c10-104--ve--operatörleri-x-macro"></a>10.4 `#` ve `##` Operatörleri; X-Macro

<b>`#`: metne çevirme.</b> Gövdede `#` ile başlayan bir parametre, argümanın yazıldığı haliyle bir metne dönüşür. Hata mesajlarında ifadenin kendisini yazdırmak için kullanılır:

```c
#define SHOW(expr)   printf("%s = %ld\n", #expr, (long)(expr))

SHOW(1u << 7);        /* "1u << 7 = 128" */
```

<b>`##`: birleştirme.</b> İki parçayı tek bir ad yapar:

```c
#define REG(periph, reg)    periph##_##reg
#define BIT_MSK(name)       (1u << name##_Pos)

REG(GPIOD, ODR)             /* GPIOD_ODR */
BIT_MSK(USART_SR_TXE)       /* (1u << USART_SR_TXE_Pos) */
```

![stringify: BIT_MSK açılımları 128 ve 160, REG(GPIOD, ODR), STR_(FW_MAJOR) "FW_MAJOR" ve STR(FW_MAJOR) "2", FW_VERSION "2.7", __FILE__, __LINE__ ve __func__](../images/preproc/05_stringify.png)

```bash
make stringify && ./stringify
```

### <a name="c10-x-macro-tek-liste-birden-fazla-çıktı"></a>X-macro: tek liste, birden fazla çıktı

Gömülü projelerde sık görülen bir sorun: Bir `enum` (hata kodları, komutlar) ve ona paralel bir tablo (adlar, açıklamalar) ayrı ayrı tutulur. Biri güncellenip diğeri unutulunca tablo kayar: 5 numaralı hata 6 numaranın açıklamasıyla yazdırılır. <b>X-macro</b> bütün bilgiyi tek bir listede tutar ve her çıktıyı o listeden üretir:

```c
/*       ad              kod  açıklama */
#define ERROR_LIST(X)                                  \
    X(ERR_OK,             0,  "başarılı")              \
    X(ERR_TIMEOUT,        1,  "zaman aşımı")           \
    X(ERR_BUSY,           2,  "meşgul")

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

`ERROR_LIST` parametre olarak bir makro alır (`X`) ve her satır için onu çağırır. `X_ENUM` verirsen enum satırları, `X_TEXT` verirsen tablo satırları üretilir. Yeni bir hata eklemek listeye bir satır eklemektir; enum ve tablo birlikte güncellenir. Mini projede bu tekniği kullanacağız.

---

## <a name="c10-105-koşullu-derleme"></a>10.5 Koşullu Derleme

| Yönerge | Ne yapar? |
|---|---|
| `#if İFADE` | İfade sıfırdan farklıysa bloğu tut; tanımsız bir ad 0 sayılır |
| `#ifdef AD` / `#ifndef AD` | Makro tanımlı mı / değil mi |
| `#elif`, `#else`, `#endif` | Dallar |
| `#error "mesaj"` | Derlemeyi mesajla durdur |

`#if` derleme anında, `if` çalışma anında karar verir. `#if` ile çıkarılan kod derleyiciye hiç ulaşmaz; yazım hatası bile içerse fark edilmez. Bu yüzden mümkün olan yerlerde sabit koşullu normal bir `if` tercih edilir: Derleyici ölü dalı yine siler ama önce derleyip denetler.

Tipik kullanımlar: debug/release ayrımı (`-DDEBUG_BUILD=1`), kart veya MCU seçimi ([`board.h`](../code/10_preprocessor/board.h)) ve derleyicinin hazır makrolarına göre karar vermek. ARM derleyicisi hedefini anlatan makroları kendiliğinden tanımlar; örneğin FPU açıksa `__ARM_FP` tanımlıdır (`make arm_macros` ile hepsini görebilirsin).

### <a name="c10-include-guard"></a>Include guard

Bir başlık aynı `.c` dosyasına iki kez eklenirse içindeki tanımlar iki kez görünür ve derleme hatası verir. Her başlık bir <b>include guard</b> ile korunur:

```c
#ifndef BOARD_H
#define BOARD_H
/* ... başlığın içeriği ... */
#endif /* BOARD_H */
```

İlk eklemede `BOARD_H` tanımsızdır, içerik işlenir ve `BOARD_H` tanımlanır; ikinci eklemede blok atlanır. `#pragma once` aynı işi tek satırla yapar ama standart değildir.

---

## <a name="c10-106-static-inline-fonksiyonlar-ve-makrolar"></a>10.6 `static inline` Fonksiyonlar ve Makrolar

`inline`, derleyiciye "bu fonksiyonu çağırmak yerine gövdesini çağrı yerine koyabilirsin" diye bir öneridir. Makrodan farkı metin değiştirme olmamasıdır: Argümanlar bir kez hesaplanır, tipleri denetlenir; [10.2](#c10-102-nesne-ve-fonksiyon-benzeri-makrolar)'deki tuzakların hiçbiri yoktur. Peki bedeli? [`inline_vs_macro.c`](../code/10_preprocessor/inline_vs_macro.c):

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

İki fonksiyon <b>komutu komutuna aynı</b>: inline fonksiyonun çalışma anında hiçbir bedeli yok. Kazanç tip denetiminde: `min_u32`'ye işaretli bir değer vermek uyarı veriyor; makro aynı hatayı sessizce yutuyor.

Neden `static`? Başlıkta tanımlanan bir fonksiyon her `.c` dosyasına kopyalanır; `static` her kopyanın o dosyaya özel kalmasını sağlar, linker'da "multiple definition" hatası olmaz.

| | Makro | `static inline` fonksiyon |
|---|---|---|
| Argümanlar | Metin olarak, belki birden fazla kez | Bir kez hesaplanır |
| Tip denetimi | Yok | Var |
| Derleme anı sabiti (dizi boyutu, `#if`) | Evet | Hayır |
| `#`, `##`, çağıranın `__FILE__`/`__LINE__`'ı | Evet | Hayır |

Kural: <b>Yapabildiğin her şey için `static inline` fonksiyon</b>; sabitler, koşullu derleme, `#`/`##` ve çağıranın dosya/satır bilgisi gerektiğinde makro.

---

## <a name="c10-107-derleme-anı-ve-çalışma-anı-kontrolleri"></a>10.7 Derleme Anı ve Çalışma Anı Kontrolleri

<b>`_Static_assert`</b> ([Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)'de register ofsetlerini doğruladığımız) koşul yanlışsa derlemeyi durdurur; kod üretmez:

```c
_Static_assert(sizeof(struct pkt_header) == 3, "başlık 3 byte olmalı");
```

<b>`assert`</b> ise çalışma anında kontrol eder ve koşul yanlışsa dosya adını ve satırı bildirir. Bunu iki hazır makro mümkün kılar: `__FILE__` (dosya adı) ve `__LINE__` (satır numarası). Bunlar makronun <b>kullanıldığı</b> yerin bilgisini verir; bu yüzden `assert` ve log fonksiyonları makro olarak yazılır. Bare-metal'de standart `assert`'in yazacağı bir ekran yoktur; gömülü projeler kendi `ASSERT`'lerini yazar:

```c
void assert_failed(const char *file, int line);          /* bilgiyi kaydet, LED yak, dur */

#define ASSERT(cond)                                     \
    do {                                                 \
        if (!(cond)) {                                   \
            assert_failed(__FILE__, __LINE__);           \
        }                                                \
    } while (0)
```

---

## <a name="c10-108-gcc-öznitelikleri"></a>10.8 GCC Öznitelikleri

Öznitelikler (attribute), derleyiciye C'nin ifade edemediği bilgiyi verir ([`attrs.c`](../code/10_preprocessor/attrs.c)):

```c
__attribute__((weak))                void board_init_hook(void) { }
__attribute__((section(".ramfunc"))) uint32_t fast_crc_step(uint32_t crc, uint8_t b);
__attribute__((aligned(32)))         uint8_t dma_buffer[64];
__attribute__((used)) static const char fw_version[] = "FW 2.7";
```

![make attrs: nm'de board_init_hook W (weak), dma_buffer .bss'te ve bölümü 32 byte hizalı, fast_crc_step .ramfunc bölümünde, fw_version kullanılmadığı halde mevcut, get_msp'nin gövdesi sadece mrs ve bx lr](../images/preproc/08_attrs.png)

```bash
make attrs
```

| Öznitelik | Ne yapar? | Nerede kullanılır? |
|---|---|---|
| `weak` | Başka yerde aynı adla bir tanım varsa o kullanılır (`nm`'de `W`) | Startup'taki kesme işleyicileri ([2.7](#c2-27-startupc-resetten-maine)) |
| `section(".ad")` | Nesneyi adı verilen section'a koyar | Vektör tablosu, RAM'de çalışacak kod |
| `aligned(N)` | En az N byte hizalama | DMA tamponları |
| `packed` | Dolguyu kaldırır | Kablodaki düzen ([Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama)) |
| `used` | Hiçbir yerden kullanılmasa da silme | Vektör tablosu, sürüm bilgisi |
| `naked` | Fonksiyon giriş/çıkış kodu üretme | Tamamen assembly olan fonksiyonlar ([Bölüm 11](#c11-bölüm-11--arm-cortex-m4-mimarisi)) |

Çıktıdan: `board_init_hook` `W` (weak); `dma_buffer` 32 byte hizalı; `fast_crc_step` `.text`'te değil kendi `.ramfunc` section'ında; `fw_version` hiç kullanılmadığı halde duruyor (`used` olmasaydı silinirdi).

Öznitelikler GCC'ye (ve Clang'a) özgüdür; başka derleyiciler farklı yazımlar kullanır. Taşınabilir kod için CMSIS'teki gibi makrolarla (`__WEAK`, `__PACKED`, `__ALIGNED(x)`) sarmalanırlar.

---

## <a name="c10-109-özet"></a>10.9 Özet

- Önişlemci derlemeden önce çalışan bir metin değiştiricidir. Çıktısını `gcc -E -P` ile gör.
- Fonksiyon benzeri makrolarda her parametre ve bütün gövde parantez içinde olmalı. Makro argümanları birden fazla kez değerlendirilebilir; yan etkili argüman verme.
- Çok satırlı makrolar `do { ... } while (0)` ile tek bir deyime çevrilir.
- `#` argümanı metne, `##` iki parçayı tek ada çevirir. X-macro tek bir listeden enum ve tablo üretir.
- `#if` derleme anında karar verir. Her başlık include guard ile korunur.
- `static inline` fonksiyonlar makrolarla aynı kodu üretir, tip denetimi ve tek değerlendirme sağlar. Makroyu sabitler, `#if`, `#`/`##` ve `__FILE__`/`__LINE__` için kullan.
- `_Static_assert` derleme anında, `ASSERT` çalışma anında doğrular. `weak`, `section`, `aligned`, `used` linker ve donanımla konuşmanın yoludur.

| Akılda kalsın | |
|---|---|
| Önişlemci çıktısı | `gcc -E -P dosya.c` |
| Güvenli makro | `#define SQ(x) ((x) * (x))` |
| Çok satırlı makro | `do { ... } while (0)` |
| Tek listeden çok çıktı | X-macro: `#define LIST(X) X(a, 1) X(b, 2)` |

---

## <a name="c10-1010-mini-proje"></a>10.10 Mini Proje

### <a name="c10-gereksinim"></a>Gereksinim

Bir sürücü projesi için hata kodu ve log altyapısı kur:

- Hata kodları tek bir listede tanımlansın; enum, ad tablosu (`"ERR_TIMEOUT"`) ve açıklama tablosu bu listeden üretilsin.
- Hata dönen bir çağrıyı tek satırda kontrol eden, hata durumunda ifadenin metniyle loglayıp aynı hatayla dönen bir `TRY(expr)` makrosu olsun.
- Log makroları (`LOG_ERR`, `LOG_WRN`, `LOG_INF`, `LOG_DBG`) dosya adını ve satırı otomatik eklesin.
- Log seviyesi derleme anında seçilsin; kapalı seviyelerin kodu ve metinleri programa hiç girmesin.

Dosyalar: [`code/10_preprocessor/errlog/`](../code/10_preprocessor/errlog/).

### <a name="c10-hata-kodları"></a>Hata kodları

[`errors.h`](../code/10_preprocessor/errlog/errors.h)'deki `ERROR_LIST` [10.4](#c10-104--ve--operatörleri-x-macro)'teki gibi. [`errors.c`](../code/10_preprocessor/errlog/errors.c) aynı listeden ad tablosunu da üretiyor:

```c
static const char *const s_names[ERR_COUNT] = {
#define X_NAME(name, code, text) [name] = #name,       /* # : ERR_TIMEOUT -> "ERR_TIMEOUT" */
    ERROR_LIST(X_NAME)
#undef X_NAME
};
```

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

Bu bir fonksiyon olarak yazılamaz: Çağıranın fonksiyonundan `return` etmesi ve ifadenin <b>metnini</b> (`#expr`) kullanması gerekiyor. Kullanımı ([`sensor.c`](../code/10_preprocessor/errlog/sensor.c)):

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

#define LOG_FILE  __FILE__              /* dosya adı (log.h'de GCC 12+ için __FILE_NAME__) */

void log_write(int level, const char *file, int line, const char *fmt, ...);

#define LOG_AT(level, ...)                                            \
    do {                                                              \
        if ((level) <= LOG_LEVEL) {                                   \
            log_write((level), LOG_FILE, __LINE__, __VA_ARGS__);      \
        }                                                             \
    } while (0)

#define LOG_ERR(...)  LOG_AT(LOG_LEVEL_ERR, __VA_ARGS__)
#define LOG_DBG(...)  LOG_AT(LOG_LEVEL_DBG, __VA_ARGS__)
```

- `...` ve `__VA_ARGS__`: değişken sayıda argümanı olduğu gibi `log_write`'a geçirir.
- `if ((level) <= LOG_LEVEL)`: İki taraf da sabit olduğu için derleyici kapalı dalı tamamen siler.

`log_write` platforma özgüdür: [`log_host.c`](../code/10_preprocessor/errlog/log_host.c) ekrana yazar; Bölüm 22'de kart sürümü UART'a yazacak.

### <a name="c10-çalıştırma"></a>Çalıştırma

![errlog: hata tablosu ERROR_LIST'ten; normal açılışta [I] sensör hazır; okuma zaman aşımında [E] sensor.c:40 bus_read(0x0F, &id) -> zaman aşımı (ERR_TIMEOUT); yazma CRC hatası; debug sürümünde [D] satırları da görünüyor](../images/preproc/09_errlog.png)

```bash
cd ~/Embedded_System/code/10_preprocessor/errlog
make && ./errlog
make debug && ./errlog_debug
```

Hata mesajında hangi dosyanın hangi satırında, <b>hangi çağrının</b> (`bus_read(0x0F, &id)`), hangi hatayla başarısız olduğu yazıyor. Bu bilgilerin hepsi önişlemciden geliyor.

### <a name="c10-kapalı-loglar-gerçekten-yok-mu"></a>Kapalı loglar gerçekten yok mu?

![make arm_sizes: sensor_dbg.o 387 byte, sensor_inf.o 263 byte, sensor_err.o 210 byte](../images/preproc/10_errlog_sizes.png)

```bash
make arm_sizes
```

Aynı `sensor.c` Cortex-M4 için üç log seviyesiyle derlendi: Debug loglarını kapatmak 124 byte, uyarı ve bilgi loglarını da kapatmak 53 byte daha kazandırdı. Kod ve metinler birlikte gitti. Sahadaki üründe sadece hata logları, geliştirme sırasında hepsi: tek bir `-DLOG_LEVEL=` farkıyla.

---

## <a name="c10-1011-teorik-değerlendirme-soruları"></a>10.11 Teorik Değerlendirme Soruları

1. Önişlemci ne zaman çalışır? Çıktısını nasıl görürsün?
2. `#define SQUARE(x) x * x` için `SQUARE(a + 1)` neye açılır?
3. Makro argümanlarının birden fazla kez değerlendirilmesi neden tehlikelidir? Bir gömülü örnek ver.
4. Çok satırlı bir makro neden `{ }` yerine `do { } while (0)` ile yazılır?
5. X-macro tekniği hangi sorunu çözer?
6. `static inline` fonksiyonun makroya göre avantajları nelerdir? Hangi durumlarda makro gerekir?

### <a name="c10-cevap-anahtarı"></a>Cevap Anahtarı

1. Derlemeden önce: include, makro açma ve koşullu derleme. `gcc -E` (satır işaretleri olmadan `-E -P`).
2. `a + 1 * a + 1` (= 2a + 1). Doğrusu `((x) * (x))`.
3. Yan etkiler tekrarlanır: bir donanım register'ını veya sensörü iki kez okumak, `i++`'yı iki kez yapmak.
4. `{ }` makrodan sonra gelen `;` ile iki deyim olur; `if (c) MACRO(); else ...` yapısında `else` bağlanamaz. `do { } while (0)` sonunda `;` bekleyen tek bir deyimdir.
5. Paralel tutulan enum ve tabloların birbirinden kaymasını: Bütün bilgi tek listede, her çıktı ondan üretilir.
6. Argümanlar bir kez hesaplanır, tip denetimi yapılır, hata ayıklanabilir; makine kodu aynıdır. Makro gerekir: derleme anı sabitleri, `#if`, `#`/`##`, çağıranın `__FILE__`/`__LINE__`'ı, çağıranın fonksiyonundan `return` (`TRY`).

---

## <a name="c10-1012-uygulamalı-lab-ve-kodlama-soruları"></a>10.12 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/10_preprocessor/lab/`](../code/10_preprocessor/lab/). Hepsi bilgisayarda derlenip çalışır.

<b>Lab 10.1 — `MIN` makrosu.</b> Mülakat klasiği: "`MIN(a, b)` makrosu yaz ve sorunlarını söyle." Sonra argümanları bir kez değerlendiren bir çözüm yaz.

<b>Çözüm</b> ([`min_safe.c`](../code/10_preprocessor/lab/min_safe.c)): `#define MIN(a, b) ((a) < (b) ? (a) : (b))`. Sorunları: Argümanlar iki kez değerlendirilir, tip denetimi yok. Tek değerlendirmeli çözüm bir `static inline` fonksiyondur:

```c
static inline int min_int(int a, int b)
{
    return (a < b) ? a : b;
}
```

![min_safe: MIN_NAIVE sonucu 20 ve next_sample 2 kez çağrıldı; MIN_SAFE ve min_int sonucu 10, 1 kez çağrıldı](../images/preproc/11_lab_min.png)

(`min_safe.c`'de GCC eklentileriyle yazılmış, makro olup argümanı bir kez değerlendiren `MIN_SAFE` sürümü de var.)

<b>Lab 10.2 — Bir yıldaki saniye.</b> Bir yıldaki saniye sayısını veren bir makro yaz (artık yılı yok say). Sonra milisaniyeyi yaz.

![seconds: GCC 1000 * 60 * 60 * 24 * 365 için integer overflow in expression of type int results in 1471228928 uyarısı veriyor; MS_PER_YEAR_BAD 1471228928, doğru değer 31536000000](../images/preproc/12_lab_seconds.png)

```bash
make seconds && ./seconds
```

<b>Çözüm</b> ([`seconds.c`](../code/10_preprocessor/lab/seconds.c)): `#define SECONDS_PER_YEAR (60UL * 60UL * 24UL * 365UL)`. Sonda `;` yok; çarpım açık bırakılmış (derleyici hesaplar); `UL`: 16 bitlik `int`'li bir işlemcide çarpım taşardı. Milisaniye 32 bite de sığmaz: `1000 * 60 * 60 * 24 * 365` taşar (GCC uyarıyor). Doğrusu `(1000ULL * 60 * 60 * 24 * 365)`: İlk sabit 64 bit olunca bütün çarpım 64 bitte yapılır.

<b>Lab 10.3 — Makro hata avı.</b> Her makroda bir hata var; bul ve düzelt.

```c
#define BIT(n)           1 << n
#define IS_SET(r, n)     r & BIT(n) != 0
#define CLEAR(r, mask)   r &= ~mask;
#define LED_ON()         GPIOD->BSRR = (1u << 12)  GPIOD->BSRR = (1u << 13)
```

<b>Çözüm:</b>

1. `BIT(n)`: parantez yok ve `1` işaretli. `BIT(3) * 2` → `1 << 3 * 2` = 64. → `#define BIT(n) (1u << (n))`.
2. `IS_SET`: `!=`, `&`'den önce bağlanır. → `#define IS_SET(r, n) (((r) & BIT(n)) != 0u)`.
3. `CLEAR`: sonda `;` ve `~mask` parantezsiz (`CLEAR(r, A | B)` → `~A | B`). → `#define CLEAR(r, mask) ((r) &= ~(mask))`.
4. `LED_ON`: iki ifade arasında `;` yok (derlenmez). → `#define LED_ON() (GPIOD->BSRR = (1u << 12) | (1u << 13))`: tek yazmada iki bit.

---

## <a name="c10-1013-mülakat-soruları-ve-cevapları"></a>10.13 Mülakat Soruları ve Cevapları

<b>S1. İki sayının küçüğünü veren bir `MIN` makrosu yaz. Kullanırken nelere dikkat edersin?</b>

<b>İdeal cevap:</b> `#define MIN(a, b) ((a) < (b) ? (a) : (b))`: Her argüman ve bütün ifade parantez içinde. Dikkat: Argümanlar iki kez değerlendirilebilir; `MIN(x++, y)` veya `MIN(read_reg(), 10)` yan etkiyi tekrarlar. Tip denetimi yoktur; `MIN(-1, 1u)` işaretli/işaretsiz dönüşüm yüzünden `1u` döndürür. Çözüm: yan etkisiz argümanlar veya tipli bir `static inline` fonksiyon.

<b>Mülakatçı neyi ölçüyor?</b> Makronun metin değiştirme olduğunu ve sonuçlarını bilmeni. Sadece makroyu yazmak yarım cevaptır.

---

<b>S2. Makro mu inline fonksiyon mu?</b>

<b>İdeal cevap:</b> Varsayılan olarak `static inline` fonksiyon: aynı makine kodunu üretir, argümanları bir kez hesaplar, tip denetimi yapar, hata ayıklanabilir. Makroyu sadece fonksiyonun yapamadığı işler için kullanırım: derleme anı sabitleri, koşullu derleme, `#`/`##`, çağıranın `__FILE__`/`__LINE__`'ı (log, assert), çağıranın fonksiyonundan `return`.

---

<b>S3. Bir yıldaki saniye sayısını veren bir önişlemci sabiti tanımla.</b>

<b>İdeal cevap:</b> `#define SECONDS_PER_YEAR (60UL * 60UL * 24UL * 365UL)`. Sonda `;` yok; çarpım açık; `UL`: 16 bitlik `int`'li bir sistemde 31 536 000 `int`'e sığmaz. Milisaniye için 32 bit de yetmez; `ULL` gerekir.

<b>Mülakatçı neyi ölçüyor?</b> Sözdizimi, taşma farkındalığı ve tip bilgisi.

---

<b>S4. Çok satırlı bir makroyu neden `do { ... } while (0)` içine alırız?</b>

<b>İdeal cevap:</b> Makroyu, sonuna `;` konan tek bir deyim gibi davranır hale getirmek için. Düz `{ }` ile yazılırsa `if (c) MACRO(); else ...` yapısında `else` bağlanamaz. Parantezsiz yazılırsa `if (c) MACRO();` sadece ilk deyimi koşula bağlar. `do-while(0)` döngüsünü derleyici tamamen kaldırır.

---

<b>S5. X-macro nedir?</b>

<b>İdeal cevap:</b> Bir veri listesini, parametre olarak makro alan tek bir makroda tutup, farklı makrolar vererek listeden farklı kodlar üretme tekniğidir. Örnek: `#define ERRORS(X) X(OK, "tamam") X(TIMEOUT, "zaman aşımı")`; bir makroyla enum, başka bir makroyla metin tablosu üretilir. Enum ile tablo birbirinden kayamaz, yeni öğe tek satırla eklenir.

---

<b>S6. `weak` sembol nedir? Startup kodunda neden kullanılır?</b>

<b>İdeal cevap:</b> Aynı adla güçlü bir tanım varsa linker'ın onu tercih ettiği bir tanımdır. Startup kodunda kesme işleyicileri `weak` ve `Default_Handler`'ın takma adı olarak tanımlanır: Uygulama `void USART2_IRQHandler(void)` yazınca vektör tablosu onu gösterir; yazmazsa `Default_Handler`'ı. Tuzak: İşleyici adını yanlış yazarsan (`USART2_IRQHandle`) hata almazsın; kesme geldiğinde program `Default_Handler`'da takılır.

---

## <a name="c10-1014-kaynakça"></a>10.14 Kaynakça

- GCC belgeleri: [The C Preprocessor](https://gcc.gnu.org/onlinedocs/cpp/) ("Macro Pitfalls", "Stringizing", "Concatenation"), [Common Function Attributes](https://gcc.gnu.org/onlinedocs/gcc/Common-Function-Attributes.html).
- ISO/IEC 9899:2011 (C11), taslak N1570. §6.10 (önişlemci yönergeleri), §6.10.3 (`#`, `##`, `__VA_ARGS__`).
- Brian W. Kernighan, Dennis M. Ritchie, <i>The C Programming Language</i>, 2. baskı, Bölüm 4.11 ("The C Preprocessor").
- Nigel Jones, ["A 'C' Test: The 0x10 Best Questions for Would-be Embedded Programmers"](https://rmbconsulting.us/publications/a-c-test-the-0x10-best-questions-for-would-be-embedded-programmers/) (soru 1: `SECONDS_PER_YEAR`, soru 2: `MIN`).
- Randy Meyers, "The New C: X Macros", C/C++ Users Journal, Mayıs 2001.
- Michael Barr, <i>Embedded C Coding Standard (BARR-C:2018)</i>, Bölüm 6.3 (makrolar).


<div class="page-break"></div>

<div class="part-title">Kısım III<br>Mimari, Derleme ve Açılış</div>

<div class="page-break"></div>

# <a name="c11-bölüm-11--arm-cortex-m4-mimarisi"></a>Bölüm 11 — ARM Cortex-M4 Mimarisi

> <b>Bu bölümde:</b>
> - Cortex-M4 çekirdeğinin parçalarını PM0214'deki blok şemasından okuyacaksın.
> - İşlemcinin 16 register'ını (R0–R15) ve en çok kullanılan özel register'ları (xPSR, PRIMASK, CONTROL) öğreneceksin.
> - İki stack işaretçisini (MSP, PSP) ve Thread/Handler modlarını tanıyacaksın.
> - Bir kesme geldiğinde donanımın stack'e ne yazdığını ve LR'deki EXC_RETURN değerinin ne anlama geldiğini çözeceksin.
> - Thumb-2 komutlarını okumayı ve fonksiyonların argümanlarını hangi register'larda aldığını (AAPCS) öğreneceksin.
> - FPU'yu açmayı öğrenecek, mini projede C'den çağrılan bir assembly fonksiyonu yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup) — vektör tablosu ve reset, [Bölüm 9](#c9-bölüm-9--bellek-yönetimi-stack-heap-ve-statik-bellek) — stack.

---

## <a name="c11-111-cortex-m4ün-blok-şeması"></a>11.1 Cortex-M4'ün Blok Şeması

STM32F407 iki katmandan oluşur: Arm'ın tasarladığı <b>Cortex-M4 işlemcisi</b> ve ST'nin onun etrafına koyduğu çevre birimleri (GPIO, UART, zamanlayıcılar...). İşlemcinin kendisini PM0214, çevre birimlerini RM0090 anlatır. İşlemcinin içi:

![PM0214 Figure 1: STM32 Cortex-M4 gerçeklemesi; NVIC, FPU ve işlemci çekirdeği, bellek koruma birimi ve bus matrisi işaretli](../images/cortex/pm_block.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 1.3, Figure 1 "STM32 Cortex-M4 implementation", s. 13</sub>

- ① <b>NVIC</b>: Kesmeleri önceliklendirip işlemciye iletir. Çekirdeğin bir parçası olduğu için kesme gecikmesi kısadır (12 çevrim). [Bölüm 16](#c16-bölüm-16--i̇stisnalar-kesmeler-ve-nvic)'da.
- ② <b>İşlemci çekirdeği ve FPU</b>: Komutları çalıştıran kısım; FPU `float` işlemlerini donanımda yapar ([11.9](#c11-119-fpuyu-açmak)).
- ③ <b>MPU</b>: Belleği bölgelere ayırıp erişim hakkı verir (Bölüm 29).
- ④ <b>Bus matrisi</b>: İşlemci Flash'tan komut çekerken aynı anda RAM'den veri okuyabilir ([Bölüm 12](#c12-bölüm-12--derleme-süreci-ve-bellek-haritası)).

Debug birimleri, [Bölüm 1](#c1-bölüm-1--gömülü-sistemlere-giriş-ve-geliştirme-ortamı)'de kullandığın SWD bağlantısının arkasındaki donanımdır; GDB'nin breakpoint'leri bunları kullanır.

---

## <a name="c11-112-çekirdek-registerları"></a>11.2 Çekirdek Register'ları

İşlemcinin hesap yaparken kullandığı 16 adet 32 bitlik register vardır. Her C satırı sonunda bunlarla yapılan işlemlere dönüşür:

![PM0214 Table 2 ve Figure 2: Thread ve Handler modları; R0-R12 genel amaçlı register'lar, SP (R13) ve onun iki kopyası PSP ve MSP, LR (R14), PC (R15) ve özel register'lar](../images/cortex/pm_core_regs_full.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.1.2–2.1.3, Table 2 ve Figure 2 "Processor core registers", s. 18</sub>

| Register | Görevi |
|---|---|
| <b>R0–R12</b> | Genel amaçlı: hesaplar, adresler, argümanlar |
| <b>SP (R13)</b> | Stack işaretçisi. Fiziksel olarak iki tanedir: MSP ve PSP ([11.4](#c11-114-msp-ve-psp)) |
| <b>LR (R14)</b> | Link register: Bir fonksiyon `BL` ile çağrılınca dönüş adresi buraya yazılır; fonksiyon `BX LR` ile döner |
| <b>PC (R15)</b> | Program sayacı: çalışan komutun adresi |
| Özel register'lar | xPSR, PRIMASK, FAULTMASK, BASEPRI, CONTROL ([11.3](#c11-113-özel-registerlar)) |

Reset anında SP ve PC'nin nereden yüklendiğini [2.7](#c2-27-startupc-resetten-maine)'de gördük: SP vektör tablosunun ilk kelimesinden, PC ikinci kelimesinden (Reset_Handler). LR ise `0xFFFF FFFF` olur: `Reset_Handler`'dan geri dönülmeye çalışılırsa geçersiz bir adrese atlanır ve fault oluşur; startup'taki sonsuz döngü bu yüzden var.

---

## <a name="c11-113-özel-registerlar"></a>11.3 Özel Register'lar

<b>xPSR (program durum register'ı).</b> Üç parçadan oluşur:

- <b>APSR</b>: Son işlemin sonucunu anlatan bayraklar: N (negatif), Z (sıfır), C (elde), V (işaretli taşma). Koşullu dallanmalar (`beq`, `bne`) bu bayraklara bakar.
- <b>IPSR</b>: Şu an çalışan istisnanın numarası. 0 ise normal kod çalışıyordur; 15 SysTick, 16 ve üstü çevre birimi kesmeleri. Bir kodun kesme içinde çalışıp çalışmadığını anlamanın yolu IPSR'a bakmaktır.
- <b>EPSR</b>: T biti; işlemcinin Thumb durumunda olduğunu gösterir, Cortex-M'de hep 1'dir.

<b>PRIMASK.</b> 1 yapılınca NMI ve HardFault dışında bütün kesmeler engellenir. Kısa bir kod parçası kesilmeden çalışsın diye (kritik bölge, [Bölüm 16](#c16-bölüm-16--i̇stisnalar-kesmeler-ve-nvic)) kullanılır: `cpsid i` kesmeleri kapatır, `cpsie i` açar. Daha seçici iki kardeşi vardır: FAULTMASK ve BASEPRI (belli bir öncelikten düşük kesmeleri kapatır).

<b>CONTROL.</b> İki biti önemlidir: <b>SPSEL</b> (normal kod MSP mi PSP mi kullansın) ve <b>nPRIV</b> (normal kod yetkili mi yetkisiz mi). İkisinin anlamı aşağıda.

### <a name="c11-cden-özel-registerlara-erişmek"></a>C'den özel register'lara erişmek

Özel register'ların bellek adresi yoktur; işaretçiyle erişilemezler. Sadece `MRS` (oku) ve `MSR` (yaz) komutlarıyla okunup yazılırlar. C'de bunun yolu küçük bir inline assembly satırıdır. [`core_regs.h`](../code/11_cortex_m4/core_regs.h) Arm'ın CMSIS kütüphanesindeki adlarla aynı fonksiyonları tanımlıyor:

```c
static inline __attribute__((always_inline)) uint32_t __get_PRIMASK(void)
{
    uint32_t v;
    __asm__ volatile("mrs %0, primask" : "=r"(v));   /* v = PRIMASK */
    return v;
}
```

`"=r"(v)` "sonucu bir register'a yaz, sonra `v`'ye koy" demektir. Gerçek projelerde bu fonksiyonları kendin yazmazsın; CMSIS'teki `cmsis_gcc.h` dosyasında hazır bulunur. Derleyicinin ürettiği kod:

![special_regs.lst: read_control tek mrs r0, CONTROL komutu; use_psp mrs, orr ve msr ardından isb; counter_add_atomic PRIMASK'ı saklıyor, cpsid i ile kesmeleri kapatıyor ve eski değeri geri yüklüyor; mask_low_priority BASEPRI'ye 0x50 yazıyor](../images/cortex/01_special_regs.png)

```bash
cd ~/Embedded_System/code/11_cortex_m4
make special_regs.lst
```

Her erişim tek bir komut. `counter_add_atomic` bir kritik bölge örneğidir: PRIMASK'ın eski değerini saklıyor, `cpsid i` ile kesmeleri kapatıyor, sayacı artırıyor, eski değeri geri yüklüyor ([Lab 11.3](#c11-1114-uygulamalı-lab-ve-kodlama-soruları)).

---

## <a name="c11-114-msp-ve-psp"></a>11.4 MSP ve PSP

Cortex-M'de iki stack işaretçisi vardır:

- <b>MSP</b> (Main Stack Pointer): Reset'ten sonra kullanılan, vektör tablosunun ilk kelimesinden yüklenen stack işaretçisi. Kesme işleyicileri <b>her zaman</b> MSP kullanır.
- <b>PSP</b> (Process Stack Pointer): CONTROL.SPSEL = 1 yapılırsa normal kod onu kullanır.

Bu kitabın şimdiye kadarki bütün programları sadece MSP kullanıyor ve bu yeterli. PSP'nin asıl amacı <b>işletim sistemleridir</b> (RTOS): Her görevin kendi stack'i olur ve görevler arası geçiş PSP'yi diğer görevin stack'ine çevirmektir. Kesmeler tek, ortak MSP'yi kullanmaya devam eder. Bunu Bölüm 31'de kendi küçük zamanlayıcımızı yazarken kullanacağız.

---

## <a name="c11-115-çalışma-modları"></a>11.5 Çalışma Modları

| | Thread modu | Handler modu |
|---|---|---|
| Ne çalışır? | Normal kod (`main` ve çağırdıkları) | Kesme ve istisna işleyicileri |
| Nasıl girilir? | Reset; kesmeden dönüş | Bir kesme veya istisna |
| Stack | MSP veya PSP | Her zaman MSP |
| IPSR | 0 | İstisna numarası |

Thread modu ayrıca <b>yetkili</b> veya <b>yetkisiz</b> çalışabilir (CONTROL.nPRIV). Yetkisiz kod kesmeleri kapatamaz, NVIC ve SysTick gibi çekirdek register'larına dokunamaz. Böylece bir işletim sistemi, uygulama kodunun sistemi bozmasını engeller. Bare-metal programlarımız hep yetkili çalışır; bu ayrımı da Bölüm 31'de kullanacağız.

---

## <a name="c11-116-kesme-girişinde-stack-çerçevesi-ve-exc_return"></a>11.6 Kesme Girişinde Stack Çerçevesi ve EXC_RETURN

Bir kesme geldiğinde donanım, yazılımın hiçbir şey yapmasına gerek kalmadan şunları yapar:

1. O an kullanılan stack'e 8 kelimelik bir <b>çerçeve</b> yazar: R0–R3, R12, LR, PC, xPSR.
2. Aynı anda vektör tablosundan işleyicinin adresini okur.
3. Handler moduna geçer, IPSR'a kesmenin numarasını yazar.
4. <b>LR'ye özel bir değer (EXC_RETURN) yazar</b> ve işleyiciye atlar.

![PM0214 Figure 12: FPU'lu ve FPU'suz istisna stack çerçevesi](../images/memory/pm_stack_frame.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.3.7, Figure 12 "Cortex-M4 stack frame layout", s. 43</sub>

① FPU kullanılmadığında yazılan 8 kelimelik çerçeve. ② Kesilen kod FPU kullanıyorsa yazılan uzun çerçeve (kayan nokta register'ları da eklenir).

Çerçevedeki register'lar tam olarak bir C fonksiyonunun bozmasına izin verilen register'lardır ([11.8](#c11-118-aapcs-çağrı-kuralı)). Diğerlerini (R4–R11) derleyici zaten kendisi saklar. Sonuç: <b>Kesme işleyicileri sıradan C fonksiyonlarıdır</b>; özel bir işarete gerek yoktur.

### <a name="c11-exc_return"></a>EXC_RETURN

İşleyici normal bir fonksiyon gibi `bx lr` ile döner. Ama LR'de bir dönüş adresi değil, `0xFFFF FFxx` biçiminde özel bir değer vardır:

![PM0214 2.3.7 ve Table 18: EXC_RETURN değerlerinin bit 31:5'i 1'dir; 0xFFFFFFF9 MSP ile Thread'e, 0xFFFFFFFD PSP ile Thread'e dönüş; 0xFFFFFFE1, E9, ED FPU çerçeveli dönüşler](../images/cortex/pm_exc_return.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.3.7 "Exception return", Table 18, s. 44</sub>

İşlemci PC'ye böyle bir değer yüklendiğini görünce bunun bir kesme dönüşü olduğunu anlar, çerçeveyi geri yükler ve kesilen koda döner. En sık göreceğin değerler:

| EXC_RETURN | Anlamı |
|---|---|
| ① `0xFFFF FFF9` | Normal koda dön, çerçeve MSP'de. Bare-metal programlarda gördüğün değer |
| ② `0xFFFF FFFD` | Normal koda dön, çerçeve PSP'de. RTOS görevleri |
| ③ `0xFFFF FFE9` / `FFED` | Aynısı, ama çerçevede FPU register'ları da var |

Bu bilginin pratik kullanımı: Bir program fault'a düştüğünde, fault işleyicisi EXC_RETURN'e bakıp çerçeveyi hangi stack'te arayacağını bulur, çerçevenin 7. kelimesinden (yığılmış PC) hatanın oluştuğu komutun adresini okur. Bunu Bölüm 29'da yapacağız.

---

## <a name="c11-117-thumb-2-komut-setine-kısa-bakış"></a>11.7 Thumb-2 Komut Setine Kısa Bakış

Cortex-M sadece <b>Thumb</b> komut setini çalıştırır. Thumb-2, 16 bitlik ve 32 bitlik komutları karıştırır: Sık kullanılan basit işlemler 16 bit (kod küçük kalır), geri kalanlar 32 bit. Hangisinin kullanılacağına derleyici karar verir ([`thumb.c`](../code/11_cortex_m4/thumb.c)):

![thumb.lst: sum fonksiyonunda cbz, subs, movs, cmp, add, bne.n, bx lr gibi komutlar 16 bit, add.w ve ldr.w ile ön indeksli yükleme 32 bit; pack fonksiyonunda bfi, add.w ve addw 32 bit](../images/cortex/04_thumb.png)

```bash
make thumb.lst
```

Komutun sonundaki `.w` (wide) 32 bitlik, `.n` (narrow) 16 bitlik kodlamayı gösterir. Listeleri okurken en sık karşılaşacağın komutlar:

| Komut | Anlamı | Örnek |
|---|---|---|
| `MOV`, `MOVW`, `MOVT` | Register'a değer koy | `movw r2, #0xaa55` |
| `LDR`, `LDRB`, `LDRH` | Bellekten oku (32, 8, 16 bit) | `ldr r3, [r2, #20]` |
| `STR`, `STRB`, `STRH` | Belleğe yaz | `str r3, [r2, #24]` |
| `ADD`, `SUB`, `MUL` | Aritmetik | `add r0, r1` |
| `AND`, `ORR`, `EOR`, `BIC` | Bit işlemleri ([Bölüm 5](#c5-bölüm-5--bit-düzeyinde-i̇şlemler)) | `orr r3, #8` |
| `CMP` | Karşılaştır, sadece bayrakları ayarla | `cmp r0, #10` |
| `B`, `BEQ`, `BNE` | Dallan (koşulsuz / koşullu) | `bne.n 1a` |
| `BL` | Fonksiyon çağır: dönüş adresini LR'ye yaz | `bl 0 <sink>` |
| `BX LR` | LR'deki adrese dön | `bx lr` |
| `PUSH`, `POP` | Register'ları stack'e yaz / oku | `push {r4, lr}` |
| `MRS`, `MSR` | Özel register oku / yaz | `mrs r0, PRIMASK` |
| `CPSID i`, `CPSIE i` | Kesmeleri kapat / aç | `cpsid i` |

Bir fonksiyonun girişi ve çıkışı neredeyse hep aynı kalıptır: `push {r4, ..., lr}` ile kullanılacak register'lar ve dönüş adresi saklanır, `pop {r4, ..., pc}` ile geri yüklenir; LR'nin değeri doğrudan PC'ye yüklendiği için `pop` aynı zamanda dönüştür.

---

## <a name="c11-118-aapcs-çağrı-kuralı"></a>11.8 AAPCS Çağrı Kuralı

C'de yazılmış iki fonksiyonun (veya C ile assembly'nin) birbirini çağırabilmesi, argümanların nereye konacağı konusunda anlaşmalarına bağlıdır. Bu anlaşma Arm'ın <b>AAPCS</b> belgesidir:

![AAPCS32 6.1.1: r0-r3 argüman/sonuç/geçici register'lar, r4-r11 değişken (korunan) register'lar, r12 IP, r13 SP, r14 LR, r15 PC](../images/cortex/aapcs_regs.png)

<sub>Kaynak: Arm IHI 0042 AAPCS32, 2024Q3, Bölüm 6.1.1 "Core registers", s. 17</sub>

- ① <b>R0–R3</b>: İlk dört argüman ve dönüş değeri. Çağrılan fonksiyon bunları serbestçe bozabilir.
- ② <b>R4–R11</b>: Çağrılan fonksiyon bunları kullanırsa önce saklamak ve dönerken geri yüklemek zorundadır.
- ③ <b>R12</b>: Geçici; bozulabilir.
- ④ <b>SP, LR, PC</b>: [11.2](#c11-112-çekirdek-registerları)'deki görevleri.

| Durum | Kural |
|---|---|
| İlk dört 32 bitlik argüman | R0, R1, R2, R3 |
| Beşinci ve sonraki argümanlar | Stack'te |
| 32 bitlik dönüş | R0 |
| 64 bitlik dönüş | R0 (alt), R1 (üst) |

Gerçek koda bakalım ([`aapcs.c`](../code/11_cortex_m4/aapcs.c)):

![aapcs.lst: add4 R0-R3'ü topluyor; add6 5. ve 6. argümanı stack'ten okuyor; mul64 umull ile sonucu R0:R1'e yazıyor; mix'te 64 bitlik b R2:R3'te ve R1 boş; make_vec yapıyı R0'daki adrese yazıyor; keep_alive R4-R6 ve LR'yi saklıyor](../images/cortex/02_aapcs.png)

```bash
make aapcs.lst
```

- `add4`: Dört argüman R0–R3'te, sonuç R0'da; stack hiç kullanılmıyor.
- `add6`: 5. ve 6. argüman stack'ten okunuyor. Çok argümanlı fonksiyonlar yerine bir yapıya işaretçi vermek bu yüzden yaygın bir tercihtir.
- `mul64`: 64 bitlik sonuç R0 (alt) ve R1'de (üst).
- `keep_alive`: Değerler başka bir fonksiyon çağrısından sonra da lazım. R0–R3 çağrıda bozulabileceği için derleyici onları R4–R6'ya taşıyor; ama önce onları kendisi saklıyor (`push {r4, r5, r6, lr}`).

Bu kurallar hata ayıklarken de işe yarar: Bir fonksiyonun başında durduğunda R0–R3 argümanlarını gösterir.

---

## <a name="c11-119-fpuyu-açmak"></a>11.9 FPU'yu Açmak

STM32F407'nin FPU'su `float` işlemlerini donanımda yapar; `double` yine yazılımla yapılır ([4.9](#c4-49-kayan-nokta-float)). Reset'ten sonra FPU <b>kapalıdır</b>: Bir FPU komutu çalıştırmak fault üretir. FPU, CPACR register'ında iki alana tam erişim yazılarak açılır:

![PM0214 4.6.1 CPACR: bit 23:20'deki CP11 ve CP10 alanları; 0b11 tam erişim](../images/cortex/pm_cpacr.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.6.1 "Coprocessor access control register (CPACR)", s. 253</sub>

① CP10 ve CP11 alanlarına `0b11` (tam erişim) yazılır: bit 23:20 = `1111`. CPACR'ın adresi `0xE000 ED88`'dir:

```c
#define CPACR   (*(volatile uint32_t *)0xE000ED88u)

CPACR |= (0xFu << 20);                 /* CP10, CP11 = tam erişim */
__asm__ volatile("dsb\n\tisb");        /* yazma tamamlansın, sonraki komutlar yeni ayarla çalışsın */
```

Bu işlem startup kodunda, `main`'den <b>önce</b> yapılmalıdır: FPU açık derlenen bir projede derleyici FPU register'larını beklenmedik yerlerde de kullanabilir.

Derleyiciye FPU'yu kullanmasını `-mfpu=fpv4-sp-d16 -mfloat-abi=hard` bayraklarıyla söylersin. Aynı fonksiyonun FPU'lu ve FPU'suz derlenmiş hali ([`fpu.c`](../code/11_cortex_m4/fpu.c)):

![fpu_hard.lst: fpu_enable CPACR'a 0xF00000 yazıp dsb ve isb çalıştırıyor; lowpass vsub, vmul, vadd ile üç FPU komutu, argümanlar S0-S2'de; fpu_soft.lst: lowpass __aeabi_fsub, __aeabi_fmul, __aeabi_fadd kütüphane çağrıları](../images/cortex/05_fpu.png)

```bash
make fpu_hard.lst fpu_soft.lst
```

FPU ile 3 komut (her biri 1 çevrim), FPU'suz 3 kütüphane çağrısı (her biri onlarca çevrim). Projedeki bütün dosyalar <b>aynı</b> `-mfloat-abi` ile derlenmelidir; karıştırılırsa linker hata verir.

> [!NOTE]
> FPU kullanan bir kod kesilince kayan nokta register'larının da saklanması gerekir; bu, kesme gecikmesini artırabilir. Cortex-M4 bunu "tembel" yapar: Yer ayırır ama register'ları ancak kesme işleyicisi gerçekten FPU kullanırsa yazar. Varsayılan ayar doğrudur, değiştirmen gerekmez.

---

## <a name="c11-1110-özet"></a>11.10 Özet

- Cortex-M4 = işlemci çekirdeği + NVIC + FPU + MPU + debug birimleri. Çekirdeği PM0214, çevre birimlerini RM0090 anlatır.
- R0–R12 genel amaçlı; SP (R13) iki tanedir: MSP ve PSP; LR (R14) dönüş adresi; PC (R15).
- xPSR: bayraklar (APSR), istisna numarası (IPSR; 0 = normal kod), Thumb biti. PRIMASK kesmeleri kapatır. Özel register'lara sadece `MRS`/`MSR` ile erişilir.
- Normal kod Thread modunda, kesmeler Handler modunda çalışır; Handler her zaman MSP kullanır. PSP ve yetkisiz mod işletim sistemleri içindir.
- Kesme girişinde donanım R0–R3, R12, LR, PC, xPSR'ı stack'e yazar ve LR'ye EXC_RETURN koyar (`0xFFFF FFF9`: MSP ile normal koda dön). Bu sayede kesme işleyicileri sıradan C fonksiyonlarıdır.
- AAPCS: argümanlar R0–R3, dönüş R0, R4–R11 korunur.
- FPU reset'te kapalıdır: CPACR'a tam erişim yaz, `DSB` + `ISB`, `main`'den önce.

| Akılda kalsın | |
|---|---|
| Kesmedeyim mi? | IPSR != 0 |
| Kritik bölge | PRIMASK sakla → `cpsid i` → geri yükle |
| `0xFFFFFFF9` / `FFFD` | Normal koda dön, MSP / PSP |
| Argümanlar | R0–R3, sonra stack; dönüş R0 |
| FPU'yu aç | <code>CPACR &#124;= 0xF &lt;&lt; 20; DSB; ISB;</code> |

---

## <a name="c11-1111-mini-proje"></a>11.11 Mini Proje

### <a name="c11-gereksinim"></a>Gereksinim

AAPCS'e uyan bir fonksiyonu <b>assembly'de</b> yaz ve C'den çağır: `int32_t asm_sum(const int32_t *a, uint32_t n)` dizinin elemanlarını toplasın. Kartta C programı sonucu bir global değişkene yazsın; GDB ile 150 olduğunu doğrula.

### <a name="c11-tasarım"></a>Tasarım

AAPCS'e göre: `a` (dizinin adresi) R0'da, `n` R1'de gelir; sonuç R0'da döner. Sadece R0–R3 kullanırsak hiçbir register saklamamız gerekmez. Fonksiyon başka fonksiyon çağırmadığı için LR'yi de saklamaya gerek yok.

### <a name="c11-kod"></a>Kod

[`asm_sum.S`](../code/11_cortex_m4/lab/asm_sum.S):

```asm
    .syntax unified
    .thumb
    .global asm_sum
    .type   asm_sum, %function
asm_sum:
    movs    r2, #0              /* r2 = toplam */
    cbz     r1, 2f              /* n == 0 ise doğrudan dön */
1:
    ldr     r3, [r0], #4        /* r3 = *a; a += 4 */
    adds    r2, r2, r3          /* toplam += r3 */
    subs    r1, r1, #1          /* n-- ve bayrakları ayarla */
    bne     1b                  /* n != 0 ise başa */
2:
    mov     r0, r2              /* dönüş değeri R0'da */
    bx      lr                  /* LR'deki adrese dön */
```

- `.global asm_sum`: Adı linker'a duyur; C dosyası onu bulabilsin.
- `.type asm_sum, %function`: Bunun bir fonksiyon olduğunu söyle; linker çağrılırken Thumb bitini doğru ayarlar.
- `1:` ve `1b`: Yerel etiketler; `1b` "geriye doğru en yakın `1:`" demektir.
- Dosya uzantısı büyük `.S`: önce C önişlemcisinden geçer, `/* */` yorumları kullanılabilir.

C tarafı ([`asm_test.c`](../code/11_cortex_m4/lab/asm_test.c)):

```c
int32_t asm_sum(const int32_t *a, uint32_t n);    /* bildirim: tanımı assembly'de */

volatile int32_t g_sum;

int main(void)
{
    static const int32_t data[5] = { 10, 20, 30, 40, 50 };
    g_sum = asm_sum(data, 5);
    for (;;) {
    }
}
```

### <a name="c11-test"></a>Test

![asm_test.lst: main dizi adresini R0'a, n = 5'i R1'e koyup bl ile asm_sum'u çağırıyor ve R0'daki sonucu g_sum'a yazıyor; asm_sum'un döngüsü](../images/cortex/11_lab_asm.png)

```bash
cd ~/Embedded_System/code/11_cortex_m4/lab
make asm_test.elf asm_test.lst
```

Listede `main` dizinin adresini R0'a, 5'i R1'e koyup `bl asm_sum` yapıyor, dönüşte R0'daki sonucu `g_sum`'a yazıyor: AAPCS'in iki tarafı da tutuyor. Kartta GDB ile `print g_sum` 150 vermeli.

Elle yazılan assembly'nin her zaman daha hızlı olduğu bir efsanedir: Bu döngüyü GCC `-O2` ile en az bu kadar iyi derler ([`thumb.c`](../code/11_cortex_m4/thumb.c)'deki `sum`). Assembly'yi derleyicinin erişemediği şeyler için kullan: özel register'lar, açılış kodu, görev değiştirme.

---

## <a name="c11-1112-karşılaşılabilecek-problemler"></a>11.12 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| İlk `float` işleminde HardFault | FPU açılmamış | Startup'ta <code>CPACR &#124;= 0xF &lt;&lt; 20</code>, `DSB`, `ISB`; `main`'den önce |
| Linker: "uses VFP register arguments, ... does not" | Dosyalar farklı `-mfloat-abi` ile derlenmiş | Bütün proje aynı `-mfloat-abi` |
| `Reset_Handler`'dan `main` dönünce fault | LR = `0xFFFF FFFF`'e dönülmeye çalışıldı | `main`'den sonra sonsuz döngü |
| Assembly fonksiyonu çağrılınca fault | `.type ..., %function` eksik; Thumb biti 0 | `.type` satırını ekle |
| C ve assembly birbirini çağırınca değerler bozuluyor | R4–R11 saklanmamış | Korunan register'ları `push`/`pop` et |

---

## <a name="c11-1113-teorik-değerlendirme-soruları"></a>11.13 Teorik Değerlendirme Soruları

1. PM0214 ile RM0090 arasındaki iş bölümü nedir?
2. Reset'te SP, PC ve LR hangi değerlerle yüklenir?
3. Bir kodun kesme içinde çalışıp çalışmadığını nasıl anlarsın?
4. MSP ve PSP ne zaman kullanılır?
5. Bir kesme girişinde donanım stack'e hangi register'ları yazar? Kesme işleyicileri neden sıradan C fonksiyonu olabilir?
6. AAPCS'e göre `int32_t f(int32_t a, int32_t b)` fonksiyonunun argümanları ve dönüş değeri nerededir?

### <a name="c11-cevap-anahtarı"></a>Cevap Anahtarı

1. PM0214 Arm çekirdeğini ve çekirdek birimlerini (NVIC, SysTick, FPU) anlatır; RM0090 ST'nin çevre birimlerini (GPIO, UART...).
2. SP: vektör tablosunun ilk kelimesi. PC: ikinci kelime (Reset_Handler, en düşük biti 1). LR: `0xFFFF FFFF`.
3. IPSR'a bakarak: 0 ise normal kod, değilse çalışan istisnanın numarası.
4. MSP: reset sonrası ve bütün kesme işleyicileri; bare-metal programlar sadece MSP kullanır. PSP: işletim sisteminde görevlerin kendi stack'leri için.
5. R0–R3, R12, LR, PC, xPSR. Bunlar bir C fonksiyonunun bozmasına izin verilen register'lardır; R4–R11'i derleyici zaten saklar. Dönüş de normal `bx lr` ile yapılır.
6. `a` R0'da, `b` R1'de, dönüş R0'da.

---

## <a name="c11-1114-uygulamalı-lab-ve-kodlama-soruları"></a>11.14 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/11_cortex_m4/lab/`](../code/11_cortex_m4/lab/). Hepsi ARM için derlenir; kart gerekmez.

<b>Lab 11.1 — EXC_RETURN'ü çöz.</b> Bir kesme işleyicisinde LR'de şu değerleri görüyorsun. Her biri için: Kesmeden önce hangi stack kullanılıyordu, çerçevede FPU register'ları var mı?

`0xFFFF FFF9`, `0xFFFF FFFD`, `0xFFFF FFE9`

<b>Çözüm:</b>

| EXC_RETURN | Stack | FPU register'ları |
|---|---|---|
| `F9` | MSP | Yok |
| `FD` | PSP | Yok |
| `E9` | MSP | Var |

<b>Lab 11.2 — Argümanlar nerede?</b> [`aapcs_quiz.c`](../code/11_cortex_m4/lab/aapcs_quiz.c)'deki fonksiyon için her argümanın yerini tahmin et; sonra `make aapcs_quiz.lst` ile çağıranın koduna bak.

```c
int32_t q1(int8_t a, int64_t b, int32_t c, int32_t d);
```

![aapcs_quiz.lst: q1'de c ve d stack'ten ldrd ile okunuyor; çağıran c=5 ve d=6'yı strd ile stack'e yazıyor, a = -1 R0'da, b'nin alt yarısı R2, üst yarısı R3'te; q2 soft ABI'de x R0'da, n R1'de, y R2'de bit deseni olarak; struct pair {3, 4} tek kelime olarak R0'da](../images/cortex/10_lab_aapcs.png)

<b>Çözüm:</b> `a` R0'da (8 bit de olsa bir register'ın tamamı). `b` 64 bit: R1:R2'ye değil, <b>R2:R3</b>'e konur, R1 boş kalır; 64 bitlik değerler çift numaralı register'dan başlar. Register'lar bittiği için `c` ve `d` stack'e taşar: `[sp]` ve `[sp+4]`. (Listede iki fonksiyon daha var: `float` argümanlar ve 4 byte'lık bir yapı; ikisi de aynı kurallarla okunur.)

<b>Lab 11.3 — Kritik bölge.</b> Hem ana koddan hem bir kesmeden artırılan bir sayacı, araya kesme girmeden artıran `counter_add_atomic(volatile uint32_t *counter, uint32_t n)` fonksiyonunu yaz. Fonksiyon kesmelerin zaten kapalı olduğu bir yerden çağrılırsa, dönerken kesmeleri yanlışlıkla açmamalı.

<b>Çözüm</b> ([`special_regs.c`](../code/11_cortex_m4/special_regs.c)):

```c
void counter_add_atomic(volatile uint32_t *counter, uint32_t n)
{
    uint32_t primask = __get_PRIMASK();          /* eski durumu sakla */
    __asm__ volatile("cpsid i" ::: "memory");    /* kesmeleri kapat */
    *counter += n;                               /* oku-artır-yaz, kesilmeden */
    __set_PRIMASK(primask);                      /* eski durumu geri yükle */
}
```

"Kapat, sonra aç" yerine "sakla, sonra geri yükle": Kesmeler zaten kapalıyken çağrılırsa geri yükleme onları kapalı bırakır. Kritik bölgeyi olabildiğince kısa tut; kesme gecikmesi bu süre kadar uzar. Ayrıntısı [Bölüm 16](#c16-bölüm-16--i̇stisnalar-kesmeler-ve-nvic)'da.

---

## <a name="c11-1115-mülakat-soruları-ve-cevapları"></a>11.15 Mülakat Soruları ve Cevapları

<b>S1. MSP ile PSP arasındaki fark nedir? Neden iki stack işaretçisi var?</b>

<b>İdeal cevap:</b> İkisi de SP'nin (R13) fiziksel kopyalarıdır; bir anda biri aktiftir. MSP reset'te vektör tablosunun ilk kelimesinden yüklenir ve bütün kesme işleyicileri onu kullanır. PSP, CONTROL.SPSEL = 1 iken normal kod tarafından kullanılır. Amaç işletim sistemleridir: Her görevin kendi stack'i PSP ile gösterilir, görev değiştirmek PSP'yi değiştirmektir; kesmeler tek bir MSP kullandığı için görev stack'lerine kesme payı eklemek gerekmez. Bare-metal kodda genellikle sadece MSP kullanılır.

<b>Mülakatçı neyi ölçüyor?</b> İkisinin <b>neden</b> var olduğunu (RTOS) anlatabilmeni.

---

<b>S2. Bir kesme geldiğinde Cortex-M donanımı neler yapar?</b>

<b>İdeal cevap:</b> (1) O an kullanılan stack'e R0–R3, R12, LR, PC, xPSR'ı yazar. (2) Aynı anda vektör tablosundan işleyicinin adresini okur. (3) Handler moduna geçer, IPSR'a istisna numarasını yazar. (4) LR'ye EXC_RETURN yazar ve işleyiciye atlar. Toplam 12 çevrim. İşleyici `bx lr` ile dönünce donanım EXC_RETURN'ü tanır ve çerçeveyi geri yükler.

---

<b>S3. LR'de 0xFFFFFFF9 görürsen ne anlarsın?</b>

<b>İdeal cevap:</b> Bir kesme işleyicisinin içindeyim; bu bir dönüş adresi değil EXC_RETURN değeridir. Anlamı: normal koda dön, çerçeve MSP'de, FPU register'ları çerçevede yok. Yani kesme, MSP kullanan normal kodu (tipik bare-metal) kesmiş. `0xFFFFFFFD` olsaydı çerçeve PSP'de olurdu (RTOS görevi).

---

<b>S4. PRIMASK ne işe yarar? Kritik bölgeyi nasıl yazarsın?</b>

<b>İdeal cevap:</b> PRIMASK = 1, NMI ve HardFault dışındaki bütün kesmeleri engeller (`cpsid i`). Kritik bölgede PRIMASK'ın eski değerini saklar, kesmeleri kapatır, işi yapar ve eski değeri geri yüklerim; "aç" yerine "geri yükle", iç içe çağrılarda kesmeleri yanlışlıkla açmamak için. Kritik bölgeyi mümkün olduğunca kısa tutarım. Sadece düşük öncelikli kesmeleri kapatmak istersem BASEPRI kullanırım.

---

<b>S5. AAPCS'e göre bir fonksiyonun argümanları ve dönüş değeri nerede? Hangi register'ları korumak zorundasın?</b>

<b>İdeal cevap:</b> İlk dört 32 bitlik argüman R0–R3, sonrakiler stack'te. Dönüş R0'da, 64 bitlik dönüş R0:R1'de. 64 bitlik bir argüman çift numaralı register'dan başlayan bir çifte konur. Çağrılan fonksiyon R4–R11'i korumak zorundadır; R0–R3 ve R12 bozulabilir.

<b>Mülakatçı neyi ölçüyor?</b> Assembly ile C'yi birleştirebilmeni ve hata ayıklayıcıda register'ları yorumlayabilmeni.

---

<b>S6. Cortex-M'de kesme işleyicileri neden sıradan C fonksiyonu olarak yazılabilir?</b>

<b>İdeal cevap:</b> Çünkü donanım, bir C fonksiyonunun bozmasına izin verilen register'ları (R0–R3, R12, LR, PC, xPSR) kesme girişinde otomatik saklar ve dönüşte geri yükler; diğerlerini derleyici normal fonksiyon kuralıyla saklar. Dönüş de normal `bx lr` ile yapılır; LR'deki EXC_RETURN sayesinde donanım bunun bir kesme dönüşü olduğunu anlar. 8051 veya AVR gibi mimarilerde işleyicinin özel bir dönüş komutu kullanması gerekir; bu yüzden derleyiciye özel işaretlerle bildirilir.

---

## <a name="c11-1116-kaynakça"></a>11.16 Kaynakça

- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 1.3 (blok şeması), 2.1 (register'lar, modlar, stack'ler), 2.3.7 (istisna girişi ve dönüşü, EXC_RETURN), 3 (komut seti), 4.6 (FPU, CPACR).
- Arm, <i>Procedure Call Standard for the Arm Architecture (AAPCS32)</i>, IHI 0042, 2024Q3. Bölüm 6.
- Arm, CMSIS-Core: `cmsis_gcc.h` (`__get_PRIMASK`, `__set_PRIMASK`, `__get_IPSR`).
- GCC belgeleri: [Extended Asm](https://gcc.gnu.org/onlinedocs/gcc/Extended-Asm.html), [ARM Options (`-mfloat-abi`, `-mfpu`)](https://gcc.gnu.org/onlinedocs/gcc/ARM-Options.html).
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı, Newnes, 2014. Bölüm 4 (mimari), 5 (komut seti), 8 (istisnalar).
- Interrupt (Memfault), ["A Practical Guide to ARM Cortex-M Exception Handling"](https://interrupt.memfault.com/blog/arm-cortex-m-exceptions-and-nvic).


<div class="page-break"></div>

# <a name="c12-bölüm-12--derleme-süreci-ve-bellek-haritası"></a>Bölüm 12 — Derleme Süreci ve Bellek Haritası

> <b>Bu bölümde:</b>
> - Bir `.c` dosyasının makine koduna dönüşürken geçtiği dört aşamayı (önişleme, derleme, assembly, bağlama) ara dosyalarıyla göreceksin.
> - Nesne dosyasının içine bakacak, linker'ın "boş bıraktığı" adresleri nasıl doldurduğunu izleyeceksin.
> - ELF, BIN ve HEX dosyalarının farkını öğreneceksin.
> - En önemli GCC bayraklarını (optimizasyon, uyarılar, kullanılmayan kodu atma) gerçek boyut çıktılarıyla karşılaştıracaksın.
> - Cortex-M'nin adres uzayını, STM32F407'nin bus yapısını ve bit-banding'i öğreneceksin.
> - Mini projede şablon Makefile'a debug ve release yapılandırması ekleyeceksin.
>
> <b>Ön koşul:</b> [Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup) — Makefile ve linker script, [Bölüm 11](#c11-bölüm-11--arm-cortex-m4-mimarisi) — Thumb komutları.

---

## <a name="c12-121-dört-aşama"></a>12.1 Dört Aşama

[Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup)'de `gcc -c` ile derleyip linker ile bağladık. Aslında `gcc` tek bir program değil, dört aracı sırayla çalıştıran bir <b>sürücüdür</b>:

```text
main.c ──(önişlemci)──> main.i ──(derleyici)──> main.s ──(assembler)──> main.o
                                                                           │
util.o, startup.o ────────────────────────────────────(linker)──────────> prog.elf
```

| Aşama | Ne yapar? | Durmak için | Çıktı |
|---|---|---|---|
| Önişleme | `#include`'ları kopyalar, makroları açar ([Bölüm 10](#c10-bölüm-10--önişlemci-makrolar-ve-inline-fonksiyonlar)) | `-E` | `.i`: saf C metni |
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

## <a name="c12-122-nesne-dosyası-ve-bağlama"></a>12.2 Nesne Dosyası ve Bağlama

Bir nesne dosyasının içinde makine kodundan fazlası vardır: section'lar, bir sembol tablosu ve linker'a bırakılmış "notlar". Üç araçla bakalım:

![readelf -S main.o: .text, .rel.text, .data ve .bss section'ları, hepsinin adresi 0; nm main.o: g_result B, main T, scale U; objdump -dr: bl 0 <scale> altında R_ARM_THM_CALL scale ve .word 0 altında R_ARM_ABS32 .bss](../images/buildproc/02_object.png)

```bash
arm-none-eabi-readelf -S main.o
arm-none-eabi-nm main.o
arm-none-eabi-objdump -dr main.o
```

- <b>`readelf -S`</b>: Section'lar ([2.6](#c2-26-linkerld-neyi-nereye-koyacağını-söylemek)). Hepsinin adresi `00000000`: Nesne dosyası henüz belleğin neresine konacağını bilmez.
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

Linker hataları da bu adımdan gelir: Bir `U` sembolün tanımını hiçbir dosyada bulamazsa "undefined reference", iki dosyada bulursa "multiple definition" der ([6.6](#c6-66-extern-ve-bağlantı-birden-fazla-dosyada-çalışmak)).

---

## <a name="c12-123-elf-bin-hex-karta-ne-yüklenir"></a>12.3 ELF, BIN, HEX: Karta Ne Yüklenir?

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

## <a name="c12-124-gcc-bayrakları"></a>12.4 GCC Bayrakları

### <a name="c12-optimizasyon-seviyeleri"></a>Optimizasyon seviyeleri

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

Optimizasyonla bozulan kod neredeyse her zaman koddaki bir hatadır, derleyicinin değil: eksik `volatile` ([Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)) veya tanımsız davranış ([Bölüm 4](#c4-bölüm-4--veri-tipleri-sayı-sistemleri-ve-bellekte-gösterim)). Kodunu en baştan `-Og` veya `-O2` ile de dene.

### <a name="c12-kullanılmayan-kodu-atmak---gc-sections"></a>Kullanılmayan kodu atmak: `--gc-sections`

Linker normalde bir `.o` dosyasının `.text` section'ını bütün olarak alır; içindeki bir fonksiyon hiç çağrılmasa bile. İki bayrak birlikte bunu düzeltir:

- `-ffunction-sections -fdata-sections` (derleyiciye): Her fonksiyonu ve değişkeni kendi küçük section'ına koy (`.text.checksum`, `.text.unused_helper`...).
- `-Wl,--gc-sections` (linker'a): Hiçbir yerden ulaşılamayan section'ları at.

![make gc: nogc.elf 204, gc.elf 196 byte; unused_helper sadece nogc.elf'te; gc.map'in Discarded input sections bölümünde .text.unused_helper atılmış](../images/buildproc/06_gc.png)

```bash
make gc
grep -A6 'Discarded input' gc.map
```

`unused_helper` hiç çağrılmıyor; `gc.elf`'te yok. Map dosyasının "Discarded input sections" kısmı neyin atıldığını listeler. Bu örnekte kazanç 8 byte; ama hazır bir kütüphane kullanan gerçek projelerde kilobaytlar eder. Vektör tablosu da kimse tarafından çağrılmadığı için atılırdı; linker script'teki `KEEP` onu korur ([2.6](#c2-26-linkerld-neyi-nereye-koyacağını-söylemek)).

### <a name="c12-ek-uyarılar"></a>Ek uyarılar

`-Wall -Wextra` her şeyi yakalamaz. Gömülü kodda üç uyarı daha çok işe yarar ([`warn.c`](../code/12_build_process/opt/warn.c)):

![make warn: -Wconversion 32 bitten uint8_t'ye kırpmayı, -Wshadow global count'u gölgeleyen yerel değişkeni, -Wdouble-promotion float'ın double'a yükseltilmesini yakalıyor](../images/buildproc/07_warn.png)

```bash
make warn
```

| Bayrak | Neyi yakalar? |
|---|---|
| `-Wconversion` | Büyük tipten küçüğe sessiz kırpma (`uint32_t` → `uint8_t`) |
| `-Wshadow` | Dıştaki bir değişkeni gölgeleyen aynı adlı yerel değişken |
| `-Wdouble-promotion` | `float` hesabın sessizce `double`'a çıkması ([4.9](#c4-49-kayan-nokta-float)) |

Bu üç dosya da `-Wall -Wextra` ile <b>uyarısız</b> derleniyor. Uyarıları hata yapmak için `-Werror` eklenir; ekip projelerinde yaygındır.

### <a name="c12-mimari-bayrakları"></a>Mimari bayrakları

| Bayrak | Anlamı |
|---|---|
| `-mcpu=cortex-m4 -mthumb` | Cortex-M4 için Thumb kodu üret |
| `-mfpu=fpv4-sp-d16` | Kartın FPU'su (tek duyarlık) |
| `-mfloat-abi=hard` | `float` işlemleri için FPU komutlarını kullan ([11.9](#c11-119-fpuyu-açmak)) |
| `--specs=nano.specs` | C kütüphanesinin küçük sürümünü (newlib-nano) kullan; `printf` gibi fonksiyonlar gerektiğinde |

Kitaptaki programlar şimdiye kadar C kütüphanesini hiç kullanmadı (`-nostdlib`). [Bölüm 13](#c13-bölüm-13--linker-script-ve-startup-i̇leri-konular)'te `printf`'i kullanmak için newlib-nano'yu ekleyeceğiz.

---

## <a name="c12-125-cortex-mnin-adres-uzayı"></a>12.5 Cortex-M'nin Adres Uzayı

32 bitlik bir adres 4 GB'lık bir alanı gösterebilir. Cortex-M bu alanı sabit bölgelere ayırır; her üretici kendi belleğini ve çevre birimlerini bu bölgelere yerleştirir:

![PM0214 Figure 8: Cortex-M4 bellek haritası; 0x0000 0000'dan Code, 0x2000 0000'dan SRAM, 0x4000 0000'dan Peripheral bölgeleri ve 0xE000 0000'da Private peripheral bus](../images/buildproc/pm_memory_map.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.2, Figure 8 "Memory map", s. 28</sub>

| Bölge | Adres | STM32F407'de ne var? |
|---|---|---|
| ① Code | `0x0000 0000` – `0x1FFF FFFF` | Flash (`0x0800 0000`), CCM RAM (`0x1000 0000`), sistem belleği (ST'nin bootloader'ı) |
| ② SRAM | `0x2000 0000` – `0x3FFF FFFF` | SRAM1 + SRAM2 (128 KB) |
| ③ Peripheral | `0x4000 0000` – `0x5FFF FFFF` | GPIO, RCC, UART... bütün ST çevre birimleri |
| ④ Private peripheral bus | `0xE000 0000` – `0xE00F FFFF` | Çekirdeğin kendi birimleri: NVIC, SysTick, SCB (CPACR dahil) |

Bölgelerin çoğu boştur: 4 GB'lık alanın sadece birkaç megabaytında gerçek bir şey vardır. Boş bir adrese erişmek fault üretir ([9.7](#c9-97-segmentation-fault-mcuda-neye-karşılık-gelir)).

<b>Memory-mapped I/O.</b> Kitabın ilk satırından beri yaptığımız şey budur: Çevre birimlerinin register'ları bu haritada birer adrestir ve onlara sıradan `LDR`/`STR` komutlarıyla, sıradan bir değişken gibi erişiriz. Bazı işlemcilerde (x86 gibi) çevre birimleri ayrı bir adres uzayında durur ve özel komutlarla (`IN`, `OUT`) erişilir; buna <b>port-mapped I/O</b> denir. ARM'da böyle bir şey yoktur.

---

## <a name="c12-126-bus-matrisi-kim-neye-erişir"></a>12.6 Bus Matrisi: Kim Neye Erişir?

İşlemci, DMA ve diğer birimler belleklere ve çevre birimlerine bir <b>bus matrisi</b> üzerinden bağlıdır:

![RM0090 Figure 1: STM32F405/407 sistem mimarisi; Cortex-M4'ün I-bus, D-bus ve S-bus'ı, DMA'lar, Ethernet ve USB bus matrisine bağlı; Flash ICODE ve DCODE üzerinden, SRAM'ler, AHB1/AHB2 çevre birimleri ve APB1/APB2 köprüleri](../images/buildproc/rm_system_arch.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 2.1, Figure 1 "System architecture for STM32F405xx/07xx and STM32F415xx/17xx devices", s. 60</sub>

- ① Cortex-M4'ün üç bus'ı: <b>I-bus</b> (Flash'tan komut), <b>D-bus</b> (Flash'tan sabit veri, CCM RAM) ve <b>S-bus</b> (SRAM ve çevre birimleri). Ayrı yollar olduğu için işlemci aynı anda hem komut çekip hem veri okuyabilir. CCM RAM'in sadece D-bus'a bağlı olduğuna dikkat et: DMA oraya erişemez ([9.1](#c9-91-bir-programın-bellek-düzeni)).
- ② Flash, ICODE ve DCODE yollarıyla bağlı; aradaki ART hızlandırıcı (ACCEL), Flash'ın yavaşlığını önbellekle gizler.
- ③ Çevre birimleri hızlarına göre gruplanmıştır. <b>AHB</b> yüksek hızlı bus'tır (GPIO'lar AHB1'de). <b>APB1</b> ve <b>APB2</b> daha yavaş bus'lardır (UART, I2C, SPI, zamanlayıcılar); AHB1'e köprülerle bağlıdırlar.

Bu ayrım iki yerde karşına çıkar:

| Nerede? | Ne demek? |
|---|---|
| Saati açmak | Her çevre biriminin saati bağlı olduğu bus'ın register'ında açılır: GPIOD AHB1'de → `RCC_AHB1ENR`; USART2 APB1'de → `RCC_APB1ENR` ([Bölüm 14](#c14-bölüm-14--rcc-saat-ağacı-ve-çevre-birimi-saatleri)) |
| Saat hızı | APB1 en çok 42 MHz, APB2 84 MHz, AHB 168 MHz; baud rate ve zamanlayıcı hesapları buna göre yapılır ([Bölüm 14](#c14-bölüm-14--rcc-saat-ağacı-ve-çevre-birimi-saatleri), 19, 22) |

Hangi çevre biriminin hangi bus'ta olduğunu RM0090'deki register sınır adresleri tablosu (Table 1) söyler; 1.7'de GPIOD'nin satırında AHB1 yazdığını görmüştük.

---

## <a name="c12-127-bit-banding"></a>12.7 Bit-Banding

[5.6](#c5-56-okudeğiştiryaz-atomik-değildir)'da oku-değiştir-yaz'ın atomik olmadığını, GPIO için çözümün BSRR olduğunu gördük. Cortex-M3/M4'ün her register için işe yarayan bir çözümü daha var: <b>bit-banding</b>. SRAM'in ve çevre birimi bölgesinin ilk 1 MB'ındaki <b>her bit</b>, ayrı bir 32 bitlik "takma ad" (alias) adresine sahiptir. Bu adrese 1 yazmak o biti kurar, 0 yazmak temizler; diğer bitlere dokunulmaz ve işlemi donanım tek seferde yapar.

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
> Bit-banding sadece Cortex-M3 ve M4'te vardır; Cortex-M0, M7 ve M33'te yoktur. Taşınabilir kodda kritik bölge ([Bölüm 16](#c16-bölüm-16--i̇stisnalar-kesmeler-ve-nvic)) daha yaygın bir çözümdür. GPIO için BSRR her zaman en basit yoldur.

---

## <a name="c12-128-özet"></a>12.8 Özet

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

## <a name="c12-129-karşılaşılabilecek-problemler"></a>12.9 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| `-O0`'da çalışan program `-O2`'de bozuluyor | Eksik `volatile` veya tanımsız davranış | Bölüm 4 ve 6; ek uyarılarla derle |
| BIN dosyası yüzlerce MB | Bir section Flash'tan uzak bir adrese "yüklenecek" olarak konmuş | `objdump -h` ile adreslere bak; linker script'i düzelt |
| `--gc-sections` sonrası program açılışta çöküyor | Vektör tablosu atıldı | Linker script'te `KEEP(*(.isr_vector))` |
| Linker: "uses VFP register arguments, ... does not" | Dosyalar farklı `-mfloat-abi` ile derlenmiş | Bütün proje aynı mimari bayraklarıyla |
| Bir çevre birimi hiç çalışmıyor | Saati yanlış bus'ın register'ında açıldı | RM0090 Table 1'de bus'ına bak |
| Bit-band adresine yazınca etkisiz | Adres 1 MB'lık bölgenin dışında veya formül yanlış | Ofseti ve ×32, ×4'ü kontrol et |

---

## <a name="c12-1210-mini-proje"></a>12.10 Mini Proje

### <a name="c12-gereksinim"></a>Gereksinim

[Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup)'nin proje şablonuna iki yapılandırma ekle:

- <b>debug</b> (varsayılan): optimizasyon yok, tam hata ayıklama bilgisi, `DEBUG` makrosu tanımlı.
- <b>release</b>: boyut optimizasyonu, kullanılmayan kodun atılması, `NDEBUG` tanımlı.

İkisi ayrı klasörlere derlensin (`build/debug/`, `build/release/`); birbirini ezmesin. Debug derlemede turuncu LED de yansın: karttaki programın hangi yapılandırmayla derlendiği bir bakışta görülsün.

### <a name="c12-kod"></a>Kod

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

### <a name="c12-test"></a>Test

![make sizes: debug 464 byte (-O0 -g3 -DDEBUG), release 300 byte (-Os + --gc-sections); led_off debug'da var, release'te atılmış](../images/buildproc/09_mini.png)

```bash
cd ~/Embedded_System/code/12_build_process/mini
make sizes
make flash                  # debug: yeşil yanıp söner, turuncu sürekli yanar
make MODE=release flash     # release: sadece yeşil
```

Release %35 daha küçük. Hiç çağrılmayan `led_off` release'te atılmış.

---

## <a name="c12-1211-teorik-değerlendirme-soruları"></a>12.11 Teorik Değerlendirme Soruları

1. Derlemenin dört aşaması nedir? Her birinin çıktısını görmek için hangi bayrak kullanılır?
2. `nm` çıktısında `U` ne demektir? Bu sembolün adresi ne zaman belli olur?
3. ELF, BIN ve HEX dosyaları arasındaki fark nedir?
4. `--gc-sections`'ın işe yaraması için derleyiciye hangi bayraklar verilmelidir? Neden?
5. Memory-mapped I/O ile port-mapped I/O farkı nedir? ARM hangisini kullanır?
6. USART2'nin saatini açmak için neden `RCC_AHB1ENR` değil `RCC_APB1ENR` kullanılır?

### <a name="c12-cevap-anahtarı"></a>Cevap Anahtarı

1. Önişleme (`-E`, `.i`), derleme (`-S`, `.s`), assembly (`-c`, `.o`), bağlama (`.elf`).
2. Sembol bu dosyada kullanılıyor ama tanımlı değil (başka dosyada). Adresi bağlama sırasında, linker tanımı bulup relocation'ı doldurunca belli olur.
3. ELF: kod ve verinin yanında adresler, semboller, hata ayıklama bilgisi. BIN: sadece Flash'a yazılacak byte'lar, adres yok. HEX: aynı byte'lar metin olarak, satır satır adres ve sağlama toplamıyla.
4. `-ffunction-sections -fdata-sections`. Linker section bazında atar; her fonksiyon kendi section'ında değilse bir dosyanın bütün kodu tek section olur ve atılamaz.
5. Memory-mapped: register'lar normal adres uzayında, sıradan yükle/sakla komutlarıyla erişilir. Port-mapped: ayrı bir adres uzayı ve özel komutlar (x86 `IN`/`OUT`). ARM memory-mapped kullanır.
6. Her çevre biriminin saati bağlı olduğu bus'ın enable register'ında açılır; USART2 APB1 bus'ına bağlıdır.

---

## <a name="c12-1212-uygulamalı-lab-ve-kodlama-soruları"></a>12.12 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/12_build_process/lab/`](../code/12_build_process/lab/).

<b>Lab 12.1 — Bit-band adresi hesapla.</b> Aşağıdakilerin alias adreslerini hesapla:

- (a) `GPIOA_IDR` (`0x4002 0010`), bit 0: butonun durumu
- (b) `RCC_AHB1ENR` (`0x4002 3830`), bit 3: `GPIODEN`
- (c) SRAM'deki `0x2000 0004` adresli değişkenin bit 7'si

<b>Çözüm</b> ([`bitband_calc.c`](../code/12_build_process/lab/bitband_calc.c), cevapları `_Static_assert` ile doğrular; `make bitband_calc`):

- (a) `0x4200 0000 + 0x2 0010 × 32 + 0 × 4` = `0x4200 0000 + 0x40 0200` = `0x4240 0200`
- (b) `0x4200 0000 + 0x2 3830 × 32 + 3 × 4` = `0x4200 0000 + 0x47 0600 + 0xC` = `0x4247 060C`
- (c) `0x2200 0000 + 0x4 × 32 + 7 × 4` = `0x2200 0000 + 0x80 + 0x1C` = `0x2200 009C`

<b>Lab 12.2 — Sembol nerede?</b> [12.2](#c12-122-nesne-dosyası-ve-bağlama)'deki `nm -n prog.elf` çıktısına bakarak her sembol için şunu söyle: Flash'ta mı RAM'de mi? Hangi section'da? Açılışta değeri ne olur?

```text
08000040 T main
08000054 T scale
20000000 B g_result
20000004 B g_calls
```

<b>Çözüm:</b> `main` ve `scale`: `T`, `.text`, Flash (`0x0800 xxxx`). `g_result` ve `g_calls`: `B`, `.bss`, RAM (`0x2000 xxxx`); açılışta startup tarafından 0 yapılır ([2.7](#c2-27-startupc-resetten-maine)).

<b>Lab 12.3 — Uyarıları düzelt.</b> [`opt/warn.c`](../code/12_build_process/opt/warn.c)'deki üç uyarıyı düzelt; dosya `-Wshadow -Wconversion -Wdouble-promotion -Werror` ile derlensin.

<b>Çözüm</b> ([`warn_fixed.c`](../code/12_build_process/lab/warn_fixed.c), `make warn_fixed`):

```c
return (uint8_t)(raw * 100u / 4095u);   /* kırpma bilinçli: açık dönüşüm */
uint32_t next = n + 1u;                 /* farklı ad: gölgeleme yok */
return x * 0.5f;                        /* f soneki: hesap float'ta */
```

İlk düzeltmede uyarıyı susturmak için değil, sonucun gerçekten 0–100 aralığında olduğunu bildiğimiz için dönüşüm yazıyoruz. Bunu bilmeden her uyarıyı bir cast ile susturmak hatayı gizler.

---

## <a name="c12-1213-mülakat-soruları-ve-cevapları"></a>12.13 Mülakat Soruları ve Cevapları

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

## <a name="c12-1214-kaynakça"></a>12.14 Kaynakça

- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.2 (bellek haritası), 2.2.5 (bit-banding).
- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 2.1 (sistem mimarisi, bus matrisi), 2.3 (bellek haritası, Table 1), 2.3.3 (bit-banding).
- GCC belgeleri: [Overall Options](https://gcc.gnu.org/onlinedocs/gcc/Overall-Options.html) (`-E`, `-S`, `-c`), [Optimize Options](https://gcc.gnu.org/onlinedocs/gcc/Optimize-Options.html), [Warning Options](https://gcc.gnu.org/onlinedocs/gcc/Warning-Options.html), [ARM Options](https://gcc.gnu.org/onlinedocs/gcc/ARM-Options.html).
- GNU Binutils belgeleri: `objdump`, `readelf`, `nm`, `objcopy`, `size`.
- John R. Levine, <i>Linkers and Loaders</i>, Morgan Kaufmann, 1999. Bölüm 1 ve 7 (relocation).
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı. Bölüm 6 (bellek sistemi, bit-banding).
- Interrupt (Memfault), ["Code Size Optimization: GCC Compiler Flags"](https://interrupt.memfault.com/blog/code-size-optimization-gcc-flags).


<div class="page-break"></div>

# <a name="c13-bölüm-13--linker-script-ve-startup-i̇leri-konular"></a>Bölüm 13 — Linker Script ve Startup: İleri Konular

> <b>Bu bölümde:</b>
> - Map dosyasını okuyup her sembolün nereye, hangi dosyadan ve kaç byte olarak yerleştiğini bulacaksın.
> - Bir fonksiyonu RAM'den çalıştırmayı, veriyi CCM RAM'e koymayı ve reset'te silinmeyen (`.noinit`) değişken tanımlamayı öğreneceksin.
> - Vektör tablosunu bütün çevre birimi kesmeleriyle tamamlayacak, `SystemInit` ile FPU'yu açacaksın.
> - BOOT pinlerini, ST'nin hazır bootloader'ını ve vektör tablosunu VTOR ile taşımayı göreceksin.
> - C kütüphanesini (newlib-nano) projeye ekleyip `snprintf` kullanacaksın.
>
> <b>Ön koşul:</b> [Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup) — linker.ld ve startup.c, [Bölüm 12](#c12-bölüm-12--derleme-süreci-ve-bellek-haritası) — section'lar, `nm`, `size`.

---

[Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup)'deki linker script ve startup, programı çalıştırmaya yetiyordu. Bu bölümde ikisini bir ürün projesinde kullanılacak hale getiriyoruz. Bütün örnekler aynı iki dosyayı kullanıyor: [`code/13_linker_startup/common/linker.ld`](../code/13_linker_startup/common/linker.ld) ve [`common/startup.c`](../code/13_linker_startup/common/startup.c).

## <a name="c13-131-map-dosyası"></a>13.1 Map Dosyası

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
- <b>`.data 0x20000000 0x14 load address 0x08000270`:</b> Section RAM'de `0x2000 0000`'da çalışacak, ama Flash'ta `0x0800 0270`'te saklanıyor ([2.6](#c2-26-linkerld-neyi-nereye-koyacağını-söylemek)'daki `> SRAM AT> FLASH`). Bu iki adres arasındaki kopyalamayı startup yapıyor.
- <b>Girintili satırlar:</b> Section'a hangi dosyanın hangi parçası, kaç byte ile girdi. Burada `.data`'nın tamamı `main.o`'dan gelen `.ramfunc`: değişken değil, bir fonksiyon ([13.2](#c13-132-özel-yerleşimler)).
- <b>`_edata = .` gibi satırlar:</b> Linker script'teki atamaların sonucu. Startup'ın kullandığı `_sidata`, `_sdata`, `_edata` değerlerini buradan okursun.

Map dosyasının diğer işe yarar kısımları:

| Ne arıyorsun? | Map dosyasında nerede? |
|---|---|
| Hangi fonksiyon Flash'ı dolduruyor? | `.text` altında her dosyanın satırı ve boyu |
| `--gc-sections` neyi attı? | `Discarded input sections` ([12.4](#c12-124-gcc-bayrakları)) |
| Bir kütüphane fonksiyonu neden bağlandı? | `Archive member included to satisfy reference by file (symbol)` |

---

## <a name="c13-132-özel-yerleşimler"></a>13.2 Özel Yerleşimler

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

### <a name="c13-ramden-çalışan-fonksiyon-ramfunc"></a>RAM'den çalışan fonksiyon: `.ramfunc`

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

`ldr.w pc, [pc]` hemen arkasındaki kelimeyi PC'ye yükler: `0x2000 0001`. En düşük bit 1: Thumb kodu ([2.7](#c2-27-startupc-resetten-maine)). `main`, köprüyü `bl` ile çağırır, köprü de RAM'e atlar. Bedeli birkaç saat çevrimi.

> [!NOTE]
> RAM'de kod olunca linker "LOAD segment with RWX permissions" uyarısı verir: aynı bölge hem yazılabilir hem çalıştırılabilir. Masaüstünde bu bir güvenlik açığıdır; burada bilinçli bir tercih. Makefile'da `-Wl,--no-warn-rwx-segments` ile susturduk.

### <a name="c13-ccm-ram-ccmram"></a>CCM RAM: `.ccmram`

STM32F407'de 128 KB'lık ana SRAM'in yanında `0x1000 0000`'da 64 KB'lık bir <b>CCM RAM</b> (core coupled memory) daha var. Sadece işlemcinin D-bus'ına bağlıdır ([12.6](#c12-126-bus-matrisi-kim-neye-erişir)):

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

### <a name="c13-resette-silinmeyen-değişken-noinit"></a>Reset'te silinmeyen değişken: `.noinit`

Reset butonuna bastığında RAM'in elektriği kesilmez; içindeki değerler durur. Onları silen startup'tır: `.data`'yı yeniden kopyalar, `.bss`'i sıfırlar. Bir değişken ikisinin de dışında kalırsa değeri reset'ten sağ çıkar:

```ld
    .noinit (NOLOAD) :                      /* NOLOAD: Flash'ta yok, startup dokunmaz */
    {
        *(.noinit*)
        . = ALIGN(4);
    } > SRAM
```

Kullanım yerleri: reset sayacı, "neden reset oldum?" bilgisi (watchdog mı, HardFault mu?), bootloader ile uygulama arasında mesaj. Dikkat: Kart ilk kez enerjilendiğinde bu alan rastgeledir; değeri geçerli saymadan önce bir imzayla kontrol et ([13.8](#c13-138-mini-proje)'deki mini proje).

### <a name="c13-heap-ve-stack-yer-kaldı-mı"></a>Heap ve stack: yer kaldı mı?

[9.4](#c9-94-heap-malloc-ve-free-nasıl-çalışır)'te heap'i gördük. linker.ld'de ona da bir alan ayırdık; boyu dışarıdan verilir, varsayılanı 0:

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

## <a name="c13-133-tam-vektör-tablosu-ve-systeminit"></a>13.3 Tam Vektör Tablosu ve SystemInit

[Bölüm 2](#c2-bölüm-2--proje-dosyaları-make-cmake-linker-script-ve-startup)'deki vektör tablosunda sadece 16 Cortex-M istisnası vardı. STM32F407'nin çevre birimlerinin kesmeleri onların arkasından gelir. Listenin tamamı RM0090'de:

![RM0090 Table 62: vektör tablosunun ilk sayfası; Reset 0x0000 0004, NMI, HardFault, ..., SysTick 0x0000 003C, sonra pozisyon 0 WWDG 0x0000 0040, PVD, TAMP_STAMP, RTC_WKUP, FLASH, RCC, EXTI0...](../images/linkstart/rm_vector_table.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 12.1.3, Table 62 "Vector table for STM32F405xx/07xx and STM32F415xx/17xx", s. 374</sub>

- ① <b>Reset</b>, adres `0x0000 0004`: tablonun ikinci kelimesi. İlk kelime (`0x0000 0000`) başlangıç SP değeri.
- ② <b>SysTick</b>, `0x0000 003C`: Cortex-M istisnalarının sonuncusu (16. giriş). "Position" sütunu boş: bunlar çekirdeğin istisnaları.
- ③ <b>WWDG</b>, position 0, `0x0000 0040`: ilk çevre birimi kesmesi. "Position" IRQ numarasıdır; NVIC register'larında bu numara kullanılır ([Bölüm 16](#c16-bölüm-16--i̇stisnalar-kesmeler-ve-nvic)). Adresi `0x40 + 4 × position`.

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

Her işleyici [2.7](#c2-27-startupc-resetten-maine)'deki gibi `weak` ve `Default_Handler`'a takma ad. Bir kesmeyi kullanmak için aynı adla bir fonksiyon yazman yeter: `void TIM2_IRQHandler(void) { ... }`. Adı yanlış yazarsan (`TIM2_IRQhandler`) linker hata vermez; kesme `Default_Handler`'ın sonsuz döngüsüne düşer. İşleyici adlarını `startup.c`'den kopyala.

### <a name="c13-systeminit-mainden-önce-sistem-ayarı"></a>SystemInit: main'den önce sistem ayarı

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

- <b>Neden main'den önce?</b> Bazı ayarlar programın geri kalanından önce yapılmalı. FPU kapalıyken tek bir `float` komutu UsageFault üretir ([11.9](#c11-119-fpuyu-açmak)); derleyici `-mfloat-abi=hard` ile `main`'in ilk satırlarında bile FPU komutu kullanabilir.
- <b>Neden weak?</b> Varsayılan sürüm sadece FPU'yu açıyor. [Bölüm 14](#c14-bölüm-14--rcc-saat-ağacı-ve-çevre-birimi-saatleri)'te saati 168 MHz'e çıkaran kendi `SystemInit`'imizi yazacağız; aynı adla yazılan normal fonksiyon weak olanın yerini alır, startup'a dokunmak gerekmez (Lab 13.3).
- `main` dönerse: Reset_Handler'ın sonundaki sonsuz döngüye düşer. Gömülü programda `main` dönmemeli; dönerse bunun bir hata olduğunu bil.

> [!NOTE]
> ST'nin hazır projelerinde (CubeMX) aynı iş `startup_stm32f407xx.s` adlı bir <b>assembly</b> dosyasında yapılır; içinde aynı vektör tablosu, aynı kopyalama ve sıfırlama döngüleri ve `SystemInit`, `main` çağrıları vardır. Cortex-M'de SP'yi donanım ayarladığı için ilk komuttan itibaren C çalışabilir; bu kitapta okunması kolay olduğu için C sürümünü kullanıyoruz.

---

## <a name="c13-134-açılış-boot-pinleri-ve-vtor"></a>13.4 Açılış: BOOT Pinleri ve VTOR

İşlemci reset'te vektör tablosunu `0x0000 0000`'da arar. Oysa Flash'ımız `0x0800 0000`'da. Bunu [2.6](#c2-26-linkerld-neyi-nereye-koyacağını-söylemek)'da "BOOT0 = 0 olduğu için orada Flash görünür" diye geçtik. Belgeye bakalım:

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

### <a name="c13-vtor-tabloyu-taşımak"></a>VTOR: tabloyu taşımak

Vektör tablosunun yeri sadece açılışta sabittir. Çekirdekteki <b>VTOR</b> register'ı (vector table offset register) tablonun adresini tutar ve değiştirilebilir:

![PM0214 Bölüm 4.4.4: VTOR register'ı; bit 29:9 TBLOFF, bit 8:0 ayrılmış; TBLOFF açıklaması: ofset, tablodaki giriş sayısına hizalanmalı, en az 128 kelime](../images/linkstart/pm_vtor.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.4.4 "Vector table offset register (VTOR)", s. 227</sub>

- ① TBLOFF alanı bit 29:9. Bit 8:0 her zaman 0: Tablonun adresi en az 512'nin katı olmalı.
- ② Hizalama kuralı: Tablo, giriş sayısını kapsayan 2'nin kuvveti kadar kelimeye hizalanır, en az 128 kelime. Bizim 98 girişimiz 128'e yuvarlanır: 128 × 4 = <b>512 byte</b> hizalama.

VTOR'un adresi `0xE000 ED08` (SCB'nin `0x08` ofseti). Ne zaman taşınır?

- <b>Bootloader + uygulama:</b> Flash'ın başında bir bootloader, `0x0800 8000`'de uygulama. Bootloader, uygulamaya atlamadan önce VTOR'u `0x0800 8000` yapar; yoksa kesmeler bootloader'ın işleyicilerine gider.
- <b>Kesme işleyicisini çalışma anında değiştirmek:</b> Tabloyu RAM'e kopyala, VTOR'u RAM'deki kopyaya çevir; artık girişler değiştirilebilir (Lab 13.2).

---

## <a name="c13-135-c-kütüphanesini-eklemek"></a>13.5 C Kütüphanesini Eklemek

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

### <a name="c13-syscalls-işletim-sistemi-yerine-biz"></a>syscalls: işletim sistemi yerine biz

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

## <a name="c13-136-özet"></a>13.6 Özet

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

## <a name="c13-137-karşılaşılabilecek-problemler"></a>13.7 Karşılaşılabilecek Problemler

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

## <a name="c13-138-mini-proje"></a>13.8 Mini Proje

### <a name="c13-gereksinim"></a>Gereksinim

"Kaç kez reset oldum?" sayacı. Kart her reset'te (B2 butonu) sayacı bir artırsın ve alt 4 bitini LED'lerde ikilik olarak göstersin: yeşil = bit 0, turuncu = bit 1, kırmızı = bit 2, mavi = bit 3. Kartın elektriği kesilip verilince sayaç sıfırdan başlasın.

### <a name="c13-tasarım"></a>Tasarım

Sayaç `.noinit`'te durur: Startup onu ne kopyalar ne sıfırlar. Elektrik ilk geldiğinde RAM rastgeledir; "geçerli bir sayaç var mı?" sorusunu yanına konan sabit bir imza (magic) cevaplar. Rastgele 32 bitin tam olarak imzaya eşit çıkma ihtimali 4 milyarda 1.

```text
açılış ──> magic == 0xB007C0DE ? ──evet──> count++           (reset)
                │
               hayır ──> magic = 0xB007C0DE, count = 0        (ilk enerji)
```

### <a name="c13-kod"></a>Kod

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

### <a name="c13-test"></a>Test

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

## <a name="c13-139-teorik-değerlendirme-soruları"></a>13.9 Teorik Değerlendirme Soruları

1. Map dosyasında `.data 0x20000000 0x14 load address 0x08000270` satırı ne söyler?
2. `.ramfunc` section'ı linker script'te neden `.data`'nın içine konur?
3. `.noinit` ve `.ccmram` section'ları neden `NOLOAD`? Bu, açılıştaki değerleri için ne demek?
4. TIM2'nin IRQ numarası 28'dir. Vektör tablosundaki adresi nedir?
5. VTOR'a yazılacak adres neden 512'nin katı olmalı?
6. `-nostdlib` ile `-nostartfiles` arasındaki fark nedir?

### <a name="c13-cevap-anahtarı"></a>Cevap Anahtarı

1. `.data` section'ı RAM'de `0x2000 0000`'da çalışacak, boyu `0x14` byte, içeriği Flash'ta `0x0800 0270`'te saklanıyor. Startup bu 20 byte'ı Flash'tan RAM'e kopyalar.
2. Fonksiyonun kodu Flash'ta saklanıp açılışta RAM'e kopyalanmalı; `.data` tam olarak böyle işler. `.data`'nın içine konunca startup'ın kopyalama döngüsü onu da kopyalar, ayrıca kod gerekmez.
3. `NOLOAD`: Flash'ta içerikleri yok, sadece RAM'de yer ayrılır. `_sbss`..`_ebss` aralığının dışında oldukları için startup sıfırlamaz da. Açılıştaki değerleri RAM'de ne varsa odur: ilk enerjide rastgele, reset'ten sonra eski değer.
4. `0x40 + 4 × 28` = `0x40 + 0x70` = `0x0000 00B0`.
5. VTOR'un bit 8:0'ı ayrılmıştır ve 0'dır. Tablo, giriş sayısını kapsayan 2'nin kuvvetine hizalanmalı: 98 giriş → 128 kelime → 512 byte.
6. `-nostdlib`: Ne açılış dosyaları (`crt0`) ne kütüphaneler (libc, libgcc) bağlanır. `-nostartfiles`: Kütüphaneler bağlanır, sadece açılış dosyaları bağlanmaz.

---

## <a name="c13-1310-uygulamalı-lab-ve-kodlama-soruları"></a>13.10 Uygulamalı Lab ve Kodlama Soruları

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

`s_ram_vectors` `0x2000 0000`'da: 512'nin katı. SysTick'in kendisi [Bölüm 18](#c18-bölüm-18--systick-ile-zaman-tabanı)'in konusu; burada sadece işleyicinin tablodan bulunduğunu görmek için kullanıyoruz. `startup.c`'deki `SysTick_Handler` hâlâ `Default_Handler`; tablo taşınmasaydı LED yanıp sönmez, program sonsuz döngüde takılırdı.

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

## <a name="c13-1311-mülakat-soruları-ve-cevapları"></a>13.11 Mülakat Soruları ve Cevapları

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

## <a name="c13-1312-kaynakça"></a>13.12 Kaynakça

- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 2.4 (boot yapılandırması), 12.1.3 (vektör tablosu, Table 62).
- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.3.4 (vektör tablosu), 4.4.4 (VTOR), 4.6.1 (CPACR).
- STMicroelectronics, AN2606 <i>STM32 microcontroller system memory boot mode</i> (ST bootloader'ı).
- GNU ld belgeleri: [Scripts](https://sourceware.org/binutils/docs/ld/Scripts.html) (`NOLOAD`, `ASSERT`, `AT>`), [Options](https://sourceware.org/binutils/docs/ld/Options.html) (`-Map`, `--print-memory-usage`, `--defsym`).
- newlib belgeleri: [System Calls](https://sourceware.org/newlib/libc.html#Syscalls).
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı. Vektör tablosu, VTOR, startup kodu ve C kütüphanesi konuları.
- Interrupt (Memfault), ["From Zero to main(): Bare metal C"](https://interrupt.memfault.com/blog/zero-to-main-1) ve ["From Zero to main(): Bootstrapping libc with Newlib"](https://interrupt.memfault.com/blog/boostrapping-libc-with-newlib).


<div class="page-break"></div>

<div class="part-title">Kısım IV<br>Temel Çevre Birimleri</div>

<div class="page-break"></div>

# <a name="c14-bölüm-14--rcc-saat-ağacı-ve-çevre-birimi-saatleri"></a>Bölüm 14 — RCC: Saat Ağacı ve Çevre Birimi Saatleri

> <b>Bu bölümde:</b>
> - Saat ağacını RM0090'den okuyup bir saat sinyalinin kaynaktan çevre birimine kadar izlediği yolu göreceksin.
> - HSI, HSE ve PLL'i tanıyacak, 8 MHz'lik kristalden 168 MHz'i PLL hesabıyla elde edeceksin.
> - Bus bölücülerini ve Flash bekleme durumlarını hızla birlikte ayarlamayı öğreneceksin.
> - İlk gerçek sürücünü yazacaksın: `rcc.c`, kartı 168 MHz'e çıkarır ve o anki saatleri hesaplar.
> - Çevre birimi saatini açmanın inceliklerini (errata) ve saati MCO pininden ölçmeyi göreceksin.
>
> <b>Ön koşul:</b> [Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama) — register struct'ları, [Bölüm 12](#c12-bölüm-12--derleme-süreci-ve-bellek-haritası) — AHB/APB bus'ları, [Bölüm 13](#c13-bölüm-13--linker-script-ve-startup-i̇leri-konular) — `SystemInit`.

---

Kart açıldığında işlemci iç RC osilatörüyle, 16 MHz'de çalışır. STM32F407 168 MHz'e kadar çıkabilir. Bu bölümde bu farkı kapatacağız. Saat ayarı Kısım IV'ün temelidir: UART'ın baud rate'i, zamanlayıcının süresi, SysTick'in milisaniyesi hep buradaki frekanslardan hesaplanır.

Bu bölümden itibaren kart projeleri iki ortak klasör kullanır:

| Klasör | İçinde |
|---|---|
| [`code/platform/`](../code/platform/) | [Bölüm 13](#c13-bölüm-13--linker-script-ve-startup-i̇leri-konular)'teki `startup.c`, `linker.ld`, `syscalls.c` |
| [`code/drivers/`](../code/drivers/) | `stm32f407xx.h` ve sürücüler |

Bu bölümün saat sürücüsü [`code/14_rcc/rcc_v1/`](../code/14_rcc/rcc_v1/)'de: `rcc.h`, `rcc.c`, `rcc_calc.c`. [Bölüm 15](#c15-bölüm-15--gpio-sürücüsü-ve-sürücü-tasarımı)'te onu yapılandırma struct'ıyla genelleştirip `code/drivers/`'a taşıyacağız.

## <a name="c14-141-saat-ağacı"></a>14.1 Saat Ağacı

İşlemci ve çevre birimlerinin her biri bir saat sinyaliyle çalışır: Her saat darbesinde bir adım ilerler. Saat ne kadar hızlıysa iş o kadar çabuk biter, ama güç tüketimi de o kadar artar. Bu yüzden STM32'de tek bir saat yoktur; birkaç kaynak, bölücüler ve anahtarlardan oluşan bir <b>saat ağacı</b> (clock tree) vardır. Hepsini <b>RCC</b> (reset and clock control) birimi yönetir.

![RM0090 Figure 21 saat ağacının üst kısmı: 16 MHz HSI RC, 4-26 MHz HSE OSC, /M ve PLL bloğu, SW anahtarı ve SYSCLK 168 MHz max, AHB PRESC ve APB PRESC bölücüleri, if APBx presc = 1 x1 else x2 kutusu, MCO1 ve MCO2 çıkışları](../images/rcc/rm_clock_tree.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.2, Figure 21 "Clock tree", s. 217</sub>

Şekli soldan sağa oku:

- ① <b>HSI</b>: çipin içindeki 16 MHz'lik RC osilatör. Reset'ten sonra sistem saati budur.
- ② <b>HSE</b>: dışarıdaki kristalle çalışan osilatör (4–26 MHz).
- ③ <b>PLL</b>: girişini önce `/M` ile böler, `xN` ile çarpar, `/P` ile sistem saatini, `/Q` ile USB'nin 48 MHz'ini üretir.
- ④ <b>SW</b> anahtarı: HSI, HSE ve PLL'den birini <b>SYSCLK</b> (sistem saati) olarak seçer. En çok 168 MHz.
- ⑤ <b>Bölücüler</b>: AHB bölücüsü SYSCLK'tan <b>HCLK</b>'ı (çekirdek, bellek, DMA, GPIO) üretir. İki APB bölücüsü HCLK'tan <b>PCLK1</b> ve <b>PCLK2</b>'yi üretir ([12.6](#c12-126-bus-matrisi-kim-neye-erişir)'daki APB1 ve APB2 bus'ları).
- ⑥ Zamanlayıcı saati kuralı: APB bölücüsü 1 değilse zamanlayıcılar APB saatinin <b>iki katıyla</b> çalışır ([14.4](#c14-144-bus-bölücüleri)).
- ⑦ <b>MCO1</b>, <b>MCO2</b>: seçilen bir saati dışarıdaki bir pine verir; ölçmek için ([14.8](#c14-148-saati-ölçmek-mco)).

Bölümün geri kalanı bu şeklin üzerinde soldan sağa ilerliyor: kaynak → PLL → anahtar → bölücüler → çevre birimi.

---

## <a name="c14-142-saat-kaynakları"></a>14.2 Saat Kaynakları

| Kaynak | Frekans | Nerede? | Kullanım |
|---|---|---|---|
| <b>HSI</b> | 16 MHz | Çipin içinde, RC | Reset sonrası sistem saati. Kristal gerekmez, ama sıcaklıkla %1 kayabilir |
| <b>HSE</b> | 4–26 MHz (kartta 8 MHz) | Dışarıda, kristal | Hassas saat: UART, USB ve PLL girişi için |
| <b>LSI</b> | ~32 kHz | Çipin içinde, RC | Bağımsız watchdog (Bölüm 29) |
| <b>LSE</b> | 32,768 kHz | Dışarıda, saat kristali | RTC (kartta takılı değil) |

Kartta HSE için 8 MHz'lik X2 kristali var (UM1472 7.11). UART ve özellikle USB, HSI'ın %1'lik kaymasına dayanamaz; hassas saat gereken her yerde HSE kullanılır. Ama 8 MHz, 168 MHz'den çok uzak; aradaki işi PLL yapar.

---

## <a name="c14-143-pll-hesabı"></a>14.3 PLL Hesabı

<b>PLL</b> (phase-locked loop), giriş frekansını bir kesirle çarpan bir devredir. Ayarı tek bir register'da:

![RM0090 7.3.2 RCC_PLLCFGR: üç formül (VCO = giriş × PLLN / PLLM, genel çıkış = VCO / PLLP, USB = VCO / PLLQ) ve register şekli; bit 27:24 PLLQ, bit 22 PLLSRC, bit 17:16 PLLP, bit 14:6 PLLN, bit 5:0 PLLM](../images/rcc/rm_pllcfgr.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.2 "RCC PLL configuration register (RCC_PLLCFGR)", s. 227</sub>

- ① Üç formül: `VCO = giriş × N / M`, `SYSCLK = VCO / P`, `USB = VCO / Q`. <b>VCO</b>, PLL'in içindeki yüksek frekanslı osilatördür; diğer iki çıkış ondan bölünür.
- ② <b>PLLM</b> (bit 5:0): girişi böler.
- ③ <b>PLLN</b> (bit 14:6): VCO çarpanı.
- ④ <b>PLLP</b> (bit 17:16): `00` = /2, `01` = /4, `10` = /6, `11` = /8. Alanın değeri bölenin kendisi değil!
- ⑤ <b>PLLSRC</b> (bit 22): PLL girişi; 0 = HSI, 1 = HSE.
- ⑥ <b>PLLQ</b> (bit 27:24): USB bölücüsü.

Register açıklamasında (RM0090 s. 227–228) her alan için bir sınır yazıyor:

| Kural | Sınır | Neden? |
|---|---|---|
| VCO girişi (giriş / M) | 1–2 MHz, <b>2 MHz önerilir</b> | Daha az titreşim (jitter) |
| VCO çıkışı | 100–432 MHz | PLL'in çalışma aralığı |
| SYSCLK (VCO / P) | en çok 168 MHz | Çekirdeğin sınırı |
| USB (VCO / Q) | <b>tam</b> 48 MHz | USB'nin şartı |

### <a name="c14-hesapla-8-mhzden-168-mhze"></a>Hesapla: 8 MHz'den 168 MHz'e

Sondan başla: USB 48 MHz, SYSCLK 168 MHz olsun. VCO ikisine de tam bölünmeli:

```text
VCO / P = 168  ve  VCO / Q = 48
P = 2  ->  VCO = 336 MHz        (100..432 aralığında)
Q = 336 / 48 = 7                (tam sayı: tamam)

M: 8 MHz / M = 2 MHz  ->  M = 4
N: 2 MHz × N = 336    ->  N = 168
```

| Alan | Değer | Register'a yazılan |
|---|---|---|
| PLLM | 4 | `4` |
| PLLN | 168 | `168 << 6` |
| PLLP | /2 | `00 << 16` |
| PLLSRC | HSE | `1 << 22` |
| PLLQ | 7 | `7 << 24` |

Toplam: `0x0740 2A04`. Bu hesabı her seferinde elle yapmak zorunda değilsin: Lab 14.2'deki küçük program bütün geçerli ayarları listeler.

---

## <a name="c14-144-bus-bölücüleri"></a>14.4 Bus Bölücüleri

SYSCLK 168 MHz olunca her bus aynı hızda çalışamaz. Sınırlar RM0090'de, `RCC_CFGR`'nin alan açıklamalarında yazıyor:

![RM0090 7.3.3 RCC_CFGR register şekli: bit 31:30 MCO2, 29:27 MCO2PRE, bit 15:13 PPRE2, 12:10 PPRE1, 7:4 HPRE, 3:2 SWS, 1:0 SW](../images/rcc/rm_cfgr.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.3 "RCC clock configuration register (RCC_CFGR)", s. 229</sub>

| | Alan | Sınır | Seçim | Sonuç |
|---|---|---|---|---|
| ③ | HPRE (AHB) | 168 MHz | `0000`: /1 | HCLK = 168 MHz |
| ② | PPRE1 (APB1) | 42 MHz | `101`: /4 | PCLK1 = 42 MHz |
| ① | PPRE2 (APB2) | 84 MHz | `100`: /2 | PCLK2 = 84 MHz |

- ④ <b>SW</b> (bit 1:0): saat kaynağını seçer; `00` HSI, `01` HSE, `10` PLL. <b>SWS</b> (bit 3:2) aynı kodlarla <b>şu an</b> hangi kaynağın kullanıldığını söyler. SW'ye yazmak isteğindir; geçiş SWS değişince tamamlanmıştır.
- ⑤ <b>MCO2</b> ve bölücüsü: [14.8](#c14-148-saati-ölçmek-mco).

Bölücü alanlarının kodlaması da "değer = bölen" değil: PPRE'de `0xx` bölme yok, `100` /2, `101` /4, `110` /8, `111` /16.

<b>Zamanlayıcıların ×2 kuralı.</b> Saat ağacındaki ⑥: APB bölücüsü 1'den büyükse o bus'taki zamanlayıcıların saati APB saatinin iki katıdır. Bizim ayarda:

| Bus | PCLK | Zamanlayıcı saati |
|---|---|---|
| APB1 (TIM2–7, 12–14) | 42 MHz | <b>84 MHz</b> |
| APB2 (TIM1, 8–11) | 84 MHz | <b>168 MHz</b> |

Bölüm 19'da zamanlayıcı hesabı yaparken PCLK1'i değil 84 MHz'i kullanacağız. Bu kural unutulursa bütün süreler iki kat yanlış çıkar.

---

## <a name="c14-145-flash-bekleme-durumları"></a>14.5 Flash Bekleme Durumları

Flash, 168 MHz'lik bir çekirdeğe yetişecek kadar hızlı okunamaz. Çekirdek hızlandıkça Flash'tan her okumada birkaç saat çevrimi beklemesi gerekir. Bu beklemelere <b>wait state</b> (WS) denir:

![RM0090 Table 11: bekleme durumu sayısı ve HCLK aralıkları; 2,7-3,6 V sütununda 0 WS 30 MHz'e kadar, 5 WS 150 < HCLK ≤ 168](../images/rcc/rm_flash_ws.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 3.5.1, Table 11 "Number of wait states according to CPU clock (HCLK) frequency", s. 81</sub>

- ① Kartın besleme gerilimi 3 V; bu sütunu kullanıyoruz.
- ② 150 < HCLK ≤ 168 MHz için <b>5 WS</b>: her Flash okuması 6 çevrim sürer.

Ayar `FLASH_ACR`'de (RM0090 3.9.1, adres `0x4002 3C00`):

| Bit | Ad | Ne yapar? |
|---|---|---|
| 2:0 | `LATENCY` | Bekleme durumu sayısı: `5` |
| 8 | `PRFTEN` | Önden okuma: sıradaki komutları önceden getirir |
| 9 | `ICEN` | Komut önbelleği |
| 10 | `DCEN` | Veri önbelleği |

Bu üç bit (ART hızlandırıcısı, [12.6](#c12-126-bus-matrisi-kim-neye-erişir)) bekleme durumlarının çoğunu gizler; düz kodda çekirdek neredeyse beklemeden çalışır.

> [!WARNING]
> Sıra önemli: <b>Önce</b> bekleme durumunu artır, <b>sonra</b> hızlan. Tersini yaparsan çekirdek bir an için Flash'ın yetişemediği hızda okur; okunan komutlar bozuk olur ve program HardFault'a düşer. Yavaşlarken sıra tersine döner: önce yavaşla, sonra bekleme durumunu azalt.

Gerilim ölçeği (PWR'ın `VOS` biti) 168 MHz için "Scale 1" olmalı; STM32F407'de reset değeri zaten budur (RM0090 5.4.1), dokunmuyoruz.

---

## <a name="c14-146-adım-adım-168-mhz"></a>14.6 Adım Adım 168 MHz

Son parça `RCC_CR`: kaynakları açan ve hazır olduklarını söyleyen register.

![RM0090 7.3.1 RCC_CR register şekli: bit 25 PLLRDY, 24 PLLON, bit 19 CSSON, bit 17 HSERDY, 16 HSEON](../images/rcc/rm_cr.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.1 "RCC clock control register (RCC_CR)", s. 225</sub>

- ① <b>HSEON</b> (bit 16): HSE'yi açar. <b>HSERDY</b> (bit 17, salt okunur): kristal oturdu, frekans kararlı.
- ② <b>PLLON</b> (bit 24): PLL'i açar. <b>PLLRDY</b> (bit 25): PLL kilitlendi, çıkışı kullanılabilir.
- ③ <b>CSSON</b> (bit 19): saat güvenlik sistemi ([14.9](#c14-149-clock-security-system)).

"ON" bitini yazmak bir istektir; donanım hazır olunca "RDY" bitini kurar. Kristalin oturması milisaniyeler sürebilir. Bu yüzden her adımda bekleriz.

Altı adımlık sıra ([`code/14_rcc/rcc_v1/rcc.c`](../code/14_rcc/rcc_v1/rcc.c)):

```text
1. HSEON = 1        -> HSERDY'yi bekle
2. RCC_PLLCFGR      M=4, N=168, P=/2, HSE, Q=7   (PLL kapalıyken)
3. PLLON = 1        -> PLLRDY'yi bekle
4. FLASH_ACR        5 WS + önbellekler           (hızlanmadan önce!)
5. RCC_CFGR         AHB /1, APB1 /4, APB2 /2
6. SW = PLL         -> SWS = PLL olana kadar bekle
```

### <a name="c14-kod"></a>Kod

```c
static int wait_set(volatile uint32_t *reg, uint32_t mask)
{
    for (uint32_t i = 0; i < TIMEOUT; i++) {
        if (*reg & mask) {
            return 1;
        }
    }
    return 0;
}

rcc_status_t rcc_init_168mhz(void)
{
    /* 1. HSE'yi aç ve kristalin oturmasını bekle */
    RCC->CR |= RCC_CR_HSEON_Msk;                            /* HSEON = 1 */
    if (!wait_set(&RCC->CR, RCC_CR_HSERDY_Msk)) {           /* HSERDY = 1 ? */
        RCC->CR &= ~RCC_CR_HSEON_Msk;
        return RCC_ERR_HSE;                                 /* HSI ile devam */
    }

    /* 2. PLL'i ayarla (PLL kapalıyken yazılmalı; reset sonrası kapalı) */
    RCC->PLLCFGR = (PLL_M << RCC_PLLCFGR_PLLM_Pos)          /* PLLM = 4   */
                 | (PLL_N << RCC_PLLCFGR_PLLN_Pos)          /* PLLN = 168 */
                 | (((PLL_P / 2u) - 1u) << RCC_PLLCFGR_PLLP_Pos)   /* PLLP = 00: /2 */
                 | RCC_PLLCFGR_PLLSRC_Msk                   /* PLLSRC = 1: HSE */
                 | (PLL_Q << RCC_PLLCFGR_PLLQ_Pos);         /* PLLQ = 7   */

    /* 3. PLL'i aç ve kilitlenmesini bekle */
    RCC->CR |= RCC_CR_PLLON_Msk;                            /* PLLON = 1 */
    if (!wait_set(&RCC->CR, RCC_CR_PLLRDY_Msk)) {           /* PLLRDY = 1 ? */
        return RCC_ERR_PLL;
    }

    /* 4. Flash'ı yeni hıza hazırla: hızlanmadan ÖNCE */
    FLASH->ACR = (5u << FLASH_ACR_LATENCY_Pos)              /* LATENCY = 5 WS */
               | FLASH_ACR_PRFTEN_Msk                       /* PRFTEN = 1 */
               | FLASH_ACR_ICEN_Msk                         /* ICEN = 1 */
               | FLASH_ACR_DCEN_Msk;                        /* DCEN = 1 */
    if ((FLASH->ACR & FLASH_ACR_LATENCY_Msk) != (5u << FLASH_ACR_LATENCY_Pos)) {
        return RCC_ERR_SWITCH;                              /* yazma etkili olmadı */
    }

    /* 5. Bus bölücüleri: AHB /1, APB1 /4, APB2 /2 */
    RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_HPRE_Msk | RCC_CFGR_PPRE1_Msk | RCC_CFGR_PPRE2_Msk))
              | (0x0u << RCC_CFGR_HPRE_Pos)                 /* HPRE  = 0000: /1 */
              | (0x5u << RCC_CFGR_PPRE1_Pos)                /* PPRE1 = 101:  /4 */
              | (0x4u << RCC_CFGR_PPRE2_Pos);               /* PPRE2 = 100:  /2 */

    /* 6. Saat kaynağını PLL yap ve değişmesini bekle */
    RCC->CFGR = (RCC->CFGR & ~RCC_CFGR_SW_Msk) | (RCC_CFGR_SW_PLL << RCC_CFGR_SW_Pos);
    for (uint32_t i = 0; i < TIMEOUT; i++) {
        if (((RCC->CFGR & RCC_CFGR_SWS_Msk) >> RCC_CFGR_SWS_Pos) == RCC_CFGR_SW_PLL) {
            return RCC_OK;                                  /* SWS = 10: PLL */
        }
    }
    return RCC_ERR_SWITCH;
}
```

Tasarım kararları:

- <b>Her bekleme sınırlı.</b> `while (!(RCC->CR & RCC_CR_HSERDY_Msk));` yazmak kolay, ama kristal lehimlenmemiş veya bozuksa program sonsuza kadar orada kalır ve kart "ölü" görünür. `wait_set` belli bir süre sonra vazgeçer; fonksiyon hata kodu döndürür, kart HSI ile çalışmaya devam eder.
- <b>Hata kodu döndürür, durmaz.</b> Ne yapılacağına uygulama karar verir: LED yakmak, hata kaydetmek, yavaş çalışmaya devam etmek.
- <b>`RCC_PLLCFGR`'ye `=` ile yazıyoruz,</b> `|=` ile değil: Reset değeri (`0x2400 3010`) alanlarda başka değerler taşır; onları korumak istemiyoruz.

### <a name="c14-doğrula-derleyici-ne-yazdı"></a>Doğrula: derleyici ne yazdı?

Bit kaydırmalarının sonucu derleme anında hesaplanır; makine kodunda sadece sabitler kalır. Elle hesapladığımız değerlerle karşılaştıralım:

![make: rcc_demo.elf text 992 byte; objdump: .word 0x07402a04 RCC_PLLCFGR, movw r2 #1797 FLASH_ACR LATENCY=5 PRFTEN ICEN DCEN, orr.w #0x9400 RCC_CFGR PPRE1 ve PPRE2](../images/rcc/03_mini.png)

```bash
cd ~/Embedded_System/code/14_rcc/mini
make
arm-none-eabi-objdump -d rcc_demo.elf | grep -E '0x7402a04|#1797|0x9400'
```

- `0x0740 2A04`: [14.3](#c14-143-pll-hesabı)'teki toplam.
- `1797` = `0x705` = `0b111_0000_0101`: bit 10, 9, 8 (DCEN, ICEN, PRFTEN) ve `LATENCY = 5`.
- `0x9400`: PPRE2 = `100` (bit 15:13) ve PPRE1 = `101` (bit 12:10).

### <a name="c14-nereden-çağrılır"></a>Nereden çağrılır?

Saat ayarı her şeyden önce yapılmalı: SysTick, UART ve zamanlayıcıların ayarı saat frekansına bağlıdır. [13.3](#c13-133-tam-vektör-tablosu-ve-systeminit)'te bunun yerini hazırlamıştık: `SystemInit`. Uygulama kendi sürümünü yazar:

```c
void SystemInit(void)
{
    SCB_CPACR |= (0xFu << 20);          /* CP10, CP11 = 11: FPU tam erişim */
    __asm__ volatile("dsb\n\tisb");
    (void)rcc_init_168mhz();            /* main'den önce 168 MHz */
}
```

Bu bölümün mini projesi saat değişimini gözle görmek için `rcc_init_168mhz()`'i `main`'in ortasında çağırıyor.

### <a name="c14-şu-anki-saat-kaç"></a>Şu anki saat kaç?

Bir sürücü (UART, SysTick) çalışırken saat frekansını bilmelidir. Sabit yazmak yerine register'lardan hesaplamak daha güvenlidir: Saat ayarı başarısız olup HSI'da kalınırsa bile doğru değer bulunur. [`rcc_calc.c`](../code/14_rcc/rcc_v1/rcc_calc.c):

```c
void rcc_clocks_from_regs(uint32_t cfgr, uint32_t pllcfgr, rcc_clocks_t *clk)
{
    uint32_t sws = (cfgr & RCC_CFGR_SWS_Msk) >> RCC_CFGR_SWS_Pos;

    if (sws == RCC_CFGR_SW_HSE) {
        clk->sysclk = RCC_HSE_HZ;
    } else if (sws == RCC_CFGR_SW_PLL) {
        uint32_t in = (pllcfgr & RCC_PLLCFGR_PLLSRC_Msk) ? RCC_HSE_HZ : RCC_HSI_HZ;
        uint32_t m  = (pllcfgr & RCC_PLLCFGR_PLLM_Msk) >> RCC_PLLCFGR_PLLM_Pos;
        uint32_t n  = (pllcfgr & RCC_PLLCFGR_PLLN_Msk) >> RCC_PLLCFGR_PLLN_Pos;
        uint32_t p  = 2u * (((pllcfgr & RCC_PLLCFGR_PLLP_Msk) >> RCC_PLLCFGR_PLLP_Pos) + 1u);
        uint32_t vco = in / m * n;                      /* önce böl: taşma olmasın */
        clk->sysclk = vco / p;
    } else {
        clk->sysclk = RCC_HSI_HZ;                       /* reset değeri */
    }

    clk->hclk  = clk->sysclk / ahb_div((cfgr & RCC_CFGR_HPRE_Msk) >> RCC_CFGR_HPRE_Pos);
    clk->pclk1 = clk->hclk / apb_div((cfgr & RCC_CFGR_PPRE1_Msk) >> RCC_CFGR_PPRE1_Pos);
    clk->pclk2 = clk->hclk / apb_div((cfgr & RCC_CFGR_PPRE2_Msk) >> RCC_CFGR_PPRE2_Pos);
}
```

Fonksiyon register'ları kendisi okumuyor, değerlerini parametre olarak alıyor. Kartta `rcc_get_clocks()` onu `RCC->CFGR` ve `RCC->PLLCFGR` ile çağırır. Aynı fonksiyon bilgisayarda, kart olmadan test edilebilir (Lab 14.3). Donanıma dokunan kodu hesap yapan koddan ayırmak gömülü yazılımda test edilebilirliğin ilk adımıdır.

`in / m * n` sırasına dikkat: `in × n` ara sonucu bazı ayarlarda 32 biti aşar (HSI'dan 168 MHz için geçerli bir ayar olan M=16, N=336'da 16 MHz × 336 = 5,4 milyar; `uint32_t` en çok 4,29 milyar). Önce bölmek taşmayı önler; M girişi tam böldüğü sürece sonuç aynıdır.

---

## <a name="c14-147-çevre-birimi-saatini-açmak"></a>14.7 Çevre Birimi Saatini Açmak

Reset'ten sonra çevre birimlerinin çoğunun saati <b>kapalıdır</b>: Kullanılmayan birim güç harcamasın. Kitabın ilk satırından beri her programda `RCC_AHB1ENR`'de `GPIODEN`'i kurmamızın sebebi bu. Kural:

| Çevre birimi hangi bus'ta? | Saati açan register | Resetleyen register |
|---|---|---|
| AHB1 (GPIO, DMA) | `RCC_AHB1ENR` | `RCC_AHB1RSTR` |
| APB1 (USART2, I2C, TIM2–7) | `RCC_APB1ENR` | `RCC_APB1RSTR` |
| APB2 (USART1, SPI1, TIM1, ADC) | `RCC_APB2ENR` | `RCC_APB2RSTR` |

Hangi birimin hangi bus'ta olduğu RM0090 Table 1'de yazar ([12.6](#c12-126-bus-matrisi-kim-neye-erişir)).

<b>Reset register'ları.</b> `RSTR`'deki bite 1 yazıp sonra 0 yazmak çevre birimini reset değerlerine döndürür. Bir sürücünün `deinit()` fonksiyonu için ya da bir birim takıldığında (ör. I2C, Bölüm 25) kullanılır:

```c
RCC->APB1RSTR |=  (1u << 17);           /* USART2RST = 1: reset uygula */
RCC->APB1RSTR &= ~(1u << 17);           /* USART2RST = 0: bırak */
```

<b>Saat açıldıktan hemen sonra.</b> Errata belgesinde, kitap boyunca uyacağımız bir not var:

![ES0182 2.2.13: RCC'de çevre birimi saati açıldıktan sonra birimin gerçekten etkinleşmesi arasında gecikme olabilir; AHB için iki AHB çevrimi, APB için 1 + AHB/APB bölücüsü kadar çevrim; çözüm: DSB, NOP veya ilgili register'dan boş bir okuma](../images/rcc/es_rcc_delay.png)

<sub>Kaynak: ES0182 Rev 19, Bölüm 2.2.13 "Delay after an RCC peripheral clock enabling", s. 12</sub>

- ① Saati açan yazma ile birimin gerçekten çalışması arasında birkaç çevrimlik gecikme olabilir. Hemen ardından birimin register'ına yazılan değer kaybolabilir.
- ② En kolay çözüm: saati açtıktan sonra aynı register'ı bir kez okumak.

```c
RCC->AHB1ENR |= RCC_AHB1ENR_GPIODEN_Msk;    /* GPIODEN = 1 */
(void)RCC->AHB1ENR;                         /* errata 2.2.13: saat otursun */
```

`(void)` okunan değeri kullanmadığımızı söyler; `volatile` olduğu için derleyici okumayı silmez ([Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)). 16 MHz'de bu sorunla pek karşılaşılmaz; 168 MHz'de ve APB bölücüsü büyükken karşılaşılır.

---

## <a name="c14-148-saati-ölçmek-mco"></a>14.8 Saati Ölçmek: MCO

Saatin gerçekten 168 MHz olduğunu nasıl bilirsin? En doğrudan yol, saati bir pinden dışarı verip ölçmektir. Saat ağacındaki ⑦: iki <b>MCO</b> (microcontroller clock output) pini var (RM0090 7.2.10):

| Pin | Seçilebilen kaynaklar | Bölücü |
|---|---|---|
| MCO1 (PA8) | HSI, LSE, HSE, PLL | 1–5 |
| MCO2 (PC9) | SYSCLK, PLLI2S, HSE, PLL | 1–5 |

Pin en çok 100 MHz verebilir; 168 MHz'i doğrudan veremeyiz. `SYSCLK / 4 = 42 MHz` seçersek osiloskopta 42 MHz görmeliyiz. Ayar `RCC_CFGR`'nin ⑤ numaralı alanlarında; pinin de "alternate function" moduna alınması gerekir (ayrıntılar [Bölüm 15](#c15-bölüm-15--gpio-sürücüsü-ve-sürücü-tasarımı)):

```c
void rcc_mco2_sysclk(uint32_t div)
{
    uint32_t pre = (div <= 1u) ? 0u : (0x4u | (div - 2u));  /* 1 -> 0xx, 2..5 -> 100..111 */

    RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_MCO2_Msk | RCC_CFGR_MCO2PRE_Msk))
              | (0x0u << RCC_CFGR_MCO2_Pos)                 /* MCO2 = 00: SYSCLK */
              | (pre << RCC_CFGR_MCO2PRE_Pos);              /* MCO2PRE: bölen */

    /* PC9: alternate function 0 (MCO2), en yüksek hız. GPIO ayrıntıları Bölüm 15. */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOCEN_Msk;                /* GPIOCEN = 1 */
    (void)RCC->AHB1ENR;                                     /* errata 2.2.13: saat otursun */
    GPIOC->MODER   = (GPIOC->MODER & ~GPIO_MODER_Msk(9u))
                   | (GPIO_MODER_AF << GPIO_MODER_Pos(9u)); /* MODER9 = 10: AF */
    GPIOC->OSPEEDR |= (3u << 18);                           /* OSPEEDR9 = 11: çok yüksek */
    GPIOC->AFR[1]  &= ~(0xFu << 4);                         /* AFRH9 = 0000: AF0 */
}
```

RM0090, MCO kaynağını osilatörler ve PLL açılmadan önce seçmeyi öneriyor: Çalışırken değiştirmek pinde bozuk darbeler (glitch) üretebilir. Ölçüm amaçlı kullanımda bu sorun değil.

Osiloskobun yoksa ikinci yol: zaman ölçmek. Mini projede LED'in yanıp sönme hızıyla bunu kabaca yapacağız; [Bölüm 18](#c18-bölüm-18--systick-ile-zaman-tabanı)'de SysTick ile kesin olarak yapacağız.

---

## <a name="c14-149-clock-security-system"></a>14.9 Clock Security System

HSE'nin kristali çalışırken bozulursa (titreşim, lehim kopması) sistem saati durur ve program donar. <b>CSS</b> (clock security system) bunu izler (RM0090 7.2.7):

- `RCC_CR`'de `CSSON = 1` ile açılır.
- HSE durursa donanım sistem saatini <b>kendiliğinden HSI'a</b> geçirir, HSE'yi ve PLL'i kapatır.
- Bir <b>NMI</b> üretir (kapatılamayan kesme, [Bölüm 16](#c16-bölüm-16--i̇stisnalar-kesmeler-ve-nvic)). NMI işleyicisi `RCC_CIR`'deki `CSSC` bitine 1 yazıp bayrağı temizlemelidir; yoksa NMI sürekli tekrar gelir.

Program 16 MHz'de çalışmaya devam eder ama bütün hesaplar (baud rate, süreler) yanlış olur. NMI işleyicisinde güvenli bir duruma geçmek (motorları durdurmak, hatayı kaydetmek) uygulamanın işidir. Kartla deneme yaparken CSS'e ihtiyacın yok; ürünlerde açık olmalıdır.

---

## <a name="c14-1410-özet"></a>14.10 Özet

- Saat ağacı: kaynaklar (HSI, HSE) → PLL → SW anahtarı (SYSCLK) → AHB bölücüsü (HCLK) → APB bölücüleri (PCLK1, PCLK2).
- Reset sonrası SYSCLK = HSI = 16 MHz. Kartın HSE'si 8 MHz kristal.
- PLL: `VCO = giriş × N / M`, `SYSCLK = VCO / P`, `USB = VCO / Q`. Kurallar: VCO girişi 1–2 MHz (2 önerilir), VCO 100–432 MHz, USB tam 48 MHz.
- 168 MHz için M=4, N=168, P=2, Q=7. AHB /1 (168), APB1 /4 (42), APB2 /2 (84).
- APB bölücüsü 1 değilse zamanlayıcı saati APB'nin iki katı: APB1 zamanlayıcıları 84 MHz.
- 168 MHz'de Flash 5 bekleme durumu ister; önce `LATENCY`'yi artır, sonra hızlan.
- "ON" bitini yaz, "RDY" bitini <b>sınırlı süre</b> bekle; hata durumunda HSI ile devam et.
- Çevre birimi saati: `RCC_xxxENR`; açtıktan sonra register'ı bir kez oku (errata 2.2.13).

| Akılda kalsın | |
|---|---|
| PLL (8 MHz → 168 MHz) | M=4, N=168, P=2, Q=7 → `RCC_PLLCFGR = 0x0740 2A04` |
| Bus sınırları | AHB 168, APB1 42, APB2 84 MHz |
| Zamanlayıcı saati | APB bölücüsü > 1 ise ×2 |
| Flash | 168 MHz, 3,3 V → 5 WS |
| Kaynak değiştirme | `SW`'ye yaz, `SWS`'yi bekle |
| Saati ölç | MCO2 = PC9, en çok 100 MHz |

---

## <a name="c14-1411-karşılaşılabilecek-problemler"></a>14.11 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Çevre birimi hiç tepki vermiyor | Saati açılmamış veya yanlış bus'ın ENR register'ında açılmış | RM0090 Table 1'de bus'a bak; `RCC_xxxENR` |
| Saati açtıktan hemen sonraki ilk yazma kayboluyor | Errata 2.2.13 | ENR'yi bir kez oku |
| Saat ayarından hemen sonra HardFault | Flash bekleme durumu hızlanmadan önce ayarlanmamış | Önce `FLASH_ACR`, sonra `SW` |
| Kart `rcc_init`'te donuyor | Bekleme döngüsü sınırsız, HSE başlamıyor | Zaman aşımı; kristali ve lehimleri kontrol et |
| PLL kilitlenmiyor | M/N/P/Q sınır dışında veya PLL açıkken yazıldı | [14.3](#c14-143-pll-hesabı)'teki tablo; önce `PLLON = 0` |
| UART'ta anlamsız karakterler, süreler yanlış | Sürücü sabit 16 MHz varsayıyor | Frekansı `rcc_get_clocks()`'tan al |
| Zamanlayıcı süreleri tam iki kat | ×2 kuralı unutulmuş | APB bölücüsü > 1 ise zamanlayıcı saati 2 × PCLK |
| MCO pininde sinyal yok | Pin AF moduna alınmamış veya saati kapalı | `MODER = 10`, `AFR = AF0`, `GPIOCEN` |

---

## <a name="c14-1412-mini-proje"></a>14.12 Mini Proje

### <a name="c14-gereksinim"></a>Gereksinim

Saat değişimini gözle görmek: Yeşil LED aynı bekleme döngüsüyle önce 16 MHz'de 5 kez yanıp sönsün, sonra kart 168 MHz'e çıksın ve LED aynı döngüyle yanıp sönmeye devam etsin. Saat ayarı başarısız olursa kırmızı LED yansın. Hesaplanan frekanslar bir değişkende tutulsun; GDB ile bakılabilsin.

### <a name="c14-kod-1"></a>Kod

[`code/14_rcc/mini/main.c`](../code/14_rcc/mini/main.c):

```c
#include "stm32f407xx.h"
#include "rcc.h"

#define LED_GREEN   12u
#define LED_RED     14u

rcc_clocks_t g_clocks;

int main(void)
{
    leds_init();

    rcc_get_clocks(&g_clocks);                              /* 16 MHz: HSI */
    for (int i = 0; i < 10; i++) {                          /* 5 kez yan-sön */
        toggle_green();
        delay(400000u);
    }

    if (rcc_init_168mhz() != RCC_OK) {
        GPIOD->BSRR = GPIO_BSRR_BS(LED_RED);                /* hata: kırmızı yan */
    }
    rcc_get_clocks(&g_clocks);                              /* 168 MHz: PLL */

    for (;;) {
        toggle_green();
        delay(400000u);                                     /* aynı döngü, ~10 kat hızlı */
    }
}
```

Makefile iki ortak klasörü ve bu bölümün sürücüsünü kullanıyor:

```make
PLATFORM = ../../platform
DRIVERS  = ../../drivers
RCCV1    = ../rcc_v1
CFLAGS   = $(CPU) -O2 -g -std=c11 -Wall -Wextra -ffreestanding -ffunction-sections -I$(RCCV1) -I$(DRIVERS)
LDFLAGS  = $(CPU) -nostdlib -T $(PLATFORM)/linker.ld -Wl,--gc-sections
SRCS     = main.c $(RCCV1)/rcc.c $(RCCV1)/rcc_calc.c $(PLATFORM)/startup.c
```

### <a name="c14-test"></a>Test

```bash
cd ~/Embedded_System/code/14_rcc/mini
make flash
```

Beklenen davranış: LED önce yaklaşık yarım saniyede bir yanıp söner (5 kez), sonra belirgin şekilde hızlanır. Hız farkı tam 168 / 16 = 10,5 kat olmaz: 168 MHz'de Flash bekleme durumları var, önbellekler bunun çoğunu gizler. Kırmızı LED yanmamalı.

GDB ile durdurup (Bölüm 35) saatlere bakabilirsin:

```text
(gdb) print g_clocks
$1 = {sysclk = 168000000, hclk = 168000000, pclk1 = 42000000, pclk2 = 84000000}
```

---

## <a name="c14-1413-teorik-değerlendirme-soruları"></a>14.13 Teorik Değerlendirme Soruları

1. Reset'ten sonra sistem saati nedir? Neden UART ve USB için HSE tercih edilir?
2. PLL'in VCO girişi neden 2 MHz seçilir? 8 MHz'lik HSE için PLLM kaç olur?
3. `RCC_PLLCFGR`'nin PLLP alanına `01` yazılırsa bölen kaçtır?
4. PCLK1 = 42 MHz iken TIM2'nin saati kaç MHz'dir? Neden?
5. HCLK = 168 MHz'de Flash için kaç bekleme durumu gerekir? Saat hızını artırırken bekleme durumu neden önce ayarlanır?
6. CSS etkinken HSE bozulursa ne olur?

### <a name="c14-cevap-anahtarı"></a>Cevap Anahtarı

1. HSI, 16 MHz. HSI bir RC osilatörüdür ve sıcaklıkla yaklaşık %1 kayar; UART'ın ve özellikle USB'nin hassas frekans şartını sağlamaz. HSE kristallidir ve çok daha kararlıdır.
2. RM0090 VCO girişini 1–2 MHz aralığında istiyor ve titreşimi azaltmak için 2 MHz'i öneriyor. 8 / M = 2 → M = 4.
3. /4. Kodlama `00` /2, `01` /4, `10` /6, `11` /8.
4. 84 MHz. APB1 bölücüsü /4, yani 1'den büyük; bu durumda zamanlayıcı saati APB saatinin iki katıdır.
5. 5 WS (2,7–3,6 V). Önce hızlanılırsa, bekleme durumu artmadan çekirdek Flash'ı yetişemeyeceği hızda okur; okunan komutlar bozulur.
6. Donanım sistem saatini HSI'a geçirir, HSE'yi ve (HSE'den besleniyorsa) PLL'i kapatır ve NMI üretir. NMI işleyicisi `RCC_CIR`'de `CSSC`'yi yazıp bayrağı temizlemeli ve uygulamayı güvenli bir duruma almalıdır.

---

## <a name="c14-1414-uygulamalı-lab-ve-kodlama-soruları"></a>14.14 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/14_rcc/lab/`](../code/14_rcc/lab/).

<b>Lab 14.1 — Saati dışarı ver.</b> Kartı 168 MHz'e çıkar ve SYSCLK / 4'ü PC9'a (MCO2) ver. Osiloskopla ölç. Saat ayarı başarısız olsaydı ne ölçerdin?

<b>Çözüm</b> ([`mco.c`](../code/14_rcc/lab/mco.c), `make mco.elf`):

```c
int main(void)
{
    (void)rcc_init_168mhz();
    rcc_mco2_sysclk(4u);                /* PC9 = SYSCLK / 4 */

    for (;;) {
    }
}
```

Beklenen: PC9'da 42 MHz. Saat ayarı başarısız olsaydı SYSCLK HSI'da kalırdı: 16 / 4 = 4 MHz. /1 seçilemez: 168 MHz pinin sınırı olan 100 MHz'i aşar.

<b>Lab 14.2 — PLL ayarı bul.</b> Giriş frekansı ve hedef SYSCLK verilince bütün geçerli M, N, P, Q değerlerini listeleyen bir host programı yaz. USB için tam 48 MHz şart olsun. Sonra şu soruları programla cevapla: 8 MHz'den 168 MHz; 25 MHz'lik kristalli bir kartta 168 MHz; 8 MHz'den 120 MHz.

<b>Çözüm</b> ([`pll_search.c`](../code/14_rcc/lab/pll_search.c), `make pll_search`): M'yi gez, VCO girişini kontrol et; her P için VCO'yu hedeften geri hesapla ve N'yi bul; USB'yi veren Q'yu ara.

```c
for (unsigned m = 2; m <= 63; m++) {
    if (in_khz % m != 0) {
        continue;                                   /* tam bölünmeyen girişi atla */
    }
    unsigned vin = in_khz / m;                      /* kHz */
    if (vin < 1000 || vin > 2000) {
        continue;
    }
    for (unsigned p = 2; p <= 8; p += 2) {
        unsigned vco = out_khz * p;                 /* SYSCLK = VCO / P */
        if (vco < 100000 || vco > 432000 || vco % vin != 0) {
            continue;
        }
        unsigned n = vco / vin;
        if (n < 50 || n > 432) {
            continue;
        }
        for (unsigned q = 2; q <= 15; q++) {
            if (vco == 48000u * q) {                /* USB tam 48 MHz */
                /* ... yazdır ... */
            }
        }
    }
}
```

![./pll_search 8 168: M=4 N=168 P=2 Q=7 VCO girişi 2 MHz önerilen, ayrıca M=5 N=210 ve M=8 N=336; ./pll_search 25 168: M=25 N=336 P=2 Q=7, VCO girişi 1 MHz](../images/rcc/01_pll_search.png)

```bash
cd ~/Embedded_System/code/14_rcc/lab
make pll_search
./pll_search 8 168
./pll_search 25 168
./pll_search 8 120
```

25 MHz'te VCO girişi en çok 1 MHz olabiliyor (25 / M = 2 MHz için M = 12,5 gerekir). 8 MHz'den 120 MHz için önerilen ayar M=4, N=120, P=2, Q=5 (VCO 240 MHz). Döngü en çok 62 × 4 × 14 adım; anında biter.

<b>Lab 14.3 — Saat hesabını test et.</b> `rcc_clocks_from_regs()`'u bilgisayarda test eden bir program yaz: reset değerleri, bizim 168 MHz ayarımız ve doğrudan HSE için sonuçları kontrol etsin.

<b>Çözüm</b> ([`clock_test.c`](../code/14_rcc/lab/clock_test.c), `make clock_test`):

```c
/* Reset: CFGR = 0 (HSI), PLLCFGR = 0x2400 3010 (RM0090 7.3.2) */
check("reset (HSI)", 0x00000000u, 0x24003010u, 16000000u, 16000000u, 16000000u);

/* Bizim ayar: M=4, N=168, P=2 (00), HSE, Q=7; SWS=PLL, PPRE1=/4, PPRE2=/2 */
uint32_t pll  = (4u << RCC_PLLCFGR_PLLM_Pos) | (168u << RCC_PLLCFGR_PLLN_Pos)
              | RCC_PLLCFGR_PLLSRC_Msk | (7u << RCC_PLLCFGR_PLLQ_Pos);
uint32_t cfgr = (RCC_CFGR_SW_PLL << RCC_CFGR_SWS_Pos)
              | (0x5u << RCC_CFGR_PPRE1_Pos) | (0x4u << RCC_CFGR_PPRE2_Pos);
check("HSE + PLL (rcc_init)", cfgr, pll, 168000000u, 42000000u, 84000000u);
```

![make clock_test ve ./clock_test: reset (HSI) 16/16/16/16 MHz OK, HSE + PLL 168/168/42/84 MHz OK, HSE 8/8/8/8 MHz OK, Hepsi geçti](../images/rcc/02_clock_test.png)

```bash
make clock_test
./clock_test
```

Aynı `rcc_calc.c` hem kartta hem bilgisayarda derleniyor; başlık dosyasındaki bit tanımları iki tarafta da aynı. Donanım olmadan yazılan bu test, kartta saatlerin neden yanlış göründüğünü ararken ilk elenecek şüpheliyi ortadan kaldırır.

---

## <a name="c14-1415-mülakat-soruları-ve-cevapları"></a>14.15 Mülakat Soruları ve Cevapları

<b>S1. Bir çevre birimine yazıyorsun ama hiçbir şey olmuyor. İlk neye bakarsın?</b>

<b>İdeal cevap:</b> Saatine. STM32'de çevre birimlerinin saati reset'ten sonra kapalıdır; `RCC_AHB1ENR`/`APB1ENR`/`APB2ENR`'deki bit kurulmadan register'larına yazılanlar etkisizdir ve okunanlar 0 gelir. Birimin hangi bus'ta olduğuna bakar, doğru ENR register'ında açıldığını debugger ile doğrularım. Sonra pin ayarlarına (alternate function) ve birimin kendi enable bitine bakarım. Saati açtıktan hemen sonra yazıyorsam errata'daki gecikmeyi de hatırlarım.

<b>Mülakatçı neyi ölçüyor?</b> Sistematik hata ayıklama alışkanlığını ve STM32'nin en sık karşılaşılan tuzağını bilmeni.

---

<b>S2. 8 MHz'lik kristalden 168 MHz ve USB için 48 MHz nasıl elde edilir?</b>

<b>İdeal cevap:</b> PLL ile. Önce VCO'yu ortak kat olarak seçerim: 168 × 2 = 336 MHz, 336 / 48 = 7 tam sayı. M ile girişi 2 MHz'e bölerim (M = 4; RM0090 1–2 MHz istiyor, 2 MHz titreşimi azaltır), N = 336 / 2 = 168, P = 2, Q = 7. Sınırları kontrol ederim: VCO 100–432 MHz arasında, SYSCLK ≤ 168, USB tam 48.

<b>Sık yapılan hata:</b> PLLP alanına bölenin kendisini (2) yazmak; doğrusu `00`.

---

<b>S3. Flash bekleme durumları neden gerekir? Hangi sırayla ayarlanır?</b>

<b>İdeal cevap:</b> Flash'ın okuma süresi sabittir (yaklaşık 30 ns); çekirdek hızlandıkça bir okuma birden fazla saat çevrimi sürer. Bekleme durumu sayısı bu farkı karşılar: 168 MHz'de 5 WS. Hızlanırken önce bekleme durumunu artırır, sonra saati değiştiririm; yavaşlarken tersi. Yanlış sıra, çekirdeğin Flash'ı yetişemediği hızda okumasına ve bozuk komutlara yol açar. Önden okuma ve önbellekler (ART hızlandırıcı) bu beklemelerin çoğunu gizler.

---

<b>S4. Saat frekansı ile güç tüketimi arasındaki ilişki nedir?</b>

<b>İdeal cevap:</b> CMOS devrelerde dinamik güç yaklaşık `C × V² × f`'dir: frekansla doğru orantılı artar. Bu yüzden gerekenden hızlı çalışmak pili boşa harcar. Kullanılan yöntemler: kullanılmayan çevre birimlerinin saatini kapatmak, işi bitince uyku moduna girmek, iş yükü düşükken frekansı veya bus bölücülerini düşürmek, düşük frekansta gerilim ölçeğini (VOS) azaltmak. "Hızlı çalış, erken uyu" (race to idle) çoğu zaman yavaş ve sürekli çalışmaktan daha az enerji harcar.

<b>Mülakatçı neyi ölçüyor?</b> Saat ayarını sadece "en hızlı" diye değil, enerji açısından da düşünebilmeni.

---

<b>S5. Saati değiştirmek için `while (!(RCC->CR & RCC_CR_HSERDY_Msk));` yazmanın sakıncası nedir?</b>

<b>İdeal cevap:</b> Kristal yoksa, bozuksa veya lehimi kopmuşsa bit hiç kurulmaz ve program sonsuza kadar orada kalır; kart hiçbir iz bırakmadan "ölü" görünür. Bekleme döngüsüne bir zaman aşımı koyarım, hata kodu döndürürüm ve sistem HSI ile çalışmaya devam eder; uygulama hatayı bildirir. Üründe CSS'i de açarım: HSE çalışırken bozulursa donanım HSI'a geçer ve NMI üretir.

<b>Sık yapılan hata:</b> Donanımın her zaman cevap vereceğini varsaymak.

---

<b>S6. APB1 bölücüsü 4 iken TIM2'ye 1 ms'lik bir kesme ayarlamak istiyorsun. Hangi saati kullanırsın?</b>

<b>İdeal cevap:</b> PCLK1 = 168 / 4 = 42 MHz, ama APB1 bölücüsü 1 olmadığı için zamanlayıcı saati iki katıdır: 84 MHz. 1 ms için 84 000 sayım gerekir; ör. PSC = 83 (84 MHz / 84 = 1 MHz) ve ARR = 999. PCLK1'i kullanırsam süre iki kat uzun çıkar. Saati sabit yazmak yerine RCC register'larından hesaplarım.

<b>Mülakatçı neyi ölçüyor?</b> Saat ağacındaki ×2 kuralını bilip bilmediğini; bu kural sahada çok sık unutulur.

---

## <a name="c14-1416-kaynakça"></a>14.16 Kaynakça

- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 3.5.1 ve 3.9.1 (Flash bekleme durumları, `FLASH_ACR`), 7.2 (saatler, saat ağacı, CSS, MCO), 7.3 (RCC register'ları).
- STMicroelectronics, <i>ES0182</i>, Rev 19. Bölüm 2.2.13 (çevre birimi saati açıldıktan sonra gecikme).
- STMicroelectronics, <i>UM1472</i>, Rev 9. Bölüm 7.11 (kartın saat kaynakları).
- STMicroelectronics, AN2867 <i>Guidelines for oscillator design on STM8AF/AL/S and STM32 MCUs/MPUs</i> (kristal seçimi ve yük kapasitörleri).
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı. Saat ve güç yönetimi konuları.


<div class="page-break"></div>

# <a name="c15-bölüm-15--gpio-sürücüsü-ve-sürücü-tasarımı"></a>Bölüm 15 — GPIO Sürücüsü ve Sürücü Tasarımı

> <b>Bu bölümde:</b>
> - GPIO'nun dört yapılandırma register'ını (MODER, OTYPER, OSPEEDR, PUPDR) belgeden okuyacaksın.
> - Push-pull ile open-drain, pull-up ile pull-down arasındaki farkı ve ne zaman hangisinin seçileceğini öğreneceksin.
> - Genel kapsamlı bir sürücünün nasıl tasarlandığını göreceksin: yapılandırma struct'ı, enum'lar, durum kodları, katmanlar.
> - [Bölüm 14](#c14-bölüm-14--rcc-saat-ağacı-ve-çevre-birimi-saatleri)'teki saat sürücüsünü bu kurallarla yeniden yazacak, ardından GPIO sürücüsünü yazacaksın.
> - Butonu okuyup sıçramasını (bounce) süzecek, butonla LED modları arasında geçen bir program yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 3](#c3-bölüm-3--datasheet-ve-reference-manual-okumak) — GPIO'nun iç yapısı ve AF tablosu, [Bölüm 8](#c8-bölüm-8--struct-union-bit-field-ve-register-haritalama) — struct'lar, [Bölüm 14](#c14-bölüm-14--rcc-saat-ağacı-ve-çevre-birimi-saatleri) — saat sürücüsü.

---

Kitabın başından beri LED'i `GPIOD->MODER = ...` gibi satırlarla yaktık. Her yeni programda aynı satırları yeniden yazdık; her seferinde bir bit kaydırmayı yanlış yapma riski vardı. Bu bölümde bunu bir kez ve doğru yapan bir <b>sürücü</b> yazacağız. Ama asıl konu GPIO değil, <b>sürücünün nasıl tasarlandığı</b>: Burada koyacağımız kurallar UART, SPI, I2C, zamanlayıcı ve DMA sürücülerinde aynen tekrar edecek.

## <a name="c15-151-gpioyu-hatırla"></a>15.1 GPIO'yu Hatırla

GPIO'nun iç yapısını [3.4](#c3-34-reference-manualın-anatomisi)'te RM0090 Figure 25 üzerinde gördük. Kısaca:

```text
         ┌─────────── çıkış sürücüsü (P-MOS + N-MOS) ◄── ODR ◄── BSRR
 pin ────┤
         ├─ pull-up / pull-down dirençleri (açılıp kapatılabilir)
         └─────────── giriş (Schmitt trigger) ──► IDR
```

Her portta (A–I) 16 pin var; her pinin ayarı aynı register'ların farklı bitlerindedir. Bir pin için beş soru cevaplanır:

| Soru | Register | Alan genişliği |
|---|---|---|
| Giriş mi, çıkış mı, başka bir birime mi bağlı (AF), analog mu? | `MODER` | 2 bit |
| Çıkış push-pull mu, open-drain mi? | `OTYPER` | 1 bit |
| Çıkışın kenarları ne kadar hızlı? | `OSPEEDR` | 2 bit |
| İç pull-up veya pull-down açık mı? | `PUPDR` | 2 bit |
| AF modundaysa hangi birim? | `AFRL` / `AFRH` | 4 bit |

AF numarasının datasheet'teki tablodan nasıl bulunduğunu [3.2](#c3-32-datasheetin-anatomisi)'de, `BSRR`'yi [3.5](#c3-35-register-açıklamasını-okumak)'te gördük.

---

## <a name="c15-152-yapılandırma-registerları"></a>15.2 Yapılandırma Register'ları

Dört register'ın alan açıklamaları RM0090'de art arda gelir:

![RM0090 8.4.1-8.4.4: MODERy (00 giriş, 01 çıkış, 10 alternate function, 11 analog), OTy (0 push-pull, 1 open-drain), OSPEEDRy (00 düşük, 01 orta, 10 yüksek, 11 çok yüksek hız), PUPDRy (00 yok, 01 pull-up, 10 pull-down, 11 ayrılmış)](../images/gpio/rm_gpio_cfg.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 8.4.1–8.4.4, s. 283–285</sub>

- ① <b>MODER</b>: `00` giriş (reset durumu), `01` çıkış, `10` alternate function, `11` analog (ADC/DAC pinleri, Bölüm 21).
- ② <b>OTYPER</b>: `0` push-pull (reset durumu), `1` open-drain.
- ③ <b>OSPEEDR</b>: Çıkışın 0'dan 1'e ne kadar hızlı geçtiği.
- ④ <b>PUPDR</b>: `00` dirençsiz (reset durumu), `01` pull-up, `10` pull-down, `11` kullanılmaz.

Her alanın `0` değerinin <b>reset durumu</b> olduğuna dikkat et. Sürücüyü tasarlarken bu gözlemi kullanacağız ([15.4](#c15-154-genel-kapsamlı-sürücü-tasarımı)).

### <a name="c15-push-pull-ve-open-drain"></a>Push-pull ve open-drain

| | Push-pull | Open-drain |
|---|---|---|
| 1 yazınca | P-MOS pini V<sub>DD</sub>'ye çeker: pin 3 V | Hiçbir transistör açık değil: pin <b>boşta</b> (bir dirençle yukarı çekilmeli) |
| 0 yazınca | N-MOS pini toprağa çeker | N-MOS pini toprağa çeker |
| Kullanım | LED, çoğu dijital çıkış | I2C (Bölüm 25), birden fazla çıkışın aynı hatta bağlandığı durumlar, 5 V'a çekilen hat |

Open-drain'de pin sadece 0'a çekebilir; 1'i dışarıdaki bir pull-up direnci üretir. Bu yüzden iki cihaz aynı hatta çakışmadan bağlanabilir: Biri 0 yazarsa hat 0 olur, kimse kısa devre yapmaz.

### <a name="c15-pull-up-ve-pull-down"></a>Pull-up ve pull-down

Bir giriş pini hiçbir yere bağlı değilse <b>boşta</b> (floating) kalır: Okunan değer gürültüyle 0 ile 1 arasında rastgele değişir. Butonlu bir girişte bu yüzden pin bir dirençle kararlı bir seviyeye çekilir:

- <b>Pull-up</b>: Pin normalde 1; buton pini toprağa bağlar, basınca 0 okunur.
- <b>Pull-down</b>: Pin normalde 0; buton pini V<sub>DD</sub>'ye bağlar, basınca 1 okunur.

Kartın kullanıcı butonu B1 (PA0) için dirençler kartta var ([1.5](#c1-15-stm32f4discovery-kartını-tanımak)'teki şematik): 220 kΩ'luk pull-down. İç dirence gerek yok; basılıyken 1 okunur.

### <a name="c15-hız"></a>Hız

`OSPEEDR` frekansı değil, kenarın dikliğini seçer. Dik kenar yüksek frekanslı sinyaller (SPI saati, MCO) için gerekir, ama gürültü (EMI) yayar ve hatta yansımalara yol açar. Kural: <b>İhtiyacın olan en düşük hız.</b> LED için düşük hız yeter.

---

## <a name="c15-153-okumak-ve-yazmak"></a>15.3 Okumak ve Yazmak

| İş | Register | Not |
|---|---|---|
| Pini oku | `IDR` | Bit y = pin y'nin o anki seviyesi |
| Pini 1 yap | `BSRR` bit y | Tek yazma; diğer pinlere dokunmaz |
| Pini 0 yap | `BSRR` bit y+16 | Tek yazma |
| Çıkışta ne yazdığını oku | `ODR` | Pinin gerçek seviyesi değil, istenen değer |

[5.6](#c5-56-okudeğiştiryaz-atomik-değildir)'da `ODR |= mask`'ın oku-değiştir-yaz olduğunu ve bir kesmenin araya girip aynı porttaki başka bir pini bozabileceğini gördük. `BSRR`'ye yazmak tek bir yazmadır; araya bir şey giremez. Sürücümüz pinleri hep `BSRR` ile değiştirecek.

---

## <a name="c15-154-genel-kapsamlı-sürücü-tasarımı"></a>15.4 Genel Kapsamlı Sürücü Tasarımı

[Bölüm 14](#c14-bölüm-14--rcc-saat-ağacı-ve-çevre-birimi-saatleri)'te `rcc_init_168mhz()` yazdık. Çalışıyor, ama tek bir iş yapıyor: 120 MHz istersen yeni bir fonksiyon yazman gerekir. Bir GPIO sürücüsünü de böyle yazsaydık `led_init()`, `button_init()`, `mco_pin_init()`... diye uzayıp giderdi. <b>Genel kapsamlı</b> bir sürücü, donanımın sunduğu bütün seçenekleri tek bir arayüzle verir; hangi seçeneğin kullanılacağına uygulama karar verir.

### <a name="c15-katmanlar"></a>Katmanlar

```text
uygulama   main.c            "butona basılınca yeşil LED'i yak"
               │
kart       board.h           LED_GREEN = PD12, BUTTON_USER = PA0
               │
sürücü     gpio.c, rcc.c     gpio_init(), gpio_write(), rcc_enable()
               │
aygıt      stm32f407xx.h     GPIOD->BSRR, RCC->AHB1ENR
               │
donanım    register'lar
```

Her katman sadece bir altındakini bilir. Uygulamada tek bir register adresi geçmez; sürücü hangi LED'in hangi pinde olduğunu bilmez. Kart değişirse sadece `board.h` değişir; yonga değişirse sadece sürücü ve aygıt başlığı.

### <a name="c15-sekiz-kural"></a>Sekiz kural

| # | Kural | Neden? |
|---|---|---|
| 1 | Ayar bir <b>struct</b>'tır | Altı parametreli bir fonksiyonda sırayı karıştırmak kolaydır; struct'ta her alanın adı var. Yeni bir alan eklemek eski kodu bozmaz. |
| 2 | Seçenekler <b>enum</b>'dır | `GPIO_PULL_UP` yazmak `1` yazmaktan okunaklıdır. Enum değerleri register kodlarıyla aynı seçilir: sürücü çeviri yapmadan yazar. |
| 3 | Her enum'ın <b>0 değeri reset durumudur</b> | Yazılmayan alan 0 olur ve güvenli varsayılanı alır (aşağıda). |
| 4 | Ayar <b>`const` işaretçiyle</b> verilir | Struct kopyalanmaz, sürücü onu değiştiremez. `const` bir ayar Flash'ta durur, RAM harcamaz ([Lab 13.1](#c13-1310-uygulamalı-lab-ve-kodlama-soruları)). |
| 5 | Kullanıcı <b>gerçek değerleri</b> yazar | `.apb1_div = 4` yazılır, register kodu `101`'i sürücü üretir. Kodlama kuralı tek bir yerde kalır. |
| 6 | Önce <b>doğrula</b>, sonra donanıma dokun; <b>durum kodu</b> döndür | Geçersiz bir ayar yarım uygulanmaz. Hata sessizce yutulmaz. |
| 7 | Her ad modülün <b>ön ekiyle</b> başlar | `gpio_init`, `GPIO_MODE_OUTPUT`, `rcc_enable`: C'de isim alanı yok; çakışmayı ön ek önler. |
| 8 | <b>Hesabı</b> donanımdan ayır | Register'a dokunmayan kısım bilgisayarda test edilebilir ([14.6](#c14-146-adım-adım-168-mhz)'daki `rcc_calc.c` gibi). |

### <a name="c15-yapılandırma-structı-ve-adlı-ilk-değer-verme"></a>Yapılandırma struct'ı ve adlı ilk değer verme

C99'dan beri bir struct'a alanların <b>adıyla</b> ilk değer verilebilir (designated initializer):

```c
const gpio_config_t led = {
    .mode  = GPIO_MODE_OUTPUT,
    .speed = GPIO_SPEED_LOW,
};
```

Yazılmayan alanlar (`otype`, `pull`, `af`) <b>0</b> olur. Kural 3 sayesinde 0 her alanda reset durumudur: push-pull, dirençsiz. Yani en kısa yazım bile güvenli sonuç verir:

```c
const gpio_config_t led = { .mode = GPIO_MODE_OUTPUT };   /* push-pull, düşük hız, pull yok */
```

Alanların sırası önemli değildir ve struct'a ileride yeni bir alan eklenirse bu satır değişmeden derlenmeye devam eder.

> [!TIP]
> Bir sürücünün tasarımını değerlendirmenin kolay yolu: <b>Kullanım örneğini önce yaz.</b> `gpio_init(LED_GREEN, &led); gpio_write(LED_GREEN, 1);` okunaklıysa API iyidir. Sürücünün içi ancak bundan sonra yazılır.

---

## <a name="c15-155-rcc-sürücüsünü-genelleştirmek"></a>15.5 RCC Sürücüsünü Genelleştirmek

[Bölüm 14](#c14-bölüm-14--rcc-saat-ağacı-ve-çevre-birimi-saatleri)'teki saat sürücüsünü bu kurallarla yeniden yazalım. İki iş var: saat ağacını ayarlamak ve çevre birimi saatlerini açmak. Yeni sürücü `code/drivers/`'ta; Bölüm 14'ün sürümü karşılaştırma için [`code/14_rcc/rcc_v1/`](../code/14_rcc/rcc_v1/)'de duruyor.

### <a name="c15-saat-ağacı-ayarı-bir-struct"></a>Saat ağacı ayarı bir struct

[`code/drivers/rcc.h`](../code/drivers/rcc.h):

```c
typedef enum {
    RCC_SYSCLK_HSI = 0,             /* RCC_CFGR SW kodlarıyla aynı sıra */
    RCC_SYSCLK_HSE = 1,
    RCC_SYSCLK_PLL = 2
} rcc_sysclk_t;

typedef struct {
    rcc_sysclk_t sysclk;            /* sistem saatinin kaynağı */
    rcc_pllsrc_t pll_src;           /* PLL kullanılıyorsa girişi */
    uint32_t pll_m;                 /* 2..63, VCO girişi 1..2 MHz */
    uint32_t pll_n;                 /* 50..432, VCO 100..432 MHz */
    uint32_t pll_p;                 /* 2, 4, 6, 8 */
    uint32_t pll_q;                 /* 2..15, USB için VCO / Q = 48 MHz */
    uint32_t ahb_div;               /* 1, 2, 4, 8, 16, 64, 128, 256, 512 */
    uint32_t apb1_div;              /* 1, 2, 4, 8, 16 */
    uint32_t apb2_div;              /* 1, 2, 4, 8, 16 */
} rcc_config_t;

extern const rcc_config_t RCC_CONFIG_168MHZ;    /* HSE + PLL: 168 / 42 / 84 MHz */

rcc_status_t rcc_init(const rcc_config_t *cfg);
rcc_status_t rcc_config_check(const rcc_config_t *cfg, rcc_clocks_t *clk);
```

Bölüm 14'teki ayar artık bir veri, bir fonksiyon değil:

```c
const rcc_config_t RCC_CONFIG_168MHZ = {
    .sysclk   = RCC_SYSCLK_PLL,
    .pll_src  = RCC_PLLSRC_HSE,
    .pll_m    = 4u,
    .pll_n    = 168u,
    .pll_p    = 2u,                 /* register'a 00 yazılır: kodlamayı sürücü yapar */
    .pll_q    = 7u,
    .ahb_div  = 1u,
    .apb1_div = 4u,                 /* register'a 101 */
    .apb2_div = 2u,                 /* register'a 100 */
};
```

`rcc_init_168mhz()` geriye uyumluluk için kaldı; tek satırdır: `return rcc_init(&RCC_CONFIG_168MHZ);`.

### <a name="c15-rcc_init-aynı-altı-adım-her-ayar-için"></a>rcc_init: aynı altı adım, her ayar için

[`code/drivers/rcc.c`](../code/drivers/rcc.c)'deki `rcc_init`, [14.6](#c14-146-adım-adım-168-mhz)'daki sırayı izler; farklar genelleştirmeden gelir:

```text
0. rcc_config_check()   geçersizse RCC_ERR_CONFIG; donanıma hiç dokunma
1. HSE gerekiyorsa      HSEON, HSERDY'yi bekle
2. PLL kullanılacaksa   PLL çalışırken ayarı değişmez: önce HSI'a geç, PLL'i kapat,
                        RCC_PLLCFGR'yi yaz, aç, PLLRDY'yi bekle
3. Hızlanıyorsa         LATENCY'yi ÖNCE artır     (rcc_flash_latency(hclk))
4. Bölücüler            gerçek değer -> register kodu (hpre_code, ppre_code)
5. SW                   SWS'yi bekle
6. Yavaşladıysa         LATENCY'yi SONRA azalt
```

Bekleme durumu artık sabit `5` değil, hedef HCLK'tan hesaplanıyor. RM0090 Table 11'in 2,7–3,6 V sütunu basit bir kurala uyuyor: her 30 MHz için bir bekleme durumu.

```c
uint32_t rcc_flash_latency(uint32_t hclk)
{
    return (hclk == 0u) ? 0u : (hclk - 1u) / 30000000u;    /* 0-30 -> 0 ... 150-168 -> 5 */
}
```

### <a name="c15-doğrulama-ayar-karta-gitmeden"></a>Doğrulama: ayar karta gitmeden

`rcc_config_check()` ([`rcc_calc.c`](../code/drivers/rcc_calc.c)) register'lara dokunmaz. Struct'taki her alanı RM0090'deki sınırlarla karşılaştırır ve frekansları hesaplar:

```c
        uint32_t vin = in / cfg->pll_m;
        uint32_t vco = vin * cfg->pll_n;
        if (vin < 1000000u || vin > 2000000u || vco < 100000000u || vco > 432000000u) {
            return RCC_ERR_CONFIG;                          /* RM0090 7.3.2'deki aralıklar */
        }
        clk->sysclk = vco / cfg->pll_p;
    ...
    if (clk->sysclk > SYSCLK_MAX || clk->pclk1 > PCLK1_MAX || clk->pclk2 > PCLK2_MAX) {
        return RCC_ERR_CONFIG;                              /* DS8626 Table 14 sınırları */
    }
```

Bilgisayarda birkaç ayarı deneyelim (Lab 15.3):

![./rcc_config_test: 168 MHz ve 120 MHz HSE+PLL, HSI 16 MHz ve M=8 84 MHz ayarları RCC_OK, frekanslar ve bekleme durumları; M=2 VCO girişi 4 MHz, APB1 /2, AHB /3 ve boş struct RCC_ERR_CONFIG; Hepsi geçti](../images/gpio/02_rcc_config.png)

Son satır önemli: `{ 0 }` ile bırakılmış bir struct'ın bölenleri 0'dır; `rcc_config_check` onu reddeder. Doğrulama olmasaydı `hclk / 0` ile sıfıra bölme olurdu.

### <a name="c15-çevre-birimi-saati-tek-bir-kimlik"></a>Çevre birimi saati: tek bir kimlik

[14.7](#c14-147-çevre-birimi-saatini-açmak)'de her çevre biriminin saatini açmak için hangi register'ı ve hangi biti kullanacağını bilmen gerekiyordu. Sürücü bu bilgiyi tek bir sayıda saklar: `kimlik = bus × 32 + bit`.

```c
#define RCC_PERIPH(bus, bit)   ((uint32_t)(bus) * 32u + (bit))

typedef enum {
    RCC_GPIOA  = RCC_PERIPH(RCC_BUS_AHB1, 0),
    RCC_GPIOD  = RCC_PERIPH(RCC_BUS_AHB1, 3),
    RCC_USART2 = RCC_PERIPH(RCC_BUS_APB1, 17),
    RCC_SPI1   = RCC_PERIPH(RCC_BUS_APB2, 12),
    ...
} rcc_periph_t;

void rcc_enable(rcc_periph_t periph)
{
    volatile uint32_t *reg = enr_reg((uint32_t)periph / 32u);   /* AHB1ENR, APB1ENR... */
    *reg |= 1u << ((uint32_t)periph % 32u);                 /* xxxEN = 1 */
    (void)*reg;                                             /* errata 2.2.13: saat otursun */
}
```

Uygulama artık `rcc_enable(RCC_USART2);` yazar. Bus'ı ve bit numarasını bir kez, enum'da, RM0090'ye bakarak yazdık. Errata'daki boş okuma da bir kez, sürücüde yazıldı: Unutulması imkânsız. Aynı kimlikle `rcc_disable()` ve `rcc_reset()` da çalışır (`RSTR` register'larında bitler aynı yerde).

---

## <a name="c15-156-gpio-sürücüsü"></a>15.6 GPIO Sürücüsü

### <a name="c15-arayüz"></a>Arayüz

[`code/drivers/gpio.h`](../code/drivers/gpio.h):

```c
typedef struct {
    GPIO_TypeDef *port;             /* GPIOA ... GPIOI */
    uint8_t pin;                    /* 0..15 */
} gpio_pin_t;

typedef enum {                      /* MODER kodlarıyla aynı (RM0090 8.4.1) */
    GPIO_MODE_INPUT  = 0,
    GPIO_MODE_OUTPUT = 1,
    GPIO_MODE_AF     = 2,
    GPIO_MODE_ANALOG = 3
} gpio_mode_t;

/* gpio_otype_t, gpio_speed_t, gpio_pull_t aynı düzende */

typedef struct {
    gpio_mode_t  mode;
    gpio_otype_t otype;
    gpio_speed_t speed;
    gpio_pull_t  pull;
    uint8_t      af;                /* 0..15, sadece GPIO_MODE_AF'de (DS8626 Table 9) */
} gpio_config_t;

gpio_status_t gpio_init(gpio_pin_t p, const gpio_config_t *cfg);
void gpio_toggle(gpio_pin_t p);

static inline void gpio_write(gpio_pin_t p, int value)
{
    p.port->BSRR = value ? GPIO_BSRR_BS(p.pin) : GPIO_BSRR_BR(p.pin);   /* atomik */
}

static inline int gpio_read(gpio_pin_t p)
{
    return (int)((p.port->IDR >> p.pin) & 1u);                          /* IDRy */
}
```

İki tasarım kararı:

- <b>Pin bir değer olarak geçiyor</b> (`gpio_pin_t p`, işaretçi değil). İki alanlı küçük bir struct iki register'a sığar ([11.8](#c11-118-aapcs-çağrı-kuralı)); kopyalamak işaretçiden pahalı değildir ve `gpio_write(LED_GREEN, 1)` yazımı mümkün olur. Büyük ayar struct'ı ise işaretçiyle geçiyor (kural 4).
- <b>`gpio_write` ve `gpio_read` `static inline`</b>: Başlıkta tanımlı; derleyici çağrının yerine gövdeyi koyar. Sık çağrılan, tek satırlık fonksiyonlarda fonksiyon çağrısının maliyeti ortadan kalkar ([Bölüm 10](#c10-bölüm-10--önişlemci-makrolar-ve-inline-fonksiyonlar)).

### <a name="c15-gpio_init"></a>gpio_init

[`code/drivers/gpio.c`](../code/drivers/gpio.c):

```c
gpio_status_t gpio_init(gpio_pin_t p, const gpio_config_t *cfg)
{
    int idx = port_index(p.port);
    if (idx < 0 || p.pin > 15u || cfg->af > 15u ||
        cfg->mode > GPIO_MODE_ANALOG || cfg->otype > GPIO_OTYPE_OPENDRAIN ||
        cfg->speed > GPIO_SPEED_VERYHIGH || cfg->pull > GPIO_PULL_DOWN) {
        return GPIO_ERR_PARAM;
    }

    rcc_enable((rcc_periph_t)(RCC_GPIOA + (uint32_t)idx));  /* GPIOxEN = 1 */

    GPIO_TypeDef *g = p.port;
    uint32_t pos2 = 2u * p.pin;                             /* 2 bitlik alanların konumu */

    /* AF numarasını moddan önce yaz: pin AF moduna geçtiği anda doğru birime bağlansın */
    if (cfg->mode == GPIO_MODE_AF) {
        uint32_t pos4 = 4u * (p.pin % 8u);                  /* AFRL: pin 0-7, AFRH: 8-15 */
        g->AFR[p.pin / 8u] = (g->AFR[p.pin / 8u] & ~(0xFu << pos4))
                           | ((uint32_t)cfg->af << pos4);   /* AFRy */
    }
    g->OTYPER  = (g->OTYPER & ~(1u << p.pin))
               | ((uint32_t)cfg->otype << p.pin);           /* OTy */
    g->OSPEEDR = (g->OSPEEDR & ~(3u << pos2))
               | ((uint32_t)cfg->speed << pos2);            /* OSPEEDRy */
    g->PUPDR   = (g->PUPDR & ~(3u << pos2))
               | ((uint32_t)cfg->pull << pos2);             /* PUPDRy */
    g->MODER   = (g->MODER & ~(3u << pos2))
               | ((uint32_t)cfg->mode << pos2);             /* MODERy: en son */
    return GPIO_OK;
}
```

- <b>Saati sürücü açıyor.</b> Kullanıcı `rcc_enable(RCC_GPIOD)`'yi unutamaz. Port numarası adresten hesaplanıyor: portlar `0x400` arayla dizili (RM0090 Table 1), `RCC_GPIOA`..`RCC_GPIOI` de art arda bitlerde.
- <b>Sıra bilinçli:</b> Önce AF, tip, hız ve direnç; mod en son. Mod değiştiği anda pin yeni ayarlarla çalışmaya başlar; arada yanlış bir birime veya yanlış seviyeye bağlı kalmaz.
- <b>Sadece bu pinin alanları değişiyor:</b> Her satır oku-değiştir-yaz ([5.3](#c5-53-çok-bitli-alanlar-okudeğiştiryaz)). `GPIOA` için bu hayati: PA13/PA14 debugger pinleri ([3.6](#c3-36-register-haritası-ve-adres-hesabı)).

### <a name="c15-gpio_toggle"></a>gpio_toggle

```c
void gpio_toggle(gpio_pin_t p)
{
    uint32_t mask = 1u << p.pin;
    /* ODR'yi oku, BSRR'ye yaz: diğer pinlerin ODR bitleri bu yazmadan etkilenmez */
    p.port->BSRR = (p.port->ODR & mask) ? (mask << 16) : mask;
}
```

`ODR ^= mask` yerine `BSRR` kullanılıyor: Okuma ile yazma arasında bir kesme aynı porttaki başka bir pini değiştirse bile bu yazma o pini geri almaz.

### <a name="c15-kart-başlığı"></a>Kart başlığı

Hangi LED'in hangi pinde olduğu sürücünün değil kartın bilgisidir. [`code/platform/board.h`](../code/platform/board.h):

```c
#define LED_GREEN    ((gpio_pin_t){ GPIOD, 12u })   /* LD4 */
#define LED_ORANGE   ((gpio_pin_t){ GPIOD, 13u })   /* LD3 */
#define LED_RED      ((gpio_pin_t){ GPIOD, 14u })   /* LD5 */
#define LED_BLUE     ((gpio_pin_t){ GPIOD, 15u })   /* LD6 */

#define BUTTON_USER  ((gpio_pin_t){ GPIOA, 0u })
```

`(gpio_pin_t){ GPIOD, 12u }` bir <b>bileşik değişmez</b>dir (compound literal): adı olmayan, yerinde oluşturulan bir struct değeri. Kaynak: UM1472 7.5 ve 7.6.

### <a name="c15-kullanım-ve-doğrulama"></a>Kullanım ve doğrulama

```c
const gpio_config_t out = { .mode = GPIO_MODE_OUTPUT };

gpio_init(LED_GREEN, &out);
gpio_write(LED_GREEN, 1);
```

Sürücü, register'a elle yazmaktan yavaş mı? Mini projenin makine koduna bakalım:

![make: led_modes.elf 2356 byte; nm --size-sort: gpio_toggle 0x20, rcc_enable 0x24, debounce_update 0x30, gpio_init 0xdc, rcc_config_check 0x130, rcc_init 0x1e8 byte; objdump -dS: gpio_write(leds[step % 4u], 1) satırı altı komuta açılmış, sonuncusu str r3, [r2, #24] BSRR'ye tek yazma](../images/gpio/03_mini.png)

```bash
cd ~/Embedded_System/code/15_gpio/mini
make
arm-none-eabi-nm --size-sort -S led_modes.elf | grep -E 'gpio|rcc|debounce'
arm-none-eabi-objdump -dS led_modes.elf | grep -A6 'gpio_write(leds\[step'
```

- `gpio_write` listede yok: inline olduğu için ayrı bir fonksiyon olarak var olmuyor. Çağrı, diziden port ve pin numarasını alan birkaç komut ile <b>tek bir `str`</b>'a dönüşmüş: `[r2, #24]`, yani `BSRR` (ofset `0x18`). Elle yazacağımız kodla aynı.
- `rcc_init` ve `rcc_config_check` en büyük fonksiyonlar (toplam ~800 byte) ama bir kez, açılışta çalışırlar.

---

## <a name="c15-157-buton-ve-debounce"></a>15.7 Buton ve Debounce

Mekanik bir butonun kontakları kapanırken birkaç milisaniye boyunca birbirine çarpıp ayrılır. Pin bu sürede 0 ile 1 arasında gidip gelir:

```text
          basış                                     bırakış
ham:   ___|‾|_|‾‾|_|‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾|_|‾|__|‾|________
           sıçrama (1-10 ms)                         sıçrama
süzülmüş: ______________|‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾‾|______
```

Ham sinyali sayan bir program tek basışta birden fazla "basış" görür. <b>Debounce</b> (sıçrama süzme) bu kısa değişimleri yok sayar.

### <a name="c15-algoritma-kararlılık-sayacı"></a>Algoritma: kararlılık sayacı

Sabit aralıkla (her 1 ms) pin okunur. Okuma kabul edilmiş durumdan farklıysa sayaç artar, aynıysa sıfırlanır. Sayaç bir eşiğe (20) ulaşınca yeni durum kabul edilir. Sıçrama sırasında okumalar gidip geldiği için sayaç hep sıfırlanır ve eşiğe ulaşamaz.

[`code/drivers/debounce.c`](../code/drivers/debounce.c):

```c
typedef struct {
    uint8_t state;                  /* kararlı durum: 0 veya 1 */
    uint8_t count;                  /* farklı okumaların art arda sayısı */
    uint8_t threshold;              /* durum değişimi için gereken sayı */
} debounce_t;

debounce_event_t debounce_update(debounce_t *d, int raw)
{
    uint8_t in = raw ? 1u : 0u;

    if (in == d->state) {
        d->count = 0u;                  /* kararlı durumla aynı: saymaya baştan başla */
        return DEBOUNCE_NONE;
    }
    if (++d->count < d->threshold) {
        return DEBOUNCE_NONE;           /* henüz yeterince uzun değil */
    }
    d->state = in;                      /* yeni kararlı durum */
    d->count = 0u;
    return in ? DEBOUNCE_PRESSED : DEBOUNCE_RELEASED;
}
```

Bu modül GPIO'yu hiç bilmiyor: Ham değeri parametre olarak alıyor (kural 8). Her buton kendi `debounce_t`'sini taşır; aynı kod istenen sayıda butonla çalışır. Bu, sürücülerde sık göreceğin bir desen: <b>durum bir struct'ta, fonksiyonlar o struct'ın işaretçisini alır</b>. UART sürücüsünde (Bölüm 22) aynı desenle her UART için bir "handle" struct'ı kullanacağız.

Bilgisayarda, sıçrayan bir sinyalle test edelim (Lab 15.2):

![./debounce_test: 39 ms PRESSED, 87 ms RELEASED; ham 0->1 geçişi 8, süzülmüş basış 1, bırakış 1; Geçti](../images/gpio/01_debounce.png)

Ham sinyalde 8 tane 0→1 geçişi var; süzülmüş çıktıda tek basış ve tek bırakış. Olay, sıçrama bittikten 20 ms sonra geliyor: Debounce'un bedeli bu gecikmedir. 20 ms bir insan için fark edilmez.

---

## <a name="c15-158-elektriksel-sınırlar"></a>15.8 Elektriksel Sınırlar

Sürücü doğru olsa da pinin elektriksel sınırları aşılırsa devre çalışmaz veya yanar. Ayrıntıları [3.3](#c3-33-elektriksel-karakteristikler)'te gördük; sürücü yazarken akılda tutulacaklar:

| Sınır | Değer | Pratikte |
|---|---|---|
| Pin başına akım | 8 mA (seviyeleri koruyarak), 25 mA mutlak sınır | LED'i dirençle sür; röle, motor için transistör |
| Toplam akım | 240 mA | Çok sayıda LED aynı anda |
| 5 V toleransı | Sadece FT pinler, sadece dijital modda | 5 V'luk bir hatta open-drain + FT pin |

<b>LED direnci.</b> `R = (V_pin − V_LED) / I`. Kırmızı bir LED (yaklaşık 2,0 V) için 3,0 V'tan 5 mA: `R = (3,0 − 2,0) / 0,005 = 200 Ω`; standart değer 220 Ω. Kartın LED'leri 510 Ω ile yaklaşık 2 mA çekiyor.

---

## <a name="c15-159-özet"></a>15.9 Özet

- GPIO pini dört register'la ayarlanır: `MODER` (giriş/çıkış/AF/analog), `OTYPER` (push-pull/open-drain), `OSPEEDR` (kenar hızı), `PUPDR` (iç direnç); AF modunda `AFRL`/`AFRH`.
- Her alanın 0 değeri reset durumudur. Pinler `BSRR` ile atomik olarak değiştirilir; `IDR` okunur.
- Open-drain sadece 0'a çeker; 1'i dış direnç verir (I2C, ortak hat). Boşta kalan giriş pull-up/down ister. Hız: gereken en düşük.
- Sürücü tasarımı: katmanlar (uygulama → kart → sürücü → aygıt başlığı); ayar struct'ı + enum'lar; 0 = reset durumu; `const` işaretçi; gerçek değerler; önce doğrula, durum kodu döndür; ön ekler; hesabı donanımdan ayır.
- `rcc_init(&ayar)` her geçerli saat ayarını uygular; `rcc_config_check` ayarı karta gitmeden doğrular; `rcc_enable(RCC_xxx)` bus ve biti kendisi bilir.
- `gpio_init` portun saatini açar, alanları sırayla (mod en son) ve sadece o pin için yazar. `gpio_write`/`gpio_read` inline: tek komut.
- Debounce: her 1 ms okuma, kararlı durumdan farklı okuma eşiğe kadar art arda gelirse durum değişir.

| Akılda kalsın | |
|---|---|
| Çıkış pini | `{ .mode = GPIO_MODE_OUTPUT }` |
| AF pini | `{ .mode = GPIO_MODE_AF, .af = N }`, AF numarası DS8626 Table 9 |
| Atomik yazma | `BSRR`: alt 16 bit kur, üst 16 bit temizle |
| Saati aç | `rcc_enable(RCC_GPIOx)` (gpio_init kendisi yapar) |
| Saat ayarı | `rcc_init(&RCC_CONFIG_168MHZ)` |
| Debounce | 1 ms aralık, eşik 20 |

---

## <a name="c15-1510-karşılaşılabilecek-problemler"></a>15.10 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Buton rastgele basılı/bırakılmış okunuyor | Giriş boşta (floating) | Dış direnç yoksa `GPIO_PULL_UP`/`DOWN` |
| Bir basışta birden fazla olay | Debounce yok | [15.7](#c15-157-buton-ve-debounce)'deki sayaç |
| LED'i yakınca aynı porttaki başka bir pin değişiyor | `ODR` ile oku-değiştir-yaz, araya kesme girdi | `BSRR` (`gpio_write`, `gpio_toggle`) |
| GPIOA'yı ayarladıktan sonra debugger bağlanamıyor | `MODER`'a `=` ile yazıldı, PA13/PA14 bozuldu | Sadece ilgili pinin alanını değiştir |
| Open-drain çıkış hiç 1 olmuyor | Pull-up direnci yok | Dış direnç veya `GPIO_PULL_UP` (zayıf, ~40 kΩ) |
| AF pininde sinyal yok | AF numarası yanlış, pin 8+ için `AFRL` kullanıldı | `AFR[pin / 8]` |
| `rcc_init` `RCC_ERR_CONFIG` döndürüyor | Struct'ta bir alan sınır dışında veya unutulmuş (0) | `rcc_config_check`'i host'ta dene |
| Yüksek hızlı pin çevredeki devreleri bozuyor | Gereksiz `VERYHIGH` hız, EMI | En düşük yeterli hız |

---

## <a name="c15-1511-mini-proje"></a>15.11 Mini Proje

### <a name="c15-gereksinim"></a>Gereksinim

Kullanıcı butonuyla LED modları arasında geçiş: Her basış bir sonraki moda geçsin.

| Mod | Davranış |
|---|---|
| KAPALI | Bütün LED'ler sönük |
| YEŞİL | Yeşil LED 250 ms'de bir yanıp söner |
| DÖNEN | LED'ler sırayla, her biri 250 ms yanar |
| HEPSİ | Dört LED birlikte yanıp söner |

Kodda tek bir register adresi geçmesin: sadece `board.h` ve sürücüler. Kart 168 MHz'de çalışsın.

### <a name="c15-tasarım"></a>Tasarım

Bir <b>durum makinesi</b>: Program her an bir moddadır; bir olay (basış) onu sonraki moda geçirir. Modlar bir enum'dur; son elemanı `MODE_COUNT` mod sayısını verir:

```c
typedef enum {
    MODE_OFF = 0,
    MODE_GREEN,
    MODE_CHASE,
    MODE_ALL,
    MODE_COUNT                          /* mod sayısı: sona eklenen her mod otomatik sayılır */
} led_mode_t;
```

Ana döngü her 1 ms'de bir döner: butonu debounce'tan geçirir, 250 ms'de bir animasyonu bir adım ilerletir. Zaman tabanı şimdilik kaba bir bekleme döngüsü; [Bölüm 18](#c18-bölüm-18--systick-ile-zaman-tabanı)'de SysTick ile kesinleşecek.

### <a name="c15-kod"></a>Kod

[`code/15_gpio/mini/main.c`](../code/15_gpio/mini/main.c):

```c
/* Startup main'den önce çağırır (Bölüm 13.3): FPU ve 168 MHz */
void SystemInit(void)
{
    SCB_CPACR |= (0xFu << 20);                          /* CP10, CP11 = 11: FPU */
    __asm__ volatile("dsb\n\tisb");
    (void)rcc_init(&RCC_CONFIG_168MHZ);                 /* başarısızsa HSI ile devam */
}

int main(void)
{
    const gpio_pin_t leds[4] = { LED_GREEN, LED_ORANGE, LED_RED, LED_BLUE };
    const gpio_config_t out = { .mode = GPIO_MODE_OUTPUT };     /* push-pull, düşük hız */
    const gpio_config_t in  = { .mode = GPIO_MODE_INPUT };      /* kartta dış pull-down var */

    rcc_clocks_t clk;
    rcc_get_clocks(&clk);
    s_loops_per_ms = clk.hclk / 1000u / 6u;             /* döngü başına ~6 çevrim (kaba) */

    for (uint32_t i = 0; i < 4u; i++) {
        (void)gpio_init(leds[i], &out);
    }
    (void)gpio_init(BUTTON_USER, &in);

    debounce_t button;
    debounce_init(&button, DEBOUNCE_MS, (uint8_t)gpio_read(BUTTON_USER));

    led_mode_t mode = MODE_OFF;
    uint32_t ms = 0, step = 0;

    for (;;) {
        delay_ms(1u);

        if (debounce_update(&button, gpio_read(BUTTON_USER)) == DEBOUNCE_PRESSED) {
            mode = (led_mode_t)((mode + 1u) % MODE_COUNT);      /* sonraki mod */
            ms = 0;
            step = 0;
            leds_off(leds);
        }

        if (++ms >= STEP_MS) {
            ms = 0;
            show(mode, step++, leds);
        }
    }
}
```

`show()` modu bir `switch` ile işler (`MODE_CHASE`'te `gpio_write(leds[step % 4u], 1)`). Bekleme döngüsünün sayısı sabit değil, `rcc_get_clocks()`'tan hesaplanıyor: Saat ayarı başarısız olup 16 MHz'de kalınsa bile süreler kabaca doğru kalır.

### <a name="c15-test"></a>Test

```bash
cd ~/Embedded_System/code/15_gpio/mini
make flash
```

Beklenen davranış: Açılışta LED'ler sönük. Her B1 basışında mod değişir; tek basış asla iki mod atlatmaz. Butonu basılı tutmak modu değiştirmez (sadece basma kenarı sayılıyor). Süreler kaba: 250 ms yerine 200–300 ms görülebilir.

---

## <a name="c15-1512-teorik-değerlendirme-soruları"></a>15.12 Teorik Değerlendirme Soruları

1. `MODER`'da bir pinin alanı hangi bitlerdedir? Pin 9'u alternate function moduna almak için hangi değer nereye yazılır?
2. Open-drain bir çıkışa 1 yazınca pin neden 1 olmayabilir?
3. Bir sürücünün ayar struct'ında her enum'ın 0 değerinin reset durumu olması neden önemlidir?
4. `rcc_periph_t` değeri `RCC_USART2 = 2 × 32 + 17 = 81`. `rcc_enable()` bu sayıdan register'ı ve biti nasıl bulur?
5. `gpio_write` neden `static inline`, `gpio_init` neden değil?
6. Debounce eşiği 20 ve okuma aralığı 1 ms ise bir basış en erken ne zaman algılanır? Eşik çok küçük veya çok büyük seçilirse ne olur?

### <a name="c15-cevap-anahtarı"></a>Cevap Anahtarı

1. Bit `2y+1:2y`; pin 9 için bit 19:18. `MODER9 = 10`: `MODER = (MODER & ~(3u << 18)) | (2u << 18)`. Ayrıca `AFRH`'nin 4–7. bitlerine AF numarası yazılır.
2. Open-drain'de P-MOS hiç açılmaz; 1 yazmak sadece N-MOS'u kapatır ve pin boşta kalır. Seviyeyi bir pull-up direnci belirler; direnç yoksa pin rastgele bir değerde kalır.
3. Adlı ilk değer vermede (designated initializer) yazılmayan alanlar 0 olur. 0 reset durumuysa, kullanıcının belirtmediği her seçenek güvenli ve beklenen değeri alır; yeni bir alan eklendiğinde eski kod da güvenli kalır.
4. `81 / 32 = 2` → bus 2 = APB1 → `RCC_APB1ENR`. `81 % 32 = 17` → bit 17 (`USART2EN`).
5. `gpio_write` tek bir register yazmasıdır ve sık çağrılır; inline olunca çağrı maliyeti kalkar ve kod elle yazılmış register erişimine eşit olur. `gpio_init` büyüktür ve nadiren çağrılır; inline olsaydı her çağrıldığı yere kopyalanıp kodu büyütürdü.
6. Sıçrama bittikten 20 ms sonra (20 ardışık aynı okuma). Çok küçük eşik sıçramanın bir parçasını basış sanar; çok büyük eşik tepkiyi yavaşlatır ve kısa basışları kaçırır. 10–50 ms yaygın bir aralıktır.

---

## <a name="c15-1513-uygulamalı-lab-ve-kodlama-soruları"></a>15.13 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/15_gpio/lab/`](../code/15_gpio/lab/).

<b>Lab 15.1 — Sürücüyle MCO1.</b> HSE'yi (8 MHz) MCO1 pininden (PA8) dışarı ver. Pin ayarını [14.8](#c14-148-saati-ölçmek-mco)'deki gibi elle değil, `gpio_init` ile yap. DS8626 Table 9'da PA8'in MCO1 işlevi hangi AF'de?

<b>Çözüm</b> ([`mco1.c`](../code/15_gpio/lab/mco1.c), `make mco1.elf`): AF0.

```c
const gpio_config_t mco = {
    .mode  = GPIO_MODE_AF,
    .speed = GPIO_SPEED_VERYHIGH,       /* 8 MHz kare dalga: kenarlar keskin olsun */
    .af    = 0u,                        /* AF0: MCO1 (DS8626 Table 9) */
};

RCC->CR |= RCC_CR_HSEON_Msk;                            /* HSEON = 1 */
while (!(RCC->CR & RCC_CR_HSERDY_Msk)) {                /* deneme programı: kısa yol */
}
RCC->CFGR = (RCC->CFGR & ~(RCC_CFGR_MCO1_Msk | RCC_CFGR_MCO1PRE_Msk))
          | (0x2u << RCC_CFGR_MCO1_Pos);                /* MCO1 = 10: HSE, bölme yok */

(void)gpio_init(MCO1_PIN, &mco);
```

Beş satırlık elle pin ayarı tek bir struct ve tek bir çağrıya indi; GPIOA'nın saatini açmayı unutmak artık mümkün değil. Beklenen: PA8'de 8 MHz.

<b>Lab 15.2 — Debounce'u test et.</b> `debounce.c`'yi bilgisayarda test eden bir program yaz: Kenarlarında sıçrayan bir basış-bırakış sinyalini milisaniye milisaniye ver; tam bir PRESSED ve bir RELEASED olayı beklensin. Süzülmemiş sinyalde kaç 0→1 geçişi olduğunu da yazdır.

<b>Çözüm</b> ([`debounce_test.c`](../code/15_gpio/lab/debounce_test.c), `make debounce_test`):

```c
/* 0-1 dizisi: her karakter 1 ms. Basışta 6 ms, bırakışta 5 ms sıçrama var. */
static const char *const SIGNAL =
    "0000000000"
    "1010011010"            /* basış: sıçrama */
    "1111111111111111111111111111111111111111"
    "0101100100"            /* bırakış: sıçrama */
    "0000000000000000000000000000000000000000";

    for (int ms = 0; SIGNAL[ms] != '\0'; ms++) {
        int raw = SIGNAL[ms] == '1';
        ...
        debounce_event_t ev = debounce_update(&btn, raw);
```

```bash
cd ~/Embedded_System/code/15_gpio/lab
make debounce_test
./debounce_test
```

Çıktı [15.7](#c15-157-buton-ve-debounce)'deki görüntüde. Test sinyalini bir metin olarak yazmak, yeni bir senaryo (ör. uzun sıçrama, çok kısa basış) eklemeyi tek satıra indirir.

<b>Lab 15.3 — Saat ayarlarını doğrula.</b> `rcc_config_check()`'i bilgisayarda test et: 168 MHz, 120 MHz, HSI ve 84 MHz geçerli olsun; VCO girişi 4 MHz olan, APB1'i 84 MHz yapan, var olmayan bir bölen (/3) kullanan ve boş bırakılmış (`{ 0 }`) ayarlar reddedilsin.

<b>Çözüm</b> ([`rcc_config_test.c`](../code/15_gpio/lab/rcc_config_test.c), `make rcc_config_test`):

```c
const rcc_config_t mhz120 = {           /* Lab 14.2'de bulunan ayar */
    .sysclk = RCC_SYSCLK_PLL, .pll_src = RCC_PLLSRC_HSE,
    .pll_m = 4, .pll_n = 120, .pll_p = 2, .pll_q = 5,
    .ahb_div = 1, .apb1_div = 4, .apb2_div = 2,
};

rcc_config_t bad_apb1 = mhz168;
bad_apb1.apb1_div = 2;                  /* PCLK1 = 84 MHz > 42 */

check("120 MHz (HSE+PLL)", &mhz120, RCC_OK);
check("APB1 /2", &bad_apb1, RCC_ERR_CONFIG);
```

```bash
make rcc_config_test
./rcc_config_test
```

Çıktı [15.5](#c15-155-rcc-sürücüsünü-genelleştirmek)'teki görüntüde. 120 MHz için bekleme durumu otomatik olarak 3 hesaplandı. Bir ayarın karta yüklenmeden reddedilmesi, kartta "neden açılmıyor?" diye saatler harcamaktan iyidir.

---

## <a name="c15-1514-mülakat-soruları-ve-cevapları"></a>15.14 Mülakat Soruları ve Cevapları

<b>S1. Open-drain çıkış ne zaman kullanılır?</b>

<b>İdeal cevap:</b> Open-drain çıkış hattı sadece 0'a çekebilir; 1'i bir pull-up direnci verir. Üç tipik kullanım: (1) Birden fazla cihazın aynı hattı paylaştığı durumlar (I2C'nin SDA/SCL'si, ortak kesme hattı): Biri 0 çekerse hat 0 olur, kısa devre olmaz ("wired-AND"). (2) Seviye çevirme: Pull-up farklı bir gerilime (ör. 5 V) bağlanır; pin 5 V toleranslı (FT) olmalıdır. (3) Bir hattı sadece "aktif düşük" olarak sürmek gerektiğinde. Dezavantajı: 0→1 geçişi dirençle olduğu için yavaştır.

<b>Mülakatçı neyi ölçüyor?</b> Yazılımcının pinin elektriksel tarafını bilip bilmediğini.

---

<b>S2. Bir pini atomik olarak nasıl değiştirirsin?</b>

<b>İdeal cevap:</b> STM32'de `BSRR` register'ıyla: Alt 16 bite yazılan 1'ler pinleri kurar, üst 16 bite yazılanlar temizler; 0 yazılan bitler etkilenmez. Tek bir yazma olduğu için araya kesme giremez. `ODR |= mask` ise oku-değiştir-yaz'dır: Okuma ile yazma arasında bir kesme aynı porttaki başka bir pini değiştirirse ana kod eski değeri geri yazar. Cortex-M3/M4'te bit-banding de bir seçenektir.

<b>Sık yapılan hata:</b> `volatile`'ın atomiklik sağladığını düşünmek.

---

<b>S3. (Canlı kodlama) Her 1 ms'de çağrılan bir buton debounce fonksiyonu yaz.</b>

<b>İdeal cevap:</b> Kararlılık sayacı:

```c
typedef struct { uint8_t state, count, threshold; } debounce_t;

/* 1: basıldı, -1: bırakıldı, 0: değişiklik yok */
int debounce_update(debounce_t *d, int raw)
{
    uint8_t in = raw ? 1u : 0u;
    if (in == d->state) { d->count = 0; return 0; }
    if (++d->count < d->threshold) return 0;
    d->state = in;
    d->count = 0;
    return in ? 1 : -1;
}
```

Her çağrı O(1) zaman, buton başına 3 byte bellek. Kenar durumları: Başlangıç durumu pinden okunmalı (açılışta basılıysa sahte bir olay üretilmesin); eşik 0 olmamalı; sayaç taşmaz çünkü eşikte sıfırlanıyor. Alternatifler: kaydırma register'ı (`hist = (hist << 1) | raw; if (hist == 0xFF)...`), donanımda RC filtre + Schmitt trigger, kesme ile ilk kenarı yakalayıp zamanlayıcıyla bekleme.

<b>Mülakatçı neyi ölçüyor?</b> Durumu bir struct'ta tutup çok sayıda butonla çalışabilen, test edilebilir bir çözüm yazabilmeni.

---

<b>S4. Bir sürücünün init fonksiyonu için parametre listesi mi, yapılandırma struct'ı mı kullanırsın?</b>

<b>İdeal cevap:</b> Üç-dört parametreyi geçince struct. Sebepler: Alanlar adlıdır (designated initializer), sıra karışmaz; yeni bir seçenek eklemek imzayı değiştirmez, eski kod derlenmeye devam eder; aynı ayar birden fazla yerde kullanılabilir ve `const` olarak Flash'ta durur; doğrulama tek bir yerde yapılır. Struct `const` işaretçiyle geçirilir. Enum'ların 0 değerini reset durumu seçerim ki yazılmayan alanlar güvenli olsun. Pin gibi iki alanlı küçük bir değeri ise değer olarak geçirmek daha okunaklı ve aynı hızdadır.

---

<b>S5. Donanıma bağlı bir sürücüyü kart olmadan nasıl test edersin?</b>

<b>İdeal cevap:</b> Önce hesap ve karar mantığını register erişiminden ayırırım: saat frekansı hesabı, baud rate böleni, ayar doğrulama, debounce, protokol ayrıştırma saf fonksiyonlar olur ve bilgisayarda normal birim testleriyle çalışır. Register'a dokunan ince katman için iki yol var: register struct'larının bir RAM kopyasını sahte çevre birimi olarak verip yazılan değerleri kontrol etmek, ya da donanım erişimini bir fonksiyon işaretçisi/arayüz arkasına almak. Kalan kısım kartta, otomatik test donanımıyla (HIL) doğrulanır.

<b>Mülakatçı neyi ölçüyor?</b> Test edilebilir tasarım düşüncesini; Bölüm 34'te birim test çatısıyla genişleteceğiz.

---

<b>S6. Bir giriş pinini boşta bırakmanın sakıncası nedir?</b>

<b>İdeal cevap:</b> Boşta (floating) bir giriş elektriksel gürültüyle rastgele 0 ve 1 okunur; okunan değer anlamsızdır. Ayrıca giriş tamponu ara gerilimde kaldığında iki transistörü de yarı açık kalır ve gereksiz akım çeker; düşük güç tasarımlarında bu ölçülebilir bir kayıptır. Kullanılan girişlere dış veya iç pull-up/down verilir; kullanılmayan pinler analog moda alınır (en düşük tüketim) ya da bir seviyeye çekilir.

---

## <a name="c15-1515-kaynakça"></a>15.15 Kaynakça

- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 8.3 (GPIO işlevsel tanımı), 8.4 (GPIO register'ları), 7.3 (RCC register'ları).
- STMicroelectronics, <i>DS8626</i>, Rev 12. Table 9 (alternate function), Bölüm 6.3.16 (I/O karakteristikleri).
- STMicroelectronics, <i>UM1472</i>, Rev 9. Bölüm 7.5 (LED'ler), 7.6 (butonlar).
- Jack G. Ganssle, ["A Guide to Debouncing"](https://www.ganssle.com/debouncing.htm) (sıçramanın ölçümleri ve yazılım/donanım çözümleri).
- Elecia White, <i>Making Embedded Systems</i>, 2. baskı, O'Reilly. Katmanlı tasarım, sürücü arayüzleri ve test edilebilirlik.
- James W. Grenning, <i>Test-Driven Development for Embedded C</i>, Pragmatic Bookshelf. Donanımdan ayrılmış kodu test etmek.


<div class="page-break"></div>

# <a name="c16-bölüm-16--i̇stisnalar-kesmeler-ve-nvic"></a>Bölüm 16 — İstisnalar, Kesmeler ve NVIC

> <b>Bu bölümde:</b>
> - Polling ile kesme arasındaki farkı ve bir kesmenin baştan sona yaşam döngüsünü (inactive, pending, active) göreceksin.
> - NVIC register'larını ve STM32F4'ün 4 bitlik öncelik sistemini belgeden okuyacaksın.
> - Önceliklerin iç içe geçmeyi (nesting) nasıl belirlediğini kartta, yazılımla tetiklenen iki kesmeyle deneyeceksin.
> - Struct tabanlı bir NVIC sürücüsü yazacaksın.
> - Kritik bölgeyi (PRIMASK, BASEPRI) ve kesmeyle paylaşılan veriye güvenli erişimi öğreneceksin.
>
> <b>Ön koşul:</b> [Bölüm 11](#c11-bölüm-11--arm-cortex-m4-mimarisi) — özel register'lar ve kesme girişinde stack çerçevesi, [Bölüm 13](#c13-bölüm-13--linker-script-ve-startup-i̇leri-konular) — vektör tablosu, [Bölüm 15](#c15-bölüm-15--gpio-sürücüsü-ve-sürücü-tasarımı) — sürücü tasarımı.

---

Şimdiye kadar programlarımız tek bir döngüden ibaretti: butonu sürekli okuduk, LED'i sırayla yaktık. Gerçek bir sistemde aynı anda UART'tan bayt gelir, zamanlayıcı dolar, buton basılır. Hepsini sırayla sormak yerine işlemcinin "bir şey olunca haber ver" demesi gerekir. Bu bölüm o mekanizmayı anlatıyor: <b>kesmeler</b> ve onları yöneten <b>NVIC</b>.

## <a name="c16-161-polling-ve-kesme"></a>16.1 Polling ve Kesme

<b>Polling</b> (yoklama): Ana döngü bir olayın olup olmadığını sürekli sorar.

```c
for (;;) {
    if (gpio_read(BUTTON_USER)) {   /* basıldı mı? basıldı mı? basıldı mı? */
        ...
    }
}
```

<b>Kesme</b> (interrupt): Olay olunca donanım işlemciyi o an yaptığı işten alıkoyar, olaya ayrılmış fonksiyonu (<b>ISR</b>, interrupt service routine; Cortex-M'de "handler" da denir) çalıştırır, sonra kaldığı yere döner.

| | Polling | Kesme |
|---|---|---|
| Tepki süresi | Döngünün bir turu kadar; döngü uzadıkça kötüleşir | Sabit ve kısa: Cortex-M4'te 12 çevrim |
| İşlemci zamanı | Olay yokken de sorar, harcar | Olay yokken başka iş yapar veya uyur |
| Kodun yapısı | Basit, sıralı | ISR ile ana kod arasında paylaşılan veri: dikkat ister |
| Ne zaman? | Çok sık ve düzenli olaylar, basit programlar | Seyrek, öngörülemeyen, zamanı kritik olaylar |

İkisi birbirinin rakibi değildir. Tipik bir gömülü program kesmede sadece olayı kaydeder ve ana döngüde işler ([16.9](#c16-169-isr-yazma-kuralları)).

---

## <a name="c16-162-i̇stisna-modeli"></a>16.2 İstisna Modeli

Cortex-M'de kesmeler daha genel bir kavramın parçasıdır: <b>istisna</b> (exception). Normal akışı kesen her şey bir istisnadır: reset, hata (fault), sistem çağrısı ve çevre birimi kesmeleri.

![PM0214 Table 17: istisna numarası ve IRQ numarası sütunları; Reset -3, NMI -2, HardFault -1 sabit öncelikli; MemManage, BusFault, UsageFault, SVCall, PendSV ayarlanabilir öncelikli](../images/nvic/pm_exc_table.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.3.2, Table 17 "Properties of the different exception types", s. 38</sub>

- ① <b>Reset, NMI, HardFault</b>: Öncelikleri sabit ve negatif (−3, −2, −1). Ayarlanabilen her önceliğin üstündedirler; kapatılamazlar.
- ② İki numara sistemi var. <b>İstisna numarası</b> vektör tablosundaki sıradır (1 Reset ... 15 SysTick, 16 ve üstü çevre birimleri); IPSR'da bu yazar ([11.3](#c11-113-özel-registerlar)). <b>IRQ numarası</b> = istisna numarası − 16: Çevre birimi kesmeleri 0'dan başlar, çekirdeğinkiler negatiftir. NVIC register'ları IRQ numarasıyla çalışır.

Tablonun devamında SysTick (istisna 15, IRQ −1) ve çevre birimi kesmeleri (IRQ 0, 1, 2...) var. STM32F407'nin 82 kesmesinin listesi [13.3](#c13-133-tam-vektör-tablosu-ve-systeminit)'te gördüğümüz RM0090 Table 62'dir.

| İstisna | Ne zaman? | Kitapta |
|---|---|---|
| Reset | Açılış, reset butonu, watchdog | [Bölüm 13](#c13-bölüm-13--linker-script-ve-startup-i̇leri-konular) |
| NMI | Kapatılamayan kesme: saat arızası (CSS) | [14.9](#c14-149-clock-security-system) |
| HardFault, MemManage, BusFault, UsageFault | Hatalı bellek erişimi, geçersiz komut, sıfıra bölme | Bölüm 29 |
| SVCall, PendSV | İşletim sistemi çağrısı ve görev değiştirme | Bölüm 31 |
| SysTick | Çekirdeğin zamanlayıcısı | [Bölüm 18](#c18-bölüm-18--systick-ile-zaman-tabanı) |
| IRQ 0–81 | Çevre birimleri: EXTI, TIM, USART, DMA... | [Bölüm 17](#c17-bölüm-17--exti-harici-kesmeler) ve sonrası |

Bu numaralar kodda tek bir enum'da: `IRQn_t` ([`code/drivers/stm32f407xx.h`](../code/drivers/stm32f407xx.h)). 82 satırı elle yazmak yerine [`tools/gen_irqn.py`](../tools/gen_irqn.py) onları startup'taki vektör tablosundan üretiyor; iki liste her zaman aynı sırada kalıyor.

```c
typedef enum {
    /* Cortex-M istisnaları: negatif */
    NonMaskableInt_IRQn           = -14,
    HardFault_IRQn                = -13,
    ...
    SysTick_IRQn                  = -1,
    /* STM32F407 çevre birimi kesmeleri */
    WWDG_IRQn                     = 0,
    ...
    EXTI0_IRQn                    = 6,
    TIM2_IRQn                     = 28,
    USART2_IRQn                   = 38,
    ...
    FPU_IRQn                      = 81
} IRQn_t;
```

Adlar CMSIS'tekilerle aynı: ST'nin örneklerinde gördüğün `TIM2_IRQn` burada da aynı anlamda.

---

## <a name="c16-163-bir-kesmenin-yaşam-döngüsü"></a>16.3 Bir Kesmenin Yaşam Döngüsü

Her istisna dört durumdan birindedir:

![PM0214 2.3.1: Inactive, Pending (çevre birimi veya yazılım isteği; işlemcinin hizmetini bekliyor), Active (hizmet ediliyor; bir işleyici başka bir işleyiciyi kesebilir, ikisi de active olur), Active and pending](../images/nvic/pm_exc_states.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.3.1 "Exception states", s. 37</sub>

- ① <b>Pending</b> (bekliyor): Çevre birimi veya yazılım kesme istedi, işlemci henüz başlamadı. Kesme kapalıysa veya daha öncelikli bir iş sürüyorsa burada bekler.
- ② <b>Active</b> (etkin): İşleyici çalışıyor. Not: Bir işleyici başka bir işleyiciyi kesebilir; o zaman <b>ikisi birden</b> active'dir. Mini projede bunu ölçeceğiz.

Bir kesmenin baştan sona yolculuğu:

```text
 çevre birimi       NVIC                     çekirdek
 ────────────       ────                     ────────
 olay (ör. bayt     ISPR'da bit 1  ──►  öncelik yeterli mi, açık mı (ISER)?
 geldi), bayrak     (pending)                │ evet
 kurulur                                     ▼
                                     stack çerçevesi yazılır (11.6)
                    IABR'de bit 1  ◄──  vektör tablosundan adres okunur
                    pending silinir          │
                    (active)                 ▼
                                     ISR çalışır: çevre biriminin
 bayrak temizlenir  ◄─────────────── bayrağını temizler, işini yapar
                                             │ bx lr (EXC_RETURN)
                    IABR'de bit 0  ◄──  çerçeve geri yüklenir,
                    (inactive)            kesilen koda dönülür
```

Stack çerçevesi ve EXC_RETURN [11.6](#c11-116-kesme-girişinde-stack-çerçevesi-ve-exc_return)'da anlatıldı. Buradaki yeni bilgi <b>bayrak</b>: Çevre birimi bir olayı kendi durum register'ındaki bir bitle bildirir ve isteği o bit 1 olduğu sürece sürdürür. ISR bayrağı temizlemezse çıkar çıkmaz kesme yeniden pending olur ve program sonsuza kadar ISR'a girip çıkar; ana döngü bir daha hiç çalışmaz.

---

## <a name="c16-164-nvic-registerları"></a>16.4 NVIC Register'ları

<b>NVIC</b> (nested vectored interrupt controller) çekirdeğin bir parçasıdır, ST'nin değil: Register'ları PM0214'de anlatılır ve her Cortex-M4'te aynı adrestedir.

![PM0214 Table 45 NVIC register özeti: 0xE000E100 ISER0-7, 0xE000E180 ICER0-7, 0xE000E200 ISPR0-7, 0xE000E280 ICPR0-7, 0xE000E300 IABR0-7, 0xE000E400 IPR0-59, 0xE000EF00 STIR](../images/nvic/pm_nvic_regs.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.3, Table 45 "NVIC register summary", s. 208</sub>

- ① <b>ISER</b> (set-enable) ve <b>ICER</b> (clear-enable): kesmeyi aç, kapat.
- ② <b>ISPR</b> (set-pending) ve <b>ICPR</b> (clear-pending): kesmeyi yazılımla bekliyor yap, bekleyeni sil.
- ③ <b>IABR</b> (active bit): kesme şu an çalışıyor mu? Salt okunur gibi kullanılır.
- ④ <b>IPR</b>: her kesmenin önceliği.

ISER'den IABR'ye kadar her register grubu 8 adet 32 bitlik register'dır: her bit bir IRQ. IRQ `n`'nin yeri:

```text
register = n / 32       bit = n % 32
TIM2  (28):  ISER[0], bit 28
USART2 (38): ISER[1], bit 6
```

<b>"1 yaz" register'ları.</b> ISER, ICER, ISPR ve ICPR'de 0 yazılan bitler değişmez; 1 yazılan bit etkilenir. Bu yüzden oku-değiştir-yaz gerekmez, gerekmemesi de iyidir: Tek bir yazma atomiktir ([5.6](#c5-56-okudeğiştiryaz-atomik-değildir)). Kesmeyi kapatmak için ISER'e 0 yazmak işe yaramaz; ICER'e 1 yazılır.

```c
NVIC->ISER[28 / 32] = 1u << (28 % 32);     /* TIM2'yi aç: |= değil, = */
```

### <a name="c16-öncelik-8-bitin-4ü"></a>Öncelik: 8 bitin 4'ü

![PM0214 Table 47 NVIC_IPRx: her alan 0-255 arası öncelik tutar, küçük değer yüksek önceliktir; işlemci her alanın sadece bit 7:4'ünü uygular, bit 3:0 sıfır okunur ve yazılanlar yok sayılır](../images/nvic/pm_ipr.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.3.7, Table 47 "NVIC_IPRx bit assignment", s. 215</sub>

- ① Her IRQ'nun 8 bitlik bir öncelik alanı var, ama STM32F4'te sadece <b>üst 4 biti</b> gerçek: 16 seviye. Alt 4 bite yazılanlar kaybolur.

İki sonucu var:

- <b>Küçük sayı yüksek öncelik.</b> 0 en acil, 15 en sıradan.
- <b>Öncelik değeri 4 bit sola kaydırılarak yazılır.</b> Öncelik 5 → `0x50`. `IP[n] = 5` yazmak önceliği 0 yapar (alt 4 bit atılır): klasik bir hata.

Çekirdek istisnalarının (SysTick, PendSV, SVCall, fault'lar) öncelikleri NVIC'te değil SCB'nin `SHPR` register'larındadır; aynı kural geçerli. Sürücümüz ikisini de aynı fonksiyonla ayarlayacak.

---

## <a name="c16-165-öncelik-kim-kimi-keser"></a>16.5 Öncelik: Kim Kimi Keser?

Kural basit: <b>Bir kesme, sadece kendinden daha öncelikli (sayısı küçük) bir kesme tarafından kesilebilir.</b> Eşit öncelikli kesmeler birbirini kesemez; sırayla çalışırlar. Aynı anda pending olan iki kesmeden önce önceliği yüksek olan, öncelikler eşitse IRQ numarası küçük olan çalışır.

### <a name="c16-öncelik-gruplama"></a>Öncelik gruplama

Cortex-M, 4 öncelik bitini ikiye bölmeye izin verir: <b>grup önceliği</b> (preemption: kim kimi kesebilir) ve <b>alt öncelik</b> (subpriority: sadece aynı anda bekleyenlerin sırası). Bölme noktası `SCB_AIRCR`'nin PRIGROUP alanındadır:

![PM0214 Table 51: PRIGROUP 0b0xx satırı işaretli; grup önceliği bit 7:4, alt öncelik yok, 16 grup önceliği; altında 0b100 ... 0b111 satırları 8/2, 4/4, 2/8, 0/16 bölmeleri](../images/nvic/pm_prigroup.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.4.5, Table 51 "Priority grouping", s. 229</sub>

- ① Reset değeri PRIGROUP = 0: Dört bitin hepsi grup önceliği, alt öncelik yok. 16 seviye; her seviye bir alttakini kesebilir.

Kitapta bu varsayılanı kullanıyoruz. Alt öncelik kafa karıştırır ve kazancı azdır; FreeRTOS da bütün bitlerin grup önceliği olmasını ister (Bölüm 32). Bir öncelik değeri artık tek bir sayıdır: 0–15.

### <a name="c16-öncelikleri-nasıl-seçersin"></a>Öncelikleri nasıl seçersin?

| Kesme türü | Öncelik | Neden? |
|---|---|---|
| Güvenlik: aşırı akım, acil durdurma | 0–2 | Her şeyi kesebilmeli |
| Kaçırılırsa veri kaybolan: UART alma, hızlı ADC | 3–6 | Tampon taşmadan hizmet edilmeli |
| Zaman tabanı: SysTick, zamanlayıcılar | 7–10 | Düzenli ama birkaç µs gecikmeye dayanır |
| Yavaş, kullanıcıya dönük: buton, LED | 11–15 | Milisaniyeler önemsiz |

Ölçüt "önemli olan" değil, <b>ne kadar beklemeye dayanabildiğidir</b>. Önemli ama yavaş bir iş (ör. dosyaya yazmak) ana döngüde yapılır.

---

## <a name="c16-166-tail-chaining-ve-kesme-gecikmesi"></a>16.6 Tail-Chaining ve Kesme Gecikmesi

Kesmeye girmek ve çıkmak ücretsiz değildir: Çerçeveyi yazmak ve geri okumak zaman alır. NVIC iki yöntemle bu süreyi kısaltır:

![PM0214 2.3.7: Tail-chaining, bir işleyici bittiğinde bekleyen bir istisna varsa stack geri yüklenmeden yeni işleyiciye geçilir; Late-arriving, çerçeve yazılırken daha öncelikli bir istisna gelirse işlemci ona geçer, çerçeve aynı olduğu için yazma kesintisiz sürer](../images/nvic/pm_tailchain.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.3.7 "Exception entry and return", s. 42</sub>

- ① <b>Tail-chaining</b>: Bir ISR bittiğinde başka bir kesme bekliyorsa, çerçeve geri yüklenip yeniden yazılmaz; doğrudan ikinci ISR'a geçilir.
- ② <b>Late-arriving</b>: Düşük öncelikli bir kesme için çerçeve yazılırken yüksek öncelikli biri gelirse, aynı çerçeve kullanılır ve önce yüksek öncelikli ISR çalışır.

Yaklaşık süreler (Cortex-M4, Flash bekleme durumu yokken):

| Olay | Çevrim |
|---|---|
| Kesme girişi (istek → ISR'ın ilk komutu) | 12 |
| Tail-chaining (bir ISR'dan diğerine) | 6 |

168 MHz'de 12 çevrim yaklaşık 70 ns. Gerçek gecikme bundan uzundur: Daha öncelikli bir ISR çalışıyorsa veya ana kod kesmeleri kapatmışsa (kritik bölge), istek o süre boyunca pending kalır. Bu yüzden <b>en uzun kritik bölge ve en uzun yüksek öncelikli ISR</b>, sistemdeki en kötü kesme gecikmesini belirler.

---

## <a name="c16-167-nvic-sürücüsü"></a>16.7 NVIC Sürücüsü

[15.4](#c15-154-genel-kapsamlı-sürücü-tasarımı)'teki kurallarla bir NVIC sürücüsü yazalım. [`code/drivers/nvic.h`](../code/drivers/nvic.h):

```c
#define NVIC_PRIO_LOWEST   ((1u << NVIC_PRIO_BITS) - 1u)    /* 15 */

typedef struct {
    uint8_t priority;               /* 0..15; 0 = en yüksek (reset değeri) */
    uint8_t enable;                 /* 1: ayardan sonra kesmeyi aç; 0: kapalı bırak */
} nvic_irq_config_t;

nvic_status_t nvic_irq_init(IRQn_t irq, const nvic_irq_config_t *cfg);
nvic_status_t nvic_set_priority(IRQn_t irq, uint32_t priority);
uint32_t nvic_get_priority(IRQn_t irq);

void nvic_enable(IRQn_t irq);
void nvic_disable(IRQn_t irq);
void nvic_set_pending(IRQn_t irq);
void nvic_clear_pending(IRQn_t irq);
int  nvic_is_pending(IRQn_t irq);
int  nvic_is_active(IRQn_t irq);
```

Kullanım:

```c
const nvic_irq_config_t cfg = { .priority = 5, .enable = 1 };
nvic_irq_init(TIM2_IRQn, &cfg);
```

Kurallar sürücüde nasıl karşılık buldu?

- <b>Gerçek değer:</b> Kullanıcı önceliği 0–15 yazar; 4 bit kaydırmayı sürücü yapar. `IP[n] = 5` hatası yapılamaz.
- <b>0 = reset durumu:</b> `{ 0 }` "öncelik 0, kapalı" demektir: reset sonrası durum.
- <b>Doğrulama:</b> Geçersiz IRQ numarası veya 15'ten büyük öncelik `NVIC_ERR_PARAM` döndürür; donanıma dokunulmaz.
- <b>Kimlik bir enum:</b> `IRQn_t`. Negatif değerler çekirdek istisnalarıdır; `nvic_set_priority(SysTick_IRQn, 15)` SCB'deki doğru byte'ı bulur.

[`code/drivers/nvic.c`](../code/drivers/nvic.c)'nin çekirdeği:

```c
#define REG(irq)   ((uint32_t)(irq) >> 5)           /* n / 32 */
#define BIT(irq)   (1u << ((uint32_t)(irq) & 31u))  /* n % 32 */

nvic_status_t nvic_set_priority(IRQn_t irq, uint32_t priority)
{
    if (priority > NVIC_PRIO_LOWEST) {
        return NVIC_ERR_PARAM;
    }
    uint8_t value = (uint8_t)(priority << (8u - NVIC_PRIO_BITS));   /* bit 7:4 */

    if (valid_irq(irq)) {
        NVIC->IP[irq] = value;                              /* IP[n]: 1 byte */
    } else if (valid_sys(irq)) {
        SCB->SHP[SHP_INDEX(irq)] = value;                   /* PRI_n: 1 byte */
    } else {
        return NVIC_ERR_PARAM;                              /* NMI, HardFault: sabit öncelik */
    }
    return NVIC_OK;
}

nvic_status_t nvic_irq_init(IRQn_t irq, const nvic_irq_config_t *cfg)
{
    if (!valid_irq(irq) || cfg->priority > NVIC_PRIO_LOWEST) {
        return NVIC_ERR_PARAM;
    }
    nvic_disable(irq);                                      /* ayar sırasında gelmesin */
    nvic_clear_pending(irq);                                /* eskiden kalan istek silinsin */
    (void)nvic_set_priority(irq, cfg->priority);
    if (cfg->enable) {
        nvic_enable(irq);
    }
    return NVIC_OK;
}

void nvic_disable(IRQn_t irq)
{
    if (valid_irq(irq)) {
        NVIC->ICER[REG(irq)] = BIT(irq);                    /* CLRENA: 1 yaz */
        __DSB();                                            /* yazma tamamlansın */
        __ISB();                                            /* sonraki komut kesmesiz başlasın */
    }
}
```

İki ayrıntı:

- `IP` bir <b>byte dizisi</b> (`uint8_t IP[240]`): Her IRQ'nun öncelik alanına doğrudan, diğerlerine dokunmadan yazılır. PM0214 bu register'ların byte erişimine izin verdiğini söylüyor.
- `nvic_disable`'daki `DSB` + `ISB`: ICER'e yazma bir bus üzerinden NVIC'e gider. Bariyerler olmadan, yazmadan hemen sonraki birkaç komut sırasında kesme hâlâ gelebilir. "Kapattım" dediğin anda gerçekten kapalı olsun diye.

`nvic_irq_init` önce kesmeyi kapatır ve eski pending isteği siler. Böylece ayar yarım kalmışken veya açılıştan önceki eski bir olay yüzünden ISR çalışmaz.

---

## <a name="c16-168-kritik-bölge"></a>16.8 Kritik Bölge

Ana kod ile ISR aynı değişkeni kullanıyorsa ([6.3](#c6-63-volatile-ne-zaman-kullanılır-neyi-çözmez)), ana kodun yaptığı oku-değiştir-yaz arasına ISR girip değişkeni değiştirebilir; bir güncelleme kaybolur. Çözüm, o kısa parçayı <b>kritik bölge</b> yapmaktır: araya kesme girmemesini sağlamak.

### <a name="c16-üç-maske-registerı"></a>Üç maske register'ı

| Register | 1 yapılınca | Kullanım |
|---|---|---|
| PRIMASK | NMI ve HardFault dışında bütün kesmeler bekletilir | Genel kritik bölge (`cpsid i` / `cpsie i`) |
| BASEPRI | Önceliği bu değer ve daha düşük olanlar bekletilir; daha acil olanlar çalışır | Seçici kritik bölge, RTOS'lar |
| FAULTMASK | HardFault dahil hepsi (NMI hariç) | Nadiren; fault işleyicilerinde |

Kesmeler kapalıyken gelen istekler <b>kaybolmaz</b>: pending kalır, maske kalkınca çalışır. Kaybolan şey zamandır: kritik bölge ne kadar uzunsa kesme o kadar gecikir.

### <a name="c16-i̇ç-içe-çağrılabilen-kritik-bölge"></a>İç içe çağrılabilen kritik bölge

[`code/drivers/cm4.h`](../code/drivers/cm4.h):

```c
CM4_INLINE uint32_t crit_enter(void)
{
    uint32_t key = __get_PRIMASK();     /* kesmeler zaten kapalı mıydı? */
    __disable_irq();                    /* PRIMASK = 1 */
    return key;
}

CM4_INLINE void crit_exit(uint32_t key)
{
    __set_PRIMASK(key);                 /* eski durum: iç içe kullanımda dıştaki açar */
}
```

`__disable_irq(); ... __enable_irq();` yazmak daha kısa görünür ama bir tuzağı var: Bu parça kesmeler <b>zaten kapalıyken</b> çağrılırsa (ör. başka bir kritik bölgenin içinden), sondaki `__enable_irq()` dıştaki bölgenin korumasını erkenden kaldırır. "Kapat, sonra aç" yerine "<b>sakla, kapat, eski hale dön</b>": İçteki çağrı eski durumu (kapalı) geri yükler, kesmeleri dıştaki açar.

Kullanım:

```c
uint32_t key = crit_enter();
g_counter += delta;                     /* ISR de g_counter'ı değiştiriyor */
crit_exit(key);
```

### <a name="c16-seçici-kritik-bölge-basepri"></a>Seçici kritik bölge: BASEPRI

PRIMASK her şeyi durdurur; motoru koruyan acil kesme de bekler. Paylaşılan veriye sadece önceliği 5 ve daha düşük kesmeler dokunuyorsa, sadece onları durdurmak yeter:

```c
CM4_INLINE uint32_t crit_enter_prio(uint32_t prio)
{
    uint32_t key = __get_BASEPRI();
    __set_BASEPRI_MAX(prio << (8u - NVIC_PRIO_BITS));   /* öncelik bit 7:4'te */
    return key;
}
```

`BASEPRI_MAX`, BASEPRI'nin özel bir yazma biçimidir: Yeni değer maskeyi sadece <b>sıkılaştırıyorsa</b> yazılır. İçteki bir çağrı daha gevşek bir maske isterse dıştakinin maskesi bozulmaz. Lab 16.3'te derleyicinin ürettiği koda bakacağız.

> [!WARNING]
> BASEPRI = 0 "maske yok" demektir, "öncelik 0'a kadar maskele" değil. Öncelik 0'daki kesmeler BASEPRI ile hiçbir zaman maskelenemez; onları durdurmanın yolu PRIMASK'tır.

---

## <a name="c16-169-isr-yazma-kuralları"></a>16.9 ISR Yazma Kuralları

| Kural | Neden? |
|---|---|
| <b>Kısa tut.</b> Olayı kaydet (bayrak, sayaç, tampona bayt), işi ana döngüye bırak | ISR çalışırken düşük öncelikli her şey bekliyor |
| <b>Bayrağı temizle</b> | Yoksa ISR'dan çıkar çıkmaz yeniden girilir ([16.3](#c16-163-bir-kesmenin-yaşam-döngüsü)) |
| <b>Paylaşılan değişken `volatile`</b> | Ana kod değeri register'da tutup değişikliği görmez ([Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)) |
| <b>Paylaşılan veriye ana koddan kritik bölgeyle eriş</b> | Oku-değiştir-yaz ve 32 bitten geniş veriler bölünebilir |
| <b>Bekleme, `printf`, `malloc` yok</b> | Uzun sürer, yeniden girilemez (reentrant değil) ve ana kodun yarıda bıraktığı yapıyı bozabilir |
| <b>Adı vektör tablosundakiyle aynı</b> | Yanlış yazılan ad hata vermez; kesme `Default_Handler`'a düşer ([13.3](#c13-133-tam-vektör-tablosu-ve-systeminit)) |

Tipik desen: ISR bir bayrak kurar, ana döngü onu görür ve işi yapar.

```c
static volatile uint8_t s_button_event;

void EXTI0_IRQHandler(void)
{
    /* çevre biriminin bayrağını temizle (Bölüm 17) */
    s_button_event = 1u;                /* sadece kaydet */
}

int main(void)
{
    ...
    for (;;) {
        if (s_button_event) {
            s_button_event = 0u;
            mode_next();                /* asıl iş burada */
        }
        __WFI();                        /* başka iş yoksa bir sonraki kesmeye kadar uyu */
    }
}
```

ISR bir değer döndüremez ve parametre alamaz: Onu çağıran bir C fonksiyonu değil, donanımdır. İletişim her zaman paylaşılan değişkenlerle olur.

---

## <a name="c16-1610-özet"></a>16.10 Özet

- Kesme: Olay olunca donanım işlemciyi ISR'a yönlendirir. Polling: ana döngü olayı sürekli sorar. Tipik desen: ISR kaydeder, ana döngü işler.
- Cortex-M'de her şey bir istisnadır. IRQ numarası = istisna numarası − 16; çekirdek istisnaları negatif, çevre birimleri 0–81. `IRQn_t` enum'ı.
- Durumlar: inactive → pending → active → inactive. İç içe kesmelerde birden fazla istisna active'dir. ISR çevre biriminin bayrağını temizlemeli.
- NVIC: ISER/ICER (aç/kapat), ISPR/ICPR (bekliyor yap/sil), IABR (etkin mi?), IP (öncelik). "1 yaz" register'ları: `=` ile yazılır. IRQ n → register n/32, bit n%32.
- STM32F4'te öncelik 4 bit (bit 7:4): 0 en yüksek, 15 en düşük; değer 4 bit kaydırılıp yazılır. PRIGROUP = 0: 16 grup önceliği, alt öncelik yok.
- Sadece daha öncelikli kesme keser; eşitler sırayla çalışır. Giriş 12, tail-chaining 6 çevrim.
- Kritik bölge: "sakla, kapat, eski hale dön". PRIMASK hepsini, BASEPRI belli öncelik ve altını maskeler; BASEPRI_MAX sadece sıkılaştırır.

| Akılda kalsın | |
|---|---|
| IRQ n'yi aç | `NVIC->ISER[n / 32] = 1u << (n % 32)` |
| Öncelik p | `NVIC->IP[n] = p << 4` |
| Kim kimi keser? | Sadece sayısı daha küçük olan |
| Kritik bölge | `key = crit_enter(); ...; crit_exit(key);` |
| Seçici | `crit_enter_prio(5)`: 5..15 bekler, 0..4 çalışır |
| ISR | Kısa, bayrağı temizle, `volatile`, `printf` yok |

---

## <a name="c16-1611-karşılaşılabilecek-problemler"></a>16.11 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Kesme hiç çalışmıyor | NVIC'te açılmamış, çevre biriminde kesme biti kapalı veya işleyici adı yanlış | ISER, çevre biriminin IE biti, `nm` ile işleyicinin `T` olduğunu kontrol et |
| Program `Default_Handler`'da takılı | İşleyici yazılmamış veya adı yanlış | Adı `startup.c`'den kopyala |
| Ana döngü hiç çalışmıyor, ISR sürekli tekrar ediyor | Çevre biriminin bayrağı temizlenmiyor | ISR'ın başında bayrağı temizle |
| Öncelik ayarı etkisiz, her şey öncelik 0 gibi | Değer kaydırılmadan yazıldı (`IP[n] = 5`) | `5 << 4` veya `nvic_set_priority` |
| Seyrek görülen bozuk değerler | Paylaşılan veriye kritik bölgesiz erişim | `crit_enter`/`crit_exit` |
| Kritik bölgeden çıkınca kesmeler beklenmedik şekilde açık | İç içe kullanımda `__enable_irq()` | PRIMASK'ı sakla, geri yükle |
| Kesme gecikmesi beklenenden çok uzun | Uzun kritik bölge veya uzun yüksek öncelikli ISR | ISR'ı kısalt, işi ana döngüye taşı |
| `nvic_disable` sonrası kesme bir kez daha geliyor | Bariyer yok | ICER yazmasından sonra `DSB` + `ISB` |

---

## <a name="c16-1612-mini-proje"></a>16.12 Mini Proje

### <a name="c16-gereksinim"></a>Gereksinim

İki kesmenin öncelikleri değiştiğinde iç içe geçmenin nasıl değiştiğini kartta göster:

- Deney 1: A'nın önceliği 10, B'ninki 5 (daha yüksek). A çalışırken B'yi tetikler; B hemen araya girmeli.
- Deney 2: Öncelikler ters. B, A bitene kadar beklemeli; sonra tail-chaining ile çalışmalı.

Olayların sırası kaydedilsin. İki deney de beklendiği gibiyse yeşil, değilse kırmızı LED yansın.

### <a name="c16-tasarım"></a>Tasarım

Çevre birimi gerekmez: Kullanılmayan iki kesme hattını (EXTI1 ve EXTI2) NVIC'te yazılımla pending yapacağız. Her ISR girişte ve çıkışta bir harf kaydeder:

```text
A = EXTI1 girdi   a = EXTI1 çıktı   B = EXTI2 girdi   b = EXTI2 çıktı
* = EXTI2 çalışırken EXTI1 de active (IABR)

Deney 1 (B daha öncelikli):  A B * b a      B, A'nın ortasında
Deney 2 (A daha öncelikli):  A a B b        B, A bittikten sonra
```

### <a name="c16-kod"></a>Kod

[`code/16_nvic/mini/main.c`](../code/16_nvic/mini/main.c):

```c
void EXTI1_IRQHandler(void)
{
    log_event('A');
    nvic_set_pending(IRQ_B);            /* diğer kesmeyi tetikle */
    __DSB();                            /* yazma NVIC'e ulaşsın */
    __ISB();                            /* öncelikliyse burada araya girsin */
    log_event('a');
}

void EXTI2_IRQHandler(void)
{
    log_event('B');
    if (nvic_is_active(IRQ_A)) {
        log_event('*');                 /* EXTI1 yarıda kaldı: iki kesme birden aktif */
    }
    log_event('b');
}

static void experiment(uint32_t run, uint32_t prio_a, uint32_t prio_b)
{
    const nvic_irq_config_t a = { .priority = (uint8_t)prio_a, .enable = 1 };
    const nvic_irq_config_t b = { .priority = (uint8_t)prio_b, .enable = 1 };

    s_run = run;
    s_len = 0;
    (void)nvic_irq_init(IRQ_A, &a);
    (void)nvic_irq_init(IRQ_B, &b);

    nvic_set_pending(IRQ_A);            /* deneyi başlat */
    __DSB();
    __ISB();
    /* buraya dönüldüğünde iki kesme de bitmiştir */
    nvic_disable(IRQ_A);
    nvic_disable(IRQ_B);
}

int main(void)
{
    ...
    experiment(0, 10, 5);               /* B daha öncelikli: iç içe */
    experiment(1, 5, 10);               /* A daha öncelikli: sırayla */

    int ok = str_eq(g_log[0], "AB*ba") && str_eq(g_log[1], "AaBb");
    gpio_write(ok ? LED_GREEN : LED_RED, 1);
    ...
}
```

- `nvic_set_pending`'den sonraki `DSB` + `ISB`: Yazma NVIC'e ulaşmadan sonraki satır çalışırsa 'a', 'B'den önce kaydedilebilir. Bariyerler "kesme gelecekse tam burada gelsin" der.
- İşleyiciler `EXTI1_IRQHandler` ve `EXTI2_IRQHandler` adıyla yazıldı; startup'taki weak tanımların yerini alıyorlar:

![make: nesting.elf 1520 byte; nm: EXTI1_IRQHandler ve EXTI2_IRQHandler T (güçlü), EXTI0 ve EXTI3_IRQHandler W, Default_Handler ile aynı adres](../images/nvic/01_handlers.png)

```bash
cd ~/Embedded_System/code/16_nvic/mini
make
arm-none-eabi-nm -n nesting.elf | grep -E 'EXTI[0-3]_IRQ|Default_Handler'
```

### <a name="c16-test"></a>Test

```bash
make flash
```

Beklenen davranış: Yeşil LED yanar. GDB ile kayıtlara bakabilirsin (Bölüm 35):

```text
(gdb) print g_log
$1 = {"AB*ba\000\000", "AaBb\000\000\000"}
```

Deney 1'deki `*`, EXTI2 çalışırken EXTI1'in de active olduğunu, yani iki kesmenin iç içe geçtiğini gösteriyor (PM0214 2.3.1'deki notun kendisi). Deney 2'de EXTI2, EXTI1 bitene kadar pending kaldı ve ardından tail-chaining ile çalıştı.

---

## <a name="c16-1613-teorik-değerlendirme-soruları"></a>16.13 Teorik Değerlendirme Soruları

1. Polling ile kesme arasındaki farkı tepki süresi ve işlemci kullanımı açısından karşılaştır.
2. USART2'nin istisna numarası 54'tür. IRQ numarası kaçtır? NVIC'te hangi ISER register'ının hangi biti onu açar?
3. Bir kesmenin pending ve active durumları ne demektir? İki kesme aynı anda active olabilir mi?
4. `NVIC->IP[28] = 6;` satırı TIM2'nin önceliğini kaç yapar? Doğrusu nedir?
5. Öncelikleri 4 ve 4 olan iki kesme aynı anda gelirse ne olur? Biri çalışırken diğeri gelirse?
6. Kritik bölgede `__disable_irq(); ... __enable_irq();` yerine PRIMASK'ı saklayıp geri yüklemek neden daha güvenlidir?

### <a name="c16-cevap-anahtarı"></a>Cevap Anahtarı

1. Polling'de tepki süresi döngünün uzunluğuna bağlıdır ve olay yokken de işlemci sorgulamaya zaman harcar. Kesmede tepki kısa ve sabittir (12 çevrim + varsa daha öncelikli iş), olay yokken işlemci başka iş yapar veya uyur.
2. 54 − 16 = 38. `ISER[38 / 32]` = `ISER[1]`, bit `38 % 32` = 6.
3. Pending: istek geldi, hizmet bekliyor. Active: işleyici çalışıyor (veya daha öncelikli biri tarafından kesildi ve dönmeyi bekliyor). Evet: Bir ISR daha öncelikli bir ISR tarafından kesilince ikisi de active'dir.
4. Öncelik 0 olur. Sadece bit 7:4 uygulanır; 6 = `0b0000_0110` alt 4 bitte kalır ve kaybolur. Doğrusu `NVIC->IP[28] = 6u << 4;` (`0x60`).
5. Aynı anda gelirlerse IRQ numarası küçük olan önce çalışır, diğeri pending bekler ve tail-chaining ile çalışır. Biri çalışırken diğeri gelirse eşit öncelik kesemez: İkincisi ilki bitene kadar bekler.
6. Kritik bölge, kesmelerin zaten kapalı olduğu bir yerden (başka bir kritik bölgenin içinden) çağrılabilir. `__enable_irq()` o durumda dıştaki bölgenin korumasını erken kaldırır. Eski PRIMASK'ı geri yüklemek iç çağrıda kesmeleri kapalı bırakır; onları dıştaki bölge açar.

---

## <a name="c16-1614-uygulamalı-lab-ve-kodlama-soruları"></a>16.14 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/16_nvic/lab/`](../code/16_nvic/lab/).

<b>Lab 16.1 — Adresleri hesapla.</b> Sürücü kullanmadan, register adresleri ve değerleriyle yaz:

- (a) TIM2'yi (IRQ 28) öncelik 6 ile aç.
- (b) USART2'yi (IRQ 38) aç.
- (c) SysTick'in önceliğini 15 yap. (SysTick istisna 15; öncelikleri `SHPR` byte'larında, istisna 4'ten başlayarak `0xE000 ED18`'den itibaren.)

<b>Çözüm:</b>

| | Register | Adres | Değer |
|---|---|---|---|
| (a) öncelik | `IP[28]` | `0xE000 E400 + 28` = `0xE000 E41C` | `0x60` (byte) |
| (a) aç | `ISER[0]` | `0xE000 E100` | `1 << 28` = `0x1000 0000` |
| (b) aç | `ISER[1]` | `0xE000 E104` | `1 << 6` = `0x0000 0040` |
| (c) öncelik | `SHP[15 − 4]` = `SHP[11]` | `0xE000 ED18 + 11` = `0xE000 ED23` | `0xF0` (byte) |

Önce öncelik, sonra açma: Kesme açıldığı anda pending bir istek varsa yanlış öncelikle çalışmasın.

<b>Lab 16.2 — 64 bitlik sayaç.</b> Bir zamanlayıcı ISR'ı `volatile uint64_t g_ticks` sayacını artırıyor. Ana koddan sayacı okuyan ve ona bir değer ekleyen fonksiyonları yaz. Korumasız sürümün makine kodunda tehlike nerede?

<b>Çözüm</b> ([`ticks64.c`](../code/16_nvic/lab/ticks64.c), `make`):

```c
void ticks_add_unsafe(uint32_t d)       /* ör. uykudan sonra geçen süreyi eklemek */
{
    g_ticks += d;                       /* oku ... topla ... yaz: arada kesme gelebilir */
}

uint64_t ticks_get(void)
{
    uint32_t key = crit_enter();        /* PRIMASK = 1 */
    uint64_t t = g_ticks;
    crit_exit(key);                     /* eski PRIMASK */
    return t;
}
```

![ticks64.lst: ticks_add_unsafe ldrd ile okur, adds ve adc ile toplar, strd ile yazar; arada kesme gelirse artışı kaybolur. ticks64_m0.lst: Cortex-M0 için ticks_get_unsafe alt ve üst 32 biti iki ayrı ldr ile okur. ticks_get: mrs PRIMASK, cpsid i, ldrd, msr PRIMASK](../images/nvic/02_ticks.png)

```bash
cd ~/Embedded_System/code/16_nvic/lab
make ticks64.lst ticks64_m0.lst
```

- `ticks_add_unsafe`: `ldrd` ile okuma ve `strd` ile yazma arasında üç komut var. ISR o arada `g_ticks`'i artırırsa ana kod eski değere dayalı sonucu yazar; ISR'ın artırması kaybolur. Bu her işlemcide böyledir.
- Okuma: Cortex-M4'te GCC 64 biti tek bir `ldrd` ile okudu. Ama ne C standardı ne mimari bunun bölünmez olduğunu garanti eder; aynı kod Cortex-M0'da iki ayrı `ldr` oluyor. Alt yarıyı okuduktan sonra kesme sayacı `0x0000_0000_FFFF_FFFF`'ten `0x0000_0001_0000_0000`'a çıkarırsa okunan değer `0x0000_0001_FFFF_FFFF` olur: 4 milyar adım ileride.
- `ticks_get`: kritik bölge üç komut ekliyor. Her çekirdekte ve her derleyicide doğru.

Kritik bölgenin kullanılamadığı yerlerde (ör. donanım sayacının iki yarısını okumak) bilinen bir yöntem: üst yarıyı oku, alt yarıyı oku, üst yarıyı tekrar oku; iki üst değer farklıysa baştan başla.

<b>Lab 16.3 — Seçici kritik bölge.</b> Paylaşılan bir değişkene sadece önceliği 5 ve daha düşük kesmeler dokunuyor. Öncelik 0–4 kesmeleri durdurmayan, iç içe çağrılabilen bir kritik bölge yaz ve makine koduna bak.

<b>Çözüm</b> ([`basepri.c`](../code/16_nvic/lab/basepri.c), `make basepri.lst`):

```c
#define PRIO_SHARED   5u                /* paylaşılan veriye dokunan en yüksek öncelikli kesme */

void update_shared(uint32_t v)
{
    uint32_t key = crit_enter_prio(PRIO_SHARED);    /* öncelik 5..15 maskelendi */
    g_shared += v;                                  /* öncelik 0..4 hâlâ gelebilir */
    crit_exit_prio(key);
}
```

![basepri.lst: update_shared mrs r1 BASEPRI ile eski değeri okur, movs r3 #80 (5 << 4 = 0x50), msr BASEPRI_MAX r3, toplama, msr BASEPRI r1 ile eski değeri geri yükler](../images/nvic/03_basepri.png)

```bash
make basepri.lst
```

`0x50` = 5 << 4: öncelik bitleri 7:4'te. `BASEPRI_MAX` ile yazıldığı için `update_twice` içinden iç içe çağrıldığında içteki çağrı maskeyi gevşetemez; çıkışta ise dıştakinin değerini (`0x50`) geri yükler.

---

## <a name="c16-1615-mülakat-soruları-ve-cevapları"></a>16.15 Mülakat Soruları ve Cevapları

<b>S1. ISR içinde neden `printf` kullanılmaz?</b>

<b>İdeal cevap:</b> Üç sebep: (1) Süre: `printf` biçimlendirme yapar ve çıktıyı (UART gibi) yavaş bir birime yazar; milisaniyeler sürebilir. ISR çalışırken düşük öncelikli bütün kesmeler bekler, gecikme ve veri kaybı olur. (2) Yeniden girilebilirlik: `printf` iç tamponlar ve (newlib'de) `malloc` kullanır; ana kod `printf`'in ortasındayken kesme gelip tekrar `printf` çağırırsa ortak yapılar bozulur. (3) Çıktı kanalının kendisi kesmeyle çalışıyorsa (UART TX kesmesi) kilitlenme olabilir. ISR'da bir bayrak veya kayıt tamponuna yazılır, yazdırma ana döngüde yapılır.

<b>Mülakatçı neyi ölçüyor?</b> ISR'ın sistemin geri kalanı üzerindeki etkisini düşünebilmeni.

---

<b>S2. ISR bir değer döndürebilir mi? Parametre alabilir mi?</b>

<b>İdeal cevap:</b> Hayır. ISR'ı bir C fonksiyonu çağırmaz; donanım vektör tablosundan adresini okuyup ona atlar. Dönüş de normal bir dönüş değildir: LR'deki EXC_RETURN değeri çerçevenin geri yüklenmesini tetikler. Dönüş değerini alacak, parametre verecek bir çağıran yoktur. ISR ile ana kod `volatile` paylaşılan değişkenler, kuyruklar veya bayraklarla haberleşir.

---

<b>S3. Kesme önceliklerini nasıl belirlersin?</b>

<b>İdeal cevap:</b> Önemine göre değil, ne kadar beklemeye dayanabildiğine göre. Kaçırılırsa veri kaybolan veya güvenlikle ilgili olanlar (UART alma, aşırı akım) en yükseğe; düzenli ama gecikmeye dayanıklı olanlar (zaman tabanı) ortaya; kullanıcı arayüzü en alta. Sonra en kötü durumu hesaplarım: Bir kesmenin gecikmesi, ondan daha öncelikli bütün ISR'ların ve en uzun kritik bölgenin toplamı kadar olabilir. STM32F4'te 16 seviye var; RTOS kullanılıyorsa çekirdek API'si çağıran ISR'lar RTOS'un izin verdiği eşiğin altında olmalı.

<b>Sık yapılan hata:</b> "Her şeyi yüksek önceliğe koymak": Öncelikler eşitlenir ve hiçbiri diğerini kesemez.

---

<b>S4. Öncelik tersine dönmesi (priority inversion) nedir?</b>

<b>İdeal cevap:</b> Yüksek öncelikli bir işin, düşük öncelikli bir işin tuttuğu bir kaynağı (kilit, mutex) beklemesi; bu arada orta öncelikli bir işin düşük önceliklini kesip uzun süre çalışması ve böylece yüksek önceliklinin dolaylı olarak orta öncelikliyi beklemesidir. Klasik örnek Mars Pathfinder. RTOS'larda çözümü öncelik mirasıdır (priority inheritance): Kaynağı tutan düşük öncelikli iş geçici olarak bekleyenin önceliğine yükseltilir. Bare-metal kesmelerde benzer durum, düşük öncelikli bir ISR'ın veya ana kodun uzun bir kritik bölge tutmasıyla oluşur; çözüm kritik bölgeleri kısa tutmak ve BASEPRI ile sadece gerekeni maskelemektir (Bölüm 31–33).

---

<b>S5. Kesme gecikmesini nasıl ölçersin?</b>

<b>İdeal cevap:</b> En doğrudan yol bir osiloskop veya lojik analizör: Olayı üreten sinyal (ör. buton hattı veya zamanlayıcının çıkış pini) ile ISR'ın ilk satırında kurulan bir GPIO pini arasındaki süreyi ölçerim. Yazılımla: ISR'ın başında DWT döngü sayacını (`DWT_CYCCNT`) okuyup olayın zaman damgasıyla karşılaştırırım; zamanlayıcı kesmesinde, ISR'a girildiğinde sayacın taşmadan bu yana ne kadar ilerlediği doğrudan gecikmeyi verir. Tek ölçüm değil en kötü durum önemlidir: Diğer kesmeler ve kritik bölgeler varken uzun süre ölçüp en büyük değeri alırım.

<b>Mülakatçı neyi ölçüyor?</b> Gecikmenin bir sabit değil bir dağılım olduğunu ve en kötü durumu aradığını bilmeni.

---

<b>S6. Paylaşılan bir değişkeni `volatile` yapmak yeterli mi?</b>

<b>İdeal cevap:</b> Hayır. `volatile` sadece derleyicinin her erişimi gerçekten yapmasını sağlar; erişimi bölünmez yapmaz. `counter++` hâlâ oku-değiştir-yaz'dır ve araya kesme girebilir; 32 bitten geniş veriler birden fazla erişimle okunabilir. Ana kod tarafında kritik bölge (PRIMASK veya BASEPRI), tek yazan-tek okuyan kuyruk gibi kilitsiz yapılar veya (Cortex-M3/M4'te) `LDREX`/`STREX` ile atomik işlemler gerekir.

---

## <a name="c16-1616-kaynakça"></a>16.16 Kaynakça

- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.3 (istisna modeli: durumlar, tipler, giriş ve dönüş), 4.3 (NVIC), 4.4.5 (AIRCR, öncelik gruplama).
- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 12.1 (NVIC, vektör tablosu Table 62).
- Arm, <i>ARMv7-M Architecture Reference Manual</i>. Bölüm B1.5 (istisna modeli), A3.5 (bellek erişimlerinin bölünmezliği).
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı. Kesme gecikmesi, tail-chaining, late arrival.
- Arm, CMSIS-Core belgeleri: [NVIC fonksiyonları](https://arm-software.github.io/CMSIS_5/Core/html/group__NVIC__gr.html).
- Glenn Reeves, Mars Pathfinder'daki öncelik tersine dönmesinin [orijinal açıklaması](https://www.cs.cornell.edu/courses/cs614/1999sp/papers/pathfinder.html).


<div class="page-break"></div>

# <a name="c17-bölüm-17--exti-harici-kesmeler"></a>Bölüm 17 — EXTI: Harici Kesmeler

> <b>Bu bölümde:</b>
> - Bir GPIO pinindeki kenarın nasıl kesmeye dönüştüğünü RM0090'deki EXTI blok şemasından okuyacaksın.
> - `SYSCFG_EXTICR` ile pin seçimini ve "her hatta tek port" kısıtını öğreneceksin.
> - `PR` bitinin neden 1 yazarak temizlendiğini ve temizlenmezse ne olduğunu göreceksin.
> - Kesme işleyicilerinin sahibi olan, uygulamaya geri çağırma (callback) fonksiyonuyla haber veren bir EXTI sürücüsü yazacaksın.
> - Butonu kesmeyle okuyup sıçramasını süzecek, kısa ve uzun basışı ayırt edeceksin.
>
> <b>Ön koşul:</b> [Bölüm 15](#c15-bölüm-15--gpio-sürücüsü-ve-sürücü-tasarımı) — GPIO sürücüsü ve debounce, [Bölüm 16](#c16-bölüm-16--i̇stisnalar-kesmeler-ve-nvic) — NVIC ve kritik bölge.

---

[Bölüm 15](#c15-bölüm-15--gpio-sürücüsü-ve-sürücü-tasarımı)'te butonu her milisaniye okuduk. Bu bölümde işlemci butona hiç bakmayacak; uyuyacak ve butona basıldığında uyanacak. Bunu sağlayan birim <b>EXTI</b> (external interrupt/event controller): GPIO pinlerindeki kenarları algılayıp NVIC'e kesme olarak iletir.

## <a name="c17-171-exti-denetleyicisi"></a>17.1 EXTI Denetleyicisi

![RM0090 Figure 41 EXTI blok şeması: giriş hattından kenar algılayıcıya, yükselen ve düşen kenar seçim register'ları, yazılım kesme register'ı, kesme maskesi ve VE kapısı, bekleyen istek register'ı ve NVIC'e giden 23 hat; alt kolda olay maskesi ve darbe üreteci](../images/exti/rm_exti_block.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 12.2.2, Figure 41 "External interrupt/event controller block diagram", s. 382</sub>

Şekli sağdan sola, giriş hattından NVIC'e doğru oku. Her register 23 bitlik: her bit bir hat.

- ① <b>RTSR / FTSR</b> (rising/falling trigger selection): Kenar algılayıcı hangi kenarda tetiklensin: yükselen (0→1), düşen (1→0) veya ikisi.
- ② <b>SWIER</b> (software interrupt event): Kenar beklemeden, yazılımla aynı isteği üretir. Buton olmadan test için kullanacağız.
- ③ <b>IMR</b> (interrupt mask): 1 ise istek kesmeye dönüşür. Reset değeri 0: bütün hatlar kapalı.
- ④ <b>PR</b> (pending): İstek geldi; bit 1 olur ve ISR onu temizleyene kadar 1 kalır.
- ⑤ PR'den <b>NVIC</b>'e: Kesme buradan [Bölüm 16](#c16-bölüm-16--i̇stisnalar-kesmeler-ve-nvic)'daki yoluna devam eder.
- ⑥ <b>EMR</b> (event mask): Alt kol. Kesme değil <b>olay</b> üretir: tek bir darbe, PR kurulmaz, ISR çalışmaz. İşlemciyi `WFE` uykusundan uyandırmak için kullanılır (Bölüm 30).

23 hattın 16'sı GPIO pinlerine, kalan 7'si iç olaylara bağlı (RM0090 12.2.5):

| Hat | Kaynak |
|---|---|
| 0–15 | GPIO pinleri (pin numarasıyla aynı: PA5 → hat 5) |
| 16 | PVD (besleme gerilimi eşiği) |
| 17 | RTC alarmı |
| 18 | USB OTG FS uyanma |
| 19 | Ethernet uyanma |
| 20 | USB OTG HS uyanma |
| 21 | RTC tamper ve zaman damgası |
| 22 | RTC uyanma |

EXTI'nin saati APB2'den gelir (şekilde PCLK2), ama register'ları her zaman erişilebilirdir; `RCC`'de açılması gereken birim pin seçimini yapan <b>SYSCFG</b>'dir (17.2).

---

## <a name="c17-172-pin-seçimi-syscfg_exticr"></a>17.2 Pin Seçimi: SYSCFG_EXTICR

İşlemcide 140 GPIO pini var ama sadece 16 GPIO hattı. Her hattın önünde bir seçici (multiplexer) durur:

![RM0090 Figure 42: EXTI0 hattının önünde PA0, PB0 ... PI0'dan birini seçen multiplexer; seçimi SYSCFG_EXTICR1'deki EXTI0[3:0] bitleri yapıyor; aynı yapı EXTI1 ve EXTI15 için](../images/exti/rm_exti_mapping.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 12.2.5, Figure 42 "External interrupt/event GPIO mapping", s. 384</sub>

- ① Seçimi `SYSCFG_EXTICR1`'in `EXTI0[3:0]` alanı yapar.
- ② Hat 0'a PA0, PB0, ..., PI0'dan <b>sadece biri</b> bağlanabilir.

Sonuç önemli: <b>Pin numarası hattı belirler, port sadece seçimdir.</b> PA0 ve PB0'ın ikisinden aynı anda kesme alınamaz; ikisi de hat 0'ı ister. Kesmeyle okunacak pinleri tasarım aşamasında farklı numaralardan seçmek gerekir.

Seçim register'ı:

![RM0090 9.2.3 SYSCFG_EXTICR1: bit 15:12 EXTI3, 11:8 EXTI2, 7:4 EXTI1, 3:0 EXTI0; değerler 0000 PA, 0001 PB ... 1000 PI](../images/exti/rm_exticr1.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 9.2.3 "SYSCFG external interrupt configuration register 1 (SYSCFG_EXTICR1)", s. 293</sub>

- ① Her hat için 4 bit; bir register 4 hat taşır. `EXTICR1` hat 0–3, `EXTICR2` 4–7, `EXTICR3` 8–11, `EXTICR4` 12–15.
- ② Değer port numarasıdır: `0000` PA, `0001` PB, ... `1000` PI. Reset değeri 0: Her hat A portuna bağlı.

Hat `n` için: register `EXTICR[n / 4]` (C dizisinde 0'dan), alan `4 × (n % 4)` bitinden başlar. PC13 için: `EXTICR[3]`, bit 7:4, değer `0010`.

> [!NOTE]
> RM0090'de SYSCFG için de iki bölüm var: 9.2 bizim yongamız (STM32F405/407), 9.3 STM32F42x/43x. Register'lar aynı adreste ama birkaç bit farklı ([3.4](#c3-34-reference-manualın-anatomisi)).

`SYSCFG`'nin saati APB2'de: `rcc_enable(RCC_SYSCFG)`. Unutulursa `EXTICR`'ye yazılanlar kaybolur ve hat sessizce PA portunda kalır; PA0 dışındaki bir butonla çalışırken bu "kesme hiç gelmiyor" olarak görünür.

---

## <a name="c17-173-kenar-maske-ve-bekleyen-bit"></a>17.3 Kenar, Maske ve Bekleyen Bit

| Register | Ofset | Bit = 1 ne demek? | Yazma biçimi |
|---|---|---|---|
| `IMR` | `0x00` | Hattın kesmesi açık | Oku-değiştir-yaz |
| `EMR` | `0x04` | Hattın olayı açık | Oku-değiştir-yaz |
| `RTSR` | `0x08` | Yükselen kenarda tetikle | Oku-değiştir-yaz |
| `FTSR` | `0x0C` | Düşen kenarda tetikle | Oku-değiştir-yaz |
| `SWIER` | `0x10` | Yazılımla istek üret | 1 yaz |
| `PR` | `0x14` | İstek geldi, bekliyor | <b>1 yazarak temizle</b> |

Taban adres `0x4001 3C00` (APB2).

### <a name="c17-pr-1-yazarak-temizlemek"></a>PR: 1 yazarak temizlemek

![RM0090 12.3.6 EXTI_PR: PR0..PR22 bitlerinin hepsi rc_w1; bit 1, seçilen kenar geldiğinde kurulur ve 1 yazılarak temizlenir](../images/exti/rm_exti_pr.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 12.3.6 "Pending register (EXTI_PR)", s. 388</sub>

- ① Bitlerin erişim tipi `rc_w1`: okunur, <b>1 yazılınca temizlenir</b>, 0 yazmanın etkisi yoktur.
- ② "This bit is cleared by programming it to '1'."

Bunun iki sonucu var:

```c
EXTI->PR = 1u << 0;         /* doğru: sadece PR0 temizlenir */
EXTI->PR |= 1u << 0;        /* YANLIŞ: bekleyen BÜTÜN bitler temizlenir */
```

`|=` önce PR'yi okur. O anda PR5 de 1 ise okunan değer `0x21` olur, yazılan da `0x21`: PR5'e 1 yazılmış olur ve henüz işlenmemiş hat 5 isteği silinir. `rc_w1` register'larda her zaman sadece temizlenecek bitin yazıldığı düz atama kullanılır ([3.5](#c3-35-register-açıklamasını-okumak)'teki erişim tipleri).

<b>PR temizlenmezse:</b> PR, NVIC'e giden isteği 1'de tutar. ISR'dan çıkılır çıkılmaz kesme yeniden pending olur ve ISR tekrar çalışır; ana döngü bir daha hiç çalışmaz ([16.3](#c16-163-bir-kesmenin-yaşam-döngüsü)).

---

## <a name="c17-174-kesme-vektörleri"></a>17.4 Kesme Vektörleri

16 GPIO hattının hepsinin kendi vektörü yok (RM0090 Table 62):

| Hat | Vektör (IRQ) | İşleyici |
|---|---|---|
| 0, 1, 2, 3, 4 | Her biri kendi: IRQ 6–10 | `EXTI0_IRQHandler` ... `EXTI4_IRQHandler` |
| 5–9 | Ortak: IRQ 23 | `EXTI9_5_IRQHandler` |
| 10–15 | Ortak: IRQ 40 | `EXTI15_10_IRQHandler` |

Ortak vektörde ISR hangi hattın tetiklendiğini `PR`'ye bakarak bulmalıdır; birden fazla hat aynı anda bekliyor olabilir. Ortak vektördeki hatların NVIC önceliği de ortaktır.

Hat numarasından vektöre ve `EXTICR` alanına giden hesap sürücüde iki küçük fonksiyon. Donanıma dokunmadıkları için bilgisayarda bütün hatlar için test ettik (Lab 17.2):

![./exti_map_test: 16 hat için IRQ numarası, işleyici, SYSCFG_EXTICR numarası ve bit aralığı; hat 5'te EXTI9_5 ve hat 10'da EXTI15_10 ortak vektörü başlıyor; Hepsi geçti](../images/exti/01_map.png)

---

## <a name="c17-175-exti-sürücüsü"></a>17.5 EXTI Sürücüsü

### <a name="c17-tasarım-işleyici-sürücüde-iş-uygulamada"></a>Tasarım: işleyici sürücüde, iş uygulamada

Önceki sürücülerde uygulama kesme işleyicisini kendisi yazıyordu ([16.12](#c16-1612-mini-proje)). EXTI'de bu kötü bir fikir: Ortak vektörde hangi hattın geldiğini bulmak, PR'yi doğru temizlemek her projede aynı koddur ve her seferinde yanlış yazılabilir. Bunun yerine:

```text
donanım ──► EXTI9_5_IRQHandler ──► dispatch(5, 9)          sürücü (exti.c)
                                     │ PR'de hangi bit 1?
                                     │ PR'yi temizle
                                     ▼
                                   s_callback[7](7, ctx)  ──►  on_sensor(7, ctx)   uygulama
```

İşleyiciler sürücüde; uygulama `exti_init`'e bir <b>geri çağırma</b> (callback) fonksiyonu verir. Callback bir <b>fonksiyon işaretçisidir</b> ([Bölüm 7](#c7-bölüm-7--i̇şaretçiler-ve-fonksiyon-i̇şaretçileri)): sürücü, uygulamanın fonksiyonunu adını bilmeden çağırır.

[`code/drivers/exti.h`](../code/drivers/exti.h):

```c
typedef enum {                      /* RTSR ve FTSR bitleri */
    EXTI_TRIGGER_NONE    = 0,
    EXTI_TRIGGER_RISING  = 1,
    EXTI_TRIGGER_FALLING = 2,
    EXTI_TRIGGER_BOTH    = 3
} exti_trigger_t;

typedef void (*exti_callback_t)(uint32_t line, void *ctx);

typedef struct {
    exti_trigger_t  trigger;
    uint8_t         priority;       /* NVIC önceliği 0..15 */
    exti_callback_t callback;       /* ISR içinden çağrılır; NULL olabilir */
    void           *ctx;            /* callback'e aynen verilir */
} exti_config_t;

exti_status_t exti_init(gpio_pin_t pin, const exti_config_t *cfg);
void exti_deinit(uint32_t line);
void exti_mask(uint32_t line);      /* kesmeyi geçici durdur (IMR = 0) */
void exti_unmask(uint32_t line);    /* bekleyeni sil, kesmeyi aç */
void exti_trigger_sw(uint32_t line);
```

Yeni tasarım öğeleri:

- <b>`EXTI_TRIGGER_BOTH = 3`</b>: Enum değerleri bit olarak seçildi (`RISING` bit 0, `FALLING` bit 1); `BOTH` ikisinin birleşimi. Sürücü `cfg->trigger & EXTI_TRIGGER_RISING` diye sorar.
- <b>`void *ctx`</b>: Callback'e uygulamanın istediği bir işaretçi aynen geri verilir. Aynı callback iki buton için kullanılacaksa `ctx` hangi butonun durum struct'ını göstereceğini söyler. Sürücü `ctx`'in neyi gösterdiğini bilmez ve bilmesine gerek yoktur. C'de "genel" kod yazmanın standart yolu budur.
- <b>`EXTI_ERR_BUSY`</b>: Hat başka bir portta zaten kullanılıyorsa `exti_init` eskisini sessizce ezmek yerine hata döndürür.

Kullanım:

```c
static void on_button(uint32_t line, void *ctx)     /* ISR içinde çalışır: kısa! */
{
    ...
}

const exti_config_t cfg = {
    .trigger  = EXTI_TRIGGER_RISING,
    .priority = 12,
    .callback = on_button,
};
exti_init(BUTTON_USER, &cfg);
```

`exti_init` pinin modunu değiştirmez: Pin önce `gpio_init` ile giriş yapılmalıdır. Her sürücü kendi birimine dokunur (GPIO'ya gpio, EXTI'ye exti); pull direnci gibi pin ayarları uygulamanın kararıdır.

### <a name="c17-exti_init"></a>exti_init

[`code/drivers/exti.c`](../code/drivers/exti.c), RM0090 12.2.4'teki sırayla:

```c
exti_status_t exti_init(gpio_pin_t pin, const exti_config_t *cfg)
{
    int port = gpio_port_index(pin.port);
    uint32_t line = pin.pin;
    uint32_t bit = 1u << line;

    if (port < 0 || line >= EXTI_GPIO_LINES || cfg->trigger > EXTI_TRIGGER_BOTH ||
        cfg->priority > NVIC_PRIO_LOWEST) {
        return EXTI_ERR_PARAM;
    }

    rcc_enable(RCC_SYSCFG);                                 /* SYSCFGEN = 1 (APB2) */

    uint32_t idx = exti_cr_index(line);
    uint32_t shift = exti_cr_shift(line);
    uint32_t current = (SYSCFG->EXTICR[idx] >> shift) & 0xFu;
    if ((EXTI->IMR & bit) && current != (uint32_t)port) {
        return EXTI_ERR_BUSY;                               /* hat başka portta kullanımda */
    }

    exti_mask(line);                                        /* ayar sırasında kesme gelmesin */
    s_callback[line] = cfg->callback;
    s_ctx[line] = cfg->ctx;

    SYSCFG->EXTICR[idx] = (SYSCFG->EXTICR[idx] & ~(0xFu << shift))
                        | ((uint32_t)port << shift);        /* EXTIx[3:0] = port */

    if (cfg->trigger & EXTI_TRIGGER_RISING) {
        EXTI->RTSR |= bit;                                  /* TRx = 1: yükselen kenar */
    } else {
        EXTI->RTSR &= ~bit;
    }
    ...                                                     /* FTSR aynı şekilde */

    const nvic_irq_config_t irq = { .priority = cfg->priority, .enable = 1 };
    (void)nvic_irq_init(exti_irq_of_line(line), &irq);

    exti_unmask(line);                                      /* PRx sil, MRx = 1 */
    return EXTI_OK;
}
```

Sıranın sebebi: Hat maskeliyken ayarlanır; ayar bitince önce eski bekleyen istek silinir, sonra hat açılır. Aksi halde, örneğin `EXTICR` değişirken oluşan bir kenar veya açılıştan önce kalmış bir PR biti, ilk anda sahte bir kesmeye yol açar.

### <a name="c17-i̇şleyiciler-ve-dispatch"></a>İşleyiciler ve dispatch

```c
static void dispatch(uint32_t first, uint32_t last)
{
    uint32_t pending = EXTI->PR & EXTI->IMR;                /* maskelenmiş hatları atla */

    for (uint32_t line = first; line <= last; line++) {
        uint32_t bit = 1u << line;
        if (pending & bit) {
            EXTI->PR = bit;                     /* önce temizle, sonra callback */
            if (s_callback[line]) {
                s_callback[line](line, s_ctx[line]);
            }
        }
    }
}

void EXTI0_IRQHandler(void)     { dispatch(0u, 0u); }
...
void EXTI9_5_IRQHandler(void)   { dispatch(5u, 9u); }
void EXTI15_10_IRQHandler(void) { dispatch(10u, 15u); }
```

- <b>PR önce temizleniyor, callback sonra çağrılıyor.</b> Ters sıra bir olayı kaybettirebilir: Callback çalışırken yeni bir kenar gelirse PR yeniden 1 olur; callback'ten sonra temizlersek o yeni kenarı da silmiş oluruz. Önce temizlersek yeni kenar PR'yi tekrar kurar ve ISR'dan çıkınca kesme yeniden gelir.
- <b>`PR & IMR`</b>: Bir hat, kenarı geldikten hemen sonra maskelenmiş olabilir; PR biti o zaman hâlâ 1'dir. Ortak vektörde maskeli bir hattın callback'ini çağırmamak için PR maskeyle süzülüyor; o bit `exti_unmask`'te temizlenecek.

Derlenmiş programda işleyiciler sürücüden geliyor; ortak vektör iki sayı yükleyip `dispatch`'e atlamaktan ibaret:

![make: button_irq.elf 2948 byte; nm: on_button main.c'de, dispatch ve EXTI0..EXTI15_10 işleyicileri sürücüde; objdump EXTI9_5_IRQHandler: movs r1 #9, movs r0 #5, b.w dispatch](../images/exti/02_mini.png)

```bash
cd ~/Embedded_System/code/17_exti/mini
make
arm-none-eabi-nm -n button_irq.elf | grep -E 'EXTI|dispatch|on_button'
arm-none-eabi-objdump -d button_irq.elf | grep -A3 '<EXTI9_5_IRQHandler>:'
```

`b.w dispatch`: İşleyici `dispatch`'i çağırmıyor, ona <b>atlıyor</b> (tail call). `dispatch` bitince doğrudan işleyicinin dönüş adresine, yani EXC_RETURN'e döner. Derleyici bir çağrı ve bir dönüş kazandırdı.

### <a name="c17-maske-ve-kritik-bölge"></a>Maske ve kritik bölge

```c
void exti_mask(uint32_t line)
{
    uint32_t key = crit_enter();
    EXTI->IMR &= ~(1u << line);                             /* MRx = 0 */
    crit_exit(key);
}
```

`IMR`'ye oku-değiştir-yaz yapılıyor ve aynı register'ı başka bir hattın callback'i de (ISR içinden) değiştirebilir. [16.8](#c16-168-kritik-bölge)'deki kritik bölge burada gerçek bir işe yarıyor.

---

## <a name="c17-176-kesmeyle-buton-ve-debounce"></a>17.6 Kesmeyle Buton ve Debounce

Butonu kesmeye bağlamanın bir tuzağı var: Sıçrama ([15.7](#c15-157-buton-ve-debounce)) tek basışta 5–10 kenar üretir; her biri bir kesmedir. ISR'da debounce yapmak da mümkün değil: Debounce zaman ister (20 ms), ISR ise kısa olmalıdır.

Çözüm, kesmeyi sadece <b>uyandırmak</b> için kullanmak:

```text
1. Kesme gelir      callback: hattı maskele, bayrak kur          (ISR, birkaç µs)
2. Ana döngü uyanır  butonu 1 ms aralıkla oku, debounce          (ana döngü, ~20 ms)
3. Basış gerçekse    işini yap; değilse "sahte" say
4. Hattı aç          exti_unmask: PR'yi sil, IMR'yi aç
```

Maskeleme sıçramanın kesme yağmuruna dönmesini önler: İlk kenardan sonra hat kapalıdır, diğer kenarlar kesme üretmez. Maske kapanmadan hemen önce gelen bir kenar PR'de beklemiş olabilir; `exti_unmask` hattı açmadan önce PR'yi temizlediği için bu birikmiş istek sahte bir kesmeye yol açmaz.

Alternatifler:

| Yöntem | Ne zaman? |
|---|---|
| Kesme + ana döngüde debounce (bu bölüm) | Az sayıda buton, düşük güç (işlemci uyuyabilir) |
| Periyodik zamanlayıcıyla polling ([Bölüm 18](#c18-bölüm-18--systick-ile-zaman-tabanı)–19) | Çok sayıda buton, kesmeye gerek yok |
| Donanımda RC filtre + Schmitt trigger | Gürültülü ortam, yazılım yükü istenmiyor |

---

## <a name="c17-177-özet"></a>17.7 Özet

- EXTI, 23 hattın kenarlarını algılar: 0–15 GPIO, 16–22 iç olaylar. Kesme (IMR → PR → NVIC) veya olay (EMR → darbe, WFE uyandırma) üretir.
- Pin numarası hattı belirler; port `SYSCFG_EXTICR` ile seçilir. Bir hatta tek port: PA0 ve PB0 aynı anda olmaz. SYSCFG'nin saati açılmalı.
- RTSR/FTSR kenar seçer, IMR açar, SWIER yazılımla tetikler. PR `rc_w1`: `EXTI->PR = bit` ile temizlenir, `|=` bekleyen diğer hatları da siler. PR temizlenmezse ISR sonsuza kadar tekrar eder.
- Hat 0–4'ün kendi vektörü var; 5–9 ve 10–15 ortak vektör paylaşır, ISR PR'ye bakarak hattı bulur.
- Sürücü işleyicilerin sahibidir; uygulama callback ve `ctx` verir. PR, callback'ten önce temizlenir.
- Butonda kesme sadece uyandırır: callback hattı maskeler, debounce ana döngüde yapılır, sonra hat açılır.

| Akılda kalsın | |
|---|---|
| Hat n'nin portu | `SYSCFG->EXTICR[n / 4]`, bit `4 × (n % 4)` |
| PR temizle | `EXTI->PR = 1u << n` (asla `|=`) |
| Vektörler | 0–4 tek, 5–9 ortak, 10–15 ortak |
| Sürücü | `exti_init(pin, &{ .trigger, .priority, .callback })` |
| Butonda | Callback'te maskele, ana döngüde debounce, sonra `exti_unmask` |

---

## <a name="c17-178-karşılaşılabilecek-problemler"></a>17.8 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Kesme hiç gelmiyor | IMR kapalı, NVIC kapalı, kenar seçilmemiş veya SYSCFG saati kapalı | `exti_init`; SYSCFGEN |
| PA dışındaki pinde kesme gelmiyor, PA'daki gelirse geliyor | SYSCFG saati kapalı, `EXTICR` yazılmadı | `rcc_enable(RCC_SYSCFG)` |
| Program ISR'dan çıkamıyor | PR temizlenmiyor | `EXTI->PR = bit` |
| Bir hattın kesmesi kayboluyor | `EXTI->PR |= bit` başka hatların bitlerini sildi | Düz atama |
| Tek basışta çok sayıda kesme | Sıçrama | Callback'te maskele, ana döngüde debounce |
| İki butondan biri çalışmıyor | İkisi aynı numaralı pinde (PA3 ve PC3) | Farklı numaralı pin seç |
| 5–9 arası iki hat birbirinin işini tetikliyor | Ortak vektörde PR kontrol edilmeden iş yapıldı | PR bitine göre hattı ayır (`dispatch`) |
| Açılışta bir kez sahte kesme | Eski PR biti açılmadan önce silinmedi | Açmadan önce `EXTI->PR = bit` |

---

## <a name="c17-179-mini-proje"></a>17.9 Mini Proje

### <a name="c17-gereksinim"></a>Gereksinim

Kesmeyle çalışan bir basış sayacı:

- İşlemci boşken uyusun (`WFI`); buton basılınca uyansın.
- Her kısa basış sayacı bir artırsın; 1 saniyeden uzun basış sıfırlasın.
- Sayacın alt 4 biti LED'lerde ikilik gösterilsin.
- Kaç kesme geldiği, kaçının gerçek basış, kaçının sıçrama olduğu sayılsın.

### <a name="c17-kod"></a>Kod

[`code/17_exti/mini/main.c`](../code/17_exti/mini/main.c):

```c
/* ISR içinde çalışır: kısa tut */
static void on_button(uint32_t line, void *ctx)
{
    (void)ctx;
    exti_mask(line);                    /* sıçrama kesme yağmuruna dönmesin */
    g_stats.irqs++;
    s_button_irq = 1u;
}

/* Basış gerçekse bırakılana kadar geçen ms; sıçramaysa 0 */
static uint32_t measure_press(void)
{
    debounce_t d;
    debounce_init(&d, DEBOUNCE_MS, 0u);

    for (uint32_t ms = 0; ms < 2u * DEBOUNCE_MS; ms++) {   /* basış doğrulanana kadar */
        delay_ms(1u);
        if (debounce_update(&d, gpio_read(BUTTON_USER)) == DEBOUNCE_PRESSED) {
            uint32_t held = DEBOUNCE_MS;
            while (debounce_update(&d, gpio_read(BUTTON_USER)) != DEBOUNCE_RELEASED) {
                delay_ms(1u);
                held++;
            }
            return held;
        }
    }
    return 0u;                          /* 40 ms içinde kararlı 1 olmadı: sıçrama/gürültü */
}

int main(void)
{
    ...
    const exti_config_t button = {
        .trigger  = EXTI_TRIGGER_RISING,                            /* basınca 0 -> 1 */
        .priority = 12u,                                            /* düşük öncelik */
        .callback = on_button,
    };
    ...
    (void)gpio_init(BUTTON_USER, &in);
    (void)exti_init(BUTTON_USER, &button);

    uint32_t counter = 0;
    for (;;) {
        while (!s_button_irq) {
            __WFI();                                                /* kesmeye kadar uyu */
        }
        s_button_irq = 0u;

        uint32_t held = measure_press();
        if (held == 0u) {
            g_stats.spurious++;
        } else {
            g_stats.presses++;
            counter = (held >= LONG_PRESS_MS) ? 0u : counter + 1u;
            leds_show(leds, counter);
        }
        exti_unmask(BUTTON_LINE);                                   /* PR0 sil, kesmeyi aç */
    }
}
```

- `s_button_irq` callback (ISR) ile ana döngü arasında paylaşılıyor: `volatile`.
- `while (!s_button_irq) __WFI();`: `WFI` kesme gelene kadar çekirdeği durdurur. Döngü şart: Başka bir kesme (ileride SysTick) de işlemciyi uyandırabilir; bayrak kurulmadıysa tekrar uyunur.
- Butonun önceliği 12: kullanıcı arayüzü, milisaniyeler önemsiz ([16.5](#c16-165-öncelik-kim-kimi-keser)).
- Zaman tabanı hâlâ kaba bir bekleme döngüsü; [Bölüm 18](#c18-bölüm-18--systick-ile-zaman-tabanı)'de SysTick ile değişecek.

### <a name="c17-test"></a>Test

```bash
cd ~/Embedded_System/code/17_exti/mini
make flash
```

Beklenen davranış: Her kısa basışta LED'lerdeki ikilik sayı bir artar; butonu 1 saniyeden uzun basılı tutup bırakınca LED'ler söner. GDB ile istatistiklere bakılabilir (temsili):

```text
(gdb) print g_stats
$1 = {irqs = 12, presses = 11, spurious = 1}
```

`irqs`, `presses`'ten büyük çıkabilir: Butona çok hafif dokunmak veya bırakırken oluşan bir sıçrama kesme üretir ama debounce'tan geçmez. Maskeleme sayesinde sıçramanın diğer kenarları `irqs`'i artırmaz.

---

## <a name="c17-1710-teorik-değerlendirme-soruları"></a>17.10 Teorik Değerlendirme Soruları

1. EXTI'de kesme ile olay arasındaki fark nedir?
2. PA0 ve PB0'dan aynı anda kesme alınabilir mi? PA0 ve PB1?
3. PE7'yi hat olarak seçmek için hangi register'ın hangi bitlerine ne yazılır? Hangi kesme işleyicisi çalışır?
4. `EXTI->PR |= (1u << 3);` satırının sakıncası nedir?
5. Ortak vektörlü hatlarda (5–9) ISR neden PR'yi okumak zorundadır?
6. Buton kesmesinde debounce neden ISR içinde yapılmaz?

### <a name="c17-cevap-anahtarı"></a>Cevap Anahtarı

1. Kesme: IMR açık, PR biti kurulur, NVIC'e istek gider, ISR çalışır. Olay: EMR açık, PR kurulmaz, sadece bir darbe üretilir; ISR çalışmaz, `WFE` ile uyuyan çekirdeği uyandırır.
2. PA0 ve PB0: Hayır, ikisi de hat 0'dır ve `SYSCFG_EXTICR1`'deki tek bir alan ikisinden birini seçer. PA0 ve PB1: Evet, farklı hatlar.
3. Hat 7 → `SYSCFG_EXTICR2` (C'de `EXTICR[1]`), bit 15:12, değer `0100` (PE). İşleyici `EXTI9_5_IRQHandler`.
4. `|=` önce PR'yi okur; o anda başka hatların bitleri de 1 ise onlar da 1 olarak geri yazılır ve `rc_w1` olduğu için temizlenir. Henüz işlenmemiş kesmeler kaybolur. Doğrusu `EXTI->PR = 1u << 3;`.
5. Beş hat tek bir vektörü paylaşır; işleyicinin hangi hattın (veya hangilerinin) tetiklendiğini bilmesinin tek yolu PR bitleridir. Her tetiklenen hattın bitini ayrı ayrı temizleyip ilgili işi yapmalıdır.
6. Debounce sinyalin 10–20 ms kararlı kalmasını beklemeyi gerektirir. ISR'da beklemek o süre boyunca daha düşük öncelikli bütün kesmeleri ve ana kodu durdurur. ISR sadece olayı kaydeder; bekleme ana döngüde (veya zamanlayıcıyla) yapılır.

---

## <a name="c17-1711-uygulamalı-lab-ve-kodlama-soruları"></a>17.11 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/17_exti/lab/`](../code/17_exti/lab/).

<b>Lab 17.1 — Pin planla.</b> Bir cihazda dört buton kesmeyle okunacak. Donanımcı şu pinleri önerdi: PA0, PC0, PB5, PD13. Sorun var mı? Varsa en az değişiklikle düzelt; her buton için `EXTICR` alanını ve işleyiciyi yaz.

<b>Çözüm:</b> PA0 ve PC0 aynı hatta (0): ikisi birlikte olmaz. PC0'ı numarası boş bir pine taşı, örneğin PC1.

| Buton | Hat | `EXTICR` alanı | Değer | İşleyici |
|---|---|---|---|---|
| PA0 | 0 | `EXTICR1` bit 3:0 | `0000` | `EXTI0_IRQHandler` |
| PC1 | 1 | `EXTICR1` bit 7:4 | `0010` | `EXTI1_IRQHandler` |
| PB5 | 5 | `EXTICR2` bit 7:4 | `0001` | `EXTI9_5_IRQHandler` |
| PD13 | 13 | `EXTICR4` bit 7:4 | `0011` | `EXTI15_10_IRQHandler` |

Bu kontrolü sürücü de yapıyor: PC0 için `exti_init`, hat 0 PA'da açıkken `EXTI_ERR_BUSY` döndürür.

<b>Lab 17.2 — Hat hesabını test et.</b> `exti_irq_of_line()`, `exti_cr_index()` ve `exti_cr_shift()`'i 16 hattın hepsi için bilgisayarda test et; IRQ numaralarını RM0090 Table 62 ile karşılaştır.

<b>Çözüm</b> ([`exti_map_test.c`](../code/17_exti/lab/exti_map_test.c), `make exti_map_test`):

```c
/* RM0090 Table 62: EXTI0..4 = IRQ 6..10, EXTI9_5 = 23, EXTI15_10 = 40 */
static const int expect_irq[16] = { 6, 7, 8, 9, 10, 23, 23, 23, 23, 23,
                                    40, 40, 40, 40, 40, 40 };

for (uint32_t line = 0; line < 16u; line++) {
    int irq = (int)exti_irq_of_line(line);
    int ok = (irq == expect_irq[line]);
    ...
}
```

```bash
cd ~/Embedded_System/code/17_exti/lab
make exti_map_test
./exti_map_test
```

Çıktı [17.4](#c17-174-kesme-vektörleri)'teki görüntüde. Yardımcılar `exti.h`'de `static inline`: Hem sürücü hem test aynı kodu kullanıyor.

<b>Lab 17.3 — Buton olmadan test.</b> EXTI sürücüsünü kartta, hiçbir şeye basmadan dene: PA1 hattını ayarla ve kesmeyi `SWIER` ile yazılımdan üret. Callback turuncu LED'i terslesin.

<b>Çözüm</b> ([`swier.c`](../code/17_exti/lab/swier.c), `make swier.elf`):

```c
static void on_line(uint32_t line, void *ctx)
{
    (void)line;
    (void)ctx;
    g_callbacks++;
    gpio_toggle(LED_ORANGE);
}

int main(void)
{
    ...
    (void)exti_init(TEST_PIN, &cfg);

    for (;;) {
        for (volatile uint32_t n = 0; n < 1000000u; n++) {
        }
        exti_trigger_sw(1u);            /* SWIER1 = 1 -> PR1 -> EXTI1_IRQHandler -> on_line */
    }
}
```

Beklenen: Turuncu LED düzenli aralıkla yanıp söner. `SWIER` donanım kenarıyla aynı yolu izler: PR kurulur, NVIC'e gider, `dispatch` callback'i çağırır. Böylece sürücünün kesme tarafı, sinyal üreteci olmadan doğrulanır.

---

## <a name="c17-1712-mülakat-soruları-ve-cevapları"></a>17.12 Mülakat Soruları ve Cevapları

<b>S1. PA0 ve PB0'ı aynı anda EXTI ile kullanabilir miyim?</b>

<b>İdeal cevap:</b> Hayır. STM32'de EXTI hattı pin numarasıyla belirlenir; her hattın önünde portu seçen bir multiplexer vardır (`SYSCFG_EXTICR`) ve aynı anda tek bir port seçilebilir. PA0 ve PB0 ikisi de hat 0'ı ister. Çözümler: Butonlardan birini farklı numaralı bir pine taşımak, birini polling ile okumak veya iki sinyali dışarıda birleştirip kesmede ikisini de okumak. Bu yüzden kesmeyle okunacak pinler şematik aşamasında planlanır.

<b>Mülakatçı neyi ölçüyor?</b> Yazılım-donanım sınırındaki kısıtları ve pin planlamasının erken yapılması gerektiğini bilmeni.

---

<b>S2. EXTI'de pending bitini temizlemezsen ne olur?</b>

<b>İdeal cevap:</b> PR biti NVIC'e giden isteği aktif tutar. ISR'dan döner dönmez kesme yeniden pending olur ve işleyici tekrar çalışır; işlemci sonsuza kadar aynı ISR'a girip çıkar, ana döngü ve daha düşük öncelikli her şey durur. Program "donmuş" görünür ama debugger'da durdurulunca hep aynı ISR'da bulunur. PR `rc_w1`'dir: 1 yazılarak, `|=` ile değil düz atamayla temizlenir.

---

<b>S3. `rc_w1` bir register'ı neden `|=` ile yazmamalısın?</b>

<b>İdeal cevap:</b> `|=` bir oku-değiştir-yaz'dır: Register'ın o anki değerini okur ve aynen geri yazar. `rc_w1`'de 1 yazmak biti temizlediği için, okunduğu anda 1 olan bütün bitler temizlenir: Sadece kendi bayrağını değil, henüz işlenmemiş diğer bayrakları da silersin. Doğrusu sadece temizlenecek bitin 1 olduğu bir değerle düz atamadır: `EXTI->PR = 1u << n`. Aynı kural `rc_w0` register'larında tersine geçerlidir.

---

<b>S4. Bir sürücü uygulamaya kesmeyi nasıl haber verir? Callback'in riskleri nelerdir?</b>

<b>İdeal cevap:</b> Yaygın yol geri çağırma: Uygulama init sırasında bir fonksiyon işaretçisi ve isteğe bağlı bir bağlam işaretçisi (`void *ctx`) verir; sürücünün ISR'ı olayı işler ve callback'i çağırır. Avantajı sürücünün uygulamayı tanımaması, ortak vektör ve bayrak temizleme gibi ayrıntıların tek yerde olmasıdır. Riskleri: Callback ISR bağlamında çalışır, bu yüzden kısa olmalı, beklememeli, yeniden girilemeyen fonksiyon çağırmamalıdır; paylaştığı veriler `volatile` ve gerekirse kritik bölgeyle korunmalıdır. Alternatifler: sürücünün kurduğu bir bayrak veya kuyruğu ana döngünün okuması, RTOS'ta bir semafor veya kuyruk mesajı.

---

<b>S5. Buton kesmesinde sıçramayı nasıl ele alırsın?</b>

<b>İdeal cevap:</b> ISR'da beklemem. İlk kenarda kesmeyi kullanıp hattı maskelerim ve bir bayrak kurarım; ana döngü (veya bir zamanlayıcı kesmesi) 10–20 ms boyunca pini örnekleyip basışın kararlı olduğunu doğrular, işi yapar, sonra bekleyen biti temizleyip hattı açar. Alternatifler: kesmeyi hiç kullanmayıp periyodik bir zamanlayıcıda polling, ya da donanımda RC filtre ve Schmitt trigger. Kesme yolunun avantajı işlemcinin basışa kadar uyuyabilmesidir.

---

<b>S6. EXTI'deki "event" modu ne işe yarar?</b>

<b>İdeal cevap:</b> Event modunda (EMR) hat kesme üretmez; bir darbe üretir ve PR kurulmaz. Bu darbe `WFE` ile uyuyan çekirdeği uyandırır. Uyandıktan sonra temizlenecek bir bayrak ve çalışacak bir ISR yoktur; kod `WFE`'den sonraki satırdan devam eder. Basit "bir şey olunca uyan ve devam et" durumlarında kesme işleyicisi yazmadan ve kesme gecikmesi olmadan düşük güçlü bekleme sağlar (Bölüm 30).

---

## <a name="c17-1713-kaynakça"></a>17.13 Kaynakça

- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 12.2 (EXTI: blok şeması, işlevsel tanım, hat eşlemesi), 12.3 (EXTI register'ları), 9.2 (SYSCFG, STM32F405/407), Table 62 (vektör tablosu).
- STMicroelectronics, <i>UM1472</i>, Rev 9. Bölüm 7.6 (kullanıcı butonu B1, PA0).
- Jack G. Ganssle, ["A Guide to Debouncing"](https://www.ganssle.com/debouncing.htm).
- Elecia White, <i>Making Embedded Systems</i>, 2. baskı, O'Reilly. Kesmeler ve callback'ler.


<div class="page-break"></div>

# <a name="c18-bölüm-18--systick-ile-zaman-tabanı"></a>Bölüm 18 — SysTick ile Zaman Tabanı

> <b>Bu bölümde:</b>
> - Cortex-M'nin SysTick zamanlayıcısını PM0214'den okuyup 1 ms'lik bir zaman tabanı kuracaksın.
> - RELOAD değerini hesaplayacak, 24 bitlik sınırı ve saat kaynağı seçimini göreceksin.
> - Bloklayan `delay_ms()`'in sorunlarını ve bloklamayan `systick_elapsed()` desenini öğreneceksin.
> - 32 bitlik milisaniye sayacının 49,7 günde bir taşmasının neden zaman aşımı hesabını bozmadığını kanıtlayacaksın.
> - Basit bir işbirlikçi görev zamanlayıcısı yazıp üç görevli bir süper döngü kuracaksın.
>
> <b>Ön koşul:</b> [Bölüm 14](#c14-bölüm-14--rcc-saat-ağacı-ve-çevre-birimi-saatleri) — saat frekansları, [Bölüm 16](#c16-bölüm-16--i̇stisnalar-kesmeler-ve-nvic) — kesmeler ve öncelik, [Bölüm 15](#c15-bölüm-15--gpio-sürücüsü-ve-sürücü-tasarımı) — debounce.

---

Şimdiye kadar zamanı boş döngülerle ölçtük: `delay_ms` için "döngü başına yaklaşık 6 çevrim" diye tahmin yürüttük. Bu yaklaşım derleyici ayarı, saat frekansı veya Flash bekleme durumu değişince bozulur ve beklerken işlemciyi tamamen meşgul eder. Bu bölümde gerçek bir zaman tabanı kuracağız: her milisaniye bir kesme üreten <b>SysTick</b>.

SysTick ile [6.10](#c6-610-mini-proje)'da `volatile` konusunu işlerken tanışmıştık. Şimdi onu bir sürücüye dönüştürüyoruz.

## <a name="c18-181-systick-zamanlayıcısı"></a>18.1 SysTick Zamanlayıcısı

SysTick, ST'nin değil Arm'ın birimidir: Her Cortex-M3/M4/M7'de aynı adreste ve aynı register'larla bulunur. RTOS'ların hepsi zaman tabanı olarak onu kullanır; bu yüzden taşınabilir koddan beklenen bir zamanlayıcıdır.

![PM0214 4.5: işlemcinin 24 bitlik SysTick zamanlayıcısı yeniden yükleme değerinden sıfıra sayar, sonra yeniden yükler; debug için durdurulunca sayaç azalmaz; Table 54: STK_CTRL 0xE000E010, STK_LOAD ve STK_VAL reset değeri Unknown, STK_CALIB](../images/systick/pm_systick.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.5 "SysTick timer (STK)", Table 54, s. 246</sub>

- ① <b>24 bitlik, aşağı sayan</b> bir sayaç: RELOAD değerinden 0'a iner, bir sonraki saat kenarında yeniden RELOAD'a döner. 0'a ulaştığı her seferinde bir kesme üretebilir.
- ② Debugger işlemciyi durdurunca SysTick de durur. Breakpoint'te beklerken zaman "akmaz"; programın ölçtüğü süreler gerçek süreden kısa çıkar.
- ③ `STK_LOAD` ve `STK_VAL`'in reset değeri <b>bilinmiyor</b>: İkisi de kullanmadan önce yazılmalıdır.

Dört register'ın ikisini, `CTRL` ve `LOAD`'u, [Bölüm 6](#c6-bölüm-6--volatile-const-static-extern-anahtar-kelimeler-ve-bellek)'da görmüştük:

![PM0214 STK_CTRL: bit 16 COUNTFLAG, bit 2 CLKSOURCE, bit 1 TICKINT, bit 0 ENABLE işaretli](../images/keywords/pm_stk_ctrl.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.5.1 "SysTick control and status register (STK_CTRL)", s. 247</sub>

| Bit | Ad | Anlamı |
|---|---|---|
| 0 | `ENABLE` | Sayacı başlat |
| 1 | `TICKINT` | 0'a ulaşınca SysTick istisnası üret |
| 2 | `CLKSOURCE` | 1: işlemci saati (HCLK), 0: HCLK / 8 |
| 16 | `COUNTFLAG` | Son okumadan bu yana 0'a ulaştı mı? (okuyunca temizlenir) |

<b>Saat kaynağı.</b> `CLKSOURCE = 0` "dış referans saat" demektir; STM32F4'te bu HCLK / 8'dir. [14.1](#c14-141-saat-ağacı)'deki saat ağacında "/8 → to Cortex System timer" kutusu buydu. 168 MHz'de iki seçenek: 168 MHz veya 21 MHz.

SysTick'in kesmesi bir çevre birimi kesmesi değil, bir çekirdek istisnasıdır: `SysTick_IRQn = −1`, işleyicinin adı `SysTick_Handler`. Önceliği NVIC'te değil SCB'deki `SHPR3`'te tutulur; [16.7](#c16-167-nvic-sürücüsü)'deki `nvic_set_priority` bunu biliyor.

---

## <a name="c18-182-reload-hesabı"></a>18.2 RELOAD Hesabı

Sayaç RELOAD'dan 0'a kadar sayıp yeniden yüklendiği için bir periyot <b>RELOAD + 1</b> saat çevrimidir. N çevrimlik periyot için:

```text
RELOAD = N − 1          N = saat / tick_frekansı

168 MHz, 1 kHz:  N = 168 000      RELOAD = 167 999
16 MHz (HSI):    N = 16 000       RELOAD = 15 999
```

İki sınır var:

![PM0214 4.5.2: RELOAD değeri 0x00000001-0x00FFFFFF aralığında olabilir; 4.5.3: VAL'e herhangi bir değer yazmak onu 0 yapar ve CTRL'deki COUNTFLAG'i temizler](../images/systick/pm_stk_reload_val.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.5.2 ve 4.5.3, s. 248–249</sub>

- ① RELOAD en çok `0xFF FFFF` = 16 777 215. 168 MHz'de bir periyot en çok 16 777 216 / 168 MHz ≈ <b>100 ms</b>. 10 Hz'lik (100 ms) bir tick bile HCLK'a sığmaz; HCLK / 8 ile sığar.
- ② `VAL`'e herhangi bir değer yazmak onu 0 yapar. Başlatmadan önce bir kez yazılır; böylece ilk periyot bilinmeyen bir değerden değil, tam RELOAD'dan başlar.

Başlatma sırası da belgede yazıyor:

![PM0214 4.5.5: SysTick'in reload ve current değerleri reset'te tanımsızdır, doğru başlatma sırası: 1. reload değerini yaz, 2. current değeri temizle, 3. Control and Status register'ı yaz](../images/systick/pm_systick_init.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.5.5 "SysTick design hints and tips", s. 250</sub>

- ① `LOAD` → `VAL` → `CTRL`. Sayaç `CTRL`'deki `ENABLE` ile başlar; ondan önce her şey hazır olmalıdır.

Farklı saat ve tick frekansları için hesap (Lab 18.1, sürücünün kendi fonksiyonuyla, bilgisayarda):

![./reload_test: 16 MHz 1000 Hz RELOAD 15999; 168 MHz 1000 Hz HCLK 167999, HCLK/8 20999; 168 MHz 10 Hz HCLK ERR_RANGE, HCLK/8 2099999; 1 Hz ERR_RANGE; 300 Hz ERR_PARAM; 14,7456 MHz 1000 Hz ERR_INEXACT](../images/systick/01_reload.png)

Son satır ince bir hata türünü gösteriyor: 14,7456 MHz'lik bir kristalde 1 ms = 14 745,6 çevrim. RELOAD tam sayı olmak zorunda; 14 745 seçilirse her milisaniye 0,6 çevrim (40 ns) kısa olur. Küçük görünür ama günde 3,5 saniye eder. Sürücü bu durumda sessizce yuvarlamak yerine `SYSTICK_ERR_INEXACT` döndürüyor.

---

## <a name="c18-183-systick-sürücüsü"></a>18.3 SysTick Sürücüsü

[15.4](#c15-154-genel-kapsamlı-sürücü-tasarımı)'teki kurallarla. [`code/drivers/systick.h`](../code/drivers/systick.h):

```c
typedef enum {                      /* STK_CTRL CLKSOURCE kodlarıyla aynı */
    SYSTICK_CLK_HCLK_DIV8 = 0,      /* reset değeri: HCLK / 8 (RM0090 7.2) */
    SYSTICK_CLK_HCLK      = 1       /* işlemci saati */
} systick_clk_t;

typedef void (*systick_hook_t)(void);

typedef struct {
    uint32_t       tick_hz;         /* kesme frekansı; 1000'i tam bölmeli */
    systick_clk_t  clock;
    uint8_t        priority;        /* NVIC önceliği 0..15 */
    systick_hook_t on_tick;         /* her kesmede ISR içinden; NULL olabilir */
} systick_config_t;

systick_status_t systick_init(const systick_config_t *cfg);
uint32_t systick_ms(void);
void systick_delay_ms(uint32_t ms);

/* start'tan bu yana en az ms geçti mi? İşaretsiz çıkarma sayaç taşmasına dayanıklıdır. */
static inline int systick_elapsed(uint32_t start, uint32_t ms)
{
    return (uint32_t)(systick_ms() - start) >= ms;
}
```

Tasarım kararları:

- <b>Arayüz milisaniye konuşur, tick değil.</b> Uygulama "500 ms" der; kesmenin kaç Hz'de geldiği sürücünün işidir. Bunun için `tick_hz` 1000'i tam bölmelidir (1000, 100, 10...): Sayaç her kesmede `1000 / tick_hz` ms artar. Daha seyrek tick daha az kesme, daha az güç demektir; bedeli çözünürlüktür.
- <b>Saat frekansı sabit değil.</b> `systick_init` HCLK'ı `rcc_get_clocks()`'tan okur ([14.6](#c14-146-adım-adım-168-mhz)). Saat ayarı başarısız olup 16 MHz'de kalınsa bile milisaniye yine milisaniyedir.
- <b>RELOAD hesabı ayrı bir saf fonksiyon</b> (`systick_reload_for`): Yukarıdaki tabloyu bilgisayarda üreten de buydu.
- <b>`on_tick`</b>: Her tick'te ISR'dan çağrılan isteğe bağlı fonksiyon. Kısa, düzenli işler için (ör. buton örnekleme); [Bölüm 17](#c17-bölüm-17--exti-harici-kesmeler)'deki callback ile aynı desen.

[`code/drivers/systick.c`](../code/drivers/systick.c):

```c
static volatile uint32_t s_ms;          /* ISR yazar, herkes okur: 32 bit tek LDR ile okunur */
static uint32_t s_ms_per_tick = 1u;
static systick_hook_t s_hook;

systick_status_t systick_init(const systick_config_t *cfg)
{
    rcc_clocks_t clk;
    uint32_t reload;

    if (cfg->priority > NVIC_PRIO_LOWEST) {
        return SYSTICK_ERR_PARAM;
    }
    rcc_get_clocks(&clk);
    systick_status_t st = systick_reload_for(clk.hclk, cfg->clock, cfg->tick_hz, &reload);
    if (st != SYSTICK_OK) {
        return st;                                          /* donanıma dokunmadan */
    }

    SysTick->CTRL = 0u;                                     /* ENABLE = 0: önce durdur */
    s_ms_per_tick = 1000u / cfg->tick_hz;
    s_hook = cfg->on_tick;
    (void)nvic_set_priority(SysTick_IRQn, cfg->priority);   /* SHPR3, PRI_15 */

    SysTick->LOAD = reload;                                 /* RELOAD = N - 1 */
    SysTick->VAL  = 0u;                                     /* CURRENT = 0, COUNTFLAG = 0 */
    SysTick->CTRL = ((uint32_t)cfg->clock << 2)             /* CLKSOURCE */
                  | SysTick_CTRL_TICKINT_Msk                /* TICKINT = 1: kesme */
                  | SysTick_CTRL_ENABLE_Msk;                /* ENABLE = 1 */
    return SYSTICK_OK;
}

void SysTick_Handler(void)
{
    s_ms += s_ms_per_tick;
    if (s_hook) {
        s_hook();
    }
}
```

`s_ms` 32 bit: [Lab 16.2](#c16-1614-uygulamalı-lab-ve-kodlama-soruları)'deki 64 bitlik sayacın aksine tek bir `LDR` ile okunur, okuması bölünmez; `systick_ms()` kritik bölge gerektirmez. Sadece ISR yazar; ana kod sadece okur.

Derlenmiş işleyici on komuttan kısa:

![make: superloop.elf text 2704 data 88; objdump SysTick_Handler: iki adres yükleme, s_ms ve s_ms_per_tick okuma, add r2 r0 ile toplama, str ile yazma, cbz r1 ile on_tick NULL kontrolü, bx r1 ile on_tick'e atlama, bx lr](../images/systick/04_mini.png)

```bash
cd ~/Embedded_System/code/18_systick/mini
make
arm-none-eabi-objdump -d superloop.elf | grep -A9 '<SysTick_Handler>:'
```

`cbz r1, ...`: `on_tick` NULL ise doğrudan dön; değilse `bx r1` ile ona atla (tail call, [17.5](#c17-175-exti-sürücüsü)'teki `dispatch` gibi). 168 MHz'de her milisaniye birkaç düzine çevrim: işlemci zamanının binde birinden az.

---

## <a name="c18-184-bloklayan-bekleme-delay_ms"></a>18.4 Bloklayan Bekleme: delay_ms

```c
void systick_delay_ms(uint32_t ms)
{
    uint32_t start = s_ms;
    while ((uint32_t)(s_ms - start) < ms + s_ms_per_tick) {
        __WFI();                                            /* bir sonraki kesmeye kadar uyu */
    }
}
```

İki ayrıntı:

- <b>Bir tick fazla.</b> `start` alındıktan hemen sonra bir tick gelebilir. `delay_ms(1)` sadece "sayaç 1 artana kadar" bekleseydi, bu 1 ms de olabilir 0,001 ms de. "En az `ms` bekle" sözünü tutmak için bir tick fazlası beklenir. Sonuç: Gerçek bekleme `ms` ile `ms + 1` arasında.
- <b>`__WFI()`</b>: Beklerken işlemci her tick arasında uyur; boş döngünün aksine güç harcamaz.

Ama bloklayan bekleme hâlâ bloklayandır: Beklerken başka hiçbir şey yapılamaz. 500 ms bekleyen bir LED kodu, o sırada basılan butonu kaçırır. İki tuzağı daha var:

> [!WARNING]
> `delay_ms`'i bir ISR içinden çağırma. ISR'ın önceliği SysTick'inkinden yüksek veya eşitse SysTick kesmesi gelemez, `s_ms` hiç artmaz ve program sonsuza kadar bekler. Biz SysTick'i en düşük önceliğe (15) koyduğumuz için bu her ISR için geçerlidir.

Kural: `delay_ms` sadece açılışta, basit testlerde ve gerçekten "hiçbir şey yapmadan bekle" denen yerlerde.

---

## <a name="c18-185-bloklamayan-zamanlama"></a>18.5 Bloklamayan Zamanlama

Bloklamamak için beklemek yerine <b>sormak</b> gerekir: "Son çalışmadan bu yana 500 ms geçti mi?"

```c
static uint32_t s_last;

void led_poll(void)
{
    if (systick_elapsed(s_last, 500u)) {    /* (now - s_last) >= 500 */
        s_last += 500u;
        gpio_toggle(LED_GREEN);
    }
}
```

`led_poll()` her çağrıldığında anında döner. Ana döngü onu ve başka işleri sürekli çağırır; her biri zamanı geldiğinde iş yapar.

### <a name="c18-sayaç-taşınca-ne-olur"></a>Sayaç taşınca ne olur?

32 bitlik milisaniye sayacı 2³² ms = <b>49,7 günde</b> bir taşar: `0xFFFF FFFF`'ten sonra `0`. Bir cihaz aylarca açık kalabilir; zaman hesabı taşmada bozulmamalıdır.

İki yazımı karşılaştıralım (Lab 18.2). `start` taşmadan 256 ms önce alınmış, zaman aşımı 500 ms:

![./timeout_test: start 0xFFFFFF00, timeout 500; geçen 0, 100, 255 ms için yanlış yazım "doldu" diyor; doğru yazım 500 ms'de doluyor; now 0xFFFFFFFF'ten 0x00000000'a taşıyor ama now-start düzgün artıyor](../images/systick/02_timeout.png)

```c
(uint32_t)(now - start) >= timeout     /* doğru */
now >= start + timeout                 /* yanlış */
```

- <b>Yanlış yazım</b>: `start + timeout` = `0xFFFF FF00 + 500` taşar ve `0x0000 00F4` olur. `now` (`0xFFFF FFxx`) bundan büyük olduğu için daha hiç zaman geçmeden "doldu" der.
- <b>Doğru yazım</b>: `now − start` işaretsiz çıkarmadır ve sonuç 2³²'ye göre (modüler) hesaplanır. `0x0000 0000 − 0xFFFF FF00` = `0x100` = 256: gerçekten geçen süre. Taşma, çıkarmada kendiliğinden düzelir.

Kural: <b>Zamanları asla toplayıp karşılaştırma; çıkarıp farkı karşılaştır.</b> Tek koşul, ölçülen sürenin 49,7 günden kısa olmasıdır.

> [!NOTE]
> Bu hata gerçek dünyada yaşandı: Windows 95 ve 98, milisaniye sayacının (GetTickCount) taşması yüzünden 49,7 gün kesintisiz çalışınca kilitleniyordu. Hata, sistem nadiren o kadar uzun açık kaldığı için yıllarca fark edilmedi.

---

## <a name="c18-186-basit-bir-görev-zamanlayıcısı"></a>18.6 Basit Bir Görev Zamanlayıcısı

[18.5](#c18-185-bloklamayan-zamanlama)'teki deseni birkaç görev için tekrar tekrar yazmak yerine genelleştirelim: Her görev bir fonksiyon ve bir periyot. Ana döngü bir <b>zamanlayıcı</b> (scheduler) çağırır; zamanı gelen görevler sırayla çalışır.

<b>İşbirlikçi</b> (cooperative): Görevler birbirini kesmez; her görev işini bitirip kendisi döner. Bu basitlik bir sözleşme gerektirir: <b>Görevler kısa olmalı ve beklememelidir.</b> 300 ms bekleyen bir görev o sürede bütün diğer görevleri bekletir. Görevlerin birbirini kesebildiği <b>öncelikli</b> (preemptive) çizelgeleme RTOS'un işidir (Bölüm 31).

[`code/drivers/sched.h`](../code/drivers/sched.h):

```c
typedef void (*sched_fn_t)(void *ctx);

typedef struct {
    const char *name;
    sched_fn_t  fn;
    void       *ctx;                /* fn'e aynen verilir */
    uint32_t    period_ms;
    uint32_t    next_ms;            /* bir sonraki çalışma zamanı */
    uint32_t    runs;               /* kaç kez çalıştı */
    uint32_t    skipped;            /* kaçırılan periyot sayısı (aşırı yük) */
} sched_task_t;

void sched_init(sched_task_t *tasks, size_t count, uint32_t now_ms);
size_t sched_run(sched_task_t *tasks, size_t count, uint32_t now_ms);
```

Zamanlayıcı zamanı <b>parametre olarak</b> alıyor; SysTick'i hiç bilmiyor. Kartta `sched_run(tasks, n, systick_ms())` çağrılır; bilgisayardaki testte sahte bir zaman verilir.

[`code/drivers/sched.c`](../code/drivers/sched.c):

```c
size_t sched_run(sched_task_t *tasks, size_t count, uint32_t now_ms)
{
    size_t ran = 0;

    for (size_t i = 0; i < count; i++) {
        sched_task_t *t = &tasks[i];
        if ((int32_t)(now_ms - t->next_ms) < 0) {
            continue;                                   /* henüz zamanı gelmedi */
        }
        t->next_ms += t->period_ms;
        if ((int32_t)(now_ms - t->next_ms) >= 0) {      /* bir periyottan fazla geç kaldı */
            uint32_t late = now_ms - t->next_ms;
            t->skipped += late / t->period_ms + 1u;
            t->next_ms = now_ms + t->period_ms;         /* yeniden hizala */
        }
        t->fn(t->ctx);
        t->runs++;
        ran++;
    }
    return ran;
}
```

- <b>`(int32_t)(now − next) < 0`</b>: "next henüz gelmedi". Farkı işaretli okumak, iki zamandan hangisinin önce olduğunu taşmadan bağımsız söyler (fark 24,8 günden küçük olduğu sürece).
- <b>`next += period`, `next = now + period` değil.</b> Görev 3 ms geç çalışırsa ikincisi bir sonraki periyodu 3 ms kaydırır; bu kaymalar birikir ve 100 ms'lik görev zamanla 100 ms'den seyrek çalışır. Birincisi sabit bir zaman çizelgesine bağlı kalır: Ortalama periyot kaymaz.
- <b>Aşırı yük</b>: Görev bir periyottan fazla geç kaldıysa kaçırılan çalışmalar art arda yapılmaz (bu bir patlama yaratır), atlanır ve `skipped`'de sayılır. Sahada `skipped`'in sıfırdan büyük olması "sistem yetişemiyor" uyarısıdır.

Bilgisayarda üç deney (Lab 18.3):

![./sched_test: Deney 1'de 1000 ms'de fast 10, medium 4, slow 1 kez çalıştı; Deney 2'de 300 ms bekleyen slow görevi yüzünden fast 8 periyot kaçırdı; Deney 3'te sayaç taşmasının üzerinden de sonuç 10, 4, 1](../images/systick/03_sched.png)

Deney 2 işbirlikçi çizelgelemenin zayıf noktasını sayılarla gösteriyor: "slow" görevi her çalışmasında 300 ms bekleyince 100 ms'lik "fast" görevi 2 saniyede 20 yerine 11 kez çalışabildi.

---

## <a name="c18-187-özet"></a>18.7 Özet

- SysTick: Cortex-M çekirdeğinin 24 bitlik, aşağı sayan zamanlayıcısı. `CTRL` (ENABLE, TICKINT, CLKSOURCE, COUNTFLAG), `LOAD`, `VAL`, `CALIB`. Debugger durdurunca durur.
- Saat kaynağı HCLK veya HCLK / 8. `RELOAD = N − 1`, `N = saat / tick_hz`, RELOAD ≤ `0xFF FFFF` (168 MHz'de en çok ~100 ms).
- Başlatma sırası: `LOAD` → `VAL = 0` → `CTRL`. SysTick bir çekirdek istisnasıdır (IRQ −1); önceliği SHPR3'te.
- Sürücü milisaniye konuşur; saat frekansını RCC'den okur; RELOAD hesabı saf fonksiyon. 32 bitlik `s_ms` tek komutla okunur.
- `delay_ms` bloklar; en az `ms`, en çok `ms + 1` bekler; ISR içinden çağrılmaz.
- Bloklamayan desen: `(uint32_t)(now − start) >= timeout`. 49,7 günlük taşmaya dayanıklıdır; `now >= start + timeout` değildir.
- İşbirlikçi zamanlayıcı: görevler sırayla, sonuna kadar çalışır; `next += period` ile kaymaz; görevler beklememelidir.

| Akılda kalsın | |
|---|---|
| 1 ms, 168 MHz | `RELOAD = 167 999` |
| 24 bit sınır | 168 MHz'de ~100 ms |
| Başlatma | `LOAD`, `VAL = 0`, `CTRL` |
| Zaman aşımı | `(uint32_t)(now - start) >= timeout` |
| Taşma | 2³² ms = 49,7 gün |
| Görev | Kısa, bekleme yok, `next += period` |

---

## <a name="c18-188-karşılaşılabilecek-problemler"></a>18.8 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Süreler 8 kat uzun | `CLKSOURCE = 0` (HCLK / 8) seçilmiş, hesap HCLK'a göre yapılmış | Kaynağı ve hesabı aynı tut |
| Saat değişince süreler bozuldu | `systick_init` saat ayarından önce çağrıldı | Saat ayarından sonra (yeniden) `systick_init` |
| İlk gecikme rastgele uzunlukta | `VAL` yazılmadan başlatıldı | `LOAD`, `VAL = 0`, `CTRL` sırası |
| Program `delay_ms` içinde donuyor | ISR içinden çağrıldı veya SysTick kesmesi kapalı | `delay_ms` sadece ana koddan |
| 49 gün sonra zamanlayıcılar bozuluyor | `now >= start + timeout` | Çıkarıp karşılaştır |
| Debug'da süreler kısa ölçülüyor | Breakpoint'te SysTick durur | Ölçümü serbest çalışırken yap |
| Bir görev diğerlerini geciktiriyor, `skipped` artıyor | Görev içinde bekleme veya uzun iş | İşi parçala, durum makinesine çevir |
| `systick_init` `SYSTICK_ERR_RANGE` döndürüyor | Tick periyodu 24 bite sığmıyor | Daha yüksek `tick_hz` veya `HCLK_DIV8` |

---

## <a name="c18-189-mini-proje"></a>18.9 Mini Proje

### <a name="c18-gereksinim"></a>Gereksinim

Farklı periyotlarda çalışan üç görevli bir süper döngü:

| Görev | Periyot | İş |
|---|---|---|
| `led` | 250 ms | Yeşil LED'i tersle |
| `button` | 10 ms | Butonu oku, debounce et; her basışta mavi LED'i tersle |
| `status` | 1000 ms | Turuncu LED'i tersle, çalışma süresini say |

Görevler arasında işlemci uyusun. Hiçbir görev beklemesin.

### <a name="c18-kod"></a>Kod

[`code/18_systick/mini/main.c`](../code/18_systick/mini/main.c):

```c
static void button_task(void *ctx)
{
    (void)ctx;
    if (debounce_update(&s_button, gpio_read(BUTTON_USER)) == DEBOUNCE_PRESSED) {
        gpio_toggle(LED_BLUE);
    }
}

sched_task_t g_tasks[] = {
    { .name = "led",    .fn = led_task,    .period_ms = 250u },
    { .name = "button", .fn = button_task, .period_ms = 10u },
    { .name = "status", .fn = status_task, .period_ms = 1000u },
};

int main(void)
{
    ...
    const systick_config_t tick = {
        .tick_hz  = 1000u,                              /* 1 ms */
        .clock    = SYSTICK_CLK_HCLK,
        .priority = 15u,                                /* en düşük: zaman tabanı bekleyebilir */
    };
    ...
    debounce_init(&s_button, 2u, 0u);                   /* 10 ms aralıkla 2 okuma = 20 ms */

    if (systick_init(&tick) != SYSTICK_OK) {
        gpio_write(LED_RED, 1);                         /* zaman tabanı yok: dur */
        for (;;) {
        }
    }

    sched_init(g_tasks, TASK_COUNT, systick_ms());
    for (;;) {
        sched_run(g_tasks, TASK_COUNT, systick_ms());
        __WFI();                                        /* bir sonraki tick'e kadar uyu */
    }
}
```

- <b>Buton artık her 10 ms'de bir okunuyor</b>, her milisaniye değil: [15.7](#c15-157-buton-ve-debounce)'deki debounce modülü aynı, sadece eşik 2 (2 × 10 ms = 20 ms). Örnekleme aralığı ile eşik birlikte süreyi belirler.
- <b>SysTick önceliği 15</b>: Zaman tabanı birkaç mikrosaniye beklemeye dayanır; acil kesmeleri geciktirmemeli ([16.5](#c16-165-öncelik-kim-kimi-keser)).
- <b>`__WFI()` döngünün sonunda</b>: `sched_run` işini bitirince işlemci bir sonraki kesmeye (en geç 1 ms sonra) kadar uyur. Görevler 1 ms'nin çok küçük bir kısmını kullandığı için işlemci zamanının büyük bölümünü uykuda geçirir.
- `size` çıktısındaki `data 88`: `g_tasks` ilk değerli bir dizi; `.data`'da (RAM'de yaşar, ilk değerleri Flash'ta, [Lab 13.1](#c13-1310-uygulamalı-lab-ve-kodlama-soruları)). `runs`, `next_ms` gibi alanları değiştiği için `const` olamaz.

[Bölüm 15](#c15-bölüm-15--gpio-sürücüsü-ve-sürücü-tasarımı) ve [Bölüm 17](#c17-bölüm-17--exti-harici-kesmeler)'nin mini projelerindeki kaba `delay_ms` döngüsü artık gereksiz: Aynı projeler `systick_delay_ms` veya görevlerle yazılabilir (Lab 18.4).

### <a name="c18-test"></a>Test

```bash
cd ~/Embedded_System/code/18_systick/mini
make flash
```

Beklenen davranış: Yeşil LED saniyede iki kez, turuncu saniyede bir kez yanıp söner; ikisi de düzenli ve birbirinden bağımsızdır. Butona her basışta mavi LED durum değiştirir; butonu basılı tutmak LED'leri etkilemez. GDB ile (temsili):

```text
(gdb) print g_uptime_s
$1 = 60
(gdb) print g_tasks[1]
$2 = {name = "button", fn = 0x80001c9 <button_task>, ctx = 0x0, period_ms = 10,
      next_ms = 60010, runs = 6000, skipped = 0}
```

---

## <a name="c18-1810-teorik-değerlendirme-soruları"></a>18.10 Teorik Değerlendirme Soruları

1. SysTick neden RTOS'ların ortak zaman tabanıdır?
2. 84 MHz HCLK ile 1 ms tick için RELOAD kaçtır? HCLK / 8 ile?
3. 168 MHz'de SysTick'in HCLK ile üretebileceği en uzun periyot nedir? 500 ms'lik bir tick nasıl elde edilir?
4. `LOAD` ve `CTRL`'yi yazıp `VAL`'i yazmamak ne gibi bir sonuç doğurur?
5. `systick_delay_ms(1)` en az ve en çok ne kadar bekler? Neden?
6. `(uint32_t)(now - start) >= timeout` neden sayaç taşmasında doğru çalışır?

### <a name="c18-cevap-anahtarı"></a>Cevap Anahtarı

1. Arm'ın çekirdek birimidir: Her Cortex-M3/M4/M7'de aynı adreste, aynı register'larla vardır. Bir RTOS onu kullanarak üreticiden bağımsız, taşınabilir bir zaman tabanı kurar.
2. HCLK: 84 000 − 1 = 83 999. HCLK / 8 = 10,5 MHz: 10 500 − 1 = 10 499.
3. 2²⁴ / 168 MHz ≈ 99,9 ms. 500 ms için HCLK / 8 (21 MHz): 10 500 000 çevrim, RELOAD 10 499 999 (sığar). Ya da 1 ms tick ve yazılımda sayma, ki normal yol budur.
4. `VAL`'in reset değeri belirsizdir. Sayaç o rastgele değerden saymaya başlar; ilk kesme 0 ile 2²⁴ çevrim arasında herhangi bir zamanda gelir. Ayrıca `COUNTFLAG` eski bir değerle kalabilir.
5. En az 1 ms, en çok yaklaşık 2 ms. Başlangıç zamanı iki tick arasında herhangi bir anda alınabilir; "en az 1 ms" sözünü tutmak için bir tick fazla beklenir.
6. İşaretsiz çıkarma 2³²'ye göre (modüler) yapılır: `now` taşıp küçük bir sayıya dönse bile `now − start` gerçekten geçen süreyi verir. Tek koşul sürenin 2³² ms'den (49,7 gün) kısa olmasıdır.

---

## <a name="c18-1811-uygulamalı-lab-ve-kodlama-soruları"></a>18.11 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/18_systick/lab/`](../code/18_systick/lab/). Lab 18.1–18.3 bilgisayarda çalışır.

<b>Lab 18.1 — RELOAD tablosu.</b> `systick_reload_for()` ile şu durumların sonucunu yazdıran bir program yaz: 16 ve 168 MHz'de 1 kHz; 168 MHz'de HCLK ve HCLK / 8 ile 10 Hz ve 1 Hz; 1000'i bölmeyen bir frekans; 14,7456 MHz'lik bir kristal.

<b>Çözüm</b> ([`reload_test.c`](../code/18_systick/lab/reload_test.c), `make reload_test`): Çıktı [18.2](#c18-182-reload-hesabı)'deki görüntüde.

```c
row(168000000u, SYSTICK_CLK_HCLK,        10u);  /* 16,8 milyon > 2^24 */
row(168000000u, SYSTICK_CLK_HCLK_DIV8,   10u);
row(14745600u,  SYSTICK_CLK_HCLK,      1000u);  /* UART kristali: 14745,6 çevrim */
```

```bash
cd ~/Embedded_System/code/18_systick/lab
make reload_test && ./reload_test
```

<b>Lab 18.2 — Taşma testi.</b> Zaman aşımının iki yazımını (`now - start >= timeout` ve `now >= start + timeout`), sayaç taşmadan hemen önce başlayan bir senaryoda karşılaştıran bir program yaz.

<b>Çözüm</b> ([`timeout_test.c`](../code/18_systick/lab/timeout_test.c), `make timeout_test`): Çıktı [18.5](#c18-185-bloklamayan-zamanlama)'teki görüntüde.

```c
const uint32_t start = 0xFFFFFF00u;         /* taşmaya 256 ms var */
...
uint32_t now = start + steps[i];            /* işaretsiz toplama: taşar */
int r = right(now, start, timeout);
int w = wrong(now, start, timeout);
```

```bash
make timeout_test && ./timeout_test
```

Testte 49,7 gün beklemek gerekmedi: Sayaç taşmadan hemen önceki bir değerden başlatıldı. Zamanla ilgili kodun sınır durumlarını test etmenin yolu budur. Gerçek projelerde aynı fikir, açılışta sayacı `0xFFFF0000` gibi bir değerden başlatmaktır: Taşma hataları ilk dakikada ortaya çıkar.

<b>Lab 18.3 — Zamanlayıcıyı test et.</b> `sched.c`'yi sahte bir zamanla test et: (1) 100, 250 ve 1000 ms'lik görevler 1000 ms'de kaç kez çalışır? (2) Görevlerden biri her çalışmasında 300 ms beklerse ne olur? (3) Sayaç taşmasının üzerinden geçerken sonuçlar değişir mi?

<b>Çözüm</b> ([`sched_test.c`](../code/18_systick/lab/sched_test.c), `make sched_test`): Çıktı [18.6](#c18-186-basit-bir-görev-zamanlayıcısı)'daki görüntüde.

```c
static uint32_t s_now;                  /* sahte zaman */

static void slow(void *ctx)  { (void)ctx; s_now += 300u; }   /* bloklayan görev */

static void simulate(sched_task_t *t, size_t n, uint32_t start, uint32_t duration)
{
    s_now = start;
    sched_init(t, n, s_now);
    while ((uint32_t)(s_now - start) <= duration) {   /* 0..duration dahil */
        sched_run(t, n, s_now);
        s_now++;                        /* 1 ms ilerle */
    }
}
```

`slow` görevi zamanı kendisi ileri atarak "300 ms süren bir iş"i taklit ediyor. Zamanlayıcı zamanı parametre olarak aldığı için bunu yapmak mümkün; `systick_ms()`'i içeriden çağırsaydı bilgisayarda test edilemezdi.

<b>Lab 18.4 — Eski projeyi güncelle.</b> [Bölüm 17](#c17-bölüm-17--exti-harici-kesmeler)'nin mini projesindeki kaba `delay_ms` döngüsünü `systick_delay_ms` ile değiştir. Ne değişir?

<b>Çözüm:</b> `s_loops_per_ms` hesabı ve `delay_ms` fonksiyonu silinir, `main`'de `systick_init` eklenir. `measure_press` içindeki `delay_ms(1u)` çağrıları `systick_delay_ms(1u)` olur; ama basılı kalma süresi artık bekleme sayısından değil zamandan ölçülmeli: başta `uint32_t t0 = systick_ms();`, sonda `return systick_ms() - t0;`. Sebep: `systick_delay_ms(1)` 1 ile 2 ms arasında bekler ([18.4](#c18-184-bloklayan-bekleme-delay_ms)); bekleme sayısını toplamak süreyi 2 katına kadar şişirir. Sonuç: Süreler derleyici ayarından ve saat hızından bağımsız olarak doğru, uzun basış eşiği gerçekten 1 saniye, beklerken işlemci `WFI` ile uyuyor.

---

## <a name="c18-1812-mülakat-soruları-ve-cevapları"></a>18.12 Mülakat Soruları ve Cevapları

<b>S1. `if (now - start >= timeout)` neden sayaç taşmasına dayanıklıdır?</b>

<b>İdeal cevap:</b> `now`, `start` ve `timeout` işaretsiz 32 bitlik sayılarsa çıkarma 2³²'ye göre yapılır. Sayaç `0xFFFF FF00`'dan `0x0000 0010`'a taşmış olsa bile `0x10 − 0xFFFF FF00` = `0x110`: gerçekten geçen 272 ms. Yani fark, taşmadan bağımsız olarak geçen süredir; karşılaştırma doğru sonucu verir. Koşul, ölçülen sürenin sayacın tam bir turundan (1 ms'lik sayaçta 49,7 gün) kısa olmasıdır. `now >= start + timeout` ise `start + timeout` taştığında yanlış sonuç verir. Ayrıca değişkenlerin işaretsiz olduğundan emin olurum; işaretli taşma C'de tanımsız davranıştır.

<b>Sık yapılan hata:</b> Farkı işaretli bir değişkene atayıp karşılaştırmak veya `int` kullanmak.

<b>Mülakatçı neyi ölçüyor?</b> Modüler aritmetiği ve uzun süre çalışan sistemlerdeki sınır durumlarını düşünmeni.

---

<b>S2. SysTick ile genel amaçlı bir zamanlayıcı (TIM) arasındaki fark nedir?</b>

<b>İdeal cevap:</b> SysTick Arm çekirdeğinin parçasıdır: 24 bit, sadece aşağı sayar, tek bir kesme üretir, her Cortex-M'de aynıdır. Bu yüzden işletim sistemi tick'i ve taşınabilir zaman tabanı için kullanılır. ST'nin TIM birimleri çevre birimidir: 16 veya 32 bit, yukarı/aşağı sayabilir, ön bölücüsü vardır, PWM üretir, giriş yakalar (input capture), DMA ve diğer birimleri tetikler, pinlere bağlanır. Hassas periyotlu işler, sinyal üretme ve ölçme TIM ile yapılır; SysTick genellikle tek bir genel zaman tabanı olarak ayrılır (Bölüm 19).

---

<b>S3. Bir ISR içinden `delay_ms()` çağırırsan ne olur?</b>

<b>İdeal cevap:</b> `delay_ms`, SysTick kesmesinin artırdığı sayacı bekler. ISR'ın önceliği SysTick'inkinden yüksek veya eşitse SysTick kesmesi o ISR bitene kadar çalışamaz; sayaç hiç artmaz ve program sonsuza kadar bekler (kilitlenme). SysTick daha öncelikli olsa bile ISR'ı milisaniyelerce uzatmak, daha düşük öncelikli bütün kesmeleri geciktirir. ISR'da bekleme yapılmaz; gerekiyorsa ISR bir bayrak kurar ve bekleme ana döngüde veya bir zamanlayıcıyla yapılır.

---

<b>S4. Süper döngü (zamanlayıcıyla) mı, RTOS mu? Nasıl karar verirsin?</b>

<b>İdeal cevap:</b> Görevler kısa, periyodik ve birbirinden bağımsızsa, en kötü durumda bütün görevlerin toplam süresi en kısa periyottan küçükse süper döngü yeterlidir: basit, deterministik, belleği az, hata ayıklaması kolay. RTOS'a geçme sebepleri: uzun süren ve kesilmesi gereken işler (ör. dosya yazma sırasında hızlı bir kontrol döngüsü), bloklayan iletişim protokolleri, çok sayıda bağımsız geliştirilen modül, öncelik garantisi gereken görevler. RTOS bunun karşılığında her görev için stack, bağlam değiştirme yükü ve yeni hata türleri (öncelik tersine dönmesi, kilitlenme) getirir.

<b>Mülakatçı neyi ölçüyor?</b> "Her şeye RTOS" değil, gerekçeli bir seçim yapabilmeni.

---

<b>S5. Periyodik bir görevin bir sonraki zamanını `next = now + period` mu, `next += period` mı hesaplarsın?</b>

<b>İdeal cevap:</b> Genelde `next += period`. Görev biraz geç çalıştığında (başka bir görev yüzünden) `now + period` bu gecikmeyi bir sonraki periyoda ekler; gecikmeler birikir ve ortalama frekans düşer (kayma). `next += period` sabit bir zaman çizelgesine bağlı kalır. Ama görev bir periyottan fazla geciktiyse kaçırılan çalışmaları art arda yapmamak için yeniden hizalarım ve kaçırılanları sayarım. Kontrol döngüsü gibi işlerde ise periyodun kendisi değil iki çalışma arasındaki gerçek süre önemlidir; orada ölçülen `dt` kullanılır.

---

<b>S6. Bir sistemi düşük güçte çalıştırırken 1 ms'lik SysTick neden sorun olur?</b>

<b>İdeal cevap:</b> Her tick işlemciyi uykudan uyandırır; saniyede 1000 kez uyanmak, derin uyku modlarının kazancını yok eder. Çözümler: tick frekansını düşürmek (çözünürlük pahasına), sadece ihtiyaç olduğunda tick üretmek (tickless: bir sonraki görevin zamanına kadar zamanlayıcıyı kurup uyumak) veya SysTick yerine düşük güç modlarında da çalışan bir zamanlayıcı (LPTIM, RTC) kullanmak. FreeRTOS'un "tickless idle" modu bunu yapar. Ayrıca SysTick işlemci saatiyle çalıştığı için saatin durduğu Stop modunda o da durur (PM0214 4.5.5); orada zaman tutmak için RTC gerekir (Bölüm 30).

---

## <a name="c18-1813-kaynakça"></a>18.13 Kaynakça

- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 4.5 (SysTick: register'lar, RELOAD hesabı, başlatma sırası).
- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 7.2 (SysTick'in HCLK / 8 saati).
- Jack G. Ganssle, <i>The Art of Designing Embedded Systems</i>, 2. baskı, Newnes. Zamanlama, süper döngü.
- Michael J. Pont, <i>Patterns for Time-Triggered Embedded Systems</i>, Addison-Wesley. İşbirlikçi zamanlayıcılar.
- Microsoft, "Computer Hangs After 49.7 Days" (KB216641), GetTickCount taşması.

