# Embedded System

**ARM Cortex-M4 ve STM32F407 ile Register Seviyesinde Gömülü Yazılım**

<!-- Bu dosya otomatik üretildi (python tools/book.py build). Elle düzenleme. -->

Gömülü yazılıma sıfırdan başlayanlar için adım adım bir rehber: gömülü C'den Cortex-M mimarisine, linker script ve startup kodundan register seviyesinde GPIO, kesme, zamanlayıcı, UART, SPI, I2C, CAN ve DMA sürücülerine, FreeRTOS'a ve mülakat hazırlığına kadar.

📖 <b>Okumak için:</b> [build/README.md](build/README.md) (bölüm bölüm) · [Embedded_System.md](build/Embedded_System.md) (tek parça) · [Embedded_System.pdf](build/Embedded_System.pdf)

## İçindekiler

- [Önsöz](build/00_preface.md)

**Kısım I — Başlarken**

- [Bölüm 1 — Gömülü Sistemlere Giriş ve Geliştirme Ortamı](build/01_introduction.md)
- [Bölüm 2 — Datasheet ve Reference Manual Okumak](build/02_reading_datasheets.md)

**Kısım II — Gömülü Sistemler için C**

- [Bölüm 3 — Veri Tipleri, Sayı Sistemleri ve Bellekte Gösterim](build/03_data_types.md)
- [Bölüm 4 — Bit Düzeyinde İşlemler](build/04_bitwise_operations.md)
- [Bölüm 5 — `volatile`, `const`, `static`, `extern`: Anahtar Kelimeler ve Bellek](build/05_keywords.md)
- [Bölüm 6 — İşaretçiler ve Fonksiyon İşaretçileri](build/06_pointers.md)
- [Bölüm 7 — Struct, Union, Bit-field ve Register Haritalama](build/07_structs.md)
- [Bölüm 8 — Bellek Yönetimi: Stack, Heap ve Statik Bellek](build/08_memory.md)
- [Bölüm 9 — Önişlemci, Makrolar ve Inline Fonksiyonlar](build/09_preprocessor.md)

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
