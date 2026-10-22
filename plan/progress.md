# İlerleme Kaydı

Son güncelleme: 2026-10-22

## Durum

| Kısım | Bölüm | Durum | Commit |
|---|---|---|---|
| — | Önsöz | Onaylandı (harita 2026-10-22'de yeni sıraya göre güncellendi) | 533200e |
| I — Başlarken | 1 Giriş ve geliştirme ortamı | Onaylandı (1.9 tablosu ve Bölüm 2'ye bağlantılar güncellendi) | 533200e |
| | 2 Proje dosyaları: make, CMake, linker, startup | <b>Kontrol bekliyor</b> (yeni) | (bu commit) |
| | 3 Datasheet okumak | Onaylandı | 402f66a |
| II — Gömülü Sistemler için C | 4 Veri tipleri | Sadeleştirildi | f963db0 |
| | 5 Bit işlemleri | Sadeleştirildi | (bkz. git log) |
| | 6 `volatile`, `const`, `static`, `extern` | <b>Sadeleştirilecek</b> | 2f3f841 |
| | 7 İşaretçiler | <b>Sadeleştirilecek</b> | a5d22d5 |
| | 8 Struct, union, register haritalama | <b>Sadeleştirilecek</b> | 5aa8841 |
| | 9 Bellek yönetimi | <b>Sadeleştirilecek</b> | 72e7f0f |
| | 10 Önişlemci ve makrolar | <b>Sadeleştirilecek</b> | 11f874d |
| III — Mimari, Derleme ve Açılış | 11 ARM Cortex-M4 mimarisi | <b>Sadeleştirilecek</b> | b29505f |
| | 12 Derleme süreci ve bellek haritası | Bekliyor | — |
| | 13 Linker script ve startup: ileri konular | Bekliyor | — |
| IV — Temel Çevre Birimleri | 14 RCC (ilk sürücü bölümü) | Bekliyor | — |

Tam kitap: 11 bölüm + önsöz (`build/Embedded_System.pdf`). Bölüm 2 kontrol PDF'i: `build/review/Embedded_System_Bolum_02.pdf`.

## Sıradaki adımlar

> <b>Kullanıcı talimatı (2026-10-22):</b> Bölüm 5–11'in hepsini onay beklemeden art arda sadeleştir. Her bölümden sonra commit at ve bu tabloyu güncelle. Oturum/token biterse bir sonraki oturumda tablodaki ilk "Sadeleştirilecek" bölümden devam et. Hepsi bitince kullanıcıya PDF listesini ver, sonra Bölüm 12'ye geç.
>
> Açık düzeltmeler (ilgili bölüm sadeleştirilirken yapılacak): Bölüm 6:588 "3.3" diyor (artık [4.3](04_data_types.md#43-sarma-wrap-around)); Bölüm 8:72 artık olmayan 4.5 AAPCS hizalama tablosuna atıf yapıyor.


1. Kullanıcının Bölüm 2 düzeltmelerini işle.
2. <b>Sadeleştirme</b> (kullanıcı kararı, 2026-10-22: "Kısalt ve taşı"). Kullanıcı Bölüm 4–11'de kavramlar arasında boğulduğunu söyledi. Her bölümde:
   - Ana anlatım sadece o an gereken temel kavramları anlatsın; ileri konular ihtiyaç duyulan sonraki bölüme taşınsın veya çıkarılsın. Hedef ~%40 kısalma.
   - Bölüm 2'nin artık anlattıklarını tekrar etme (section'lar, `.data`/`.bss`, startup, Makefile): kısa hatırlatma + link.
   - Bölüm sonu yedi kısım kalır ama her biri 3–5 madde; mülakat kısmı en önemli soruları tutar.
   - Taşınan konuları `plan/toc_plan.md`'de hedef bölüme not et.
   - Sıra: 4 → 5 → 6, sonra 7–10, sonra 11. Her bölümden sonra `python tools/book.py pdf N` ve kullanıcı onayı.
3. Sadeleştirme bitince Bölüm 12'ye başla (derleme süreci + GCC bayrakları + bellek haritası). `book.toml`'de Kısım III var; `python tools/link_chapter.py 12 12_... "Mimari, Derleme ve Açılış"`.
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

## Biriken notlar

- 2026-10-22: Yeni Bölüm 2 (make, Makefile, CMake, linker.ld, startup.c) eklendi; eski 2–32 bir kaydı. Eski 33 (Make/CMake) kaldırıldı, GCC bayrakları yeni 12'ye taşındı. Yeni numaralar: Datasheet 3, C 4–10, Cortex 11, derleme 12, linker/startup ileri 13, RCC 14, GPIO 15, NVIC 16, EXTI 17, SysTick 18, TIM 19, PWM 20, ADC 21, UART 22–23, SPI 24, I2C 25, CAN 26–27, DMA 28, fault 29, düşük güç 30, RTOS 31–33, kod kalitesi 34, GDB 35, mülakat 36.
- `code/02_build_system/template/` proje şablonu (Makefile + CMakeLists + toolchain + linker + startup). Sonraki bölümlerde yeni projeler bundan kurulabilir. `code/06_keywords/common/` ve `code/09_memory/common/linker.ld` eski bölümlerde hâlâ kullanılıyor.
- CMake 4.4.2 ve Ninja kurulu; CMake örnekleri `-G Ninja --toolchain cmake/arm-none-eabi.cmake` ile.
- Büyük **İ** ile başlayan veya içeren başlıklar link hedefi olamaz; başlığı yeniden adlandır.
- `link_chapter.py` belge bölümlerini ("RM0090'ın 7. bölümü") yanlışlıkla linkleyebilir; çalıştırdıktan sonra `git diff` ile kontrol et.
- Kartta çalıştırılmamış programlar: komut yorumlayıcı (Bölüm 7), LED overlay (8), stack ölçümü (9), modes (11; GDB görüntüsü temsili), Bölüm 2 şablon ve button mini projesi. QEMU kurulmasın (kullanıcı reddetti). Metinde beklenen davranış öngörü olarak yazılı.
- Kökteki `{763E3212-...}.png` kullanıcının kişisel dosyası: dokunma, commit'leme.
