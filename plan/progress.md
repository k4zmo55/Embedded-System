# İlerleme Kaydı

Son güncelleme: 2026-10-21

## Durum

| Kısım | Bölüm | Durum | Commit |
|---|---|---|---|
| — | Önsöz | Onaylandı | 533200e |
| I — Başlarken | 1 Giriş ve geliştirme ortamı | Onaylandı | 533200e |
| | 2 Datasheet okumak | Onaylandı | 402f66a |
| II — Gömülü Sistemler için C | 3 Veri tipleri | Onaylandı | 6e3be22 |
| | 4 Bit işlemleri | Onaylandı | 673c470 |
| | 5 `volatile`, `const`, `static`, `extern` | Onaylandı | 2f3f841 |
| | 6 İşaretçiler | Kontrol bekliyor | a5d22d5 |
| | 7 Struct, union, register haritalama | Kontrol bekliyor | 5aa8841 |
| | 8 Bellek yönetimi | Kontrol bekliyor | 72e7f0f |
| | 9 Önişlemci ve makrolar | Kontrol bekliyor | 11f874d |
| III — Mimari, Derleme ve Açılış | 10 ARM Cortex-M4 mimarisi | Kontrol bekliyor | (bu commit) |
| | 11 Derleme süreci ve bellek haritası | <b>Sıradaki</b> | — |
| | 12 Linker script, startup ve reset akışı | Bekliyor | — |
| IV — Temel Çevre Birimleri | 13 RCC (ilk sürücü bölümü) | Bekliyor | — |

Kısım II tamamlandı. Kontrol PDF'leri: `build/review/Embedded_System_Bolum_06.pdf` … `_09.pdf`. Tam kitap: 9 bölüm, 321 sayfa (`build/Embedded_System.pdf`).

## Sıradaki adımlar

1. Kullanıcının Bölüm 6–9 düzeltmelerini işle.
2. Bölüm 11'e başla: derleme süreci + bellek haritası (planda eski 11 ve 12 birleşti). Kısım III `book.toml`'de var; `python tools/link_chapter.py 11 11_... "Mimari, Derleme ve Açılış"`.
3. GitHub: `github.com/k4zmo55/Embedded_System` deposu henüz yok. Kullanıcı boş depoyu açınca `git push -u origin main`.

## Bölüm başına iş akışı

1. Kodu `code/NN_isim/` altında yaz; derle ve çalıştır (host: `mingw32-make`, ARM: `arm-none-eabi-gcc`).
2. Belge sayfası bul: `python tools/docpage.py rm0090 "regex"` → `python tools/doc_shots.py view rm0090 <sayfa>` → `tools/<konu>_doc_shots.py`.
3. Terminal görüntüleri: `tools/<konu>_shots.py` (gerçek çıktı).
4. `chapters/NN_isim.md` yaz; `python tools/link_chapter.py N NN_isim.md "Kısım"`; `python tools/book.py check`.
5. `python tools/book.py pdf N`; `python tools/contact_sheet.py N` ile sayfaları gözden geçir.
6. Commit (Türkçe mesaj, `git -c core.autocrlf=false commit`), kullanıcıya PDF'i ver.

## Biriken notlar

- 2026-10-21 plan değişikliği (kullanıcı isteği: sürücülere daha erken geç): eski 11+12 → Bölüm 11, eski 13+14 → Bölüm 12, sonrakiler 2 öne kaydı; kitap 36 bölüm. Yeni numaralar: RCC 13, GPIO 14, NVIC 15, EXTI 16, SysTick 17, TIM 18, PWM 19, ADC 20, UART 21–22, SPI 23, I2C 24, CAN 25–26, DMA 27, fault/MPU 28, RTOS 30–32, Make/CMake 33, statik analiz/test 34, GDB 35, mülakat 36. Eski numaralı düz metin referansları `tools/renumber_refs.py` ile çevrildi (ekler de çekimleniyor).
- `code/05_keywords/common/` (startup + linker), `code/08_memory/common/linker.ld` (heap/stack bölgeli) ve `code/drivers/stm32f407xx.h` (GPIO, RCC) sonraki bölümlerde kullanılıyor; Bölüm 12 gerçek startup/linker'ı yazacak.
- Büyük **İ** ile başlayan veya içeren başlıklar link hedefi olamaz; başlığı yeniden adlandır.
- `link_chapter.py` belge bölümlerini ("RM0090'ın 7. bölümü") yanlışlıkla linkleyebilir; çalıştırdıktan sonra `git diff` ile kontrol et.
- Kartta çalıştırılmamış programlar: komut yorumlayıcı (Bölüm 6), LED overlay (7), stack ölçümü (8), modes (10; GDB görüntüsü temsili). QEMU kurulmasın (kullanıcı reddetti). Metinde beklenen davranış öngörü olarak yazılı.
- Kökteki `{763E3212-...}.png` kullanıcının kişisel dosyası: dokunma, commit'leme.
