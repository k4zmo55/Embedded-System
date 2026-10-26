# İlerleme Kaydı

Son güncelleme: 2026-10-22

## Durum

| Kısım | Bölüm | Durum | Commit |
|---|---|---|---|
| — | Önsöz | Onaylandı (harita 2026-10-22'de yeni sıraya göre güncellendi) | 533200e |
| I — Başlarken | 1 Giriş ve geliştirme ortamı | Onaylandı (1.9 tablosu ve Bölüm 2'ye bağlantılar güncellendi) | 533200e |
| | 2 Proje dosyaları: make, CMake, linker, startup | Onaylandı | d4fffac |
| | 3 Datasheet okumak | Onaylandı | 402f66a |
| II — Gömülü Sistemler için C | 4 Veri tipleri | Sadeleştirildi, onaylandı | f963db0 |
| | 5 Bit işlemleri | Sadeleştirildi, onaylandı | (bkz. git log) |
| | 6 `volatile`, `const`, `static`, `extern` | Sadeleştirildi, onaylandı | (bkz. git log) |
| | 7 İşaretçiler | Sadeleştirildi, onaylandı | (bkz. git log) |
| | 8 Struct, union, register haritalama | Sadeleştirildi, onaylandı | (bkz. git log) |
| | 9 Bellek yönetimi | Sadeleştirildi, onaylandı | (bkz. git log) |
| | 10 Önişlemci ve makrolar | Sadeleştirildi, onaylandı | (bkz. git log) |
| III — Mimari, Derleme ve Açılış | 11 ARM Cortex-M4 mimarisi | Sadeleştirildi, onaylandı | (bkz. git log) |
| | 12 Derleme süreci ve bellek haritası | Onaylandı | dbbdab4 |
| | 13 Linker script ve startup: ileri konular | Onaylandı | 31a3250 |
| IV — Temel Çevre Birimleri | 14 RCC: saat ağacı ve çevre birimi saatleri | Onaylandı | bd757af |
| | 15 GPIO sürücüsü ve sürücü tasarımı | Onaylandı | 348f0ba |
| | 16 İstisnalar, kesmeler ve NVIC | Onaylandı | 3c10282 |
| | 17 EXTI: harici kesmeler | Onaylandı | bf5c8bb |
| | 18 SysTick ile zaman tabanı | <b>Kontrol bekliyor</b> | (bkz. git log) |
| | 19 Zamanlayıcılar (TIM) | <b>Sıradaki</b> | — |

Tam kitap: 18 bölüm + önsöz (`build/Embedded_System.pdf`). Sadeleştirilmiş bölümlerin kontrol PDF'leri: `build/review/Embedded_System_Bolum_04.pdf` … `_11.pdf`. Bölüm 4–11 toplamı 60 229 kelimeden 29 575'e indi (~%51).

## Sıradaki adımlar

1. Kullanıcının Bölüm 18 düzeltmelerini işle (`build/review/Embedded_System_Bolum_18.pdf`).
2. Bölüm 19'a (TIM: sayma ve periyodik kesme) başla: "Temel Çevre Birimleri" kısmına ekle. Sürücü `code/drivers/tim.{h,c}` (struct/enum, handle: `tim_t` ile TIMx + IRQ + callback); ×2 kuralı (Bölüm 14.4) PSC/ARR hesabında; PSC/ARR hesabı saf fonksiyon (host testi). SysTick ile fark (18.12 S2) anıldı.
3. Sonraki bölümleri yazarken `plan/toc_plan.md`'deki "(Bölüm N'den taşındı)" notlarına bak: Bölüm 4–11'den çıkarılan konular orada (ADC 21, SPI 24, UART 23, kritik bölge 16, DMA 28, fault 29, RTOS 31).
4. GitHub: `github.com/k4zmo55/Embedded_System` deposu henüz yok. Kullanıcı boş depoyu açınca `git push -u origin main`.

## Bölüm başına iş akışı

1. Kodu `code/NN_isim/` altında yaz; derle ve çalıştır (host: `mingw32-make`, ARM: `arm-none-eabi-gcc`).
2. Belge sayfası bul: `python tools/docpage.py rm0090 "regex"` → `python tools/doc_shots.py view rm0090 <sayfa>` → `tools/<konu>_doc_shots.py`.
3. Terminal görüntüleri: `tools/<konu>_shots.py` (gerçek çıktı).
4. `chapters/NN_isim.md` yaz; `python tools/link_chapter.py N NN_isim.md "Kısım"`; `python tools/book.py check`.
5. `python tools/book.py pdf N`; `python tools/contact_sheet.py N` ile sayfaları gözden geçir.
6. Commit (Türkçe mesaj), kullanıcıya PDF'i ver.

## Araya bölüm eklemek (2026-10-22'de yapılan)

1. Yer tutucu `chapters/NN_yeni.md` (sadece H1) oluştur, `book.toml`'e ekle, `python tools/book.py renumber` (dosya adları, başlıklar, linkler).
2. `tools/renumber_refs.py`'de `MAP`'i güncelle, `--apply` (düz "Bölüm N" metinleri; başlıklar ve yeni bölümün dosyaları atlanır).
3. `code/NN_isim` klasörlerini `git mv` ile kaydır, yolları `sed` ile düzelt.
4. Ekleri kontrol et: numara değişince "'de/'te", "'in/'nın" ekleri bozulur (linkli referanslar dahil). "[Bölüm N](..) ve M" gibi linksiz ikinci numaraları elle düzelt.
5. Önsöz haritasını ve `plan/toc_plan.md`'yi elle güncelle; `python tools/book.py build`.

## Bare-metal çalışma notları (`notes/`, kitaptan ayrı)

Kullanıcı isteği (2026-10-26): her çevre birimi için ayrıntılı not + o birimin bare-metal yardımcı kodu + sorular + projeler. Sıra: RCC (bitti, kontrol bekliyor) → GPIO (bitti, kontrol bekliyor: `notes/02_gpio/`, gpio_helper + 2 örnek; bm.h'ye bm_irq_save/restore eklendi) → sıradaki birim (NVIC/EXTI ya da kullanıcının seçimi).
- Her not kendi klasöründe: `notes/01_rcc/` = `01_rcc.md` + `01_rcc.pdf` + `code/` (rcc_helper, host testi, 2 örnek). Ortak `notes/common/bm.h`. PDF: `python tools/note_pdf.py notes/01_rcc/01_rcc.md` (PDF notun yanına yazılır ve git'e girer).
- `book.py` `find_orphans` `notes/`'u atlıyor. Notlar kitabın `code/drivers/`'ını değiştirmez, üstüne kurulur.
- Bulunan sorun: `code/drivers/rcc.c` `rcc_init()` yavaşlarken APB bölücülerini SW'den önce yazıyor (PCLK1 kısa süre sınır üstü). Notta 10.1 ve K6'da anlatıldı; kitap sürücüsü henüz düzeltilmedi.

## Biriken notlar

- Bölüm 18: `code/drivers/systick.{h,c}` (ms arayüzü, tick_hz 1000'i bölmeli, `systick_reload_for` saf), `sched.{h,c}` (zaman parametre, host testli). `stm32f407xx.h`'e SysTick_TypeDef. Görseller: `tools/systick_shots.py`, `tools/systick_doc_shots.py`. SysTick_Handler'ı systick.c tanımlıyor: systick.c'yi bağlayan proje kendi SysTick_Handler'ını yazamaz (on_tick kullanılır).

- Bölüm 17: `code/drivers/exti.{h,c}` (işleyiciler sürücüde, callback + ctx, dispatch), `gpio_port_index()` gpio.h'ye açıldı, `stm32f407xx.h`'e SYSCFG_TypeDef ve EXTI_TypeDef. Görseller: `tools/exti_shots.py`, `tools/exti_doc_shots.py`. EXTI işleyicilerini sürücü tanımladığı için exti.c'yi bağlayan projeler EXTI0..15 işleyicisi yazamaz (Bölüm 16 mini projesi exti.c'yi bağlamıyor).

- Bölüm 16: `code/drivers/nvic.{h,c}`, `cm4.h` (intrinsics + crit_enter/exit, crit_enter_prio); `stm32f407xx.h`'e NVIC_TypeDef, SCB_TypeDef ve `IRQn_t` (tools/gen_irqn.py startup.c'den üretir, IRQ_BEGIN/IRQ_END işaretleri arası). Görseller: `tools/nvic_shots.py`, `tools/nvic_doc_shots.py`. Not: GCC M4'te uint64 okumasını tek LDRD yapıyor; Lab 16.2 bu yüzden M0 listesi ve += ile anlatıldı.

- Bölüm 15 (kullanıcı isteği): sürücüler struct tabanlı ve genel kapsamlı yazılır ve öğretilir (memory: feedback_driver_design). `code/drivers/`: `rcc.{h,c}` (rcc_config_t, rcc_init, rcc_enable(rcc_periph_t)), `rcc_calc.c` (host'ta: rcc_config_check, rcc_flash_latency, rcc_clocks_from_regs), `gpio.{h,c}`, `debounce.{h,c}`; `code/platform/board.h` (LED_GREEN... BUTTON_USER). Bölüm 14'ün sürücüsü `code/14_rcc/rcc_v1/`'de donduruldu (Bölüm 14 görüntüleri ona dayanıyor). Görseller: `tools/gpio_shots.py`, `tools/gpio_doc_shots.py`.

- Bölüm 14: `code/platform/` (Bölüm 13 common'ın kopyası) ve `code/drivers/rcc.{h,c}`, `rcc_calc.c` (host'ta da derlenir). `stm32f407xx.h`'e RCC_CR/PLLCFGR/CFGR bitleri ve FLASH_TypeDef eklendi. Görseller: `tools/rcc_shots.py`, `tools/rcc_doc_shots.py`. Bölüm 3'teki 'VOS'u ayarlamak gerekir' cümlesi düzeltildi (reset değeri zaten Scale 1).

- Bölüm 13: `code/13_linker_startup/common/` (tam vektör tablosu, SystemInit, .ramfunc/.noinit/.ccmram/heap, syscalls.c) sonraki bölümlerin temeli olabilir. Görseller: `tools/linkstart_shots.py`, `tools/linkstart_doc_shots.py`; startup üretici `tools/gen_startup.py`. `-ffreestanding` olmadan `-O2 -nostdlib` Reset_Handler'daki döngüleri memcpy/memset'e çevirip bağlamayı bozuyor.

- 2026-10-22: Yeni Bölüm 2 (make, Makefile, CMake, linker.ld, startup.c) eklendi; eski 2–32 bir kaydı. Eski 33 (Make/CMake) kaldırıldı, GCC bayrakları yeni 12'ye taşındı. Yeni numaralar: Datasheet 3, C 4–10, Cortex 11, derleme 12, linker/startup ileri 13, RCC 14, GPIO 15, NVIC 16, EXTI 17, SysTick 18, TIM 19, PWM 20, ADC 21, UART 22–23, SPI 24, I2C 25, CAN 26–27, DMA 28, fault 29, düşük güç 30, RTOS 31–33, kod kalitesi 34, GDB 35, mülakat 36.
- `code/02_build_system/template/` proje şablonu (Makefile + CMakeLists + toolchain + linker + startup). Sonraki bölümlerde yeni projeler bundan kurulabilir. `code/06_keywords/common/` ve `code/09_memory/common/linker.ld` eski bölümlerde hâlâ kullanılıyor.
- CMake 4.4.2 ve Ninja kurulu; CMake örnekleri `-G Ninja --toolchain cmake/arm-none-eabi.cmake` ile.
- Büyük **İ** ile başlayan veya içeren başlıklar link hedefi olamaz; başlığı yeniden adlandır.
- `link_chapter.py` belge bölümlerini ("RM0090'ın 7. bölümü") yanlışlıkla linkleyebilir; çalıştırdıktan sonra `git diff` ile kontrol et.
- Kartta çalıştırılmamış programlar: komut yorumlayıcı (Bölüm 7), LED overlay (8), stack ölçümü (9), modes (11; GDB görüntüsü temsili), Bölüm 2 şablon ve button mini projesi. QEMU kurulmasın (kullanıcı reddetti). Metinde beklenen davranış öngörü olarak yazılı.
- Kökteki `{763E3212-...}.png` kullanıcının kişisel dosyası: dokunma, commit'leme.
