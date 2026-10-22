<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 14 — RCC: Saat Ağacı ve Çevre Birimi Saatleri

> <b>Bu bölümde:</b>
> - Saat ağacını RM0090'den okuyup bir saat sinyalinin kaynaktan çevre birimine kadar izlediği yolu göreceksin.
> - HSI, HSE ve PLL'i tanıyacak, 8 MHz'lik kristalden 168 MHz'i PLL hesabıyla elde edeceksin.
> - Bus bölücülerini ve Flash bekleme durumlarını hızla birlikte ayarlamayı öğreneceksin.
> - İlk gerçek sürücünü yazacaksın: `rcc.c`, kartı 168 MHz'e çıkarır ve o anki saatleri hesaplar.
> - Çevre birimi saatini açmanın inceliklerini (errata) ve saati MCO pininden ölçmeyi göreceksin.
>
> <b>Ön koşul:</b> [Bölüm 8](08_structs.md) — register struct'ları, [Bölüm 12](12_build_process.md) — AHB/APB bus'ları, [Bölüm 13](13_linker_startup.md) — `SystemInit`.

---

Kart açıldığında işlemci iç RC osilatörüyle, 16 MHz'de çalışır. STM32F407 168 MHz'e kadar çıkabilir. Bu bölümde bu farkı kapatacağız. Saat ayarı Kısım IV'ün temelidir: UART'ın baud rate'i, zamanlayıcının süresi, SysTick'in milisaniyesi hep buradaki frekanslardan hesaplanır.

Bu bölümden itibaren kart projeleri iki ortak klasör kullanır:

| Klasör | İçinde |
|---|---|
| [`code/platform/`](../code/platform/) | [Bölüm 13](13_linker_startup.md)'teki `startup.c`, `linker.ld`, `syscalls.c` |
| [`code/drivers/`](../code/drivers/) | `stm32f407xx.h` ve sürücüler |

Bu bölümün saat sürücüsü [`code/14_rcc/rcc_v1/`](../code/14_rcc/rcc_v1/)'de: `rcc.h`, `rcc.c`, `rcc_calc.c`. [Bölüm 15](15_gpio.md)'te onu yapılandırma struct'ıyla genelleştirip `code/drivers/`'a taşıyacağız.

## 14.1 Saat Ağacı

İşlemci ve çevre birimlerinin her biri bir saat sinyaliyle çalışır: Her saat darbesinde bir adım ilerler. Saat ne kadar hızlıysa iş o kadar çabuk biter, ama güç tüketimi de o kadar artar. Bu yüzden STM32'de tek bir saat yoktur; birkaç kaynak, bölücüler ve anahtarlardan oluşan bir <b>saat ağacı</b> (clock tree) vardır. Hepsini <b>RCC</b> (reset and clock control) birimi yönetir.

![RM0090 Figure 21 saat ağacının üst kısmı: 16 MHz HSI RC, 4-26 MHz HSE OSC, /M ve PLL bloğu, SW anahtarı ve SYSCLK 168 MHz max, AHB PRESC ve APB PRESC bölücüleri, if APBx presc = 1 x1 else x2 kutusu, MCO1 ve MCO2 çıkışları](../images/rcc/rm_clock_tree.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.2, Figure 21 "Clock tree", s. 217</sub>

Şekli soldan sağa oku:

- ① <b>HSI</b>: çipin içindeki 16 MHz'lik RC osilatör. Reset'ten sonra sistem saati budur.
- ② <b>HSE</b>: dışarıdaki kristalle çalışan osilatör (4–26 MHz).
- ③ <b>PLL</b>: girişini önce `/M` ile böler, `xN` ile çarpar, `/P` ile sistem saatini, `/Q` ile USB'nin 48 MHz'ini üretir.
- ④ <b>SW</b> anahtarı: HSI, HSE ve PLL'den birini <b>SYSCLK</b> (sistem saati) olarak seçer. En çok 168 MHz.
- ⑤ <b>Bölücüler</b>: AHB bölücüsü SYSCLK'tan <b>HCLK</b>'ı (çekirdek, bellek, DMA, GPIO) üretir. İki APB bölücüsü HCLK'tan <b>PCLK1</b> ve <b>PCLK2</b>'yi üretir ([12.6](12_build_process.md#126-bus-matrisi-kim-neye-erişir)'daki APB1 ve APB2 bus'ları).
- ⑥ Zamanlayıcı saati kuralı: APB bölücüsü 1 değilse zamanlayıcılar APB saatinin <b>iki katıyla</b> çalışır ([14.4](#144-bus-bölücüleri)).
- ⑦ <b>MCO1</b>, <b>MCO2</b>: seçilen bir saati dışarıdaki bir pine verir; ölçmek için ([14.8](#148-saati-ölçmek-mco)).

Bölümün geri kalanı bu şeklin üzerinde soldan sağa ilerliyor: kaynak → PLL → anahtar → bölücüler → çevre birimi.

---

## 14.2 Saat Kaynakları

| Kaynak | Frekans | Nerede? | Kullanım |
|---|---|---|---|
| <b>HSI</b> | 16 MHz | Çipin içinde, RC | Reset sonrası sistem saati. Kristal gerekmez, ama sıcaklıkla %1 kayabilir |
| <b>HSE</b> | 4–26 MHz (kartta 8 MHz) | Dışarıda, kristal | Hassas saat: UART, USB ve PLL girişi için |
| <b>LSI</b> | ~32 kHz | Çipin içinde, RC | Bağımsız watchdog (Bölüm 29) |
| <b>LSE</b> | 32,768 kHz | Dışarıda, saat kristali | RTC (kartta takılı değil) |

Kartta HSE için 8 MHz'lik X2 kristali var (UM1472 7.11). UART ve özellikle USB, HSI'ın %1'lik kaymasına dayanamaz; hassas saat gereken her yerde HSE kullanılır. Ama 8 MHz, 168 MHz'den çok uzak; aradaki işi PLL yapar.

---

## 14.3 PLL Hesabı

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

### Hesapla: 8 MHz'den 168 MHz'e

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

## 14.4 Bus Bölücüleri

SYSCLK 168 MHz olunca her bus aynı hızda çalışamaz. Sınırlar RM0090'de, `RCC_CFGR`'nin alan açıklamalarında yazıyor:

![RM0090 7.3.3 RCC_CFGR register şekli: bit 31:30 MCO2, 29:27 MCO2PRE, bit 15:13 PPRE2, 12:10 PPRE1, 7:4 HPRE, 3:2 SWS, 1:0 SW](../images/rcc/rm_cfgr.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.3 "RCC clock configuration register (RCC_CFGR)", s. 229</sub>

| | Alan | Sınır | Seçim | Sonuç |
|---|---|---|---|---|
| ③ | HPRE (AHB) | 168 MHz | `0000`: /1 | HCLK = 168 MHz |
| ② | PPRE1 (APB1) | 42 MHz | `101`: /4 | PCLK1 = 42 MHz |
| ① | PPRE2 (APB2) | 84 MHz | `100`: /2 | PCLK2 = 84 MHz |

- ④ <b>SW</b> (bit 1:0): saat kaynağını seçer; `00` HSI, `01` HSE, `10` PLL. <b>SWS</b> (bit 3:2) aynı kodlarla <b>şu an</b> hangi kaynağın kullanıldığını söyler. SW'ye yazmak isteğindir; geçiş SWS değişince tamamlanmıştır.
- ⑤ <b>MCO2</b> ve bölücüsü: [14.8](#148-saati-ölçmek-mco).

Bölücü alanlarının kodlaması da "değer = bölen" değil: PPRE'de `0xx` bölme yok, `100` /2, `101` /4, `110` /8, `111` /16.

<b>Zamanlayıcıların ×2 kuralı.</b> Saat ağacındaki ⑥: APB bölücüsü 1'den büyükse o bus'taki zamanlayıcıların saati APB saatinin iki katıdır. Bizim ayarda:

| Bus | PCLK | Zamanlayıcı saati |
|---|---|---|
| APB1 (TIM2–7, 12–14) | 42 MHz | <b>84 MHz</b> |
| APB2 (TIM1, 8–11) | 84 MHz | <b>168 MHz</b> |

Bölüm 19'da zamanlayıcı hesabı yaparken PCLK1'i değil 84 MHz'i kullanacağız. Bu kural unutulursa bütün süreler iki kat yanlış çıkar.

---

## 14.5 Flash Bekleme Durumları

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

Bu üç bit (ART hızlandırıcısı, [12.6](12_build_process.md#126-bus-matrisi-kim-neye-erişir)) bekleme durumlarının çoğunu gizler; düz kodda çekirdek neredeyse beklemeden çalışır.

> [!WARNING]
> Sıra önemli: <b>Önce</b> bekleme durumunu artır, <b>sonra</b> hızlan. Tersini yaparsan çekirdek bir an için Flash'ın yetişemediği hızda okur; okunan komutlar bozuk olur ve program HardFault'a düşer. Yavaşlarken sıra tersine döner: önce yavaşla, sonra bekleme durumunu azalt.

Gerilim ölçeği (PWR'ın `VOS` biti) 168 MHz için "Scale 1" olmalı; STM32F407'de reset değeri zaten budur (RM0090 5.4.1), dokunmuyoruz.

---

## 14.6 Adım Adım 168 MHz

Son parça `RCC_CR`: kaynakları açan ve hazır olduklarını söyleyen register.

![RM0090 7.3.1 RCC_CR register şekli: bit 25 PLLRDY, 24 PLLON, bit 19 CSSON, bit 17 HSERDY, 16 HSEON](../images/rcc/rm_cr.png)

<sub>Kaynak: RM0090 Rev 22, Bölüm 7.3.1 "RCC clock control register (RCC_CR)", s. 225</sub>

- ① <b>HSEON</b> (bit 16): HSE'yi açar. <b>HSERDY</b> (bit 17, salt okunur): kristal oturdu, frekans kararlı.
- ② <b>PLLON</b> (bit 24): PLL'i açar. <b>PLLRDY</b> (bit 25): PLL kilitlendi, çıkışı kullanılabilir.
- ③ <b>CSSON</b> (bit 19): saat güvenlik sistemi ([14.9](#149-clock-security-system)).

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

### Kod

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

### Doğrula: derleyici ne yazdı?

Bit kaydırmalarının sonucu derleme anında hesaplanır; makine kodunda sadece sabitler kalır. Elle hesapladığımız değerlerle karşılaştıralım:

![make: rcc_demo.elf text 992 byte; objdump: .word 0x07402a04 RCC_PLLCFGR, movw r2 #1797 FLASH_ACR LATENCY=5 PRFTEN ICEN DCEN, orr.w #0x9400 RCC_CFGR PPRE1 ve PPRE2](../images/rcc/03_mini.png)

```bash
cd ~/Embedded_System/code/14_rcc/mini
make
arm-none-eabi-objdump -d rcc_demo.elf | grep -E '0x7402a04|#1797|0x9400'
```

- `0x0740 2A04`: [14.3](#143-pll-hesabı)'teki toplam.
- `1797` = `0x705` = `0b111_0000_0101`: bit 10, 9, 8 (DCEN, ICEN, PRFTEN) ve `LATENCY = 5`.
- `0x9400`: PPRE2 = `100` (bit 15:13) ve PPRE1 = `101` (bit 12:10).

### Nereden çağrılır?

Saat ayarı her şeyden önce yapılmalı: SysTick, UART ve zamanlayıcıların ayarı saat frekansına bağlıdır. [13.3](13_linker_startup.md#133-tam-vektör-tablosu-ve-systeminit)'te bunun yerini hazırlamıştık: `SystemInit`. Uygulama kendi sürümünü yazar:

```c
void SystemInit(void)
{
    SCB_CPACR |= (0xFu << 20);          /* CP10, CP11 = 11: FPU tam erişim */
    __asm__ volatile("dsb\n\tisb");
    (void)rcc_init_168mhz();            /* main'den önce 168 MHz */
}
```

Bu bölümün mini projesi saat değişimini gözle görmek için `rcc_init_168mhz()`'i `main`'in ortasında çağırıyor.

### Şu anki saat kaç?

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

## 14.7 Çevre Birimi Saatini Açmak

Reset'ten sonra çevre birimlerinin çoğunun saati <b>kapalıdır</b>: Kullanılmayan birim güç harcamasın. Kitabın ilk satırından beri her programda `RCC_AHB1ENR`'de `GPIODEN`'i kurmamızın sebebi bu. Kural:

| Çevre birimi hangi bus'ta? | Saati açan register | Resetleyen register |
|---|---|---|
| AHB1 (GPIO, DMA) | `RCC_AHB1ENR` | `RCC_AHB1RSTR` |
| APB1 (USART2, I2C, TIM2–7) | `RCC_APB1ENR` | `RCC_APB1RSTR` |
| APB2 (USART1, SPI1, TIM1, ADC) | `RCC_APB2ENR` | `RCC_APB2RSTR` |

Hangi birimin hangi bus'ta olduğu RM0090 Table 1'de yazar ([12.6](12_build_process.md#126-bus-matrisi-kim-neye-erişir)).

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

`(void)` okunan değeri kullanmadığımızı söyler; `volatile` olduğu için derleyici okumayı silmez ([Bölüm 6](06_keywords.md)). 16 MHz'de bu sorunla pek karşılaşılmaz; 168 MHz'de ve APB bölücüsü büyükken karşılaşılır.

---

## 14.8 Saati Ölçmek: MCO

Saatin gerçekten 168 MHz olduğunu nasıl bilirsin? En doğrudan yol, saati bir pinden dışarı verip ölçmektir. Saat ağacındaki ⑦: iki <b>MCO</b> (microcontroller clock output) pini var (RM0090 7.2.10):

| Pin | Seçilebilen kaynaklar | Bölücü |
|---|---|---|
| MCO1 (PA8) | HSI, LSE, HSE, PLL | 1–5 |
| MCO2 (PC9) | SYSCLK, PLLI2S, HSE, PLL | 1–5 |

Pin en çok 100 MHz verebilir; 168 MHz'i doğrudan veremeyiz. `SYSCLK / 4 = 42 MHz` seçersek osiloskopta 42 MHz görmeliyiz. Ayar `RCC_CFGR`'nin ⑤ numaralı alanlarında; pinin de "alternate function" moduna alınması gerekir (ayrıntılar [Bölüm 15](15_gpio.md)):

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

Osiloskobun yoksa ikinci yol: zaman ölçmek. Mini projede LED'in yanıp sönme hızıyla bunu kabaca yapacağız; [Bölüm 18](18_systick.md)'de SysTick ile kesin olarak yapacağız.

---

## 14.9 Clock Security System

HSE'nin kristali çalışırken bozulursa (titreşim, lehim kopması) sistem saati durur ve program donar. <b>CSS</b> (clock security system) bunu izler (RM0090 7.2.7):

- `RCC_CR`'de `CSSON = 1` ile açılır.
- HSE durursa donanım sistem saatini <b>kendiliğinden HSI'a</b> geçirir, HSE'yi ve PLL'i kapatır.
- Bir <b>NMI</b> üretir (kapatılamayan kesme, [Bölüm 16](16_nvic.md)). NMI işleyicisi `RCC_CIR`'deki `CSSC` bitine 1 yazıp bayrağı temizlemelidir; yoksa NMI sürekli tekrar gelir.

Program 16 MHz'de çalışmaya devam eder ama bütün hesaplar (baud rate, süreler) yanlış olur. NMI işleyicisinde güvenli bir duruma geçmek (motorları durdurmak, hatayı kaydetmek) uygulamanın işidir. Kartla deneme yaparken CSS'e ihtiyacın yok; ürünlerde açık olmalıdır.

---

## 14.10 Özet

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

## 14.11 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| Çevre birimi hiç tepki vermiyor | Saati açılmamış veya yanlış bus'ın ENR register'ında açılmış | RM0090 Table 1'de bus'a bak; `RCC_xxxENR` |
| Saati açtıktan hemen sonraki ilk yazma kayboluyor | Errata 2.2.13 | ENR'yi bir kez oku |
| Saat ayarından hemen sonra HardFault | Flash bekleme durumu hızlanmadan önce ayarlanmamış | Önce `FLASH_ACR`, sonra `SW` |
| Kart `rcc_init`'te donuyor | Bekleme döngüsü sınırsız, HSE başlamıyor | Zaman aşımı; kristali ve lehimleri kontrol et |
| PLL kilitlenmiyor | M/N/P/Q sınır dışında veya PLL açıkken yazıldı | [14.3](#143-pll-hesabı)'teki tablo; önce `PLLON = 0` |
| UART'ta anlamsız karakterler, süreler yanlış | Sürücü sabit 16 MHz varsayıyor | Frekansı `rcc_get_clocks()`'tan al |
| Zamanlayıcı süreleri tam iki kat | ×2 kuralı unutulmuş | APB bölücüsü > 1 ise zamanlayıcı saati 2 × PCLK |
| MCO pininde sinyal yok | Pin AF moduna alınmamış veya saati kapalı | `MODER = 10`, `AFR = AF0`, `GPIOCEN` |

---

## 14.12 Mini Proje

### Gereksinim

Saat değişimini gözle görmek: Yeşil LED aynı bekleme döngüsüyle önce 16 MHz'de 5 kez yanıp sönsün, sonra kart 168 MHz'e çıksın ve LED aynı döngüyle yanıp sönmeye devam etsin. Saat ayarı başarısız olursa kırmızı LED yansın. Hesaplanan frekanslar bir değişkende tutulsun; GDB ile bakılabilsin.

### Kod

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

### Test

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

## 14.13 Teorik Değerlendirme Soruları

1. Reset'ten sonra sistem saati nedir? Neden UART ve USB için HSE tercih edilir?
2. PLL'in VCO girişi neden 2 MHz seçilir? 8 MHz'lik HSE için PLLM kaç olur?
3. `RCC_PLLCFGR`'nin PLLP alanına `01` yazılırsa bölen kaçtır?
4. PCLK1 = 42 MHz iken TIM2'nin saati kaç MHz'dir? Neden?
5. HCLK = 168 MHz'de Flash için kaç bekleme durumu gerekir? Saat hızını artırırken bekleme durumu neden önce ayarlanır?
6. CSS etkinken HSE bozulursa ne olur?

### Cevap Anahtarı

1. HSI, 16 MHz. HSI bir RC osilatörüdür ve sıcaklıkla yaklaşık %1 kayar; UART'ın ve özellikle USB'nin hassas frekans şartını sağlamaz. HSE kristallidir ve çok daha kararlıdır.
2. RM0090 VCO girişini 1–2 MHz aralığında istiyor ve titreşimi azaltmak için 2 MHz'i öneriyor. 8 / M = 2 → M = 4.
3. /4. Kodlama `00` /2, `01` /4, `10` /6, `11` /8.
4. 84 MHz. APB1 bölücüsü /4, yani 1'den büyük; bu durumda zamanlayıcı saati APB saatinin iki katıdır.
5. 5 WS (2,7–3,6 V). Önce hızlanılırsa, bekleme durumu artmadan çekirdek Flash'ı yetişemeyeceği hızda okur; okunan komutlar bozulur.
6. Donanım sistem saatini HSI'a geçirir, HSE'yi ve (HSE'den besleniyorsa) PLL'i kapatır ve NMI üretir. NMI işleyicisi `RCC_CIR`'de `CSSC`'yi yazıp bayrağı temizlemeli ve uygulamayı güvenli bir duruma almalıdır.

---

## 14.14 Uygulamalı Lab ve Kodlama Soruları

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

## 14.15 Mülakat Soruları ve Cevapları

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

## 14.16 Kaynakça

- STMicroelectronics, <i>RM0090</i>, Rev 22. Bölüm 3.5.1 ve 3.9.1 (Flash bekleme durumları, `FLASH_ACR`), 7.2 (saatler, saat ağacı, CSS, MCO), 7.3 (RCC register'ları).
- STMicroelectronics, <i>ES0182</i>, Rev 19. Bölüm 2.2.13 (çevre birimi saati açıldıktan sonra gecikme).
- STMicroelectronics, <i>UM1472</i>, Rev 9. Bölüm 7.11 (kartın saat kaynakları).
- STMicroelectronics, AN2867 <i>Guidelines for oscillator design on STM8AF/AL/S and STM32 MCUs/MPUs</i> (kristal seçimi ve yük kapasitörleri).
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı. Saat ve güç yönetimi konuları.

---

[← Bölüm 13: Linker Script ve Startup: İleri Konular](13_linker_startup.md) · [İçindekiler](README.md) · [Bölüm 15: GPIO Sürücüsü ve Sürücü Tasarımı →](15_gpio.md)
