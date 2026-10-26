# Bare-Metal Çalışma Notları

Kitabın yanında tutulan başvuru notları. Her not bir çevre birimini tek yerde toplar:
bare-metal yazım yöntemi, register'lar, hesaplar, yardımcı kod, sorular ve projeler.
Kitap bölümlerinin yerine geçmez; kitaptaki sürücülerin (`code/drivers/`) üstüne kurulur.

Her not kendi klasöründedir: not (`.md`), PDF'i ve kodu (`code/`).

| Klasör | Konu | İçerik |
|---|---|---|
| [01_rcc/](01_rcc/) | RCC: saat ağacı, PLL, bus bölücüler, çevre birimi saatleri, reset sebebi | [01_rcc.md](01_rcc/01_rcc.md), `01_rcc.pdf`, `code/` |
| [02_gpio/](02_gpio/) | GPIO: pin modları, çıkış tipi, hız, pull, atomik yazma, alternate function, kilit | [02_gpio.md](02_gpio/02_gpio.md), `02_gpio.pdf`, `code/` |

Ortak yardımcılar: `common/bm.h` (bit/alan işlemleri, süre sınırlı bekleme, hata kodları).

PDF üretmek: `python tools/note_pdf.py notes/01_rcc/01_rcc.md` → `notes/01_rcc/01_rcc.pdf`
