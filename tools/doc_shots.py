"""Datasheet / reference manual sayfalarından alıntı görselleri üretir.

PDF'ler sources/datasheets/ altındadır (git'e gönderilmez). PDF yoksa görsel atlanır,
images/ altındaki mevcut PNG olduğu gibi kalır.

Koordinatlar PDF noktasıdır (1/72 inç), sol üst köşe (0, 0), y aşağı doğru artar.
Bir sayfada kırpılacak yeri bulmak için:

    python tools/doc_shots.py view rm0090 187            # ızgaralı sayfa → build/.cache/view/
    python tools/doc_shots.py find rm0090 187 "GPIOx_MODER"   # metnin kutusu

Bölüm betiklerinde (tools/<konu>_doc_shots.py):

    from doc_shots import crop, box, row, hl, num, set_default_out
    set_default_out("images/gpio")
    crop("rm_gpio_moder.png", "rm0090", 283, (50, 90, 545, 330),
         marks=[box("Reset value"), num(1, 60, 120)])
"""
import os
import sys
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, str(Path(__file__).resolve().parent))
from book import ROOT  # noqa: E402

SRC = ROOT / "sources" / "datasheets"
OUT = sys.argv[1] if len(sys.argv) > 1 and __name__ != "__main__" else None

# kısa ad → (dosya, kitapta kullanılan künye)
DOCS = {
    "rm0090": ("rm0090.pdf", "RM0090 Rev 22 (STM32F405/407 Reference Manual)"),
    "ds8626": ("ds8626_stm32f407vg.pdf", "DS8626 Rev 12 (STM32F405xx/407xx Datasheet)"),
    "pm0214": ("pm0214.pdf", "PM0214 Rev 10 (STM32 Cortex-M4 Programming Manual)"),
    "um1472": ("um1472_discovery.pdf", "UM1472 Rev 9 (STM32F4DISCOVERY User Manual)"),
    "es0182": ("es0182_errata.pdf", "ES0182 Rev 19 (STM32F405/407 Errata Sheet)"),
    "mb997": ("mb997_schematic.pdf", "MB997 E-01 şematiği (STM32F407G-DISC1)"),
    "dui0553": ("dui0553_cortex_m4_dgug.pdf", "Arm DUI 0553B (Cortex-M4 Devices Generic User Guide)"),
    "an4013": ("an4013_timers.pdf", "AN4013 Rev 14 (Introduction to timers for STM32)"),
    "an4031": ("an4031_dma.pdf", "AN4031 Rev 3 (Using the STM32F2/F4/F7 DMA controller)"),
    "an2606": ("an2606_bootloader.pdf", "AN2606 Rev 70 (STM32 system memory boot mode)"),
    "an4488": ("an4488_hw_dev.pdf", "AN4488 Rev 7 (Getting started with STM32F4 hardware)"),
    "lis3dsh": ("lis3dsh.pdf", "LIS3DSH Datasheet DocID022405 Rev 3"),
    "n1570": ("n1570_c11.pdf", "ISO/IEC 9899:201x (C11) taslağı N1570"),
    "aapcs32": ("aapcs32.pdf", "Arm IHI 0042 AAPCS32 (Procedure Call Standard for the Arm Architecture), 2024Q3"),
}

RED = (215, 30, 40)
YELLOW_HL = (255, 230, 0, 90)
_cache = {}


def set_default_out(path):
    global OUT
    if OUT is None:
        OUT = str(ROOT / path)
    os.makedirs(OUT, exist_ok=True)


def _doc(key):
    import pypdfium2 as pdfium
    if key not in _cache:
        path = SRC / DOCS[key][0]
        _cache[key] = pdfium.PdfDocument(str(path)) if path.exists() else None
    return _cache[key]


def find(key, page, text, nth=None):
    """Sayfadaki metnin kutularını [(x0, y0, x1, y1)] olarak döndürür (sol üst orijin)."""
    pg = _doc(key)[page - 1]
    rot = pg.get_rotation()
    # get_width/height döndürülmüş (görünen) boyutu verir; karakter kutuları döndürülmemiş sayfadadır
    w, h = (pg.get_height(), pg.get_width()) if rot in (90, 270) else (pg.get_width(), pg.get_height())
    tp = pg.get_textpage()
    out = []
    s = tp.search(text, match_case=True)
    while (r := s.get_next()) is not None:
        idx, cnt = r
        boxes = [tp.get_charbox(i) for i in range(idx, idx + cnt)]
        boxes = [b for b in boxes if b[2] > b[0]]
        if boxes:
            x0, y0 = min(b[0] for b in boxes), h - max(b[3] for b in boxes)
            x1, y1 = max(b[2] for b in boxes), h - min(b[1] for b in boxes)
            if rot == 90:
                x0, y0, x1, y1 = h - y1, x0, h - y0, x1
            elif rot == 270:
                x0, y0, x1, y1 = y0, w - x1, y1, w - x0
            out.append((x0, y0, x1, y1))
    return out if nth is None else out[nth]


# --- işaretler ---------------------------------------------------------------

def box(target, nth=0, pad=2.5):
    """Kırmızı çerçeve: target bir metin (aranır) ya da (x0, y0, x1, y1)."""
    return ("box", target, nth, pad)


def hl(target, nth=0, pad=1.5):
    """Sarı fosforlu kalem."""
    return ("hl", target, nth, pad)


def row(target, x0, x1, nth=0, pad=3.0, dy=(0, 0)):
    """Tablo satırı çerçevesi: target metninin yüksekliğinde, x0..x1 genişliğinde.
    dy=(üst, alt) çok satırlı hücreler için çerçeveyi yukarı/aşağı uzatır."""
    return ("row", target, nth, pad, x0, x1, dy)


def num(n, x, y):
    """(x, y) noktasına kırmızı daire içinde numara (metinde ① ② diye açıklanır)."""
    return ("num", n, x, y)


def _resolve(key, page, target, nth, pad):
    if isinstance(target, str):
        hits = find(key, page, target)
        if len(hits) <= nth:
            raise ValueError(f"{key} s.{page}: '{target}' bulunamadı ({len(hits)} sonuç)")
        x0, y0, x1, y1 = hits[nth]
    else:
        x0, y0, x1, y1 = target
    return x0 - pad, y0 - pad, x1 + pad, y1 + pad


def _render(key, page, rect, marks=(), scale=3.0):
    """Sayfa bölgesini işaretleriyle birlikte PIL görüntüsü olarak döndürür (PDF yoksa None)."""
    pdf = _doc(key)
    if pdf is None:
        return None
    pg = pdf[page - 1]
    img = pg.render(scale=scale).to_pil().convert("RGBA")
    if rect is None:
        rect = (0, 0, pg.get_width(), pg.get_height())
    over = Image.new("RGBA", img.size, (0, 0, 0, 0))
    d = ImageDraw.Draw(over)
    font = ImageFont.truetype(r"C:\Windows\Fonts\arialbd.ttf", int(9 * scale))
    for m in marks:
        if m[0] == "row":
            _, target, nth, pad, rx0, rx1, dy = m
            _, y0, _, y1 = _resolve(key, page, target, nth, pad)
            d.rounded_rectangle((rx0 * scale, (y0 - dy[0]) * scale, rx1 * scale, (y1 + dy[1]) * scale),
                                radius=int(2 * scale), outline=RED, width=max(2, int(0.9 * scale)))
        elif m[0] in ("box", "hl"):
            x0, y0, x1, y1 = (v * scale for v in _resolve(key, page, *m[1:]))
            if m[0] == "box":
                d.rounded_rectangle((x0, y0, x1, y1), radius=int(2 * scale), outline=RED,
                                    width=max(2, int(0.9 * scale)))
            else:
                d.rectangle((x0, y0, x1, y1), fill=YELLOW_HL)
        else:
            _, n, x, y = m
            r = 7 * scale
            cx, cy = x * scale, y * scale
            d.ellipse((cx - r, cy - r, cx + r, cy + r), fill=RED)
            d.text((cx, cy), str(n), font=font, fill="white", anchor="mm")
    img = Image.alpha_composite(img, over).convert("RGB")
    x0, y0, x1, y1 = (int(v * scale) for v in rect)
    return img.crop((x0, y0, x1, y1))


def _save(name, img, width=None):
    if width and img.width > width:
        img = img.resize((width, int(img.height * width / img.width)), Image.LANCZOS)
    # İnce gri çerçeve: alıntının sayfadan kesildiği belli olsun
    framed = Image.new("RGB", (img.width + 2, img.height + 2), (170, 175, 185))
    framed.paste(img, (1, 1))
    path = os.path.join(OUT, name)
    framed.save(path, optimize=True)
    print(path, framed.size)


def crop(name, key, page, rect, marks=(), scale=3.0, width=None):
    """Sayfa bölgesini kırpıp işaretleri çizer ve OUT/name olarak kaydeder.
    rect: (x0, y0, x1, y1) nokta, None ise bütün sayfa."""
    img = _render(key, page, rect, marks, scale)
    if img is None:
        print(f"  atlandı (PDF yok): {name}")
        return
    _save(name, img, width)


def stack(name, parts, scale=3.0, gap=10, width=None):
    """Birden fazla kırpıntıyı alt alta birleştirir; aralarına kesik çizgi konur.
    parts: [(key, page, rect, marks), ...]. Ör. tablo başlığı + uzaktaki bir satır."""
    imgs = [_render(k, p, r, m, scale) for k, p, r, m in parts]
    if any(i is None for i in imgs):
        print(f"  atlandı (PDF yok): {name}")
        return
    w = max(i.width for i in imgs)
    g = int(gap * scale / 3)
    out = Image.new("RGB", (w, sum(i.height for i in imgs) + g * (len(imgs) - 1)), "white")
    d = ImageDraw.Draw(out)
    y = 0
    for k, im in enumerate(imgs):
        out.paste(im, (0, y))
        y += im.height
        if k < len(imgs) - 1:
            for x in range(0, w, 16):
                d.line((x, y + g // 2, x + 8, y + g // 2), fill=(150, 150, 160), width=2)
            y += g
    _save(name, out, width)


def cite(key, page, what=""):
    """Görselin altına yazılacak künye metni."""
    return f"Kaynak: {DOCS[key][1]}{', ' + what if what else ''}, s. {page}"


# --- yazarken kullanılan yardımcılar ------------------------------------------

def view(key, page, scale=1.6):
    """Sayfayı 50 noktalık ızgarayla build/.cache/view/ altına çizer (kırpma yeri seçmek için)."""
    pg = _doc(key)[page - 1]
    img = pg.render(scale=scale).to_pil().convert("RGB")
    d = ImageDraw.Draw(img)
    font = ImageFont.truetype(r"C:\Windows\Fonts\arial.ttf", 11)
    w, h = pg.get_width(), pg.get_height()
    for v in range(0, int(max(w, h)) + 1, 25):
        c = (255, 0, 0) if v % 100 == 0 else ((0, 140, 255) if v % 50 == 0 else (200, 220, 255))
        if v <= w:
            d.line((v * scale, 0, v * scale, h * scale), fill=c, width=1)
            if v % 50 == 0:
                d.text((v * scale + 2, 2), str(v), font=font, fill=c)
        if v <= h:
            d.line((0, v * scale, w * scale, v * scale), fill=c, width=1)
            if v % 50 == 0:
                d.text((2, v * scale + 2), str(v), font=font, fill=c)
    out = ROOT / "build" / ".cache" / "view"
    out.mkdir(parents=True, exist_ok=True)
    path = out / f"{key}_p{page}.png"
    img.save(path)
    print(path)


if __name__ == "__main__":
    cmd, key, page = sys.argv[1], sys.argv[2], int(sys.argv[3])
    if cmd == "view":
        view(key, page)
    elif cmd == "find":
        for b in find(key, page, sys.argv[4]):
            print("(%.1f, %.1f, %.1f, %.1f)" % b)
