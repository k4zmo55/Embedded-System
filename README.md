# Embedded System

**ARM Cortex-M4 ve STM32F407 ile Register Seviyesinde Gömülü Yazılım**

<!-- Bu dosya otomatik üretildi (python tools/book.py build). Elle düzenleme. -->

Gömülü yazılıma sıfırdan başlayanlar için adım adım bir rehber: gömülü C'den Cortex-M mimarisine, linker script ve startup kodundan register seviyesinde GPIO, kesme, zamanlayıcı, UART, SPI, I2C, CAN ve DMA sürücülerine, FreeRTOS'a ve mülakat hazırlığına kadar.

📖 <b>Okumak için:</b> [build/README.md](build/README.md) (bölüm bölüm) · [Embedded_System.md](build/Embedded_System.md) (tek parça) · [Embedded_System.pdf](build/Embedded_System.pdf)

## İçindekiler

- [Önsöz](build/00_preface.md)

**Kısım I — Başlarken**

- [Bölüm 1 — Gömülü Sistemlere Giriş ve Geliştirme Ortamı](build/01_introduction.md)
- [Bölüm 2 — Proje Dosyaları: make, CMake, Linker Script ve Startup](build/02_build_system.md)
- [Bölüm 3 — Datasheet ve Reference Manual Okumak](build/03_reading_datasheets.md)

**Kısım II — Gömülü Sistemler için C**

- [Bölüm 4 — Veri Tipleri, Sayı Sistemleri ve Bellekte Gösterim](build/04_data_types.md)
- [Bölüm 5 — Bit Düzeyinde İşlemler](build/05_bitwise_operations.md)
- [Bölüm 6 — `volatile`, `const`, `static`, `extern`: Anahtar Kelimeler ve Bellek](build/06_keywords.md)
- [Bölüm 7 — İşaretçiler ve Fonksiyon İşaretçileri](build/07_pointers.md)
- [Bölüm 8 — Struct, Union, Bit-field ve Register Haritalama](build/08_structs.md)
- [Bölüm 9 — Bellek Yönetimi: Stack, Heap ve Statik Bellek](build/09_memory.md)
- [Bölüm 10 — Önişlemci, Makrolar ve Inline Fonksiyonlar](build/10_preprocessor.md)

**Kısım III — Mimari, Derleme ve Açılış**

- [Bölüm 11 — ARM Cortex-M4 Mimarisi](build/11_cortex_m4.md)
- [Bölüm 12 — Derleme Süreci ve Bellek Haritası](build/12_build_process.md)
- [Bölüm 13 — Linker Script ve Startup: İleri Konular](build/13_linker_startup.md)

**Kısım IV — Temel Çevre Birimleri**

- [Bölüm 14 — RCC: Saat Ağacı ve Çevre Birimi Saatleri](build/14_rcc.md)
- [Bölüm 15 — GPIO Sürücüsü ve Sürücü Tasarımı](build/15_gpio.md)
- [Bölüm 16 — İstisnalar, Kesmeler ve NVIC](build/16_nvic.md)
- [Bölüm 17 — EXTI: Harici Kesmeler](build/17_exti.md)
- [Bölüm 18 — SysTick ile Zaman Tabanı](build/18_systick.md)

## Bu Repo Nasıl Çalışır?

| Yer | Ne var? |
|---|---|
| `chapters/` | Bölümlerin kaynağı. Düzenleme burada yapılır. |
| `book.toml` | Bölüm sırası ve karta/araçlara bağlı değerler. Bölümlerde `{{grup.isim}}` olarak geçer. |
| `code/` | Bölümlerin kaynak kodları (her bölüm kendi klasöründe, `make` ile derlenir). |
| `images/` | Görseller. Terminal görüntüleri `tools/*_shots.py`, belge alıntıları `tools/*_doc_shots.py` ile üretilir. |
| `build/` | Otomatik üretilen, okunacak kitap. Elle düzenlenmez. |
| `CLAUDE.md` | Yazım kuralları ve yeni bölüm ekleme adımları |

```bash
python tools/book.py check     # kitaba eklenmemiş not, kırık link, eski build var mı?
python tools/book.py build     # build/ klasörünü, görüntüleri ve PDF'i üret
python tools/book.py pdf 3     # sadece Bölüm 3'ün kontrol PDF'i (build/review/)
python tools/book.py renumber  # araya bölüm eklendiyse numaraları yeniden düzenle
```
