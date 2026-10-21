# Embedded System Kitabı — Çalışma Kuralları

Bu repo, ARM Cortex-M4 (STM32F407, STM32F4DISCOVERY kartı) üzerinde register seviyesinde gömülü yazılımı sıfırdan öğreten ve gömülü yazılım mülakatlarına hazırlayan Türkçe bir kitaptır. Hedef okur: gömülü yazılıma yeni başlayan biri. Altyapı ve yazım düzeni `../embedded_linux_course` kitabıyla aynıdır.

## Yapı

| Yer | Görev |
|---|---|
| `chapters/NN_isim.md` | Bölüm kaynakları. Bütün düzenlemeler burada yapılır. |
| `book.toml` | Bölüm sırası (`[[book.parts]]`) ve karta/araçlara/belgelere bağlı değerler (`[vars.*]`). |
| `plan/toc_plan.md` | Kitabın içindekiler planı. Yeni bölüme başlamadan önce buna bak; plan değişirse güncelle. |
| `plan/progress.md` | İlerleme kaydı: hangi bölüm bitti/onaylandı, sıradaki adım. Oturum başında oku, her bölümden sonra güncelle. |
| `tools/link_chapter.py` | Yeni bölümü `book.toml`'deki var olan bir kısma ekler, önceki bölümlerdeki düz "Bölüm N" referanslarını linke çevirir, önsöz haritasını günceller |
| `tools/docpage.py` | `sources/text/` içinde regex arayıp PDF sayfa numarasını verir |
| `tools/contact_sheet.py` | Kontrol PDF'ini 6 sayfalık özet görüntülere çevirir (`build/.cache/chN_sheetK.png`) |
| `code/NN_isim/` | Bölümün kaynak kodu. `code/drivers/` kitap boyunca büyüyen sürücü kütüphanesi. |
| `images/<konu>/` | Görseller. Terminal görüntüleri `tools/<konu>_shots.py`, belge alıntıları `tools/<konu>_doc_shots.py` ile üretilir. |
| `build/` | `python tools/book.py build` çıktısı. Elle düzenlenmez. `build/review/` bölüm bölüm kontrol PDF'leri. |
| `tools/book.py` | `check`, `build`, `pdf N`, `renumber` komutları |
| `tools/doc_shots.py` | PDF'ten alıntı kırpma: `view` (ızgaralı sayfa), `find` (metnin koordinatı), `crop`, `box`, `hl`, `num`, `cite` |
| `sources/datasheets/` | Git'e gönderilmeyen resmî belgeler (RM0090, DS8626, PM0214, UM1472, ES0182, MB997 şematiği, AN'ler). `sources/text/` aynı belgelerin sayfa işaretli metni (grep ile register/şekil aramak için). |

## İş akışı

- Bölümler sırayla yazılır. Her bölüm bitince `python tools/book.py pdf N` ile `build/review/Embedded_System_Bolum_NN.pdf` üretilir ve kullanıcıya kontrol için verilir. Kullanıcının düzeltmeleri işlenmeden sonraki bölüme geçilmez.
- Yeni bölüm: `chapters/NN_ingilizce_isim.md` (dosya adı İngilizce, snake_case), `book.toml`'e ekle, araya girdiyse `python tools/book.py renumber`. Önsözdeki <b>Kitabın Haritası</b> tablosunu güncelle.
- Bitiş ölçütü: `python tools/book.py build` → `Kitap: N bölüm, sorun yok.`

## Ortam notları (Windows)

- Git Bash heredoc'ları (`python - <<'EOF'`) kaçış dizilerini (`\n`, `\r`, `\t`, `\a`) bozuyor. Dosya değiştiren Python betiklerini Write aracıyla scratchpad'e yazıp oradan çalıştır, ya da Edit aracını kullan.
- `make` = `mingw32-make`; make'in hazır `CC=cc` değeri yüzünden Makefile'larda `CC ?= gcc` değil `CC = gcc` yaz. `/dev/null` yok: sadece uyarı görmek için `-fsyntax-only`.
- Host'ta (Windows gcc) `long` 4 byte'tır, Ubuntu x86-64'te 8. Platforma bağlı çıktıyı terminal görüntüsüne koyma; ARM'a ait bilgiyi `arm-none-eabi-gcc -dM -E` veya `objdump` ile göster.

## Kod kuralları

- Hedef: STM32F407VGT6, HAL ve CubeMX yok. Register erişimi önce elle adresle (ilk bölümler), [Bölüm 7]'den sonra kendi `code/drivers/stm32f407xx.h` başlığımızla.
- Kitaptaki her kod `code/` altında derlenebilir olmalı: `arm-none-eabi-gcc -Wall -Wextra` uyarısız derlenir. Host'ta çalışan C örnekleri (Kısım II) `gcc` ile derlenip çalıştırılır ve gerçek çıktısı görüntüye konur.
- Terminal görüntülerinde mümkünse gerçek çıktı kullanılır (`term_shots.run()`): `size`, `objdump`, `nm`, host programlarının çıktısı. Kartta çalışan şeylerin çıktısı (OpenOCD, GDB, UART) temsilidir.
- Yorumlar Türkçe, dosya başında ne yaptığını ve nasıl derlendiğini anlatan blok yorum. Register adları ve bit adları RM0090'daki gibi (`RCC_AHB1ENR`, `GPIODEN`).
- Her register işleminin yanında hangi bit/alan olduğunu söyleyen kısa yorum.

## Belge alıntıları (kitabın imzası)

- Okur datasheet okumayı öğrenmeli: her çevre birimi bölümünde ilgili RM0090 blok şeması, register tablosu ve bit açıklaması <b>alıntılanır</b>, önemli yerleri `box()`/`num()` ile işaretlenir ve metinde ①②③ sırasıyla açıklanır.
- Akış: <b>Belgeden oku → Hesapla → Kodla → Doğrula</b>.
- Alıntının altına künye yazılır: `doc_shots.cite()` biçiminde, ör. `Kaynak: RM0090 Rev 22, Figure 21, s. 216`. Belge sürümleri `book.toml` `[vars.docs]`'ta.
- Yer bulmak için: `grep -n "GPIOx_MODER" sources/text/rm0090.txt` → sayfa; `python tools/doc_shots.py view rm0090 <sayfa>` → ızgaralı görüntü (`build/.cache/view/`); koordinatları oradan seç.
- Kart revizyon farklarına dikkat: MB997 G01'de ivmeölçer IIS2DLPC, ses çipi WM8904; eski revizyonlarda LIS3DSH ve CS43L22. Kod iki durumu da desteklemeli (WHO_AM_I / chip ID ile).

## Yazım kuralları

- Dil Türkçe, okura "sen" diye hitap. Kısa, net cümleler. Sohbet ifadeleri yok.
- Her bölüm şu düzende:
  ```
  # Bölüm N — Başlık

  > <b>Bu bölümde:</b>
  > - ... (neler öğrenilecek)
  >
  > <b>Ön koşul:</b> [Bölüm X](0X_...md) — ...

  ---

  ## N.1 ...
  ...
  ## N.k Özet
  ## N.k+1 Karşılaşılabilecek Problemler   (Belirti | Sebep | Çözüm tablosu)
  ## N.k+2 Mini Proje
  ## N.k+3 Teorik Değerlendirme Soruları    (cevap anahtarı en sonda)
  ## N.k+4 Uygulamalı Lab ve Kodlama Soruları (çözümler code/NN_isim/lab/)
  ## N.k+5 Mülakat Soruları ve Cevapları
  ## N.k+6 Kaynakça
  ```
- Lab çözümleri sorunun hemen altında `<b>Çözüm:</b>` ile verilir. `<details>` kullanma: PDF'te kapalı (gizli) basılır.
- GCC/ld mesajlarındaki `` `isim' `` tırnaklarını metne kopyalama: tek backtick satırın geri kalanını bozar (ör. `</b>`'yi yutar). Metinde 'isim' yaz; aynen göstermek gerekiyorsa terminal görüntüsü kullan.
- Tablo hücresinde `|` gerekiyorsa `<code>&#124;=</code>` yaz; `\|` PDF'te ters bölüyle görünür.
- Mülakat soruları: soru → <b>İdeal cevap</b> → <b>Sık yapılan hata</b> → (varsa) <b>Mülakatçı neyi ölçüyor?</b>. Canlı kodlama sorularında çözüm kodu ve karmaşıklık/kenar durum tartışması.
- Alt başlıklar `## N.x`, `### N.x.y`; adımlar `### Adım 1 — ...`. "Bölüm" kelimesi sadece bölümler için; alt başlıklara `[4.5](#45-...)` biçiminde link.
- Bölüm ve başlık referansları <b>her zaman link</b>. Büyük <b>İ</b> ile başlayan başlığa link verme (slug'ı bozuk çıkar). Henüz yazılmamış bölüme link verilemez; düz metin "Bölüm 14" yaz, bölüm yazılınca linke çevir.
- Vurgu `<b>...</b>`, kod `` `...` ``, kutular GitHub alert'leri: `> [!NOTE]`, `[!TIP]`, `[!IMPORTANT]`, `[!WARNING]`, `[!CAUTION]`.
- Kod blokları dil etiketli: ```` ```c ````, ```` ```bash ````, ```` ```make ````, ```` ```ld ````, ```` ```asm ````, GDB/OpenOCD çıktısı ```` ```text ````. Mermaid kullanma; diyagramlar metin.
- Host komutları hem terminal görüntüsü hem kopyalanabilir kod bloğu olarak verilir. Görüntülerin temsili olduğu önsözde yazılı; bölümde gerekiyorsa NOTE ile hatırlat.
- Görsel yolları `../images/...`, alt metin açıklayıcı. PDF'te görseller en çok 135 mm yüksekliğe sığdırılır; tam sayfa yüksekliği gereken uzun şekillerin (blok şeması gibi) dosya adı `_full.png` ile bitmeli.
- Kaynak gösterilen görseller (RM, DS, UM, Arm belgeleri) olduğu gibi kalır, sadece işaret eklenir; künyesi altına yazılır.
