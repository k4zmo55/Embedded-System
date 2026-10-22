<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 17 — EXTI: Harici Kesmeler

> <b>Bu bölümde:</b>
> - Bir GPIO pinindeki kenarın nasıl kesmeye dönüştüğünü RM0090'deki EXTI blok şemasından okuyacaksın.
> - `SYSCFG_EXTICR` ile pin seçimini ve "her hatta tek port" kısıtını öğreneceksin.
> - `PR` bitinin neden 1 yazarak temizlendiğini ve temizlenmezse ne olduğunu göreceksin.
> - Kesme işleyicilerinin sahibi olan, uygulamaya geri çağırma (callback) fonksiyonuyla haber veren bir EXTI sürücüsü yazacaksın.
> - Butonu kesmeyle okuyup sıçramasını süzecek, kısa ve uzun basışı ayırt edeceksin.
>
> <b>Ön koşul:</b> [Bölüm 15](15_gpio.md) — GPIO sürücüsü ve debounce, [Bölüm 16](16_nvic.md) — NVIC ve kritik bölge.

---

[Bölüm 15](15_gpio.md)'te butonu her milisaniye okuduk. Bu bölümde işlemci butona hiç bakmayacak; uyuyacak ve butona basıldığında uyanacak. Bunu sağlayan birim <b>EXTI</b> (external interrupt/event controller): GPIO pinlerindeki kenarları algılayıp NVIC'e kesme olarak iletir.

## 17.1 EXTI Denetleyicisi

![RM0090 Figure 41 EXTI blok şeması: giriş hattından kenar algılayıcıya, yükselen ve düşen kenar seçim register'ları, yazılım kesme register'ı, kesme maskesi ve VE kapısı, bekleyen istek register'ı ve NVIC'e giden 23 hat; alt kolda olay maskesi ve darbe üreteci](../images/exti/rm_exti_block.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 12.2.2, Figure 41 "External interrupt/event controller block diagram", s. 382</sub>

Şekli sağdan sola, giriş hattından NVIC'e doğru oku. Her register 23 bitlik: her bit bir hat.

- ① <b>RTSR / FTSR</b> (rising/falling trigger selection): Kenar algılayıcı hangi kenarda tetiklensin: yükselen (0→1), düşen (1→0) veya ikisi.
- ② <b>SWIER</b> (software interrupt event): Kenar beklemeden, yazılımla aynı isteği üretir. Buton olmadan test için kullanacağız.
- ③ <b>IMR</b> (interrupt mask): 1 ise istek kesmeye dönüşür. Reset değeri 0: bütün hatlar kapalı.
- ④ <b>PR</b> (pending): İstek geldi; bit 1 olur ve ISR onu temizleyene kadar 1 kalır.
- ⑤ PR'den <b>NVIC</b>'e: Kesme buradan [Bölüm 16](16_nvic.md)'daki yoluna devam eder.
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

## 17.2 Pin Seçimi: SYSCFG_EXTICR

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
> RM0090'de SYSCFG için de iki bölüm var: 9.2 bizim yongamız (STM32F405/407), 9.3 STM32F42x/43x. Register'lar aynı adreste ama birkaç bit farklı ([3.4](03_reading_datasheets.md#34-reference-manualın-anatomisi)).

`SYSCFG`'nin saati APB2'de: `rcc_enable(RCC_SYSCFG)`. Unutulursa `EXTICR`'ye yazılanlar kaybolur ve hat sessizce PA portunda kalır; PA0 dışındaki bir butonla çalışırken bu "kesme hiç gelmiyor" olarak görünür.

---

## 17.3 Kenar, Maske ve Bekleyen Bit

| Register | Ofset | Bit = 1 ne demek? | Yazma biçimi |
|---|---|---|---|
| `IMR` | `0x00` | Hattın kesmesi açık | Oku-değiştir-yaz |
| `EMR` | `0x04` | Hattın olayı açık | Oku-değiştir-yaz |
| `RTSR` | `0x08` | Yükselen kenarda tetikle | Oku-değiştir-yaz |
| `FTSR` | `0x0C` | Düşen kenarda tetikle | Oku-değiştir-yaz |
| `SWIER` | `0x10` | Yazılımla istek üret | 1 yaz |
| `PR` | `0x14` | İstek geldi, bekliyor | <b>1 yazarak temizle</b> |

Taban adres `0x4001 3C00` (APB2).

### PR: 1 yazarak temizlemek

![RM0090 12.3.6 EXTI_PR: PR0..PR22 bitlerinin hepsi rc_w1; bit 1, seçilen kenar geldiğinde kurulur ve 1 yazılarak temizlenir](../images/exti/rm_exti_pr.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 12.3.6 "Pending register (EXTI_PR)", s. 388</sub>

- ① Bitlerin erişim tipi `rc_w1`: okunur, <b>1 yazılınca temizlenir</b>, 0 yazmanın etkisi yoktur.
- ② "This bit is cleared by programming it to '1'."

Bunun iki sonucu var:

```c
EXTI->PR = 1u << 0;         /* doğru: sadece PR0 temizlenir */
EXTI->PR |= 1u << 0;        /* YANLIŞ: bekleyen BÜTÜN bitler temizlenir */
```

`|=` önce PR'yi okur. O anda PR5 de 1 ise okunan değer `0x21` olur, yazılan da `0x21`: PR5'e 1 yazılmış olur ve henüz işlenmemiş hat 5 isteği silinir. `rc_w1` register'larda her zaman sadece temizlenecek bitin yazıldığı düz atama kullanılır ([3.5](03_reading_datasheets.md#35-register-açıklamasını-okumak)'teki erişim tipleri).

<b>PR temizlenmezse:</b> PR, NVIC'e giden isteği 1'de tutar. ISR'dan çıkılır çıkılmaz kesme yeniden pending olur ve ISR tekrar çalışır; ana döngü bir daha hiç çalışmaz ([16.3](16_nvic.md#163-bir-kesmenin-yaşam-döngüsü)).

---

## 17.4 Kesme Vektörleri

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

## 17.5 EXTI Sürücüsü

### Tasarım: işleyici sürücüde, iş uygulamada

Önceki sürücülerde uygulama kesme işleyicisini kendisi yazıyordu ([16.12](16_nvic.md#1612-mini-proje)). EXTI'de bu kötü bir fikir: Ortak vektörde hangi hattın geldiğini bulmak, PR'yi doğru temizlemek her projede aynı koddur ve her seferinde yanlış yazılabilir. Bunun yerine:

```text
donanım ──► EXTI9_5_IRQHandler ──► dispatch(5, 9)          sürücü (exti.c)
                                     │ PR'de hangi bit 1?
                                     │ PR'yi temizle
                                     ▼
                                   s_callback[7](7, ctx)  ──►  on_sensor(7, ctx)   uygulama
```

İşleyiciler sürücüde; uygulama `exti_init`'e bir <b>geri çağırma</b> (callback) fonksiyonu verir. Callback bir <b>fonksiyon işaretçisidir</b> ([Bölüm 7](07_pointers.md)): sürücü, uygulamanın fonksiyonunu adını bilmeden çağırır.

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

### exti_init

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

### İşleyiciler ve dispatch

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

### Maske ve kritik bölge

```c
void exti_mask(uint32_t line)
{
    uint32_t key = crit_enter();
    EXTI->IMR &= ~(1u << line);                             /* MRx = 0 */
    crit_exit(key);
}
```

`IMR`'ye oku-değiştir-yaz yapılıyor ve aynı register'ı başka bir hattın callback'i de (ISR içinden) değiştirebilir. [16.8](16_nvic.md#168-kritik-bölge)'deki kritik bölge burada gerçek bir işe yarıyor.

---

## 17.6 Kesmeyle Buton ve Debounce

Butonu kesmeye bağlamanın bir tuzağı var: Sıçrama ([15.7](15_gpio.md#157-buton-ve-debounce)) tek basışta 5–10 kenar üretir; her biri bir kesmedir. ISR'da debounce yapmak da mümkün değil: Debounce zaman ister (20 ms), ISR ise kısa olmalıdır.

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
| Periyodik zamanlayıcıyla polling ([Bölüm 18](18_systick.md)–19) | Çok sayıda buton, kesmeye gerek yok |
| Donanımda RC filtre + Schmitt trigger | Gürültülü ortam, yazılım yükü istenmiyor |

---

## 17.7 Özet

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

## 17.8 Karşılaşılabilecek Problemler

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

## 17.9 Mini Proje

### Gereksinim

Kesmeyle çalışan bir basış sayacı:

- İşlemci boşken uyusun (`WFI`); buton basılınca uyansın.
- Her kısa basış sayacı bir artırsın; 1 saniyeden uzun basış sıfırlasın.
- Sayacın alt 4 biti LED'lerde ikilik gösterilsin.
- Kaç kesme geldiği, kaçının gerçek basış, kaçının sıçrama olduğu sayılsın.

### Kod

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
- Butonun önceliği 12: kullanıcı arayüzü, milisaniyeler önemsiz ([16.5](16_nvic.md#165-öncelik-kim-kimi-keser)).
- Zaman tabanı hâlâ kaba bir bekleme döngüsü; [Bölüm 18](18_systick.md)'de SysTick ile değişecek.

### Test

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

## 17.10 Teorik Değerlendirme Soruları

1. EXTI'de kesme ile olay arasındaki fark nedir?
2. PA0 ve PB0'dan aynı anda kesme alınabilir mi? PA0 ve PB1?
3. PE7'yi hat olarak seçmek için hangi register'ın hangi bitlerine ne yazılır? Hangi kesme işleyicisi çalışır?
4. `EXTI->PR |= (1u << 3);` satırının sakıncası nedir?
5. Ortak vektörlü hatlarda (5–9) ISR neden PR'yi okumak zorundadır?
6. Buton kesmesinde debounce neden ISR içinde yapılmaz?

### Cevap Anahtarı

1. Kesme: IMR açık, PR biti kurulur, NVIC'e istek gider, ISR çalışır. Olay: EMR açık, PR kurulmaz, sadece bir darbe üretilir; ISR çalışmaz, `WFE` ile uyuyan çekirdeği uyandırır.
2. PA0 ve PB0: Hayır, ikisi de hat 0'dır ve `SYSCFG_EXTICR1`'deki tek bir alan ikisinden birini seçer. PA0 ve PB1: Evet, farklı hatlar.
3. Hat 7 → `SYSCFG_EXTICR2` (C'de `EXTICR[1]`), bit 15:12, değer `0100` (PE). İşleyici `EXTI9_5_IRQHandler`.
4. `|=` önce PR'yi okur; o anda başka hatların bitleri de 1 ise onlar da 1 olarak geri yazılır ve `rc_w1` olduğu için temizlenir. Henüz işlenmemiş kesmeler kaybolur. Doğrusu `EXTI->PR = 1u << 3;`.
5. Beş hat tek bir vektörü paylaşır; işleyicinin hangi hattın (veya hangilerinin) tetiklendiğini bilmesinin tek yolu PR bitleridir. Her tetiklenen hattın bitini ayrı ayrı temizleyip ilgili işi yapmalıdır.
6. Debounce sinyalin 10–20 ms kararlı kalmasını beklemeyi gerektirir. ISR'da beklemek o süre boyunca daha düşük öncelikli bütün kesmeleri ve ana kodu durdurur. ISR sadece olayı kaydeder; bekleme ana döngüde (veya zamanlayıcıyla) yapılır.

---

## 17.11 Uygulamalı Lab ve Kodlama Soruları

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

Çıktı [17.4](#174-kesme-vektörleri)'teki görüntüde. Yardımcılar `exti.h`'de `static inline`: Hem sürücü hem test aynı kodu kullanıyor.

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

## 17.12 Mülakat Soruları ve Cevapları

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

## 17.13 Kaynakça

- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 12.2 (EXTI: blok şeması, işlevsel tanım, hat eşlemesi), 12.3 (EXTI register'ları), 9.2 (SYSCFG, STM32F405/407), Table 62 (vektör tablosu).
- STMicroelectronics, <i>UM1472</i>, Rev 9. Bölüm 7.6 (kullanıcı butonu B1, PA0).
- Jack G. Ganssle, ["A Guide to Debouncing"](https://www.ganssle.com/debouncing.htm).
- Elecia White, <i>Making Embedded Systems</i>, 2. baskı, O'Reilly. Kesmeler ve callback'ler.

---

[← Bölüm 16: İstisnalar, Kesmeler ve NVIC](16_nvic.md) · [İçindekiler](README.md) · [Bölüm 18: SysTick ile Zaman Tabanı →](18_systick.md)
