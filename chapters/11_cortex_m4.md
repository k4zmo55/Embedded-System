# Bölüm 11 — ARM Cortex-M4 Mimarisi

> <b>Bu bölümde:</b>
> - Cortex-M4 çekirdeğinin parçalarını (işlemci, NVIC, FPU, MPU, debug birimleri, bus arayüzleri) {{docs.pm}}'deki blok şemasından okuyacaksın.
> - 16 çekirdek register'ını (R0–R15), program durum register'ını (xPSR) ve özel register'ları (PRIMASK, FAULTMASK, BASEPRI, CONTROL) öğreneceksin; özel register'lara C'den nasıl erişildiğini derleyicinin ürettiği `MRS`/`MSR` komutlarında göreceksin.
> - İki stack işaretçisini (MSP ve PSP), Thread/Handler modlarını ve yetkili/yetkisiz çalışmayı öğreneceksin.
> - Bir istisna geldiğinde donanımın stack'e ne yazdığını ve LR'ye konan EXC_RETURN değerinin ne anlama geldiğini çözeceksin.
> - Thumb-2 komut setine ve AAPCS çağrı kuralına gerçek Cortex-M4 koduyla bakacak, elle bir assembly fonksiyonu yazıp C'den çağıracaksın.
> - FPU'yu açmayı ve tembel stacking'i (lazy stacking) öğreneceksin; bu sırada {{docs.pm}}'nin kendi içinde çeliştiği bir yeri bulacaksın.
> - Mini projede MSP'den PSP'ye geçen, SVC ile Handler moduna girip EXC_RETURN'ü yakalayan ve yetkisiz moda inip geri dönen bir program yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 6](06_keywords.md) — `volatile` ve kritik bölge, [Bölüm 7](07_pointers.md) — vektör tablosu ve Thumb biti, [Bölüm 9](09_memory.md) — stack ve istisna çerçevesi.

---

## 11.1 Cortex-M4'ün Blok Şeması

STM32F407 iki katmandan oluşur: Arm'ın tasarladığı <b>Cortex-M4 işlemcisi</b> ve ST'nin onun etrafına koyduğu çevre birimleri (GPIO, UART, zamanlayıcılar, ADC...). [Bölüm 3](03_reading_datasheets.md)'te gördüğün gibi işlemcinin kendisini {{docs.pm}}, çevre birimlerini {{docs.rm}} anlatır. İşlemcinin içi:

![PM0214 Figure 1: STM32 Cortex-M4 gerçeklemesi; NVIC, FPU ve işlemci çekirdeği, bellek koruma birimi ve bus matrisi işaretli](../images/cortex/pm_block.png)

<sub>Kaynak: {{docs.pm}} {{docs.pm_rev}}, Bölüm 1.3, Figure 1 "STM32 Cortex-M4 implementation", s. 13</sub>

① <b>NVIC</b> (Nested Vectored Interrupt Controller): Kesmeleri önceliklendirir ve işlemciye iletir. Çekirdeğin bir parçasıdır; bu yüzden kesme gecikmesi kısadır (12 çevrim) ve kayıtları {{docs.pm}}'dedir (Bölüm 15).

② <b>İşlemci çekirdeği ve FPU</b>: 3 aşamalı boru hattı (pipeline), Harvard mimarisi (komut ve veri ayrı yollardan), tek çevrimde 32 × 32 çarpma, donanım bölme, DSP (SIMD) komutları. FPU tek duyarlıklı (`float`) kayan nokta işlemlerini donanımda yapar ([11.9](#119-fpu-ve-tembel-stacking)).

③ <b>MPU</b> (Memory Protection Unit): Belleği bölgelere ayırıp her bölgeye erişim hakkı verir (Bölüm 29).

④ <b>Bus matrisi</b>: Code arayüzü (Flash'tan komut ve sabit okuma: I-Code ve D-Code) ile SRAM/çevre birimi arayüzü (System bus) ayrıdır. İşlemci aynı anda hem komut çekip hem veri okuyabilir. Bus mimarisinin STM32 tarafı Bölüm 12'de.

Debug birimleri (Debug access port, Flash patch, Data watchpoints, ITM/SWV, ETM), [Bölüm 1](01_introduction.md)'de kullandığın SWD bağlantısının arkasındaki donanımdır. GDB'de koyduğun breakpoint'ler ve watchpoint'ler bu birimlerdeki sınırlı sayıdaki karşılaştırıcıyı kullanır (Bölüm 35).

> [!NOTE]
> "Cortex-M4" ve "Armv7E-M" farklı şeylerdir. <b>Armv7E-M</b> mimaridir: komut seti, register'lar, istisna modeli. <b>Cortex-M4</b> bu mimarinin bir gerçeklemesidir: boru hattı, çevrim sayıları, bus arayüzleri. Cortex-M3 (Armv7-M) aynı modeli DSP ve FPU olmadan, Cortex-M7 (Armv7E-M) daha derin bir boru hattı ve önbellekle gerçekler. Bu bölümde anlatılanların çoğu bütün Armv7-M çekirdekleri için geçerlidir. [10.5](10_preprocessor.md#105-koşullu-derleme)'teki `__ARM_ARCH_7EM__` makrosu bu mimari adından gelir.

---

## 11.2 Çekirdek Register'ları

İşlemcinin hesap yaparken kullandığı 16 adet 32 bitlik register vardır. Her C ifadesi sonunda bunlarla yapılan işlemlere dönüşür:

![PM0214 Table 2 ve Figure 2: Thread ve Handler modları; R0-R12 genel amaçlı register'lar, SP (R13) ve onun iki kopyası PSP ve MSP, LR (R14), PC (R15) ve özel register'lar](../images/cortex/pm_core_regs_full.png)

<sub>Kaynak: {{docs.pm}} {{docs.pm_rev}}, Bölüm 2.1.2–2.1.3, Table 2 ve Figure 2 "Processor core registers", s. 18</sub>

① İşlemcinin iki modu: <b>Thread</b> (uygulama kodu) ve <b>Handler</b> (istisna işleyicileri). [11.5](#115-çalışma-modları-ve-yetki-seviyeleri)'te.

② <b>SP (R13)</b>: Stack işaretçisi. Fiziksel olarak iki tanedir, <b>MSP</b> ve <b>PSP</b>; bir anda biri "SP" olarak görünür ([11.4](#114-msp-ve-psp-ana-ve-süreç-stackleri)).

③ <b>LR (R14)</b>: Link register. `BL` (branch with link) ile bir fonksiyon çağrıldığında dönüş adresi buraya yazılır; fonksiyon `BX LR` ile döner. İstisna işleyicisinde ise özel bir değer taşır: EXC_RETURN ([11.6](#116-kesme-girişinde-stack-çerçevesi-ve-exc_return)). <b>PC (R15)</b>: Program sayacı, çalışan komutun adresi.

④ <b>Özel register'lar</b>: PSR, PRIMASK, FAULTMASK, BASEPRI, CONTROL. Bunlar R0–R15 gibi doğrudan işlem görmez; sadece `MRS`/`MSR` komutlarıyla okunup yazılır ([11.3](#113-özel-registerlar)).

R0–R7 "alçak" (low), R8–R12 "yüksek" (high) register'lardır. Ayrım komut kodlamasından gelir: 16 bitlik Thumb komutlarının çoğu register numarası için sadece 3 bit ayırır ve sadece R0–R7'ye erişebilir. Derleyici bu yüzden sık kullanılan değerleri alçak register'lara koymaya çalışır ([11.7](#117-thumb-2-komut-setine-kısa-bakış)).

Reset anında üç register'ın değeri bellidir:

![PM0214 2.1.3: reset'te MSP 0x00000000 adresindeki değerle, LR 0xFFFFFFFF ile, PC 0x00000004'teki reset vektörüyle yüklenir; değerin 0. biti EPSR'ın T bitine gider ve 1 olmalıdır](../images/cortex/pm_sp_lr_pc.png)

<sub>Kaynak: {{docs.pm}} {{docs.pm_rev}}, Bölüm 2.1.3, s. 19</sub>

① MSP, `0x0000 0000`'daki kelimeyle (vektör tablosunun ilk girişi) yüklenir. ② LR `0xFFFF FFFF` olur: `Reset_Handler`'dan geri dönülmeye çalışılırsa geçersiz bir adrese atlanır ve fault oluşur. ③ PC, `0x0000 0004`'teki reset vektörüyle yüklenir; değerin en düşük biti 1 olmalıdır ([7.8](07_pointers.md#78-fonksiyon-adresleri-ve-callbackler)'deki Thumb biti). Reset'ten `main`'e kadar her adımı Bölüm 13'te yazacağız.

---

## 11.3 Özel Register'lar

### Program durum register'ı: xPSR

PSR üç register'ın birleşimidir; her biri farklı bitleri kullanır, bu yüzden tek bir 32 bitlik kelimede birlikte okunabilirler:

![PM0214 Figure 3 ve Table 6: APSR'da N, Z, C, V, Q bayrakları; IPSR'da ISR_NUMBER; EPSR'da T biti; IPSR değerleri 0 Thread modu, 11 SVCall, 15 SysTick, 16 IRQ0](../images/cortex/pm_psr.png)

<sub>Kaynak: {{docs.pm}} {{docs.pm_rev}}, Bölüm 2.1.3, Figure 3 (s. 20) ve Table 6 (s. 22)</sub>

① <b>APSR</b> (Application PSR): Son işlemin sonucunu anlatan durum bayrakları: N (negatif), Z (sıfır), C (elde/borç), V (işaretli taşma), Q (doygunluk). Koşullu dallanmalar (`beq`, `bcs`...) bu bayraklara bakar. ([Bölüm 4](04_data_types.md)'teki işaretli ve işaretsiz karşılaştırma farkı tam burada ortaya çıkar: `bcs`/`bcc` C bayrağına, `bge`/`blt` N ve V bayraklarına bakar.)

② <b>IPSR</b> (Interrupt PSR): Şu an çalışan istisnanın numarası. ④ 0 ise işlemci Thread modundadır, yani normal kod çalışıyordur. ⑤ 11 SVCall, ⑥ 15 SysTick, 16 ve üstü çevre birimi kesmeleri (IPSR = IRQ numarası + 16). Bir kodun kesme içinde mi çalıştığını anlamanın en güvenilir yolu IPSR'a bakmaktır; RTOS'lar "bu fonksiyon ISR'dan çağrılamaz" kontrolünü böyle yapar.

③ <b>EPSR</b> (Execution PSR): <b>T</b> biti işlemcinin Thumb durumunda olduğunu gösterir; Cortex-M'de her zaman 1 olmalıdır. T biti 0 olan bir adrese dallanmak (en düşük biti 0 olan bir fonksiyon işaretçisi) UsageFault üretir ([7.8](07_pointers.md#78-fonksiyon-adresleri-ve-callbackler)). ICI/IT bitleri `IT` bloklarının ve kesilen `LDM`/`STM` komutlarının durumunu tutar.

### İstisna maskeleri: PRIMASK, FAULTMASK, BASEPRI

| Register | Bit | 1 (veya sıfırdan farklı) olunca | Komut |
|---|---|---|---|
| PRIMASK | 0 | NMI ve HardFault dışında <b>bütün</b> istisnalar engellenir | `cpsid i` / `cpsie i` |
| FAULTMASK | 0 | NMI dışında bütün istisnalar engellenir (HardFault dahil) | `cpsid f` / `cpsie f` |
| BASEPRI | 7:4 | Önceliği bu değer veya daha düşük (sayı olarak büyük veya eşit) istisnalar engellenir; 0 = maske yok | `msr basepri, rN` |

[Lab 5.4](06_keywords.md#613-uygulamalı-lab-ve-kodlama-soruları)'te kullandığın kritik bölge PRIMASK'tır. BASEPRI daha incelikli bir araçtır: Sadece belli bir öncelikten düşük kesmeleri kapatır, acil kesmeler (motor koruması, iletişim zaman aşımı) çalışmaya devam eder. FreeRTOS'un kritik bölgeleri Cortex-M3/M4'te BASEPRI ile yapılır ([Lab 10.4](#1114-uygulamalı-lab-ve-kodlama-soruları), Bölüm 32).

### CONTROL

![PM0214 Table 11: CONTROL register'ında FPCA (bit 2), SPSEL (bit 1) ve nPRIV (bit 0); SPSEL Handler modunda 0 okunur ve yazmalar yok sayılır](../images/cortex/pm_control.png)

<sub>Kaynak: {{docs.pm}} {{docs.pm_rev}}, Bölüm 2.1.3, Table 11 "CONTROL register bit definitions", s. 25</sub>

① <b>FPCA</b>: Şu an bir kayan nokta bağlamı var mı? İstisna girişinde FPU register'larının da saklanıp saklanmayacağına bu bit karar verir ([11.9](#119-fpu-ve-tembel-stacking)).

② <b>SPSEL</b>: Thread modunda hangi stack işaretçisi kullanılsın: 0 = MSP, 1 = PSP. Vurgulu cümle önemli: Handler modunda SPSEL <b>0 okunur ve yazmalar yok sayılır</b>; Handler her zaman MSP kullanır. İşlemci, istisnadan dönerken SPSEL'i EXC_RETURN'e göre kendisi günceller.

③ <b>nPRIV</b>: Thread modunun yetki seviyesi: 0 = yetkili (privileged), 1 = yetkisiz (unprivileged).

### C'den özel register'lara erişmek

Özel register'ların bellek adresi yoktur; [Bölüm 7](07_pointers.md)'deki işaretçi yöntemiyle erişilemezler. C'de bunun tek yolu inline assembly'dir. [`core_regs.h`](../code/11_cortex_m4/core_regs.h) CMSIS'teki adlarla aynı fonksiyonları tanımlıyor:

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

## 11.4 MSP ve PSP: Ana ve Süreç Stack'leri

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
- Kesmeler her zaman MSP'yi kullandığı için, görev stack'lerinin her birine "en kötü durumda iç içe geçen kesmelerin ihtiyacı kadar" pay eklemek gerekmez; bu pay sadece MSP'de bir kez ayrılır ([9.2](09_memory.md#92-stack-fonksiyon-çağrısı-ve-stack-çerçevesi)).
- Bir görevin stack'i taşarsa kesmelerin ve çekirdeğin kullandığı MSP bölgesi etkilenmez.

Bir C fonksiyonunun içinden SP'yi değiştirmek tehlikelidir: Derleyici fonksiyonun yerel değişkenlerine SP'ye göre erişir ve SP aniden başka bir bölgeyi gösterirse o değişkenler "kaybolur". Bu yüzden MSP'den PSP'ye geçiş, ya yeni stack'e eski içerik kopyalanarak ya da mini projedeki gibi bir assembly fonksiyonunda, geçişten hemen sonra yeni bir fonksiyona atlanarak yapılır ([11.11](#1111-mini-proje)).

---

## 11.5 Çalışma Modları ve Yetki Seviyeleri

| | Thread modu | Handler modu |
|---|---|---|
| Ne çalışır? | Uygulama kodu (`main` ve çağırdıkları) | İstisna ve kesme işleyicileri |
| Nasıl girilir? | Reset; istisnadan dönüş | Bir istisna (kesme, fault, SVC, PendSV, SysTick) |
| Yetki | Yetkili veya yetkisiz (CONTROL.nPRIV) | Her zaman yetkili |
| Stack | MSP veya PSP (CONTROL.SPSEL) | Her zaman MSP |
| IPSR | 0 | İstisna numarası |

<b>Yetkisiz</b> (unprivileged) kodun yapamadıkları ({{docs.pm}} 2.1.1):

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

## 11.6 Kesme Girişinde Stack Çerçevesi ve EXC_RETURN

Bir kesme geldiğinde (ya da `svc` çalıştığında, bir fault oluştuğunda) donanım, yazılımın hiçbir şey yapmasına gerek kalmadan şunları yapar:

1. <b>Stacking</b>: O an kullanılan stack'e (MSP veya PSP) 8 kelimelik bir çerçeve yazar: R0–R3, R12, LR, PC, xPSR. FPU bağlamı varsa (CONTROL.FPCA = 1) S0–S15 ve FPSCR için de yer ayrılır ([9.2](09_memory.md#92-stack-fonksiyon-çağrısı-ve-stack-çerçevesi)'teki şekil).
2. <b>Hizalama</b>: SP 8'in katı değilse, çerçeveden önce 4 byte boşluk bırakır (CCR.STKALIGN = 1, Cortex-M4'te varsayılan) ve bunu çerçevedeki xPSR'ın 9. bitinde işaretler. Böylece işleyici, AAPCS'in istediği 8 byte hizalı bir stack ile başlar.
3. Aynı anda vektör tablosundan işleyicinin adresini okur.
4. Handler moduna geçer (IPSR = istisna numarası), MSP'yi kullanmaya başlar.
5. <b>LR'ye EXC_RETURN yazar</b> ve işleyiciye atlar.

![PM0214 Figure 12: FPU'lu ve FPU'suz istisna stack çerçevesi](../images/memory/pm_stack_frame.png)

<sub>Kaynak: {{docs.pm}} {{docs.pm_rev}}, Bölüm 2.3.7, Figure 12 "Cortex-M4 stack frame layout", s. 43</sub>

Çerçevedeki register'lar tam olarak AAPCS'te "çağrılanın bozabileceği" register'lardır (R0–R3, R12, LR) ([11.8](#118-aapcs-çağrı-kuralı)). Çağrılanın koruması gereken R4–R11'i, işleyici C fonksiyonu olarak derlendiğinde derleyici zaten saklar. Sonuç: kesme işleyicileri sıradan C fonksiyonlarıdır; `__attribute__((interrupt))` gibi özel bir işarete gerek yoktur. Bu, Cortex-M'yi eski 8/16 bitlik mimarilerden ayıran en önemli özelliklerden biridir.

### EXC_RETURN

İşleyici, normal bir fonksiyon gibi `bx lr` (veya `pop {..., pc}`) ile döner. Ama LR'de bir dönüş adresi değil, özel bir değer vardır:

![PM0214 2.3.7 ve Table 18: EXC_RETURN değerlerinin bit 31:5'i 1'dir; 0xFFFFFFF9 MSP ile Thread'e, 0xFFFFFFFD PSP ile Thread'e dönüş; 0xFFFFFFE1, E9, ED FPU çerçeveli dönüşler](../images/cortex/pm_exc_return.png)

<sub>Kaynak: {{docs.pm}} {{docs.pm_rev}}, Bölüm 2.3.7 "Exception return", Table 18, s. 44</sub>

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

Bir fault işleyicisinin, hatanın oluştuğu yerin PC'sini bulmak için ilk yaptığı iş budur: EXC_RETURN'ün 2. bitine bakıp çerçevenin hangi stack'te olduğunu bulmak, sonra çerçevenin 7. kelimesini (yığılmış PC) okumak. Mini projede ([11.11](#1111-mini-proje)) aynı tekniği SVC işleyicisinde kullanacağız; Bölüm 29'da HardFault analizinde.

> [!TIP]
> "Kesme gecikmesi 12 çevrim" sayısı buradan gelir: Stacking (8 kelimelik yazma) ile vektör okuma paralel yapılır ve toplam 12 saat çevrimi sürer. Bir kesme bitip hemen arkasından başka bir kesme bekliyorsa işlemci çerçeveyi geri yükleyip tekrar yazmaz; doğrudan ikinci işleyiciye geçer (<b>tail-chaining</b>, 6 çevrim). Yüksek öncelikli bir kesme, düşük öncelikli olanın stacking'i sırasında gelirse işlemci vektörü değiştirip önce yüksek öncelikliyi çalıştırır (<b>late arrival</b>). Bölüm 16'da.

---

## 11.7 Thumb-2 Komut Setine Kısa Bakış

Cortex-M sadece <b>Thumb</b> komut setini çalıştırır. Thumb-2, 16 bitlik ve 32 bitlik komutları karıştırır: Sık kullanılan basit işlemler 16 bit (kod yoğunluğu), geri kalanlar 32 bit (güç). Komutun uzunluğunu derleyici seçer; `objdump`'ın ham byte'larını göstererek bakalım ([`thumb.c`](../code/11_cortex_m4/thumb.c)):

![thumb.lst: sum fonksiyonunda cbz, subs, movs, cmp, add, bne.n, bx lr gibi komutlar 16 bit, add.w ve ldr.w ile ön indeksli yükleme 32 bit; pack fonksiyonunda bfi, add.w ve addw 32 bit](../images/cortex/04_thumb.png)

```bash
make thumb.lst
```

Gözlemler:

- `.w` (wide) son eki 32 bitlik kodlamayı, `.n` (narrow) 16 bitliği zorlar; ikisi de yoksa uzunluğu komut ve işlenenler belirler.
- `ldr.w r2, [r3, #4]!` 32 bit: "önce `r3 += 4`, sonra `r2 = *r3`" (ön indeksli yazma, `!`). Dizi üzerinde yürüyen döngünün tek komutu.
- `pack`'teki `0x12345` sabiti bir komuta sığmadı: Derleyici iki toplamaya böldü (`0x12200` + `0x145`). 32 bitlik Thumb komutları sadece belirli desenlerdeki sabitleri (8 bitlik bir değerin kaydırılmış hali veya 12 bitlik bir sayı) doğrudan taşıyabilir; diğerleri ya böyle bölünür ya da [7.7](07_pointers.md#77-tamsayıdan-adrese-registera-doğrudan-erişim)'de gördüğün gibi fonksiyonun sonundaki bir sabit havuzundan (`.word`) `ldr` ile okunur.
- `bfi r0, r1, #20, #4`: [Bölüm 5](05_bitwise_operations.md)'te gördüğün bit alanı yerleştirme komutu; `reg &= ~(0xF << 20)` satırını derleyici ayrıca yazmadı, çünkü BFI eski bitleri zaten eziyor.

Okuman gereken komutların kısa listesi (listelerde en sık bunlar geçer):

| Komut | Anlamı | Örnek |
|---|---|---|
| `MOV`, `MOVS`, `MOVW`, `MOVT` | Register'a değer koy (`W`: alt 16 bit, `T`: üst 16 bit) | `movw r2, #0xaa55` |
| `LDR`, `LDRB`, `LDRH`, `LDRSH`, `LDRD` | Bellekten oku (32, 8, 16, işaretli 16, 64 bit) | `ldr r3, [r2, #20]` |
| `STR`, `STRB`, `STRH`, `STRD` | Belleğe yaz | `str r3, [r2, #24]` |
| `ADD`, `SUB`, `MUL`, `UDIV`, `SDIV` | Aritmetik | `add r0, r1` |
| `AND`, `ORR`, `EOR`, `BIC`, `LSL`, `LSR`, `ASR` | Bit işlemleri ([Bölüm 5](05_bitwise_operations.md)) | `bic.w r3, r3, #15` |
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

## 11.8 AAPCS Çağrı Kuralı

C'de yazılmış iki fonksiyonun (veya C ile assembly'nin) birbirini çağırabilmesi, argümanların nereye konacağı ve hangi register'ların korunacağı konusunda anlaşmalarına bağlıdır. Bu anlaşma Arm'ın <b>AAPCS</b> (Procedure Call Standard for the Arm Architecture) belgesidir. [Bölüm 4](04_data_types.md) ve [Bölüm 8](08_structs.md)'de tip boyutları ve hizalama için kullandığımız belgenin register kuralları:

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
| Stack | Genel arayüzde SP 8'in katı ([9.2](09_memory.md#92-stack-fonksiyon-çağrısı-ve-stack-çerçevesi)) |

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

## 11.9 FPU ve Tembel Stacking

STM32F407'nin FPU'su (FPv4-SP) tek duyarlıklı (`float`) kayan nokta işlemlerini donanımda yapar: toplama, çarpma, çarpıp toplama (`vfma`), bölme, karekök. `double` işlemleri yine yazılımla yapılır ([4.10](04_data_types.md#410-kayan-nokta-ve-sabit-nokta-sayılar)).

### FPU'yu açmak

Reset'ten sonra FPU <b>kapalıdır</b>. Bir FPU komutu çalıştırmak UsageFault (NOCP: no coprocessor) üretir. FPU, iki yardımcı işlemcinin (coprocessor 10 ve 11) erişim izniyle açılır:

![PM0214 4.6.1 CPACR: bit 23:20'deki CP11 ve CP10 alanları; 0b11 tam erişim](../images/cortex/pm_cpacr.png)

<sub>Kaynak: {{docs.pm}} {{docs.pm_rev}}, Bölüm 4.6.1 "Coprocessor access control register (CPACR)", s. 253</sub>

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

### Tembel stacking

FPU kullanan bir kod kesilirse, kesme işleyicisi de FPU kullanabileceği için 16 FPU register'ı ve FPSCR'ın (17 kelime) saklanması gerekir. Bunu her kesmede yapmak, kesme gecikmesini 12 çevrimden yaklaşık 29 çevrime çıkarırdı; oysa çoğu kesme işleyicisi FPU kullanmaz. Cortex-M4'ün çözümü <b>tembel stacking</b>'dir (lazy stacking):

1. Kesme geldiğinde CONTROL.FPCA = 1 ise (kesilen kod FPU kullanmışsa) donanım uzun çerçeve için stack'te <b>yer ayırır</b> ama FPU register'larını <b>yazmaz</b>. Ayrılan alanın adresini FPCAR'a kaydeder ve LSPACT = 1 yapar.
2. İşleyici hiç FPU komutu çalıştırmazsa, dönüşte de bir şey yapılmaz. Kazanç: FPU'lu kodda bile kesme gecikmesi 12 çevrim.
3. İşleyici bir FPU komutu çalıştırırsa, işlemci o komutu durdurur, FPU register'larını ayrılmış alana yazar, LSPACT'ı temizler ve komuta devam eder.

Bu davranışı FPCCR register'ı denetler. Ve burada belge okumayla ilgili güzel bir ders var:

![PM0214 FPCCR: ASPEN ve LSPEN bit 31 ve 30; register şeklinde LSPACT bit 0'da; açıklama tablosunda ise "Bit 1 LSPACT" yazıyor; Arm DUI 0553 tablosunda LSPACT [0]](../images/cortex/fpccr_lspact.png)

<sub>Kaynak: {{docs.pm}} {{docs.pm_rev}}, Bölüm 4.6.2 "Floating-point context control register (FPCCR)", s. 253–254; Arm DUI 0553B, Cortex-M4 Devices Generic User Guide, Table 4-51, s. 4-50</sub>

① <b>ASPEN</b> (bit 31): Bir FPU komutu çalışınca CONTROL.FPCA'yı otomatik olarak 1 yap. <b>LSPEN</b> (bit 30): Tembel stacking açık. İkisi de reset'te 1'dir (`FPCCR` reset değeri `0xC000 0000`); varsayılan ayar doğrudur ve genellikle değiştirilmez.

② {{docs.pm}}'nin register şeklinde <b>LSPACT bit 0'da</b>. ③ Aynı belgenin bir sonraki sayfadaki açıklama tablosu ise "<b>Bit 1</b> LSPACT" diyor; bit 1 aslında USER bitidir ve bir satır yukarıda zaten "Bit 1 USER" olarak açıklanmıştır. ④ Arm'ın kendi kılavuzu (DUI 0553) tartışmayı bitiriyor: LSPACT <b>[0]</b>.

Belgeler de hata yapar. Bir register'ın bit numarası şekilde ve tabloda farklıysa iki kaynağa bak: Çekirdek register'ları için Arm'ın belgesi (DUI 0553, Armv7-M Architecture Reference Manual), çevre birimleri için reference manual'ın register haritası tablosu ve ST'nin CMSIS başlığı (`FPU_FPCCR_LSPACT_Pos` = 0). Errata belgeleri bu tür hataları düzeltmez; belgenin bir sonraki revizyonunu bekler.

---

## 11.10 Özet

- Cortex-M4 = Armv7E-M mimarisinin bir gerçeklemesi: 3 aşamalı boru hattı, Harvard bus'ları, NVIC, FPU (tek duyarlık), MPU ve debug birimleri. Çekirdeği {{docs.pm}}, çevre birimlerini {{docs.rm}} anlatır.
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

## 11.11 Mini Proje

### Gereksinim

Çalışma modlarını, iki stack işaretçisini ve EXC_RETURN'ü tek bir programda göster:

1. Reset sonrası durumu kaydet: Thread modu, yetkili, MSP (CONTROL = 0).
2. Ayrı bir görev stack'i hazırla, Thread modunda PSP'ye geç ve bir görev fonksiyonuna atla.
3. Görevden `svc #0` çağır; işleyicide IPSR'ı, EXC_RETURN'ü ve stack çerçevesindeki argümanı kaydet.
4. Yetkisiz moda in; CONTROL'ü geri yazmaya çalış ve başaramadığını kaydet.
5. `svc #1` ile yetkiyi geri iste; işleyici nPRIV'i temizlesin.
6. Bütün kaydedilenleri beklenen değerlerle karşılaştır: hepsi tutarsa yeşil, biri bile tutmazsa kırmızı LED.

Kod: [`code/11_cortex_m4/modes/main.c`](../code/11_cortex_m4/modes/main.c). Açılış kodu [Bölüm 6](06_keywords.md)'dan, linker script [Bölüm 9](09_memory.md)'dan, register tanımları [Bölüm 8](08_structs.md)'deki `stm32f407xx.h`'den geliyor.

### MSP'den PSP'ye geçiş

[11.4](#114-msp-ve-psp-ana-ve-süreç-stackleri)'te söylendiği gibi SP'yi bir C fonksiyonunun ortasında değiştiremeyiz. Geçişi `naked` bir fonksiyon yapıyor ([10.8](10_preprocessor.md#108-gcc-öznitelikleri)): derleyici bu fonksiyona giriş/çıkış kodu eklemez, stack'e hiç dokunmaz:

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

AAPCS sayesinde iki argüman R0 ve R1'de gelir ([11.8](#118-aapcs-çağrı-kuralı)); assembly onları doğrudan kullanır. `task()` artık PSP üzerinde, temiz bir stack ile başlar ve geri dönmez. Görev stack'i `aligned(8)` ile tanımlanmış: AAPCS'in 8 byte hizalama kuralı.

### SVC işleyicisi: çerçeveyi bulmak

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

- <b>Hangi stack?</b> SVC Thread modundan gelebilir (MSP veya PSP üzerinde) ya da başka bir işleyiciden. Çerçeve, istisna anında kullanılan stack'tedir; EXC_RETURN'ün 2. biti hangisi olduğunu söyler ([11.6](#116-kesme-girişinde-stack-çerçevesi-ve-exc_return)). Bunu C'de güvenle yapamayız: C fonksiyonu kendi `push`'larıyla SP'yi değiştirebilir. Bu yüzden ilk kısım `naked` assembly.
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

### Derleme

![make: modes.elf 524 byte; nm ile task, SVC_Handler, start_on_psp, g_report, s_task_stack (tepesi 0x20000438) ve _estack adresleri](../images/cortex/06_modes_build.png)

```bash
cd ~/Embedded_System/code/11_cortex_m4/modes
make
make lst
make flash
```

### Kartta test ve GDB

Kart doğru çalışıyorsa <b>yeşil LED</b> yanar. Ayrıntıya GDB ile bakılabilir (Bölüm 35'te GDB'yi ayrıntılı kullanacağız; şimdilik iki terminalde `make debug` ve `make gdb`):

![Temsili GDB oturumu: SVC_Handler'da lr 0xfffffffd, msp 0x2001fff0, psp 0x20000418, control 0, xpsr 0x0100000b; PSP'deki çerçevede R0 0x1234 ve yığılmış PC; g_report'un bütün alanları ve ok = 1](../images/cortex/09_gdb_modes.png)

> [!NOTE]
> Bu GDB görüntüsü <b>temsilidir</b>: Kart bağlı olmadan hazırlandı; adresler `modes.elf`'in gerçek sembol adreslerinden ve kodun akışından hesaplandı. Kendi kartında `msp`, flag bitleri gibi değerler biraz farklı çıkabilir; `lr`, `control`, `xpsr`'ın alt byte'ı ve `g_report` alanları aynı olmalıdır.

Okunacaklar:

- SVC_Handler'da `lr = 0xFFFF FFFD`: Thread'e dön, PSP kullan, FPU çerçevesi yok (programda kayan nokta yok).
- `psp = 0x2000 0418` = görev stack'inin tepesi (`0x2000 0438`) − 32 byte: donanımın yazdığı 8 kelimelik çerçeve. `x/8wx $psp` bu çerçeveyi gösterir; ilk kelime argüman (`0x1234`), yedinci kelime `svc 0`'dan sonraki komutun adresi (`0x0800 0058`). R1'deki `0x0800 0041`, `start_on_psp`'ye verilen `task` adresidir (Thumb bitiyle); yığılmış LR (`0x0800 019F`) ise `main`'in `bl start_on_psp` komutunun dönüş adresi: `task` hiç `bl` ile çağrılmadığı için LR o değerde kaldı.
- `control = 0`: Handler modunda SPSEL 0 okunur ([11.3](#113-özel-registerlar)'teki vurgulu cümle).
- `xpsr`'ın alt 9 biti 11: SVCall. Bit 24 (T) 1.
- `control_unpriv = control_after_try = 3`: Yetkisiz kod CONTROL'ü 0 yapamadı. `control_repriv = 2`: SVC işleyicisi nPRIV'i temizledi, SPSEL 1 kaldı.

<b>Genişletme:</b>

1. Yetkisizken SysTick'in kontrol register'ına (`0xE000 E010`) yazmayı dene. Ne olur? (İpucu: Sistem kontrol alanına yetkisiz erişim BusFault üretir; bizim startup'ımızda BusFault ayrı açılmadığı için HardFault olur ve program `Default_Handler`'da takılır. Kırmızı LED bile yanmaz.)
2. `svc #2` ile çağrılınca görevin istediği LED'i yakan bir "sistem çağrısı" ekle: görev yetkisiz kalsın, GPIO'ya doğrudan değil SVC üzerinden erişsin.
3. Görevde bir `float` hesabı yap, FPU'yu startup'ta aç ve `-mfloat-abi=hard` ile derle. EXC_RETURN ne olur?

---

## 11.12 Karşılaşılabilecek Problemler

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

## 11.13 Teorik Değerlendirme Soruları

1. {{docs.pm}} ve {{docs.rm}} arasındaki iş bölümü nedir? NVIC hangisinde anlatılır?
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

### Cevap Anahtarı

1. {{docs.pm}} Arm çekirdeğini ve çekirdek çevre birimlerini (NVIC, SysTick, SCB, MPU, FPU) anlatır; {{docs.rm}} ST'nin çevre birimlerini (GPIO, RCC, UART...). NVIC {{docs.pm}}'de; ama hangi IRQ numarasının hangi çevre birimine ait olduğu {{docs.rm}}'nin vektör tablosundadır.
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

## 11.14 Uygulamalı Lab ve Kodlama Soruları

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

FPU'lu çerçevede de ilk 8 kelime aynı yerdedir ([9.2](09_memory.md#92-stack-fonksiyon-çağrısı-ve-stack-çerçevesi)'teki şekil): R0 en düşük adreste, PC 7. kelimede. Fark sadece çerçevenin toplam boyutundadır; işleyiciden önceki SP'yi hesaplarken önemlidir.

<b>Lab 10.2 — Argümanlar nerede?</b> [`aapcs_quiz.c`](../code/11_cortex_m4/lab/aapcs_quiz.c)'deki üç fonksiyon için her argümanın yerini tahmin et; sonra `make aapcs_quiz.lst aapcs_quiz_hard.lst` ile çağıranın koduna bak.

```c
int32_t q1(int8_t a, int64_t b, int32_t c, int32_t d);
float   q2(float x, int32_t n, float y);
int32_t q3(struct pair p, int32_t k);      /* struct pair { int16_t lo, hi; } */
```

![aapcs_quiz.lst: q1'de c ve d stack'ten ldrd ile okunuyor; çağıran c=5 ve d=6'yı strd ile stack'e yazıyor, a = -1 R0'da, b'nin alt yarısı R2, üst yarısı R3'te; q2 soft ABI'de x R0'da, n R1'de, y R2'de bit deseni olarak; struct pair {3, 4} tek kelime olarak R0'da](../images/cortex/10_lab_aapcs.png)

<b>Çözüm:</b> `q1`: `a` R0 (8 bit de olsa bir register'ın tamamı), `b` R2:R3 (R1 boş), `c` `[sp]`, `d` `[sp+4]`. Dört register'dan fazlası lazım olduğu için c ve d stack'e taştı. `q2` soft ABI'de: `x` R0, `n` R1, `y` R2; `float`'lar tamsayı register'larında bit deseni olarak (`0x3FC00000` = 1.5f). Hard ABI'de (`aapcs_quiz_hard.lst`): `x` S0, `y` S1, `n` R0; kayan nokta ve tamsayı argümanlar ayrı register kümelerinden sayılır; dönüş S0. `q3`: 4 byte'lık yapı tek bir register'a sığar ve değerle R0'da geçer (`0x00040003`: `lo` = 3 alt yarıda, `hi` = 4 üst yarıda; little-endian, [Bölüm 4](04_data_types.md)); `k` R1.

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

STM32F4'te öncelik alanı 4 bittir ve bit 7:4'te durur; öncelik 5 → `5 << 4` = `0x50`. `BASEPRI_MAX`'a yazmak sadece maskeyi <b>sıkılaştırır</b>: mevcut BASEPRI zaten daha sıkıysa (ör. 0x30) dokunmaz. Böylece iç içe çağrılarda iç bölge dış bölgenin maskesini gevşetmez. Eski değeri saklayıp geri yüklemek, PRIMASK'taki "sakla-geri yükle" kuralının aynısıdır ([Lab 5.4](06_keywords.md#613-uygulamalı-lab-ve-kodlama-soruları)). Dikkat: BASEPRI'nin maskelediği bir kesme işleyicisi, bu kritik bölgeyle korunan veriye dokunabilir; korumayı sadece maskelenen kesmelere karşı sağlar.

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

<b>Çözüm:</b> `stack_top` ve `entry` yerel değişkenler; derleyici onları register'da veya MSP üzerindeki stack çerçevesinde tutar. `__set_CONTROL(0x2)`'den sonra SP artık PSP'dir (ve PSP'nin gösterdiği bölge boştur). Derleyici `entry`'yi stack'e koymuşsa (`-O0`'da kesin koyar), `entry()` çağrısından önce onu `[sp, #n]`'den okur: ama okuduğu yer artık PSP'nin altındaki boş bellektir; çöp bir adrese atlanır. `-O2`'de değişkenler register'da kaldığı için "çalışıyor gibi" görünür. Ayrıca fonksiyon dönerse `pop {..., pc}` dönüş adresini de yanlış stack'ten okur. Doğrusu: geçişi stack'e hiç dokunmayan bir `naked` fonksiyonda yapıp yeni fonksiyona atlamak ([11.11](#1111-mini-proje)).

---

## 11.15 Mülakat Soruları ve Cevapları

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

## 11.16 Kaynakça

<b>Belgeler</b>

- STMicroelectronics, <i>{{docs.pm}}</i>, {{docs.pm_rev}}. Bölüm 1.3 (blok şeması), 2.1 (programcı modeli: modlar, stack'ler, çekirdek ve özel register'lar), 2.3 (istisna modeli, vektör tablosu, istisna girişi ve dönüşü, EXC_RETURN), 3 (komut seti), 4.4.7 (CCR), 4.6 (FPU: CPACR, FPCCR, FPCAR).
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
