# Bölüm 3 — Datasheet ve Reference Manual Okumak

> <b>Bu bölümde:</b>
> - Datasheet, reference manual, programming manual, errata, application note, user manual ve şematiğin hangi soruya cevap verdiğini öğreneceksin.
> - Datasheet'te blok şemasını, pin tablosunu, alternate function tablosunu ve elektriksel karakteristikleri okuyacaksın.
> - Reference manual'da bir register açıklamasının her parçasını (ofset, reset değeri, erişim tipi, bit açıklaması) çözeceksin; `rc_w1` ve `rc_w0` bitlerinin tuzaklarını göreceksin.
> - Bir errata maddesini okuyup [Bölüm 1](01_introduction.md)'deki koda uygulayacaksın.
> - Kartın şematiğinde LED, buton ve kristal devrelerini bulacaksın.
> - "USART2'yi PA2/PA3 üzerinden kullanmak için neyi okumalıyım?" sorusunu belgeden belgeye adım adım cevaplayacaksın.
>
> <b>Ön koşul:</b> [Bölüm 1](01_introduction.md) — kartın parçaları ve üç register'la LED yakan ilk program.

---

## 3.1 Belge Ailesi: Hangi Soru Hangi Belgede?

Bir mikrodenetleyiciyle çalışırken tek bir "kılavuz" yoktur. Bilgi, her biri farklı bir soruya cevap veren birkaç belgeye dağılmıştır. İyi bir gömülü yazılımcıyı ayıran şey her şeyi ezbere bilmesi değil, <b>aradığını hangi belgede bulacağını bilmesidir</b>.

| Belge | Kim yazar? | Neyi anlatır? | Bizim kartta |
|---|---|---|---|
| <b>Datasheet (DS)</b> | ST | Bu yongada <b>ne var</b>: özellik listesi, blok şeması, pin çıkışı, pin ve alternate function tabloları, bellek haritası, <b>elektriksel karakteristikler</b>, paket ölçüleri | {{docs.ds}}, 206 sayfa |
| <b>Reference Manual (RM)</b> | ST | Çevre birimleri <b>nasıl çalışır</b>: her çevre biriminin işleyişi ve bütün register'ları. Bir yonga ailesinin hepsi için ortaktır. | {{docs.rm}}, 1741 sayfa |
| <b>Programming Manual (PM)</b> | ST (Arm'ın belgesinden) | <b>Çekirdek</b>: Cortex-M4 register'ları, komut seti, istisna modeli, NVIC, SysTick, SCB, MPU, FPU | {{docs.pm}} |
| <b>Errata Sheet (ES)</b> | ST | Yongada bilinen <b>hatalar</b> ve geçici çözümleri, silikon revizyonuna göre | {{docs.es}} |
| <b>Application Note (AN)</b> | ST | Bir konunun <b>nasıl yapılacağı</b>: örnekler, tasarım önerileri | AN4013 (timer), AN4031 (DMA), AN2606 (bootloader)... |
| <b>User Manual (UM)</b> ve <b>şematik</b> | ST | <b>Kartta</b> hangi pine ne bağlı, jumper'lar, lehim köprüleri | {{docs.um}}, {{board.pcb}} şematiği |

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
> Her belgenin ilk sayfasında belge kodu ve revizyonu (ör. {{docs.rm}} {{docs.rm_rev}}), son sayfasında <b>"Revision history"</b> tablosu bulunur. Bir forumda veya eski bir kitapta okuduğun bilgi belgeyle çelişiyorsa önce revizyonları karşılaştır: ST belgelerini düzenli olarak günceller.

---

## 3.2 Datasheet'in Anatomisi

{{docs.ds}}'nın bölümleri bütün ST datasheet'lerinde aynı sıradadır:

| Bölüm | İçerik | Ne zaman açarsın? |
|---|---|---|
| 1–2 Introduction, Description | Ailenin özeti, özellik karşılaştırma tablosu | Yonga seçerken |
| 3 Functional overview | Blok şeması, her çevre biriminin bir paragraflık tanıtımı | Yongayı ilk tanırken |
| 4 Pinouts and pin description | Pin çıkışları, pin tanım tablosu, alternate function tablosu | Devre tasarlarken, pin seçerken |
| 5 Memory mapping | Bellek haritası, çevre birimi adresleri | Adres ararken |
| 6 Electrical characteristics | Mutlak maksimum değerler, çalışma koşulları, akım tüketimi, I/O, ADC, saat karakteristikleri | Donanım tasarlarken, bir şey "garip" davranınca |
| 7 Package information | Paket ölçüleri, lehim izi | PCB tasarlarken |
| 8 Ordering information | Parça numarasının çözümü | Sipariş verirken ([1.4](01_introduction.md#14-stm32-parça-numarasını-çözmek)) |

### Kapak sayfası

Datasheet'in ilk sayfası yonganın özgeçmişidir. Bir yongayı seçmeden önce ilk okunacak yer burasıdır:

![DS8626 kapak sayfası: Features listesinde 168 MHz, 1 MB Flash ve 192+4 KB SRAM vurgulu](../images/datasheet/ds_features.png)

<sub>Kaynak: {{docs.ds}} {{docs.ds_rev}}, s. 1</sub>

İşaretli satırlar [Bölüm 1](01_introduction.md)'de kullandığımız temel bilgileri doğrular: en yüksek saat 168 MHz, 1 MB Flash ve 192 + 4 KB SRAM (192 KB'ın 64 KB'ı CCM, ayrıca 4 KB yedek SRAM). Sayfanın sağında üretilen paketler, aşağısında sayılarıyla çevre birimleri listelenir.

### Blok şeması

Blok şeması yonganın haritasıdır. Bir çevre biriminin hangi bus'a bağlı olduğunu, bu yüzden hangi saatle çalıştığını ve hangi `RCC_xxxENR` register'ıyla açıldığını buradan görürsün:

![DS8626 Figure 5 blok şeması: Cortex-M4 çekirdeği, AHB1 168 MHz, APB2 84 MHz, APB1 42 MHz, GPIO PORT D ve USART2 işaretli](../images/datasheet/ds_block_diagram_full.png)

<sub>Kaynak: {{docs.ds}} {{docs.ds_rev}}, Figure 5 "STM32F40xxx block diagram", s. 20</sub>

- ① <b>Cortex-M4 çekirdeği</b> (168 MHz, FPU, MPU, NVIC, debug birimleri). Sağındaki dikey blok, çekirdeği ve DMA'ları belleklere ve çevre birimlerine bağlayan <b>bus matrisidir</b> ([Bölüm 12](12_build_process.md)).
- ② <b>AHB1, 168 MHz</b>: Hızlı çevre birimlerinin bus'ı. GPIO portları, DMA'lar ve RCC buradadır.
- ③ <b>APB2, en çok 84 MHz</b>: Daha yavaş bir çevre birimi bus'ı; USART1/6, SPI1, ADC'ler, TIM1/8/9/10/11, SYSCFG, EXTI.
- ④ <b>APB1, en çok 42 MHz</b>: En yavaş bus; USART2/3, UART4/5, I2C'ler, SPI2/3, CAN'ler, TIM2–7/12–14.
- ⑤ <b>GPIO PORT D</b> AHB1'e bağlıdır; saati `RCC_AHB1ENR`'den açılır. ([Bölüm 1](01_introduction.md)'de yaptığımız buydu.)
- ⑥ <b>USART2</b> APB1'e bağlıdır; saati `RCC_APB1ENR`'den açılır ve baud rate hesabında 42 MHz'lik (en çok) APB1 saati kullanılır.

> [!NOTE]
> "Bu çevre birimi hangi bus'ta?" sorusu her sürücünün ilk sorusudur: saat açma register'ını, çevre biriminin giriş saatini (ve dolayısıyla baud rate, SPI hızı, timer frekansı hesaplarını) belirler. Aynı bilgi reference manual'daki Table 1'in "Bus" sütununda da vardır ([1.7](01_introduction.md)'deki ③ işareti).

### Pin çıkışı

Pin çıkışı (pinout), yonganın hangi fiziksel bacağının hangi işlevi taşıdığını gösterir:

![DS8626 Figure 13 LQFP100 pin çıkışı: pin 59 PD12 ve pin 23 PA0 işaretli](../images/datasheet/ds_pinout.png)

<sub>Kaynak: {{docs.ds}} {{docs.ds_rev}}, Figure 13 "STM32F40xxx LQFP100 pinout", s. 44</sub>

① PD12 yonganın <b>59.</b> bacağı, ② PA0 ise <b>23.</b> bacağıdır. "Pin numarası" (fiziksel bacak, 1–100) ile "port pini" (PD12: D portunun 12. biti) farklı şeylerdir. Kodda her zaman port pinini kullanırsın; pin numarası PCB tasarımında ve şematikte işine yarar. Aynı yonganın 64 pinli paketinde (LQFP64) PD12 hiç yoktur; bu yüzden datasheet her paket için ayrı bir sütun tutar.

### Pin tanım tablosu

Pin çıkışındaki her bacağın ayrıntısı "pin and ball definitions" tablosundadır. Tabloyu okumadan önce kısaltmalarına bakalım:

![DS8626 Table 6: pin tablosu kısaltmaları; FT = 5 V toleranslı I/O ve reset sonrası pinlerin floating giriş olduğu işaretli](../images/datasheet/ds_legend.png)

<sub>Kaynak: {{docs.ds}} {{docs.ds_rev}}, Table 6 "Legend/abbreviations used in the pinout table", s. 48</sub>

- ① <b>FT</b>: 5 V toleranslı giriş/çıkış. <b>TTa</b>: 3,3 V toleranslı, ADC'ye doğrudan bağlı pin (5 V'a dayanmaz). <b>S</b>: besleme pini.
- ② Aksi belirtilmedikçe <b>bütün pinler reset sırasında ve sonrasında floating (boşta) giriştir.</b> Bu yüzden [Bölüm 1](01_introduction.md)'de PD12'yi çıkış yapmak zorundaydık.

Şimdi tablodan iki satırı okuyalım. Önce LED'imizin pini PD12:

![DS8626 Table 7: tablo başlığı ve PD12 satırı; LQFP100 sütununda 59, pin tipi I/O ve FT işaretli](../images/datasheet/ds_pin_pd12.png)

<sub>Kaynak: {{docs.ds}} {{docs.ds_rev}}, Table 7 "STM32F40xxx pin and ball definitions", s. 55</sub>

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

<sub>Kaynak: {{docs.ds}} {{docs.ds_rev}}, Table 7 "STM32F40xxx pin and ball definitions", s. 51</sub>

PA2'nin alternate function'ları arasında <b>USART2_TX</b> var. Ama hangi "AF numarası" ile seçildiğini bu tablo söylemez; onun için alternate function tablosuna geçeriz. Aynı sayfadaki PA0 satırında pin adının `PA0/WKUP (PA0)` olarak yazıldığına dikkat et: parantez içindeki ad reset sonrası işlevdir; WKUP ise ek işlev (Standby'dan uyandırma pini, Bölüm 30).

### Alternate function tablosu

Bir pin aynı anda tek bir işlev taşıyabilir. Pinin hangi çevre birimine bağlanacağını `GPIOx_AFRL`/`GPIOx_AFRH` register'larına yazdığın 4 bitlik <b>AF numarası</b> (AF0–AF15) seçer. Numaraların anlamı datasheet'teki "Alternate function mapping" tablosundadır:

![DS8626 Table 9 alternate function tablosu: AF7 sütunu ve PA2 satırı işaretli, USART2_TX ve USART2_RX vurgulu](../images/datasheet/ds_af_table.png)

<sub>Kaynak: {{docs.ds}} {{docs.ds_rev}}, Table 9 "Alternate function mapping", s. 64 (yatay sayfa; AF0–AF9 sütunları)</sub>

- ① <b>AF7</b> sütunu USART1/2/3'e ayrılmıştır.
- ② PA2 satırı AF7 sütunuyla <b>USART2_TX</b>'te kesişir; bir alt satırda PA3 → USART2_RX.

Yani PA2'yi USART2'nin TX pini yapmak için: `MODER2 = 10` (alternate function) ve `AFRL2 = 7`. Aynı tablodan PA5 → AF5 → SPI1_SCK (kart üzerindeki ivmeölçerin saati, Bölüm 24) ve PB6 → AF4 → I2C1_SCL (Bölüm 25) gibi eşleşmeleri de bulacaksın.

> [!TIP]
> Alternate function tablosu ilk bakışta korkutucudur: 16 sütun, 140 satır. Okumanın kısa yolu: <b>önce sütunu bul</b> (hangi çevre birimi?), sonra o sütunda aşağı inerek çevre biriminin sinyalini taşıyan pinleri listele. Böylece "USART2_TX hangi pinlere çıkabilir?" sorusunun cevabını (PA2, PD5) tek sütundan okursun.

---

## 3.3 Elektriksel Karakteristikler

Yazılımcılar bu bölümü çoğu zaman atlar, ama mülakatlarda ve sahada en pahalı hatalar buradan çıkar: 5 V'luk bir sensörü yanlış pine bağlamak, bir pinden fazla akım çekmek, saati sınırın üstüne çıkarmak.

Datasheet'teki değerler üç gruptadır:

| Grup | Anlamı | Aşılırsa |
|---|---|---|
| <b>Absolute maximum ratings</b> (mutlak maksimum) | Yonganın <b>hasar görmeden</b> dayanabileceği sınırlar | Kalıcı hasar. Bu değerlerde <b>çalışma garanti edilmez</b>, sadece hayatta kalma garanti edilir. |
| <b>Operating conditions</b> (çalışma koşulları) | Yonganın belgelendiği gibi <b>çalıştığı</b> aralık | Tanımsız davranış: bazen çalışır, bazen çalışmaz |
| <b>Characteristics</b> (min/typ/max) | Belirtilen çalışma koşullarında ölçülen değerler | — |

### Mutlak maksimum değerler

![DS8626 Table 11 gerilim karakteristikleri: 5 V toleranslı pinde VDD+4, diğer pinlerde 4,0 V sınırı işaretli](../images/datasheet/ds_abs_max.png)

<sub>Kaynak: {{docs.ds}} {{docs.ds_rev}}, Bölüm 6.2, Table 11 "Voltage characteristics", s. 80</sub>

- ① FT (5 V toleranslı) bir pine en çok <b>V<sub>DD</sub> + 4 V</b> uygulanabilir. Kartımızda V<sub>DD</sub> ≈ 3 V olduğu için bu yaklaşık 7 V eder; 5 V'luk bir lojik sinyal güvenle bağlanabilir.
- ② FT olmayan pinlere (TTa gibi) en çok <b>4,0 V</b> uygulanabilir. 5 V bağlarsan pin hasar görebilir.

![DS8626 Table 12 akım karakteristikleri: toplam VDD akımı 240 mA ve pin başına 25 mA işaretli](../images/datasheet/ds_current.png)

<sub>Kaynak: {{docs.ds}} {{docs.ds_rev}}, Table 12 "Current characteristics", s. 81</sub>

- ① Bütün V<sub>DD</sub> pinlerinden çekilebilecek toplam akım <b>240 mA</b>. Yonganın kendi tüketimi de buna dahildir.
- ② Tek bir pinin verebileceği (source) veya çekebileceği (sink) akım <b>25 mA</b>. Bu bir "hasar sınırı"dır, çalışma değeri değil.

### Çalışma koşulları

![DS8626 Table 14 genel çalışma koşulları: AHB 168 MHz, APB1 42 MHz, APB2 84 MHz ve VDD 1,8–3,6 V işaretli](../images/datasheet/ds_operating.png)

<sub>Kaynak: {{docs.ds}} {{docs.ds_rev}}, Bölüm 6.3.1, Table 14 "General operating conditions", s. 81</sub>

- ① AHB saati (HCLK) en çok <b>168 MHz</b>, ama sadece `PWR_CR` register'ındaki VOS biti 1 iken; 0 iken sınır 144 MHz. VOS'un reset değeri 1'dir; [Bölüm 14](14_rcc.md)'te 168 MHz'e çıkarken buna dokunmayacağız.
- ② APB1 en çok <b>42 MHz</b>, ③ APB2 en çok <b>84 MHz</b>. 168 MHz'lik sistem saatini APB1'e 4'e, APB2'ye 2'ye bölerek vermek zorundasın.
- ④ Besleme gerilimi V<sub>DD</sub> <b>1,8 – 3,6 V</b>.

### I/O karakteristikleri

Bir giriş pini hangi gerilimi 0, hangisini 1 olarak okur?

![DS8626 Table 48 I/O statik karakteristikleri: VIL ve VIH satırları işaretli](../images/datasheet/ds_io_static.png)

<sub>Kaynak: {{docs.ds}} {{docs.ds_rev}}, Bölüm 6.3.16, Table 48 "I/O static characteristics", s. 116</sub>

- ① V<sub>IL</sub>: Bir girişin kesin <b>0</b> okunması için gerilim en çok <b>0,3 × V<sub>DD</sub></b> olmalı (3 V'ta 0,9 V).
- ② V<sub>IH</sub>: Kesin <b>1</b> okunması için en az <b>0,7 × V<sub>DD</sub></b> (3 V'ta 2,1 V).
- Arada kalan bölge (0,9 V – 2,1 V) tanımsızdır: pin 0 da okuyabilir 1 de. Floating (boşta) bir pin genellikle bu bölgede gezinir; bu yüzden kullanılmayan girişler pull-up veya pull-down ile sabitlenmelidir.

> [!NOTE]
> İkinci işaretli satırın parametre adında da "input <b>low</b> level voltage" yazıyor; oysa bu satır V<sub>IH</sub>'tir (input <b>high</b>). Bu, belgedeki bir yazım hatasıdır. Üretici belgeleri de hata içerebilir: bir satır anlamsız görünüyorsa sembol sütununa ve tablonun bütününe bak, gerekirse belgenin daha yeni revizyonunu kontrol et.

Bir çıkış pini ne kadar akım verebilir?

![DS8626 Output driving current paragrafı: GPIO'ların ±8 mA verebileceği vurgulu](../images/datasheet/ds_output_current.png)

<sub>Kaynak: {{docs.ds}} {{docs.ds_rev}}, Bölüm 6.3.16 "Output driving current", s. 118</sub>

Bir GPIO, çıkış gerilim seviyelerini (V<sub>OL</sub>/V<sub>OH</sub>) koruyarak <b>±8 mA</b> verebilir; ±20 mA'e kadar çıkılabilir ama bu durumda çıkış gerilimi belirgin şekilde düşer. Mutlak maksimum 25 mA ile karıştırma: 25 mA "yanmaz" demektir, "doğru çalışır" demek değildir. Daha fazla akım gereken yükleri (röle, motor, güçlü LED) bir transistör veya sürücü entegresiyle sür.

<b>Örnek:</b> Kartımızdaki yeşil LED (LD4) 510 Ω dirençle PD12'ye bağlı ([Bölüm 1](01_introduction.md)). Yeşil bir LED'in iletim gerilimi yaklaşık 2,1 V ise akım ≈ (3,0 − 2,1) / 510 ≈ <b>1,8 mA</b>. Pin sınırının çok altında.

### 5 V toleransı: FT ve TTa

Her pin 5 V'a dayanmaz. Pin tablosundaki "I/O structure" sütununa bak:

![DS8626 Table 7: PA4 ve PA5 satırları; I/O yapısı TTa işaretli](../images/datasheet/ds_pin_pa4_tta.png)

<sub>Kaynak: {{docs.ds}} {{docs.ds_rev}}, Table 7 "STM32F40xxx pin and ball definitions", s. 52</sub>

PA4 ve PA5 <b>TTa</b>'dır: DAC çıkışlarına ve ADC'ye doğrudan bağlı oldukları için 5 V toleransları yoktur. 5 V çıkış veren bir sensörü bu pinlere bağlarsan mutlak maksimum değeri (4,0 V) aşarsın. Ayrıca FT pinler de <b>analog modda</b> 5 V toleranslı değildir (Table 7'nin 5 numaralı notu).

---

## 3.4 Reference Manual'ın Anatomisi

{{docs.rm}}'ın her çevre birimi bölümü aynı iskeleti izler. GPIO bölümünü örnek alalım:

| Alt bölüm | {{docs.rm}}'da (GPIO) | Ne bulursun? |
|---|---|---|
| Introduction | 8.1 | Çevre biriminin bir paragraflık tanımı |
| Main features | 8.2 | Özellik listesi |
| Functional description | 8.3 | Nasıl çalıştığı: şekiller, modlar, adım adım işlem sıraları. <b>En önemli kısım.</b> |
| Interrupts | (varsa) | Hangi olay hangi kesmeyi üretir, hangi bayrakla |
| Registers | 8.4.1 – 8.4.10 | Her register'ın bit bit açıklaması |
| Register map | 8.4.11 | Bütün register'ların ofset ve reset değerleri tek tabloda |

> [!IMPORTANT]
> Register bölümüne doğrudan atlamak cazip gelir, ama <b>"Functional description"</b> bölümünü okumadan yazılan sürücüler çoğu zaman çalışmaz. Register açıklaması bir bitin <b>ne olduğunu</b> söyler; işlevsel tanım ise bitlerin <b>hangi sırayla</b> yazılması gerektiğini söyler (ör. "önce çevre birimini kapat, sonra ayarla, sonra aç").

### İşlevsel tanımdaki şekiller

Functional description bölümünün şekilleri, register'ların donanımda neye karşılık geldiğini gösterir:

![RM0090 Figure 25: 5 V toleranslı bir GPIO pininin iç yapısı](../images/datasheet/rm_gpio_structure.png)

<sub>Kaynak: {{docs.rm}} {{docs.rm_rev}}, Bölüm 8.3, Figure 25 "Basic structure of a 5 V-tolerant I/O port bit", s. 270</sub>

Şekli sağdan sola, pinden içeriye doğru oku:

- <b>I/O pin</b>: Yonganın bacağı. Yanındaki iki <b>koruma diyotu</b> pini V<sub>DD_FT</sub> ve V<sub>SS</sub>'e karşı korur.
- <b>Pull up / Pull down</b>: Açılıp kapatılabilen (on/off) iç dirençler; `GPIOx_PUPDR` ile seçilir.
- <b>Input driver</b>: <b>TTL Schmitt trigger</b> pindeki gerilimi 0/1'e çevirir; sonuç <b>Input data register</b>'a (`GPIOx_IDR`) ve alternate function girişine gider.
- <b>Output driver</b>: <b>P-MOS</b> pini V<sub>DD</sub>'ye, <b>N-MOS</b> V<sub>SS</sub>'e çeker. İkisi birlikte çalışırsa <b>push-pull</b>, sadece N-MOS çalışırsa <b>open-drain</b> çıkış elde edilir (`GPIOx_OTYPER`).
- <b>Output data register</b> (`GPIOx_ODR`) çıkış değerini tutar; <b>Bit set/reset registers</b> (`GPIOx_BSRR`) ODR'nin bitlerini tek tek kurar veya temizler.

Bu şekli bir kez anladığında `MODER`, `OTYPER`, `PUPDR`, `IDR`, `ODR`, `BSRR` register'larının her birinin hangi anahtarı kontrol ettiğini görürsün. Ayrıntısı [Bölüm 15](15_gpio.md)'te.

### Aynı belgede iki RCC bölümü

Reference manual birden fazla yonga ailesini anlattığı için bazen aynı çevre biriminin <b>iki ayrı bölümü</b> olur. {{docs.rm}}'da RCC için iki bölüm var. Bir PDF okuyucuda `RCC_APB1ENR` diye aradığında ilk bulduğun yanlış olabilir:

![pdfgrep ile RM0090'da RCC_APB1ENR araması: sayfa 184 (6. bölüm) ve sayfa 246 (7. bölüm)](../images/datasheet/01_pdfgrep.png)

```bash
pdfgrep -n "RCC APB1 peripheral clock enable register" RM0090.pdf
```

![RM0090: 6. ve 7. bölümlerin sayfa başlıkları ve 7.3.13 RCC_APB1ENR register'ı; USART2EN biti işaretli](../images/datasheet/rm_two_rcc.png)

<sub>Kaynak: {{docs.rm}} {{docs.rm_rev}}, s. 184 (Bölüm 6.3.13) ve s. 246 (Bölüm 7.3.13)</sub>

- ① Sayfa başlığı: "Reset and clock control for <b>STM32F42xxx and STM32F43xxx</b>". Bu bölüm bizim yongamız için <b>değil</b>.
- ② Sayfa başlığı: "Reset and clock control for <b>STM32F405xx/07xx and STM32F415xx/17xx</b>". Bizim bölümümüz bu.
- ③ `USART2EN` iki bölümde de bit 17'de, ama iki register birebir aynı değil: F42x/43x'te bit 30–31'de UART7/UART8 saatleri varken F405/407'de bu bitler ayrılmıştır (reserved).

> [!WARNING]
> Bir register'a bakarken her zaman <b>sayfa başlığını</b> kontrol et. Reference manual'larda bölüm başlıkları, register tablolarının altındaki notlar ve "(only on STM32F42xxx)" gibi ifadeler hangi yongaya ait olduğunu söyler.

---

## 3.5 Register Açıklamasını Okumak

Her register açıklaması aynı parçalardan oluşur. [Bölüm 1](01_introduction.md)'de `RCC_AHB1ENR` ve `GPIOx_MODER` üzerinde kısaca gördük; şimdi parçaları tek tek adlandıralım:

| Parça | Örnek | Anlamı |
|---|---|---|
| Başlık | "8.4.7 GPIO port bit set/reset register (GPIOx_BSRR) (x = A..I/J/K)" | Register'ın adı ve hangi portlarda bulunduğu |
| Address offset | `0x18` | Çevre biriminin taban adresine eklenecek değer |
| Reset value | `0x0000 0000` | Reset sonrası değer. Bazı register'larda porta göre farklıdır (`GPIOA_MODER` = `0xA800 0000`). |
| Erişim notu | "word, half-word or byte access" | Hangi genişlikte okunup yazılabileceği. Bazı register'lar sadece 32 bit erişim kabul eder. |
| Bit diyagramı | 31…0 kutuları | Her alanın adı ve konumu, altında erişim tipi (`rw`, `w`, `rc_w1`...) |
| Bit açıklamaları | "Bits 31:16 BRy: Port x reset bit y" | Her alanın değerlerinin anlamı |

### Erişim tipleri uygulamada

[Önsöz](00_preface.md)'deki tabloda erişim tiplerinin listesi var. Burada üç önemli türü gerçek register'larda görelim; her birinin <b>doğru yazma biçimi</b> farklıdır.

<b>`w` (sadece yazılır) — `GPIOx_BSRR`:</b>

![RM0090 GPIOx_BSRR: ofset 0x18, bütün bitler w ve BS önceliği notu işaretli](../images/datasheet/rm_bsrr.png)

<sub>Kaynak: {{docs.rm}} {{docs.rm_rev}}, Bölüm 8.4.7 "GPIO port bit set/reset register (GPIOx_BSRR)", s. 286</sub>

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

Bölüm 1'deki `GPIOD_ODR ^= ...` satırı üç komutluk bir okuma-değiştirme-yazmaydı ([1.8](01_introduction.md#18-derle-yükle-çalıştır)); BSRR ile aynı iş tek bir yazmayla, yani <b>atomik</b> olarak yapılır. Arada bir kesme gelip aynı portun başka bir pinini değiştirse bile bozulma olmaz.

<b>`rc_w0` (0 yazılarak temizlenir) — `USART_SR`:</b>

![RM0090 USART_SR bit diyagramı: CTS, LBD, TC ve RXNE bitleri rc_w0](../images/datasheet/rm_usart_sr.png)

<sub>Kaynak: {{docs.rm}} {{docs.rm_rev}}, Bölüm 30.6.1 "Status register (USART_SR)", s. 1002</sub>

`TC`, `RXNE`, `LBD`, `CTS` bayrakları donanım tarafından kurulur, yazılım tarafından <b>0 yazılarak</b> temizlenir; 1 yazmanın etkisi yoktur. `TXE`, `IDLE`, `ORE`... ise `r`'dir: yazılımla doğrudan temizlenemez, belirli bir okuma sırasıyla temizlenir (Bölüm 22). Sadece TC'yi temizlemek için:

```c
USART2_SR = ~(1u << 6);           /* DOĞRU: TC'ye 0, diğer rc_w0 bitlerine 1 (etkisiz) */
USART2_SR &= ~(1u << 6);          /* TEHLİKELİ: oku-değiştir-yaz */
```

İkinci satır neden tehlikeli? `&=` önce SR'yi okur. Okuma ile yazma arasında donanım `RXNE`'yi 1 yaparsa, okunan eski değerde RXNE = 0 olduğu için geri yazılan değerde de RXNE = 0 olur ve <b>yeni gelen bayrak silinir</b>. Bir byte kaybedersin. Bu hata nadiren ortaya çıktığı için bulması çok zordur.

<b>`rc_w1` (1 yazılarak temizlenir) — `EXTI_PR`:</b>

![RM0090 EXTI_PR: bütün PR bitleri rc_w1 ve "1 yazılarak temizlenir" cümlesi işaretli](../images/datasheet/rm_exti_pr.png)

<sub>Kaynak: {{docs.rm}} {{docs.rm_rev}}, Bölüm 12.3.6 "Pending register (EXTI_PR)", s. 388</sub>

- ① Bütün bekleyen (pending) bitleri `rc_w1`'dir.
- ② "This bit is cleared by programming it to '1'": bir kesme hattının bekleyen bayrağını temizlemek için o bite <b>1</b> yazarsın.

```c
EXTI_PR = (1u << 0);              /* DOĞRU: sadece hat 0'ın bayrağını temizle */
EXTI_PR |= (1u << 0);             /* YANLIŞ: o an kurulu olan BÜTÜN bayrakları temizler */
```

`|=` önce register'ı okur; okunan değerde 1 olan bütün bitler (başka hatların bekleyen kesmeleri) geri yazılırken yine 1 olarak yazılır ve <b>hepsi temizlenir</b>. Başka hatlardan gelen kesmeler kaybolur. Bu, gömülü yazılım mülakatlarının klasik sorularından biridir ([3.17](#317-mülakat-soruları-ve-cevapları)).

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

## 3.6 Register Haritası ve Adres Hesabı

Her çevre birimi bölümünün sonunda bütün register'ları tek tabloda toplayan bir <b>register map</b> vardır. Reset değerlerini bit bit görmek için en iyi yer burasıdır:

![RM0090 Table 40 GPIO register haritası: GPIOA_MODER ve GPIOA/GPIOB MODER reset değerleri işaretli](../images/datasheet/rm_gpio_regmap.png)

<sub>Kaynak: {{docs.rm}} {{docs.rm_rev}}, Bölüm 8.4.11, Table 40 "GPIO register map and reset values", s. 289</sub>

- ① A ve B portlarının `MODER`'i ayrı satırlarda verilmiş; çünkü reset değerleri diğer portlardan farklı.
- ② `GPIOA_MODER` reset değeri: bit 31:26 = `10 10 10` → PA15, PA14, PA13 <b>alternate function</b> modunda. Bunlar JTAG/SWD pinleridir (JTDI, SWCLK, SWDIO); debugger'ın karta bağlanabilmesi için reset'te hazır gelirler. Bu yüzden `GPIOA_MODER = 0;` gibi bir satır debugger bağlantısını koparır.
- ③ `GPIOB_MODER` reset değeri `0x0000 0280`: bit 9:8 = `10` (PB4, NJTRST) ve bit 7:6 = `10` (PB3, JTDO/SWO).

Adres hesabı her zaman aynıdır: <b>adres = çevre biriminin taban adresi + register ofseti</b>. Taban adresleri {{docs.rm}} Table 1'de ([Bölüm 1](01_introduction.md)) ve datasheet'in "Memory mapping" bölümünde, ofsetler register açıklamalarında yazar.

| Register | Taban adresi | Ofset | Adres |
|---|---|---|---|
| `GPIOD_ODR` | GPIOD `0x4002 0C00` | `0x14` | `0x4002 0C14` |
| `GPIOD_BSRR` | GPIOD `0x4002 0C00` | `0x18` | `0x4002 0C18` |
| `GPIOA_IDR` | GPIOA `0x4002 0000` | `0x10` | `0x4002 0010` |
| `RCC_APB1ENR` | RCC `0x4002 3800` | `0x40` | `0x4002 3840` |
| `USART2_SR` | USART2 `0x4000 4400` | `0x00` | `0x4000 4400` |
| `EXTI_PR` | EXTI `0x4001 3C00` | `0x14` | `0x4001 3C14` |

---

## 3.7 Uygulamalı Örnek: USART2'yi PA2/PA3'e Bağlamak

Şimdi bütün belgeleri bir arada kullanalım. Görev: <b>Kartı bilgisayara seri porttan bağlamak için USART2'yi PA2 (TX) ve PA3 (RX) pinlerinde hazırla.</b> Bu, Bölüm 22'de yazacağımız UART sürücüsünün ilk adımı olacak.

### Adım 1 — Kart: hangi pinler, nereye bağlanacak?

{{docs.um}}'un "ST-LINK/V2-A VCP configuration" bölümü (7.3.3), karttaki ST-LINK'in sanal seri portunun (VCP) STM32F407'ye <b>bağlı olmadığını</b> söyler ve iki çözüm önerir: bir USB-TTL dönüştürücüyü USART2'ye, yani <b>PA2 (P1 başlığı pin 14) ve PA3 (pin 13)</b>'e bağlamak, ya da ST-LINK'in VCP pinlerinden PA2/PA3'e kablo çekmek. Kitapta ilk yolu kullanacağız.

### Adım 2 — Datasheet: pinler bu işlevi taşıyor mu?

Pin tablosunda PA2'nin alternate function'ları arasında USART2_TX, PA3'ünkiler arasında USART2_RX var; ikisi de FT ([3.2](#32-datasheetin-anatomisi)). Alternate function tablosunda ikisi de <b>AF7</b>'de.

### Adım 3 — Reference manual: USART2 nerede, saati nereden açılır?

![RM0090 Table 1: USART2 adres aralığı 0x4000 4400 – 0x4000 47FF işaretli](../images/datasheet/rm0090_usart2_boundary.png)

<sub>Kaynak: {{docs.rm}} {{docs.rm_rev}}, Table 1 "STM32F4xx register boundary addresses", s. 67</sub>

USART2 `0x4000 4400`'den başlar. "Bus" sütunundaki birleşik hücre birkaç satırı kapsar; aşağı indiğinde <b>APB1</b> yazdığını görürsün. Saati `RCC_APB1ENR`'nin <b>bit 17</b>'si `USART2EN` ile açılır ([3.4](#34-reference-manualın-anatomisi)'teki ③). Pinlerin bulunduğu A portunun saati ise `RCC_AHB1ENR`'nin bit 0'ı `GPIOAEN`.

### Adım 4 — Reference manual: pinleri alternate function moduna almak

- `GPIOA_MODER`: `MODER2` (bit 5:4) ve `MODER3` (bit 7:6) = `10` (alternate function).
- `GPIOA_AFRL` (ofset `0x20`): her pin 4 bit; `AFRL2` bit 11:8, `AFRL3` bit 15:12. İkisine de `7` (`0111`).

### Adım 5 — Errata: dikkat edilecek bir şey var mı?

{{docs.es}}'de USART ile ilgili maddeleri ve saat açma gecikmesini ([3.9](#39-errata-okumak)) kontrol et.

### Sonuç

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
| Hangi pinler? Kartta nereye çıkıyor? | {{docs.um}} 7.3.3 | PA2 (P1-14), PA3 (P1-13) |
| Pinler USART2 işlevini taşıyor mu? Hangi AF? | {{docs.ds}} Table 7 ve Table 9 | Evet, AF7 |
| 5 V'a dayanır mı? | {{docs.ds}} Table 7 | FT: evet |
| USART2 hangi adreste, hangi bus'ta? | {{docs.rm}} Table 1 | `0x4000 4400`, APB1 |
| Saati nereden açılır? | {{docs.rm}} 7.3.13 | `RCC_APB1ENR` bit 17 |
| Pin modu ve AF nasıl seçilir? | {{docs.rm}} 8.4.1, 8.4.9 | `MODER` = 10, `AFRL` = 7 |
| Bilinen bir hata var mı? | {{docs.es}} | Saat açma gecikmesi: bir okuma ekle |

Bu tablo, kitap boyunca her yeni çevre birimine başlarken izleyeceğimiz yoldur.

---

## 3.8 Programming Manual: Çekirdek Çevre Birimleri

Reference manual'da NVIC, SysTick ve SCB (System Control Block) register'larını bulamazsın: bunlar ST'nin değil <b>Arm'ın</b> tasarımıdır ve bütün Cortex-M4 yongalarında aynı adreslerdedir. Onları {{docs.pm}} anlatır:

![PM0214 Table 37 çekirdek çevre birimleri: SysTick, NVIC ve SCB adres aralıkları işaretli](../images/datasheet/pm_core_peripherals.png)

<sub>Kaynak: {{docs.pm}} {{docs.pm_rev}}, Bölüm 4.1, Table 37 "STM32 core peripheral register regions", s. 193</sub>

| Çekirdek çevre birimi | Adres | Kitapta |
|---|---|---|
| SysTick zamanlayıcısı | `0xE000 E010` | [Bölüm 18](18_systick.md) |
| NVIC (kesme denetleyicisi) | `0xE000 E100` | [Bölüm 16](16_nvic.md) |
| SCB (sistem kontrol bloğu: VTOR, fault register'ları...) | `0xE000 ED00` | [Bölüm 13](13_linker_startup.md), 16 ve 29 |
| MPU, FPU | `0xE000 ED90`, `0xE000 EF30` | [Bölüm 11](11_cortex_m4.md) ve 28 |

Bu adresler `0xE000 0000`'dan başlayan <b>Private Peripheral Bus (PPB)</b> bölgesindedir; bu bölge Cortex-M mimarisinin bir parçasıdır (Bölüm 12). Bir NXP veya Nordic yongasında da SysTick `0xE000 E010`'dadır. Arm'ın kendi belgesi olan <i>Cortex-M4 Devices Generic User Guide</i> (DUI 0553) aynı içeriği verir; {{docs.pm}} buna STM32'ye özgü ayrıntıları ekler (ör. STM32F4'te kesme önceliği için 4 bit kullanıldığı).

---

## 3.9 Errata Okumak

Hiçbir yonga hatasız değildir. Üretici, üretimden sonra bulunan hataları <b>errata sheet</b>'te yayımlar. Bir şey belgede yazdığı gibi çalışmıyorsa ilk bakılacak yer burasıdır.

Errata'nın başında bütün maddelerin özeti ve hangi silikon revizyonunu etkilediği yer alır:

![ES0182 Table 3 özet tablosu: 2.2.13 Delay after an RCC peripheral clock enabling satırı ve revizyon sütunları](../images/datasheet/es_summary.png)

<sub>Kaynak: {{docs.es}} {{docs.es_rev}}, Table 3 "Summary of device limitations", s. 2</sub>

Sütunlar silikon revizyonlarıdır (Rev. A, Z, 1, 2, Y, 4, 5, 6). <b>A</b> "sınırlama var, geçici çözüm var", <b>N</b> "sınırlama var, geçici çözüm yok", <b>P</b> "kısmi geçici çözüm", <b>-</b> "bu revizyonda düzeltilmiş" demektir. Kartındaki yonganın revizyonunu yonganın üzerindeki yazıdan veya `DBGMCU_IDCODE` register'ından okursun ([3.14](#314-mini-proje)).

İşaretli madde doğrudan [Bölüm 1](01_introduction.md)'deki kodumuzu ilgilendiriyor:

![ES0182 2.2.13: RCC çevre birimi saati açıldıktan sonraki gecikme; geçici çözümler işaretli](../images/datasheet/es_rcc_delay.png)

<sub>Kaynak: {{docs.es}} {{docs.es_rev}}, Bölüm 2.2.13 "Delay after an RCC peripheral clock enabling", s. 12</sub>

<b>Açıklama:</b> RCC'de bir çevre biriminin saatini açan bit yazıldıktan sonra, çevre biriminin gerçekten açılması biraz zaman alır: AHB çevre birimlerinde 2 AHB saat çevrimi, APB çevre birimlerinde 1 + (AHB/APB ön bölücüsü) çevrim. Bu sürede çevre biriminin register'larına yazılanlar kaybolabilir.

<b>Geçici çözüm</b> (üçünden biri):

1. `DSB` komutuyla işlemcinin pipeline'ını yazma tamamlanana kadar durdurmak,
2. Saat bitini yazdıktan sonra n tane `NOP` koymak,
3. Saati açtıktan hemen sonra aynı register'ı <b>bir kez okumak</b>.

[Bölüm 1](01_introduction.md)'deki programda `RCC_AHB1ENR` yazımı ile `GPIOD_MODER` yazımı arasında `-O0` derlemede birkaç komut vardı ([1.8](01_introduction.md#18-derle-yükle-çalıştır)'deki `objdump` çıktısı); bu yüzden sorun görülmedi. Ama `-O2` ile derlediğinde iki yazma art arda gelebilir. Bu kitaptaki sürücüler bundan sonra saat açtıktan sonra bir okuma yapacak:

```c
RCC_AHB1ENR |= (1u << 3);   /* GPIODEN */
(void)RCC_AHB1ENR;          /* ES0182 2.2.13: geri okuma, saat etkin olana kadar bekletir */
```

> [!TIP]
> Yeni bir çevre birimiyle çalışmaya başlarken errata'da o çevre biriminin adını ara. STM32F407 errata'sında I2C, SPI, USART, ADC ve DMA için önemli maddeler vardır; ilgili bölümlerde (Bölüm 22–28) tek tek ele alınacak.

---

## 3.10 Şematik Okumak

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

### Mikrodenetleyici sayfası

![MB997 şematiği: STM32F407VGT6 sembolü; PD12 pini (bacak 59) ve net etiketi işaretli](../images/datasheet/mb997_mcu.png)

<sub>Kaynak: {{board.pcb}} E-01 şematiği (STM32F407G-DISC1), sayfa 7 "MCU"</sub>

Yonganın sembolü bir kutudur; her bacak kutunun kenarında adı (PD12) ve numarasıyla (59) gösterilir. Bacaktan çıkan hat bir <b>net etiketine</b> (sarı kutu, PD12) bağlanır. [Bölüm 1](01_introduction.md)'deki LED devresi sayfa 4'te aynı `PD12` etiketiyle başlıyordu: iki sayfadaki aynı adlı etiketler aynı tel demektir. Şematikte bir sinyali izlemek, bu etiketleri sayfadan sayfaya takip etmektir.

### Kristal devresi

![MB997 şematiği: 8 MHz X2 kristali, 20 pF yük kondansatörleri ve takılı olmayan SB13/SB14 lehim köprüleri](../images/datasheet/mb997_crystal.png)

<sub>Kaynak: {{board.pcb}} E-01 şematiği (STM32F407G-DISC1), sayfa 7 "MCU"</sub>

- <b>X2, 8 MHz</b>: Yonganın dış yüksek hızlı saat kaynağı (HSE). PH0-OSC_IN ve PH1-OSC_OUT pinlerine bağlı.
- <b>C14, C15 (20 pF)</b>: Kristalin yük kondansatörleri; değerleri kristalin datasheet'ine ve STM32'nin osilatör karakteristiklerine göre seçilir (AN2867).
- <b>SB13, SB14</b> üzerindeki kırmızı çarpı: Bu lehim köprüleri açık; yani PH0/PH1 kristale ayrılmış, başlıklara çıkmıyor.
- <b>MCO</b> etiketi: Alternatif olarak ST-LINK'in ürettiği 8 MHz saatin buraya verilebileceğini gösterir ({{docs.um}} 7.11.1); varsayılan durumda takılı değil.

[Bölüm 14](14_rcc.md)'te 168 MHz'e çıkarken kullanacağımız {{board.hse}}'lik HSE'nin kaynağı bu kristaldir.

---

## 3.11 Belgede Kaybolmamak: Çalışma Düzeni

### Yeni bir çevre birimine başlarken okuma sırası

1. <b>Datasheet, blok şeması:</b> Çevre birimi hangi bus'ta? Kaç tane var?
2. <b>Datasheet, pin ve AF tabloları:</b> Sinyalleri hangi pinlere çıkabiliyor, hangi AF ile? Kartta bu pinler boş mu?
3. <b>Reference manual, "Main features" ve "Functional description":</b> Nasıl çalışıyor, hangi sırayla ayarlanıyor?
4. <b>Reference manual, register'lar:</b> Her bitin anlamı ve erişim tipi.
5. <b>Errata:</b> O çevre birimiyle ilgili bilinen hatalar.
6. <b>Application note:</b> Varsa, önerilen kullanım ve örnek kod.
7. <b>Şematik:</b> Kartta pinlere başka bir şey bağlı mı (LED, sensör, pull-up)?

### Pratik ipuçları

- <b>Tam register adıyla ara:</b> `GPIOx_MODER`, `RCC_APB1ENR`. Kısa adlar (`MODER`) yüzlerce sonuç verir.
- <b>Yer imleri (bookmarks):</b> PDF okuyucunun yan panelindeki içindekiler ağacını açık tut; RM0090'da 1741 sayfa arasında gezinmenin en hızlı yolu budur.
- <b>Metin olarak ara:</b> Linux'ta `pdfgrep` (veya `pdftotext` + `grep`) ile bir ifadenin geçtiği bütün sayfaları bir anda listelersin ([3.4](#34-reference-manualın-anatomisi)'teki görüntü).
- <b>Revizyonu not et:</b> Kodunda bir register'ın davranışına dayanıyorsan yorumuna belgenin adını, revizyonunu ve bölümünü yaz (`/* RM0090 Rev 22, 7.3.10 */`). Bu kitaptaki kodlar böyle yazıldı.
- <b>Kendi özetini çıkar:</b> Sık kullandığın register'ların adres, bit ve anlamlarını bir sayfalık bir tabloda topla. [Bölüm 8](08_structs.md)'de bu tabloyu bir C başlık dosyasına (`stm32f407xx.h`) çevireceğiz.

---

## 3.12 Özet

- Her sorunun bir belgesi vardır: <b>DS</b> "ne var, elektriksel olarak nasıl", <b>RM</b> "nasıl çalışır, register'lar", <b>PM</b> "çekirdek", <b>ES</b> "bilinen hatalar", <b>AN</b> "nasıl yapılır", <b>UM + şematik</b> "kartta ne nereye bağlı".
- Reference manual bir aileyi anlatır; özelliğin yongada olup olmadığını datasheet'ten doğrula. Aynı RM'de aynı çevre biriminin farklı yongalar için iki bölümü olabilir: sayfa başlığını kontrol et.
- Pin numarası (fiziksel bacak) ile port pini (PD12) farklıdır. Alternate function numarası datasheet'in AF tablosundadır.
- Mutlak maksimum değerler hasar sınırıdır, çalışma değeri değil. FT pinler 5 V'a dayanır, TTa pinler dayanmaz. Bir GPIO ±8 mA verir; toplam 240 mA.
- Register açıklaması: başlık, ofset, reset değeri, bit diyagramı, erişim tipi, bit açıklamaları. Adres = taban + ofset.
- `rc_w1` bitleri `REG = BİT` ile, `rc_w0` bitleri `REG = ~BİT` ile temizlenir; `|=` ve `&=` başka bayrakları silebilir.
- ES0182 2.2.13: saat açtıktan sonra register'ı bir kez geri oku.
- Şematikte net etiketleri sayfaları birbirine bağlar; "Not Fitted" parçalar kartta yoktur.

---

## 3.13 Karşılaşılabilecek Problemler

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

## 3.14 Mini Proje

### Gereksinim

Kartındaki yonganın "kimlik kartını" çıkar: <b>aygıt kimliği (DEV_ID), silikon revizyonu (REV_ID), Flash boyutu ve 96 bitlik benzersiz kimlik (UID)</b>. Değerleri önce hiç kod yazmadan GDB ile oku, sonra bunları okuyup LED'lerle rapor eden bir program yaz. Silikon revizyonunu errata'nın sütunlarıyla eşleştir.

### Belgeden bul

<b>Aygıt kimliği:</b> {{docs.rm}}'ın "Debug support" bölümünde:

![RM0090 DBGMCU_IDCODE: adres 0xE004 2000, REV_ID ve DEV_ID alanları; Revision 5 ve 6 kodu ile 0x413 aygıt kimliği vurgulu](../images/datasheet/rm_idcode.png)

<sub>Kaynak: {{docs.rm}} {{docs.rm_rev}}, Bölüm 38.6.1 "MCU device ID code", s. 1676–1677</sub>

`DBGMCU_IDCODE` `0xE004 2000` adresinde, sadece 32 bit okunabilir. Bit 11:0 `DEV_ID` (STM32F405/407 için `0x413`), bit 31:16 `REV_ID` (ör. `0x101F` = Revision 5 veya 6).

<b>Flash boyutu ve benzersiz kimlik:</b> "Device electronic signature" bölümünde:

![RM0090 Bölüm 39: benzersiz kimlik taban adresi 0x1FFF 7A10 ve Flash boyutu adresi 0x1FFF 7A22](../images/datasheet/rm_uid_flash.png)

<sub>Kaynak: {{docs.rm}} {{docs.rm_rev}}, Bölüm 39.1 ve 39.2, s. 1701–1702</sub>

UID `0x1FFF 7A10`'dan başlayan 3 word (96 bit); Flash boyutu `0x1FFF 7A22`'de 16 bitlik bir değer, birimi KB (`0x0400` = 1024 KB). Bu değerler fabrikada yazılır, değiştirilemez. UID, USB seri numarası veya cihaza özel şifreleme anahtarı üretmek için kullanılır.

### Bölüm A — Kod yazmadan, GDB ile

GDB, çalışan bir yongadaki herhangi bir adresi okuyabilir. `make debug` OpenOCD'yi arka planda başlatır ve GDB'yi karta bağlar:

![GDB ile DBGMCU_IDCODE, Flash boyutu ve UID'nin okunması, ardından programdaki info değişkeninin yazdırılması](../images/datasheet/02_gdb_chip_id.png)

```text
(gdb) x/wx 0xE0042000
(gdb) x/hx 0x1FFF7A22
(gdb) x/3wx 0x1FFF7A10
```

`x/wx` "bu adresteki 1 word'ü (w) onaltılık (x) göster" demektir; `h` yarım word (16 bit). Kendi kartındaki değerler farklı olacak: özellikle UID her yongada farklıdır. GDB'nin ayrıntıları Bölüm 35'te.

### Bölüm B — Kod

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
- `UID_BASE` bir dizi gibi kullanılıyor: `UID_BASE[1]` = `0x1FFF 7A14`. İşaretçi aritmetiği [Bölüm 7](07_pointers.md)'de.
- `info` yerel bir değişken; çünkü [Bölüm 1](01_introduction.md)'in en küçük startup kodu global değişkenleri hazırlamıyor.
- Saat açıldıktan sonraki geri okuma, [3.9](#39-errata-okumak)'daki errata maddesinin uygulamasıdır.

### Test

```bash
cd ~/Embedded_System/code/03_reading_datasheets/chip_id
make flash
```

Beklenen: <b>yeşil</b> (DEV_ID = 0x413) ve <b>turuncu</b> (1024 KB) LED yanık, <b>mavi</b> yanıp sönüyor. Ardından `make debug` ile `print/x info` komutunu çalıştır, kendi yonganın `rev_id` değerini {{docs.rm}}'daki listeyle eşleştir ve {{docs.es}} özet tablosunda senin revizyonun için hangi maddelerin geçerli olduğunu bul.

---

## 3.15 Teorik Değerlendirme Soruları

1. Datasheet ile reference manual arasındaki fark nedir? Bir çevre biriminin yongada olup olmadığını hangisinden öğrenirsin?
2. NVIC ve SysTick register'larını neden {{docs.rm}}'da değil {{docs.pm}}'da ararsın?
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
13. `RCC_APB1ENR`'yi {{docs.rm}}'da aradığında iki sonuç buluyorsun. Hangisinin senin yongana ait olduğunu nasıl anlarsın?

### Cevap Anahtarı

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

## 3.16 Uygulamalı Lab ve Kodlama Soruları

<b>Lab 2.1 — Adres hesabı.</b> {{docs.rm}} Table 1'i ve ilgili register açıklamalarını kullanarak şu register'ların adreslerini bul: `GPIOB_IDR`, `GPIOE_BSRR`, `GPIOC_AFRH`, `RCC_APB2ENR`, `USART2_BRR`, `SPI1_CR1`.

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

<b>Lab 2.3 — I2C1 pinlerini hazırla.</b> Kartın ses çipi I2C1'e PB6 (SCL) ve PB9 (SDA) üzerinden bağlı ({{docs.um}}). Datasheet'ten AF numarasını, reference manual'dan gerekli register alanlarını bulup pinleri <b>open-drain alternate function</b> olarak ayarlayan kodu yaz. Hangi pin `AFRL`'de, hangisi `AFRH`'de?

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

<b>Çözüm:</b> 1. PE3 ({{docs.um}} 7.9 ve şematik sayfa 4: `CS_I2C/SPI` → PE3). 2. PA9 ve PB6, AF7 ({{docs.ds}} Table 9). 3. İki (CAN1, CAN2), APB1'de ({{docs.ds}} blok şeması ve {{docs.rm}} Table 1). 4. Evet: LCKK bitiyle yazma-yazma-yazma-okuma-okuma sırası ({{docs.rm}} 8.4.8). Bölüm 16'da kullanılacak.

---

## 3.17 Mülakat Soruları ve Cevapları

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

<b>İdeal cevap:</b> [3.7](#37-uygulamalı-örnek-usart2yi-pa2pa3e-bağlamak)'deki kod. Konuşurken: "GPIOA'nın saatini AHB1ENR bit 0'dan, USART2'yi APB1ENR bit 17'den açıyorum; errata yüzünden bir geri okuma yapıyorum. MODER'de her pin 2 bit, PA2'nin alanı bit 5:4, PA3'ünki 7:6, AF modu `10`. AFRL'de her pin 4 bit: PA2 bit 11:8, PA3 bit 15:12, değer 7. Her alanı önce temizleyip sonra yazıyorum."

<b>Sık yapılan hatalar:</b> GPIO portunun saatini unutmak (sadece USART saatini açmak), AFRL'de pin başına 4 bit olduğunu unutmak, pin 8 ve üstü için AFRH yerine AFRL kullanmak.

---

<b>S11. Reset sonrası kullanılmayan pinleri nasıl bırakırsın?</b>

<b>İdeal cevap:</b> Reset sonrası pinler floating giriştir. Floating girişin gerilimi tanımsız bölgede gezinebilir; giriş tamponunda ara akım çekilir ve gürültüye açık olur, bu da tüketimi artırır. Düşük güçlü tasarımlarda kullanılmayan pinler analog moda alınır (giriş tamponu kapanır) veya pull-up/pull-down ile sabitlenir. ST'nin AN4899 uygulama notu da analog modu önerir.

<b>Mülakatçı neyi ölçüyor?</b> Donanımla yazılım arasındaki ilişkiyi; düşük güç bilincini.

---

## 3.18 Kaynakça

<b>Üretici belgeleri</b>

- STMicroelectronics, <i>{{docs.ds}}: STM32F405xx/STM32F407xx Datasheet</i>, {{docs.ds_rev}}. Figure 5 (blok şeması), Figure 13 (LQFP100), Table 6–7 (pin tanımları), Table 9 (alternate function), Bölüm 6 (elektriksel karakteristikler).
- STMicroelectronics, <i>{{docs.rm}}: Reference Manual</i>, {{docs.rm_rev}}. Bölüm 1.1 (kısaltmalar), 2.3 (Table 1), 7.3.13 (`RCC_APB1ENR`), 8.3–8.4 (GPIO), 12.3.6 (`EXTI_PR`), 30.6.1 (`USART_SR`), 38.6.1 (`DBGMCU_IDCODE`), 39 (elektronik imza).
- STMicroelectronics, <i>{{docs.pm}}: STM32 Cortex-M4 MCUs and MPUs Programming Manual</i>, {{docs.pm_rev}}. Bölüm 4.1.
- STMicroelectronics, <i>{{docs.es}}: STM32F405/407xx and STM32F415/417xx Device Errata</i>, {{docs.es_rev}}. Bölüm 2.2.2, 2.2.13.
- STMicroelectronics, <i>{{docs.um}}: Discovery kit with STM32F407VG MCU</i>, {{docs.um_rev}}. Bölüm 7.3.3, 7.11; <i>MB997 şematiği</i>, E-01.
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
