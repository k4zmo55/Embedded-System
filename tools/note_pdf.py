"""Çalışma notlarının PDF'ini notun kendi klasörüne üretir.

Kullanım:
    python tools/note_pdf.py notes/01_rcc/01_rcc.md [notes/02_gpio/02_gpio.md ...]

book.py'nin dönüştürücüsünü kullanır; çıktı .md'nin yanına yazılır:
notes/01_rcc/01_rcc.md -> notes/01_rcc/01_rcc.pdf
"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import book  # noqa: E402


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 1
    _, flat = book.load_config()
    for arg in sys.argv[1:]:
        md = (book.ROOT / arg).resolve()
        text = book.unlink_outside(book.render_vars(md.read_text(encoding="utf-8"), flat))
        pdf = md.with_suffix(".pdf")
        ok = book.render_pdf(text, md.stem, f"note_{md.stem}", pdf)
        print(f"PDF: {pdf.relative_to(book.ROOT).as_posix()}" if ok else f"PDF üretilemedi: {arg}")
        if not ok:
            return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
