<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 16 — İstisnalar, Kesmeler ve NVIC

> <b>Bu bölümde:</b>
> - Polling ile kesme arasındaki farkı ve bir kesmenin baştan sona yaşam döngüsünü (inactive, pending, active) göreceksin.
> - NVIC register'larını ve STM32F4'ün 4 bitlik öncelik sistemini belgeden okuyacaksın.
> - Önceliklerin iç içe geçmeyi (nesting) nasıl belirlediğini kartta, yazılımla tetiklenen iki kesmeyle deneyeceksin.
> - Struct tabanlı bir NVIC sürücüsü yazacaksın.
> - Kritik bölgeyi (PRIMASK, BASEPRI) ve kesmeyle paylaşılan veriye güvenli erişimi öğreneceksin.
>
> <b>Ön koşul:</b> [Bölüm 11](11_cortex_m4.md) — özel register'lar ve kesme girişinde stack çerçevesi, [Bölüm 13](13_linker_startup.md) — vektör tablosu, [Bölüm 15](15_gpio.md) — sürücü tasarımı.

---

Şimdiye kadar programlarımız tek bir döngüden ibaretti: butonu sürekli okuduk, LED'i sırayla yaktık. Gerçek bir sistemde aynı anda UART'tan bayt gelir, zamanlayıcı dolar, buton basılır. Hepsini sırayla sormak yerine işlemcinin "bir şey olunca haber ver" demesi gerekir. Bu bölüm o mekanizmayı anlatıyor: <b>kesmeler</b> ve onları yöneten <b>NVIC</b>.

## 16.1 Polling ve Kesme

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

İkisi birbirinin rakibi değildir. Tipik bir gömülü program kesmede sadece olayı kaydeder ve ana döngüde işler ([16.9](#169-isr-yazma-kuralları)).

---

## 16.2 İstisna Modeli

Cortex-M'de kesmeler daha genel bir kavramın parçasıdır: <b>istisna</b> (exception). Normal akışı kesen her şey bir istisnadır: reset, hata (fault), sistem çağrısı ve çevre birimi kesmeleri.

![PM0214 Table 17: istisna numarası ve IRQ numarası sütunları; Reset -3, NMI -2, HardFault -1 sabit öncelikli; MemManage, BusFault, UsageFault, SVCall, PendSV ayarlanabilir öncelikli](../images/nvic/pm_exc_table.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.3.2, Table 17 "Properties of the different exception types", s. 38</sub>

- ① <b>Reset, NMI, HardFault</b>: Öncelikleri sabit ve negatif (−3, −2, −1). Ayarlanabilen her önceliğin üstündedirler; kapatılamazlar.
- ② İki numara sistemi var. <b>İstisna numarası</b> vektör tablosundaki sıradır (1 Reset ... 15 SysTick, 16 ve üstü çevre birimleri); IPSR'da bu yazar ([11.3](11_cortex_m4.md#113-özel-registerlar)). <b>IRQ numarası</b> = istisna numarası − 16: Çevre birimi kesmeleri 0'dan başlar, çekirdeğinkiler negatiftir. NVIC register'ları IRQ numarasıyla çalışır.

Tablonun devamında SysTick (istisna 15, IRQ −1) ve çevre birimi kesmeleri (IRQ 0, 1, 2...) var. STM32F407'nin 82 kesmesinin listesi [13.3](13_linker_startup.md#133-tam-vektör-tablosu-ve-systeminit)'te gördüğümüz RM0090 Table 62'dir.

| İstisna | Ne zaman? | Kitapta |
|---|---|---|
| Reset | Açılış, reset butonu, watchdog | [Bölüm 13](13_linker_startup.md) |
| NMI | Kapatılamayan kesme: saat arızası (CSS) | [14.9](14_rcc.md#149-clock-security-system) |
| HardFault, MemManage, BusFault, UsageFault | Hatalı bellek erişimi, geçersiz komut, sıfıra bölme | Bölüm 29 |
| SVCall, PendSV | İşletim sistemi çağrısı ve görev değiştirme | Bölüm 31 |
| SysTick | Çekirdeğin zamanlayıcısı | [Bölüm 18](18_systick.md) |
| IRQ 0–81 | Çevre birimleri: EXTI, TIM, USART, DMA... | [Bölüm 17](17_exti.md) ve sonrası |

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

## 16.3 Bir Kesmenin Yaşam Döngüsü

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

Stack çerçevesi ve EXC_RETURN [11.6](11_cortex_m4.md#116-kesme-girişinde-stack-çerçevesi-ve-exc_return)'da anlatıldı. Buradaki yeni bilgi <b>bayrak</b>: Çevre birimi bir olayı kendi durum register'ındaki bir bitle bildirir ve isteği o bit 1 olduğu sürece sürdürür. ISR bayrağı temizlemezse çıkar çıkmaz kesme yeniden pending olur ve program sonsuza kadar ISR'a girip çıkar; ana döngü bir daha hiç çalışmaz.

---

## 16.4 NVIC Register'ları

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

<b>"1 yaz" register'ları.</b> ISER, ICER, ISPR ve ICPR'de 0 yazılan bitler değişmez; 1 yazılan bit etkilenir. Bu yüzden oku-değiştir-yaz gerekmez, gerekmemesi de iyidir: Tek bir yazma atomiktir ([5.6](05_bitwise_operations.md#56-okudeğiştiryaz-atomik-değildir)). Kesmeyi kapatmak için ISER'e 0 yazmak işe yaramaz; ICER'e 1 yazılır.

```c
NVIC->ISER[28 / 32] = 1u << (28 % 32);     /* TIM2'yi aç: |= değil, = */
```

### Öncelik: 8 bitin 4'ü

![PM0214 Table 47 NVIC_IPRx: her alan 0-255 arası öncelik tutar, küçük değer yüksek önceliktir; işlemci her alanın sadece bit 7:4'ünü uygular, bit 3:0 sıfır okunur ve yazılanlar yok sayılır](../images/nvic/pm_ipr.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.3.7, Table 47 "NVIC_IPRx bit assignment", s. 215</sub>

- ① Her IRQ'nun 8 bitlik bir öncelik alanı var, ama STM32F4'te sadece <b>üst 4 biti</b> gerçek: 16 seviye. Alt 4 bite yazılanlar kaybolur.

İki sonucu var:

- <b>Küçük sayı yüksek öncelik.</b> 0 en acil, 15 en sıradan.
- <b>Öncelik değeri 4 bit sola kaydırılarak yazılır.</b> Öncelik 5 → `0x50`. `IP[n] = 5` yazmak önceliği 0 yapar (alt 4 bit atılır): klasik bir hata.

Çekirdek istisnalarının (SysTick, PendSV, SVCall, fault'lar) öncelikleri NVIC'te değil SCB'nin `SHPR` register'larındadır; aynı kural geçerli. Sürücümüz ikisini de aynı fonksiyonla ayarlayacak.

---

## 16.5 Öncelik: Kim Kimi Keser?

Kural basit: <b>Bir kesme, sadece kendinden daha öncelikli (sayısı küçük) bir kesme tarafından kesilebilir.</b> Eşit öncelikli kesmeler birbirini kesemez; sırayla çalışırlar. Aynı anda pending olan iki kesmeden önce önceliği yüksek olan, öncelikler eşitse IRQ numarası küçük olan çalışır.

### Öncelik gruplama

Cortex-M, 4 öncelik bitini ikiye bölmeye izin verir: <b>grup önceliği</b> (preemption: kim kimi kesebilir) ve <b>alt öncelik</b> (subpriority: sadece aynı anda bekleyenlerin sırası). Bölme noktası `SCB_AIRCR`'nin PRIGROUP alanındadır:

![PM0214 Table 51: PRIGROUP 0b0xx satırı işaretli; grup önceliği bit 7:4, alt öncelik yok, 16 grup önceliği; altında 0b100 ... 0b111 satırları 8/2, 4/4, 2/8, 0/16 bölmeleri](../images/nvic/pm_prigroup.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.4.5, Table 51 "Priority grouping", s. 229</sub>

- ① Reset değeri PRIGROUP = 0: Dört bitin hepsi grup önceliği, alt öncelik yok. 16 seviye; her seviye bir alttakini kesebilir.

Kitapta bu varsayılanı kullanıyoruz. Alt öncelik kafa karıştırır ve kazancı azdır; FreeRTOS da bütün bitlerin grup önceliği olmasını ister (Bölüm 32). Bir öncelik değeri artık tek bir sayıdır: 0–15.

### Öncelikleri nasıl seçersin?

| Kesme türü | Öncelik | Neden? |
|---|---|---|
| Güvenlik: aşırı akım, acil durdurma | 0–2 | Her şeyi kesebilmeli |
| Kaçırılırsa veri kaybolan: UART alma, hızlı ADC | 3–6 | Tampon taşmadan hizmet edilmeli |
| Zaman tabanı: SysTick, zamanlayıcılar | 7–10 | Düzenli ama birkaç µs gecikmeye dayanır |
| Yavaş, kullanıcıya dönük: buton, LED | 11–15 | Milisaniyeler önemsiz |

Ölçüt "önemli olan" değil, <b>ne kadar beklemeye dayanabildiğidir</b>. Önemli ama yavaş bir iş (ör. dosyaya yazmak) ana döngüde yapılır.

---

## 16.6 Tail-Chaining ve Kesme Gecikmesi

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

## 16.7 NVIC Sürücüsü

[15.4](15_gpio.md#154-genel-kapsamlı-sürücü-tasarımı)'teki kurallarla bir NVIC sürücüsü yazalım. [`code/drivers/nvic.h`](../code/drivers/nvic.h):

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

## 16.8 Kritik Bölge

Ana kod ile ISR aynı değişkeni kullanıyorsa ([6.3](06_keywords.md#63-volatile-ne-zaman-kullanılır-neyi-çözmez)), ana kodun yaptığı oku-değiştir-yaz arasına ISR girip değişkeni değiştirebilir; bir güncelleme kaybolur. Çözüm, o kısa parçayı <b>kritik bölge</b> yapmaktır: araya kesme girmemesini sağlamak.

### Üç maske register'ı

| Register | 1 yapılınca | Kullanım |
|---|---|---|
| PRIMASK | NMI ve HardFault dışında bütün kesmeler bekletilir | Genel kritik bölge (`cpsid i` / `cpsie i`) |
| BASEPRI | Önceliği bu değer ve daha düşük olanlar bekletilir; daha acil olanlar çalışır | Seçici kritik bölge, RTOS'lar |
| FAULTMASK | HardFault dahil hepsi (NMI hariç) | Nadiren; fault işleyicilerinde |

Kesmeler kapalıyken gelen istekler <b>kaybolmaz</b>: pending kalır, maske kalkınca çalışır. Kaybolan şey zamandır: kritik bölge ne kadar uzunsa kesme o kadar gecikir.

### İç içe çağrılabilen kritik bölge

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

### Seçici kritik bölge: BASEPRI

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

## 16.9 ISR Yazma Kuralları

| Kural | Neden? |
|---|---|
| <b>Kısa tut.</b> Olayı kaydet (bayrak, sayaç, tampona bayt), işi ana döngüye bırak | ISR çalışırken düşük öncelikli her şey bekliyor |
| <b>Bayrağı temizle</b> | Yoksa ISR'dan çıkar çıkmaz yeniden girilir ([16.3](#163-bir-kesmenin-yaşam-döngüsü)) |
| <b>Paylaşılan değişken `volatile`</b> | Ana kod değeri register'da tutup değişikliği görmez ([Bölüm 6](06_keywords.md)) |
| <b>Paylaşılan veriye ana koddan kritik bölgeyle eriş</b> | Oku-değiştir-yaz ve 32 bitten geniş veriler bölünebilir |
| <b>Bekleme, `printf`, `malloc` yok</b> | Uzun sürer, yeniden girilemez (reentrant değil) ve ana kodun yarıda bıraktığı yapıyı bozabilir |
| <b>Adı vektör tablosundakiyle aynı</b> | Yanlış yazılan ad hata vermez; kesme `Default_Handler`'a düşer ([13.3](13_linker_startup.md#133-tam-vektör-tablosu-ve-systeminit)) |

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

## 16.10 Özet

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

## 16.11 Karşılaşılabilecek Problemler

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

## 16.12 Mini Proje

### Gereksinim

İki kesmenin öncelikleri değiştiğinde iç içe geçmenin nasıl değiştiğini kartta göster:

- Deney 1: A'nın önceliği 10, B'ninki 5 (daha yüksek). A çalışırken B'yi tetikler; B hemen araya girmeli.
- Deney 2: Öncelikler ters. B, A bitene kadar beklemeli; sonra tail-chaining ile çalışmalı.

Olayların sırası kaydedilsin. İki deney de beklendiği gibiyse yeşil, değilse kırmızı LED yansın.

### Tasarım

Çevre birimi gerekmez: Kullanılmayan iki kesme hattını (EXTI1 ve EXTI2) NVIC'te yazılımla pending yapacağız. Her ISR girişte ve çıkışta bir harf kaydeder:

```text
A = EXTI1 girdi   a = EXTI1 çıktı   B = EXTI2 girdi   b = EXTI2 çıktı
* = EXTI2 çalışırken EXTI1 de active (IABR)

Deney 1 (B daha öncelikli):  A B * b a      B, A'nın ortasında
Deney 2 (A daha öncelikli):  A a B b        B, A bittikten sonra
```

### Kod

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

### Test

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

## 16.13 Teorik Değerlendirme Soruları

1. Polling ile kesme arasındaki farkı tepki süresi ve işlemci kullanımı açısından karşılaştır.
2. USART2'nin istisna numarası 54'tür. IRQ numarası kaçtır? NVIC'te hangi ISER register'ının hangi biti onu açar?
3. Bir kesmenin pending ve active durumları ne demektir? İki kesme aynı anda active olabilir mi?
4. `NVIC->IP[28] = 6;` satırı TIM2'nin önceliğini kaç yapar? Doğrusu nedir?
5. Öncelikleri 4 ve 4 olan iki kesme aynı anda gelirse ne olur? Biri çalışırken diğeri gelirse?
6. Kritik bölgede `__disable_irq(); ... __enable_irq();` yerine PRIMASK'ı saklayıp geri yüklemek neden daha güvenlidir?

### Cevap Anahtarı

1. Polling'de tepki süresi döngünün uzunluğuna bağlıdır ve olay yokken de işlemci sorgulamaya zaman harcar. Kesmede tepki kısa ve sabittir (12 çevrim + varsa daha öncelikli iş), olay yokken işlemci başka iş yapar veya uyur.
2. 54 − 16 = 38. `ISER[38 / 32]` = `ISER[1]`, bit `38 % 32` = 6.
3. Pending: istek geldi, hizmet bekliyor. Active: işleyici çalışıyor (veya daha öncelikli biri tarafından kesildi ve dönmeyi bekliyor). Evet: Bir ISR daha öncelikli bir ISR tarafından kesilince ikisi de active'dir.
4. Öncelik 0 olur. Sadece bit 7:4 uygulanır; 6 = `0b0000_0110` alt 4 bitte kalır ve kaybolur. Doğrusu `NVIC->IP[28] = 6u << 4;` (`0x60`).
5. Aynı anda gelirlerse IRQ numarası küçük olan önce çalışır, diğeri pending bekler ve tail-chaining ile çalışır. Biri çalışırken diğeri gelirse eşit öncelik kesemez: İkincisi ilki bitene kadar bekler.
6. Kritik bölge, kesmelerin zaten kapalı olduğu bir yerden (başka bir kritik bölgenin içinden) çağrılabilir. `__enable_irq()` o durumda dıştaki bölgenin korumasını erken kaldırır. Eski PRIMASK'ı geri yüklemek iç çağrıda kesmeleri kapalı bırakır; onları dıştaki bölge açar.

---

## 16.14 Uygulamalı Lab ve Kodlama Soruları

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

## 16.15 Mülakat Soruları ve Cevapları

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

## 16.16 Kaynakça

- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 2.3 (istisna modeli: durumlar, tipler, giriş ve dönüş), 4.3 (NVIC), 4.4.5 (AIRCR, öncelik gruplama).
- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 12.1 (NVIC, vektör tablosu Table 62).
- Arm, <i>ARMv7-M Architecture Reference Manual</i>. Bölüm B1.5 (istisna modeli), A3.5 (bellek erişimlerinin bölünmezliği).
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı. Kesme gecikmesi, tail-chaining, late arrival.
- Arm, CMSIS-Core belgeleri: [NVIC fonksiyonları](https://arm-software.github.io/CMSIS_5/Core/html/group__NVIC__gr.html).
- Glenn Reeves, Mars Pathfinder'daki öncelik tersine dönmesinin [orijinal açıklaması](https://www.cs.cornell.edu/courses/cs614/1999sp/papers/pathfinder.html).

---

[← Bölüm 15: GPIO Sürücüsü ve Sürücü Tasarımı](15_gpio.md) · [İçindekiler](README.md) · [Bölüm 17: EXTI: Harici Kesmeler →](17_exti.md)
