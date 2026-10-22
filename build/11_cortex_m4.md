<!-- Bu dosya otomatik üretildi. Düzenlemek için chapters/ altındaki kaynağı değiştir. -->
# Bölüm 11 — ARM Cortex-M4 Mimarisi

> <b>Bu bölümde:</b>
> - Cortex-M4 çekirdeğinin parçalarını PM0214'deki blok şemasından okuyacaksın.
> - İşlemcinin 16 register'ını (R0–R15) ve en çok kullanılan özel register'ları (xPSR, PRIMASK, CONTROL) öğreneceksin.
> - İki stack işaretçisini (MSP, PSP) ve Thread/Handler modlarını tanıyacaksın.
> - Bir kesme geldiğinde donanımın stack'e ne yazdığını ve LR'deki EXC_RETURN değerinin ne anlama geldiğini çözeceksin.
> - Thumb-2 komutlarını okumayı ve fonksiyonların argümanlarını hangi register'larda aldığını (AAPCS) öğreneceksin.
> - FPU'yu açmayı öğrenecek, mini projede C'den çağrılan bir assembly fonksiyonu yazacaksın.
>
> <b>Ön koşul:</b> [Bölüm 2](02_build_system.md) — vektör tablosu ve reset, [Bölüm 9](09_memory.md) — stack.

---

## 11.1 Cortex-M4'ün Blok Şeması

STM32F407 iki katmandan oluşur: Arm'ın tasarladığı <b>Cortex-M4 işlemcisi</b> ve ST'nin onun etrafına koyduğu çevre birimleri (GPIO, UART, zamanlayıcılar...). İşlemcinin kendisini PM0214, çevre birimlerini RM0090 anlatır. İşlemcinin içi:

![PM0214 Figure 1: STM32 Cortex-M4 gerçeklemesi; NVIC, FPU ve işlemci çekirdeği, bellek koruma birimi ve bus matrisi işaretli](../images/cortex/pm_block.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 1.3, Figure 1 "STM32 Cortex-M4 implementation", s. 13</sub>

- ① <b>NVIC</b>: Kesmeleri önceliklendirip işlemciye iletir. Çekirdeğin bir parçası olduğu için kesme gecikmesi kısadır (12 çevrim). [Bölüm 16](16_nvic.md)'da.
- ② <b>İşlemci çekirdeği ve FPU</b>: Komutları çalıştıran kısım; FPU `float` işlemlerini donanımda yapar ([11.9](#119-fpuyu-açmak)).
- ③ <b>MPU</b>: Belleği bölgelere ayırıp erişim hakkı verir (Bölüm 29).
- ④ <b>Bus matrisi</b>: İşlemci Flash'tan komut çekerken aynı anda RAM'den veri okuyabilir ([Bölüm 12](12_build_process.md)).

Debug birimleri, [Bölüm 1](01_introduction.md)'de kullandığın SWD bağlantısının arkasındaki donanımdır; GDB'nin breakpoint'leri bunları kullanır.

---

## 11.2 Çekirdek Register'ları

İşlemcinin hesap yaparken kullandığı 16 adet 32 bitlik register vardır. Her C satırı sonunda bunlarla yapılan işlemlere dönüşür:

![PM0214 Table 2 ve Figure 2: Thread ve Handler modları; R0-R12 genel amaçlı register'lar, SP (R13) ve onun iki kopyası PSP ve MSP, LR (R14), PC (R15) ve özel register'lar](../images/cortex/pm_core_regs_full.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.1.2–2.1.3, Table 2 ve Figure 2 "Processor core registers", s. 18</sub>

| Register | Görevi |
|---|---|
| <b>R0–R12</b> | Genel amaçlı: hesaplar, adresler, argümanlar |
| <b>SP (R13)</b> | Stack işaretçisi. Fiziksel olarak iki tanedir: MSP ve PSP ([11.4](#114-msp-ve-psp)) |
| <b>LR (R14)</b> | Link register: Bir fonksiyon `BL` ile çağrılınca dönüş adresi buraya yazılır; fonksiyon `BX LR` ile döner |
| <b>PC (R15)</b> | Program sayacı: çalışan komutun adresi |
| Özel register'lar | xPSR, PRIMASK, FAULTMASK, BASEPRI, CONTROL ([11.3](#113-özel-registerlar)) |

Reset anında SP ve PC'nin nereden yüklendiğini [2.7](02_build_system.md#27-startupc-resetten-maine)'de gördük: SP vektör tablosunun ilk kelimesinden, PC ikinci kelimesinden (Reset_Handler). LR ise `0xFFFF FFFF` olur: `Reset_Handler`'dan geri dönülmeye çalışılırsa geçersiz bir adrese atlanır ve fault oluşur; startup'taki sonsuz döngü bu yüzden var.

---

## 11.3 Özel Register'lar

<b>xPSR (program durum register'ı).</b> Üç parçadan oluşur:

- <b>APSR</b>: Son işlemin sonucunu anlatan bayraklar: N (negatif), Z (sıfır), C (elde), V (işaretli taşma). Koşullu dallanmalar (`beq`, `bne`) bu bayraklara bakar.
- <b>IPSR</b>: Şu an çalışan istisnanın numarası. 0 ise normal kod çalışıyordur; 15 SysTick, 16 ve üstü çevre birimi kesmeleri. Bir kodun kesme içinde çalışıp çalışmadığını anlamanın yolu IPSR'a bakmaktır.
- <b>EPSR</b>: T biti; işlemcinin Thumb durumunda olduğunu gösterir, Cortex-M'de hep 1'dir.

<b>PRIMASK.</b> 1 yapılınca NMI ve HardFault dışında bütün kesmeler engellenir. Kısa bir kod parçası kesilmeden çalışsın diye (kritik bölge, [Bölüm 16](16_nvic.md)) kullanılır: `cpsid i` kesmeleri kapatır, `cpsie i` açar. Daha seçici iki kardeşi vardır: FAULTMASK ve BASEPRI (belli bir öncelikten düşük kesmeleri kapatır).

<b>CONTROL.</b> İki biti önemlidir: <b>SPSEL</b> (normal kod MSP mi PSP mi kullansın) ve <b>nPRIV</b> (normal kod yetkili mi yetkisiz mi). İkisinin anlamı aşağıda.

### C'den özel register'lara erişmek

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

Her erişim tek bir komut. `counter_add_atomic` bir kritik bölge örneğidir: PRIMASK'ın eski değerini saklıyor, `cpsid i` ile kesmeleri kapatıyor, sayacı artırıyor, eski değeri geri yüklüyor ([Lab 11.3](#1114-uygulamalı-lab-ve-kodlama-soruları)).

---

## 11.4 MSP ve PSP

Cortex-M'de iki stack işaretçisi vardır:

- <b>MSP</b> (Main Stack Pointer): Reset'ten sonra kullanılan, vektör tablosunun ilk kelimesinden yüklenen stack işaretçisi. Kesme işleyicileri <b>her zaman</b> MSP kullanır.
- <b>PSP</b> (Process Stack Pointer): CONTROL.SPSEL = 1 yapılırsa normal kod onu kullanır.

Bu kitabın şimdiye kadarki bütün programları sadece MSP kullanıyor ve bu yeterli. PSP'nin asıl amacı <b>işletim sistemleridir</b> (RTOS): Her görevin kendi stack'i olur ve görevler arası geçiş PSP'yi diğer görevin stack'ine çevirmektir. Kesmeler tek, ortak MSP'yi kullanmaya devam eder. Bunu Bölüm 31'de kendi küçük zamanlayıcımızı yazarken kullanacağız.

---

## 11.5 Çalışma Modları

| | Thread modu | Handler modu |
|---|---|---|
| Ne çalışır? | Normal kod (`main` ve çağırdıkları) | Kesme ve istisna işleyicileri |
| Nasıl girilir? | Reset; kesmeden dönüş | Bir kesme veya istisna |
| Stack | MSP veya PSP | Her zaman MSP |
| IPSR | 0 | İstisna numarası |

Thread modu ayrıca <b>yetkili</b> veya <b>yetkisiz</b> çalışabilir (CONTROL.nPRIV). Yetkisiz kod kesmeleri kapatamaz, NVIC ve SysTick gibi çekirdek register'larına dokunamaz. Böylece bir işletim sistemi, uygulama kodunun sistemi bozmasını engeller. Bare-metal programlarımız hep yetkili çalışır; bu ayrımı da Bölüm 31'de kullanacağız.

---

## 11.6 Kesme Girişinde Stack Çerçevesi ve EXC_RETURN

Bir kesme geldiğinde donanım, yazılımın hiçbir şey yapmasına gerek kalmadan şunları yapar:

1. O an kullanılan stack'e 8 kelimelik bir <b>çerçeve</b> yazar: R0–R3, R12, LR, PC, xPSR.
2. Aynı anda vektör tablosundan işleyicinin adresini okur.
3. Handler moduna geçer, IPSR'a kesmenin numarasını yazar.
4. <b>LR'ye özel bir değer (EXC_RETURN) yazar</b> ve işleyiciye atlar.

![PM0214 Figure 12: FPU'lu ve FPU'suz istisna stack çerçevesi](../images/memory/pm_stack_frame.png)

<sub>Kaynak: PM0214 Rev 10, Bölüm 2.3.7, Figure 12 "Cortex-M4 stack frame layout", s. 43</sub>

① FPU kullanılmadığında yazılan 8 kelimelik çerçeve. ② Kesilen kod FPU kullanıyorsa yazılan uzun çerçeve (kayan nokta register'ları da eklenir).

Çerçevedeki register'lar tam olarak bir C fonksiyonunun bozmasına izin verilen register'lardır ([11.8](#118-aapcs-çağrı-kuralı)). Diğerlerini (R4–R11) derleyici zaten kendisi saklar. Sonuç: <b>Kesme işleyicileri sıradan C fonksiyonlarıdır</b>; özel bir işarete gerek yoktur.

### EXC_RETURN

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

## 11.7 Thumb-2 Komut Setine Kısa Bakış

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
| `AND`, `ORR`, `EOR`, `BIC` | Bit işlemleri ([Bölüm 5](05_bitwise_operations.md)) | `orr r3, #8` |
| `CMP` | Karşılaştır, sadece bayrakları ayarla | `cmp r0, #10` |
| `B`, `BEQ`, `BNE` | Dallan (koşulsuz / koşullu) | `bne.n 1a` |
| `BL` | Fonksiyon çağır: dönüş adresini LR'ye yaz | `bl 0 <sink>` |
| `BX LR` | LR'deki adrese dön | `bx lr` |
| `PUSH`, `POP` | Register'ları stack'e yaz / oku | `push {r4, lr}` |
| `MRS`, `MSR` | Özel register oku / yaz | `mrs r0, PRIMASK` |
| `CPSID i`, `CPSIE i` | Kesmeleri kapat / aç | `cpsid i` |

Bir fonksiyonun girişi ve çıkışı neredeyse hep aynı kalıptır: `push {r4, ..., lr}` ile kullanılacak register'lar ve dönüş adresi saklanır, `pop {r4, ..., pc}` ile geri yüklenir; LR'nin değeri doğrudan PC'ye yüklendiği için `pop` aynı zamanda dönüştür.

---

## 11.8 AAPCS Çağrı Kuralı

C'de yazılmış iki fonksiyonun (veya C ile assembly'nin) birbirini çağırabilmesi, argümanların nereye konacağı konusunda anlaşmalarına bağlıdır. Bu anlaşma Arm'ın <b>AAPCS</b> belgesidir:

![AAPCS32 6.1.1: r0-r3 argüman/sonuç/geçici register'lar, r4-r11 değişken (korunan) register'lar, r12 IP, r13 SP, r14 LR, r15 PC](../images/cortex/aapcs_regs.png)

<sub>Kaynak: Arm IHI 0042 AAPCS32, 2024Q3, Bölüm 6.1.1 "Core registers", s. 17</sub>

- ① <b>R0–R3</b>: İlk dört argüman ve dönüş değeri. Çağrılan fonksiyon bunları serbestçe bozabilir.
- ② <b>R4–R11</b>: Çağrılan fonksiyon bunları kullanırsa önce saklamak ve dönerken geri yüklemek zorundadır.
- ③ <b>R12</b>: Geçici; bozulabilir.
- ④ <b>SP, LR, PC</b>: [11.2](#112-çekirdek-registerları)'deki görevleri.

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

## 11.9 FPU'yu Açmak

STM32F407'nin FPU'su `float` işlemlerini donanımda yapar; `double` yine yazılımla yapılır ([4.9](04_data_types.md#49-kayan-nokta-float)). Reset'ten sonra FPU <b>kapalıdır</b>: Bir FPU komutu çalıştırmak fault üretir. FPU, CPACR register'ında iki alana tam erişim yazılarak açılır:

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

## 11.10 Özet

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

## 11.11 Mini Proje

### Gereksinim

AAPCS'e uyan bir fonksiyonu <b>assembly'de</b> yaz ve C'den çağır: `int32_t asm_sum(const int32_t *a, uint32_t n)` dizinin elemanlarını toplasın. Kartta C programı sonucu bir global değişkene yazsın; GDB ile 150 olduğunu doğrula.

### Tasarım

AAPCS'e göre: `a` (dizinin adresi) R0'da, `n` R1'de gelir; sonuç R0'da döner. Sadece R0–R3 kullanırsak hiçbir register saklamamız gerekmez. Fonksiyon başka fonksiyon çağırmadığı için LR'yi de saklamaya gerek yok.

### Kod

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

### Test

![asm_test.lst: main dizi adresini R0'a, n = 5'i R1'e koyup bl ile asm_sum'u çağırıyor ve R0'daki sonucu g_sum'a yazıyor; asm_sum'un döngüsü](../images/cortex/11_lab_asm.png)

```bash
cd ~/Embedded_System/code/11_cortex_m4/lab
make asm_test.elf asm_test.lst
```

Listede `main` dizinin adresini R0'a, 5'i R1'e koyup `bl asm_sum` yapıyor, dönüşte R0'daki sonucu `g_sum`'a yazıyor: AAPCS'in iki tarafı da tutuyor. Kartta GDB ile `print g_sum` 150 vermeli.

Elle yazılan assembly'nin her zaman daha hızlı olduğu bir efsanedir: Bu döngüyü GCC `-O2` ile en az bu kadar iyi derler ([`thumb.c`](../code/11_cortex_m4/thumb.c)'deki `sum`). Assembly'yi derleyicinin erişemediği şeyler için kullan: özel register'lar, açılış kodu, görev değiştirme.

---

## 11.12 Karşılaşılabilecek Problemler

| Belirti | Sebep | Çözüm |
|---|---|---|
| İlk `float` işleminde HardFault | FPU açılmamış | Startup'ta <code>CPACR &#124;= 0xF &lt;&lt; 20</code>, `DSB`, `ISB`; `main`'den önce |
| Linker: "uses VFP register arguments, ... does not" | Dosyalar farklı `-mfloat-abi` ile derlenmiş | Bütün proje aynı `-mfloat-abi` |
| `Reset_Handler`'dan `main` dönünce fault | LR = `0xFFFF FFFF`'e dönülmeye çalışıldı | `main`'den sonra sonsuz döngü |
| Assembly fonksiyonu çağrılınca fault | `.type ..., %function` eksik; Thumb biti 0 | `.type` satırını ekle |
| C ve assembly birbirini çağırınca değerler bozuluyor | R4–R11 saklanmamış | Korunan register'ları `push`/`pop` et |

---

## 11.13 Teorik Değerlendirme Soruları

1. PM0214 ile RM0090 arasındaki iş bölümü nedir?
2. Reset'te SP, PC ve LR hangi değerlerle yüklenir?
3. Bir kodun kesme içinde çalışıp çalışmadığını nasıl anlarsın?
4. MSP ve PSP ne zaman kullanılır?
5. Bir kesme girişinde donanım stack'e hangi register'ları yazar? Kesme işleyicileri neden sıradan C fonksiyonu olabilir?
6. AAPCS'e göre `int32_t f(int32_t a, int32_t b)` fonksiyonunun argümanları ve dönüş değeri nerededir?

### Cevap Anahtarı

1. PM0214 Arm çekirdeğini ve çekirdek birimlerini (NVIC, SysTick, FPU) anlatır; RM0090 ST'nin çevre birimlerini (GPIO, UART...).
2. SP: vektör tablosunun ilk kelimesi. PC: ikinci kelime (Reset_Handler, en düşük biti 1). LR: `0xFFFF FFFF`.
3. IPSR'a bakarak: 0 ise normal kod, değilse çalışan istisnanın numarası.
4. MSP: reset sonrası ve bütün kesme işleyicileri; bare-metal programlar sadece MSP kullanır. PSP: işletim sisteminde görevlerin kendi stack'leri için.
5. R0–R3, R12, LR, PC, xPSR. Bunlar bir C fonksiyonunun bozmasına izin verilen register'lardır; R4–R11'i derleyici zaten saklar. Dönüş de normal `bx lr` ile yapılır.
6. `a` R0'da, `b` R1'de, dönüş R0'da.

---

## 11.14 Uygulamalı Lab ve Kodlama Soruları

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

"Kapat, sonra aç" yerine "sakla, sonra geri yükle": Kesmeler zaten kapalıyken çağrılırsa geri yükleme onları kapalı bırakır. Kritik bölgeyi olabildiğince kısa tut; kesme gecikmesi bu süre kadar uzar. Ayrıntısı [Bölüm 16](16_nvic.md)'da.

---

## 11.15 Mülakat Soruları ve Cevapları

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

## 11.16 Kaynakça

- STMicroelectronics, <i>PM0214</i>, Rev 10. Bölüm 1.3 (blok şeması), 2.1 (register'lar, modlar, stack'ler), 2.3.7 (istisna girişi ve dönüşü, EXC_RETURN), 3 (komut seti), 4.6 (FPU, CPACR).
- Arm, <i>Procedure Call Standard for the Arm Architecture (AAPCS32)</i>, IHI 0042, 2024Q3. Bölüm 6.
- Arm, CMSIS-Core: `cmsis_gcc.h` (`__get_PRIMASK`, `__set_PRIMASK`, `__get_IPSR`).
- GCC belgeleri: [Extended Asm](https://gcc.gnu.org/onlinedocs/gcc/Extended-Asm.html), [ARM Options (`-mfloat-abi`, `-mfpu`)](https://gcc.gnu.org/onlinedocs/gcc/ARM-Options.html).
- Joseph Yiu, <i>The Definitive Guide to ARM Cortex-M3 and Cortex-M4 Processors</i>, 3. baskı, Newnes, 2014. Bölüm 4 (mimari), 5 (komut seti), 8 (istisnalar).
- Interrupt (Memfault), ["A Practical Guide to ARM Cortex-M Exception Handling"](https://interrupt.memfault.com/blog/arm-cortex-m-exceptions-and-nvic).

---

[← Bölüm 10: Önişlemci, Makrolar ve Inline Fonksiyonlar](10_preprocessor.md) · [İçindekiler](README.md) · [Bölüm 12: Derleme Süreci ve Bellek Haritası →](12_build_process.md)
