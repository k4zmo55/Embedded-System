<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 18 — SysTick ile Zaman Tabanı

> <b>Bu bölümde:</b>
> - Cortex-M'nin SysTick zamanlayıcısını PM0214'den okuyup 1 ms'lik bir zaman tabanı kuracaksın.
> - RELOAD değerini hesaplayacak, 24 bitlik sınırı ve saat kaynağı seçimini göreceksin.
> - Bloklayan `delay_ms()`'in sorunlarını ve bloklamayan `systick_elapsed()` desenini öğreneceksin.
> - 32 bitlik milisaniye sayacının 49,7 günde bir taşmasının neden zaman aşımı hesabını bozmadığını kanıtlayacaksın.
> - Basit bir işbirlikçi görev zamanlayıcısı yazıp üç görevli bir süper döngü kuracaksın.
>
> <b>Ön koşul:</b> [Bölüm 14](14_rcc.md) — saat frekansları, [Bölüm 16](16_nvic.md) — kesmeler ve öncelik, [Bölüm 15](15_gpio.md) — debounce.

---

Şimdiye kadar zamanı boş döngülerle ölçtük: `delay_ms` için "döngü başına yaklaşık 6 çevrim" diye tahmin yürüttük. Bu yaklaşım derleyici ayarı, saat frekansı veya Flash bekleme durumu değişince bozulur ve beklerken işlemciyi tamamen meşgul eder. Bu bölümde gerçek bir zaman tabanı kuracağız: her milisaniye bir kesme üreten <b>SysTick</b>.

SysTick ile [6.10](06_keywords.md#610-mini-proje)'da `volatile` konusunu işlerken tanışmıştık. Şimdi onu bir sürücüye dönüştürüyoruz.

## 18.1 SysTick Zamanlayıcısı

SysTick, ST'nin değil Arm'ın birimidir: Her Cortex-M3/M4/M7'de aynı adreste ve aynı register'larla bulunur. RTOS'ların hepsi zaman tabanı olarak onu kullanır; bu yüzden taşınabilir koddan beklenen bir zamanlayıcıdır.

![PM0214 4.5: işlemcinin 24 bitlik SysTick zamanlayıcısı yeniden yükleme değerinden sıfıra sayar, sonra yeniden yükler; debug için durdurulunca sayaç azalmaz; Table 54: STK_CTRL 0xE000E010, STK_LOAD ve STK_VAL reset değeri Unknown, STK_CALIB](../images/systick/pm_systick.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.5 "SysTick timer (STK)", Table 54, s. 246</sub>

- ① <b>24 bitlik, aşağı sayan</b> bir sayaç: RELOAD değerinden 0'a iner, bir sonraki saat kenarında yeniden RELOAD'a döner. 0'a ulaştığı her seferinde bir kesme üretebilir.
- ② Debugger işlemciyi durdurunca SysTick de durur. Breakpoint'te beklerken zaman "akmaz"; programın ölçtüğü süreler gerçek süreden kısa çıkar.
- ③ `STK_LOAD` ve `STK_VAL`'in reset değeri <b>bilinmiyor</b>: İkisi de kullanmadan önce yazılmalıdır.

Dört register'ın ikisini, `CTRL` ve `LOAD`'u, [Bölüm 6](06_keywords.md)'da görmüştük:

![PM0214 STK_CTRL: bit 16 COUNTFLAG, bit 2 CLKSOURCE, bit 1 TICKINT, bit 0 ENABLE işaretli](../images/keywords/pm_stk_ctrl.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 4.5.1 "SysTick control and status register (STK_CTRL)", s. 247</sub>

| Bit | Ad | Anlamı |
|---|---|---|
| 0 | `ENABLE` | Sayacı başlat |
| 1 | `TICKINT` | 0'a ulaşınca SysTick istisnası üret |
| 2 | `CLKSOURCE` | 1: işlemci saati (HCLK), 0: HCLK / 8 |
| 16 | `COUNTFLAG` | Son okumadan bu yana 0'a ulaştı mı? (okuyunca temizlenir) |

<b>Saat kaynağı.</b> `CLKSOURCE = 0` "dış referans saat" demektir; STM32F4'te bu HCLK / 8'dir. [14.1](14_rcc.md#141-saat-ağacı)'deki saat ağacında "/8 → to Cortex System timer" kutusu buydu. 168 MHz'de iki seçenek: 168 MHz veya 21 MHz.

SysTick'in kesmesi bir çevre birimi kesmesi değil, bir çekirdek istisnasıdır: `SysTick_IRQn = −1`, işleyicinin adı `SysTick_Handler`. Önceliği NVIC'te değil SCB'deki `SHPR3`'te tutulur; [16.7](16_nvic.md#167-nvic-sürücüsü)'deki `nvic_set_priority` bunu biliyor.

---

## 18.2 RELOAD Hesabı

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

## 18.3 SysTick Sürücüsü

[15.4](15_gpio.md#154-genel-kapsamlı-sürücü-tasarımı)'teki kurallarla. [`code/drivers/systick.h`](../code/drivers/systick.h):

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
- <b>Saat frekansı sabit değil.</b> `systick_init` HCLK'ı `rcc_get_clocks()`'tan okur ([14.6](14_rcc.md#146-adım-adım-168-mhz)). Saat ayarı başarısız olup 16 MHz'de kalınsa bile milisaniye yine milisaniyedir.
- <b>RELOAD hesabı ayrı bir saf fonksiyon</b> (`systick_reload_for`): Yukarıdaki tabloyu bilgisayarda üreten de buydu.
- <b>`on_tick`</b>: Her tick'te ISR'dan çağrılan isteğe bağlı fonksiyon. Kısa, düzenli işler için (ör. buton örnekleme); [Bölüm 17](17_exti.md)'deki callback ile aynı desen.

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

`s_ms` 32 bit: [Lab 16.2](16_nvic.md#1614-uygulamalı-lab-ve-kodlama-soruları)'deki 64 bitlik sayacın aksine tek bir `LDR` ile okunur, okuması bölünmez; `systick_ms()` kritik bölge gerektirmez. Sadece ISR yazar; ana kod sadece okur.

Derlenmiş işleyici on komuttan kısa:

![make: superloop.elf text 2704 data 88; objdump SysTick_Handler: iki adres yükleme, s_ms ve s_ms_per_tick okuma, add r2 r0 ile toplama, str ile yazma, cbz r1 ile on_tick NULL kontrolü, bx r1 ile on_tick'e atlama, bx lr](../images/systick/04_mini.png)

```bash
cd ~/Embedded_System/code/18_systick/mini
make
arm-none-eabi-objdump -d superloop.elf | grep -A9 '<SysTick_Handler>:'
```

`cbz r1, ...`: `on_tick` NULL ise doğrudan dön; değilse `bx r1` ile ona atla (tail call, [17.5](17_exti.md#175-exti-sürücüsü)'teki `dispatch` gibi). 168 MHz'de her milisaniye birkaç düzine çevrim: işlemci zamanının binde birinden az.

---

## 18.4 Bloklayan Bekleme: delay_ms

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

## 18.5 Bloklamayan Zamanlama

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

### Sayaç taşınca ne olur?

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

## 18.6 Basit Bir Görev Zamanlayıcısı

[18.5](#185-bloklamayan-zamanlama)'teki deseni birkaç görev için tekrar tekrar yazmak yerine genelleştirelim: Her görev bir fonksiyon ve bir periyot. Ana döngü bir <b>zamanlayıcı</b> (scheduler) çağırır; zamanı gelen görevler sırayla çalışır.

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

## 18.7 Özet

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

## 18.8 Karşılaşılabilecek Problemler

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

## 18.9 Mini Proje

### Gereksinim

Farklı periyotlarda çalışan üç görevli bir süper döngü:

| Görev | Periyot | İş |
|---|---|---|
| `led` | 250 ms | Yeşil LED'i tersle |
| `button` | 10 ms | Butonu oku, debounce et; her basışta mavi LED'i tersle |
| `status` | 1000 ms | Turuncu LED'i tersle, çalışma süresini say |

Görevler arasında işlemci uyusun. Hiçbir görev beklemesin.

### Kod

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

- <b>Buton artık her 10 ms'de bir okunuyor</b>, her milisaniye değil: [15.7](15_gpio.md#157-buton-ve-debounce)'deki debounce modülü aynı, sadece eşik 2 (2 × 10 ms = 20 ms). Örnekleme aralığı ile eşik birlikte süreyi belirler.
- <b>SysTick önceliği 15</b>: Zaman tabanı birkaç mikrosaniye beklemeye dayanır; acil kesmeleri geciktirmemeli ([16.5](16_nvic.md#165-öncelik-kim-kimi-keser)).
- <b>`__WFI()` döngünün sonunda</b>: `sched_run` işini bitirince işlemci bir sonraki kesmeye (en geç 1 ms sonra) kadar uyur. Görevler 1 ms'nin çok küçük bir kısmını kullandığı için işlemci zamanının büyük bölümünü uykuda geçirir.
- `size` çıktısındaki `data 88`: `g_tasks` ilk değerli bir dizi; `.data`'da (RAM'de yaşar, ilk değerleri Flash'ta, [Lab 13.1](13_linker_startup.md#1310-uygulamalı-lab-ve-kodlama-soruları)). `runs`, `next_ms` gibi alanları değiştiği için `const` olamaz.

[Bölüm 15](15_gpio.md) ve [Bölüm 17](17_exti.md)'nin mini projelerindeki kaba `delay_ms` döngüsü artık gereksiz: Aynı projeler `systick_delay_ms` veya görevlerle yazılabilir (Lab 18.4).

### Test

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

## 18.10 Teorik Değerlendirme Soruları

1. SysTick neden RTOS'ların ortak zaman tabanıdır?
2. 84 MHz HCLK ile 1 ms tick için RELOAD kaçtır? HCLK / 8 ile?
3. 168 MHz'de SysTick'in HCLK ile üretebileceği en uzun periyot nedir? 500 ms'lik bir tick nasıl elde edilir?
4. `LOAD` ve `CTRL`'yi yazıp `VAL`'i yazmamak ne gibi bir sonuç doğurur?
5. `systick_delay_ms(1)` en az ve en çok ne kadar bekler? Neden?
6. `(uint32_t)(now - start) >= timeout` neden sayaç taşmasında doğru çalışır?

### Cevap Anahtarı

1. Arm'ın çekirdek birimidir: Her Cortex-M3/M4/M7'de aynı adreste, aynı register'larla vardır. Bir RTOS onu kullanarak üreticiden bağımsız, taşınabilir bir zaman tabanı kurar.
2. HCLK: 84 000 − 1 = 83 999. HCLK / 8 = 10,5 MHz: 10 500 − 1 = 10 499.
3. 2²⁴ / 168 MHz ≈ 99,9 ms. 500 ms için HCLK / 8 (21 MHz): 10 500 000 çevrim, RELOAD 10 499 999 (sığar). Ya da 1 ms tick ve yazılımda sayma, ki normal yol budur.
4. `VAL`'in reset değeri belirsizdir. Sayaç o rastgele değerden saymaya başlar; ilk kesme 0 ile 2²⁴ çevrim arasında herhangi bir zamanda gelir. Ayrıca `COUNTFLAG` eski bir değerle kalabilir.
5. En az 1 ms, en çok yaklaşık 2 ms. Başlangıç zamanı iki tick arasında herhangi bir anda alınabilir; "en az 1 ms" sözünü tutmak için bir tick fazla beklenir.
6. İşaretsiz çıkarma 2³²'ye göre (modüler) yapılır: `now` taşıp küçük bir sayıya dönse bile `now − start` gerçekten geçen süreyi verir. Tek koşul sürenin 2³² ms'den (49,7 gün) kısa olmasıdır.

---

## 18.11 Uygulamalı Lab ve Kodlama Soruları

Dosyalar: [`code/18_systick/lab/`](../code/18_systick/lab/). Lab 18.1–18.3 bilgisayarda çalışır.

<b>Lab 18.1 — RELOAD tablosu.</b> `systick_reload_for()` ile şu durumların sonucunu yazdıran bir program yaz: 16 ve 168 MHz'de 1 kHz; 168 MHz'de HCLK ve HCLK / 8 ile 10 Hz ve 1 Hz; 1000'i bölmeyen bir frekans; 14,7456 MHz'lik bir kristal.

<b>Çözüm</b> ([`reload_test.c`](../code/18_systick/lab/reload_test.c), `make reload_test`): Çıktı [18.2](#182-reload-hesabı)'deki görüntüde.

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

<b>Çözüm</b> ([`timeout_test.c`](../code/18_systick/lab/timeout_test.c), `make timeout_test`): Çıktı [18.5](#185-bloklamayan-zamanlama)'teki görüntüde.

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

<b>Çözüm</b> ([`sched_test.c`](../code/18_systick/lab/sched_test.c), `make sched_test`): Çıktı [18.6](#186-basit-bir-görev-zamanlayıcısı)'daki görüntüde.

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

<b>Lab 18.4 — Eski projeyi güncelle.</b> [Bölüm 17](17_exti.md)'nin mini projesindeki kaba `delay_ms` döngüsünü `systick_delay_ms` ile değiştir. Ne değişir?

<b>Çözüm:</b> `s_loops_per_ms` hesabı ve `delay_ms` fonksiyonu silinir, `main`'de `systick_init` eklenir. `measure_press` içindeki `delay_ms(1u)` çağrıları `systick_delay_ms(1u)` olur; ama basılı kalma süresi artık bekleme sayısından değil zamandan ölçülmeli: başta `uint32_t t0 = systick_ms();`, sonda `return systick_ms() - t0;`. Sebep: `systick_delay_ms(1)` 1 ile 2 ms arasında bekler ([18.4](#184-bloklayan-bekleme-delay_ms)); bekleme sayısını toplamak süreyi 2 katına kadar şişirir. Sonuç: Süreler derleyici ayarından ve saat hızından bağımsız olarak doğru, uzun basış eşiği gerçekten 1 saniye, beklerken işlemci `WFI` ile uyuyor.

---

## 18.12 Mülakat Soruları ve Cevapları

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

## 18.13 Kaynakça

- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 4.5 (SysTick: register'lar, RELOAD hesabı, başlatma sırası).
- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 7.2 (SysTick'in HCLK / 8 saati).
- Jack G. Ganssle, <i>The Art of Designing Embedded Systems</i>, 2. baskı, Newnes. Zamanlama, süper döngü.
- Michael J. Pont, <i>Patterns for Time-Triggered Embedded Systems</i>, Addison-Wesley. İşbirlikçi zamanlayıcılar.
- Microsoft, "Computer Hangs After 49.7 Days" (KB216641), GetTickCount taşması.

---

[← Bölüm 17: EXTI: Harici Kesmeler](17_exti.md) · [İçindekiler](README.md)
