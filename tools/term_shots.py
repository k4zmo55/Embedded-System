"""Linux terminal görünümlü PNG ekran görüntüleri üretir.

Satır biçimi: her satır [(metin, renk), ...] listesidir.
Sürüm, kart adı gibi değerler book.toml'den V("grup.isim") ile okunur.
Çıktı klasörü: komut satırında verilirse o, verilmezse betiğin set_default_out() ile seçtiği klasör.

Gerçek komut çıktısı kullanmak için run() bir komutu çalıştırıp satırlarını döndürür;
böylece görüntüdeki boyutlar, adresler ve semboller kodun kendisinden gelir.
"""
import os
import subprocess
import sys
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, str(Path(__file__).resolve().parent))
from book import ROOT, load_config  # noqa: E402

OUT = sys.argv[1] if len(sys.argv) > 1 else None
_VARS = load_config()[1]


def V(key):
    """book.toml'deki [vars] değeri, ör. V("board.mcu")."""
    return _VARS[key]


def set_default_out(path):
    global OUT
    if OUT is None:
        OUT = str(ROOT / path)
    os.makedirs(OUT, exist_ok=True)


FONT = ImageFont.truetype(r"C:\Windows\Fonts\consola.ttf", 20)
FONT_B = ImageFont.truetype(r"C:\Windows\Fonts\consolab.ttf", 20)
TITLE_FONT = ImageFont.truetype(r"C:\Windows\Fonts\consola.ttf", 16)

BG = (30, 30, 36)
BAR = (52, 52, 60)
FG = (220, 220, 220)
DIM = (130, 135, 145)
GREEN = (120, 220, 110)
BLUE = (110, 170, 255)
YELLOW = (240, 200, 90)
CYAN = (100, 215, 215)
RED = (255, 110, 100)
MAGENTA = (210, 140, 230)
ORANGE = (255, 160, 80)

USER = "mehmet@ubuntu"


def host(cmd, path="~/stm32"):
    """Host PC'deki Ubuntu terminali istemi."""
    return [(USER, GREEN), (":", FG), (path, BLUE), ("$ ", FG), (cmd, FG)]


def gdb(cmd):
    """arm-none-eabi-gdb istemi."""
    return [("(gdb) ", YELLOW), (cmd, FG)]


def t(text, color=FG):
    return [(text, color)]


def note(text, color=FG, ann=""):
    """Satır + sağında macenta açıklama (<-- ...)."""
    return [(text, color), (ann, MAGENTA)] if ann else [(text, color)]


def run(cmd, cwd=None):
    """Komutu çalıştırıp çıktısını satır listesi olarak döndürür (görüntüye gerçek çıktı koymak için)."""
    r = subprocess.run(cmd, cwd=cwd or ROOT, shell=isinstance(cmd, str), capture_output=True,
                       text=True, encoding="utf-8", errors="replace")
    if r.returncode:
        raise RuntimeError(f"{cmd} başarısız:\n{r.stdout}\n{r.stderr}")
    return [ln.rstrip() for ln in (r.stdout + r.stderr).replace("\r", "").split("\n") if ln.strip()]


def render(name, title, lines, min_cols=72):
    cw = FONT.getbbox("M")[2]
    lh = 27
    cols = max([min_cols] + [sum(len(s) for s, _ in ln) for ln in lines])
    pad_x, pad_y, bar_h = 22, 18, 36
    w = pad_x * 2 + cols * cw
    h = bar_h + pad_y * 2 + lh * len(lines)

    # Gölge için kenar boşluklu tuval
    m = 14
    img = Image.new("RGB", (w + 2 * m, h + 2 * m), (255, 255, 255))
    d = ImageDraw.Draw(img)
    d.rounded_rectangle((m + 3, m + 5, m + w + 3, m + h + 5), 12, fill=(205, 205, 210))
    d.rounded_rectangle((m, m, m + w, m + h), 12, fill=BG)
    d.rounded_rectangle((m, m, m + w, m + bar_h + 12), 12, fill=BAR)
    d.rectangle((m, m + bar_h, m + w, m + bar_h + 12), fill=BG)

    for i, c in enumerate([(255, 95, 87), (254, 188, 46), (40, 200, 64)]):
        cx = m + 20 + i * 22
        d.ellipse((cx - 6, m + bar_h / 2 - 6, cx + 6, m + bar_h / 2 + 6), fill=c)
    tw = d.textlength(title, font=TITLE_FONT)
    d.text((m + (w - tw) / 2, m + bar_h / 2 - 9), title, font=TITLE_FONT, fill=(200, 200, 205))

    y = m + bar_h + pad_y
    for ln in lines:
        x = m + pad_x
        for seg, color in ln:
            font = FONT_B if color in (YELLOW, GREEN) else FONT
            d.text((x, y), seg, font=font, fill=color)
            x += len(seg) * cw
        y += lh

    path = os.path.join(OUT, name)
    img.save(path, optimize=True)
    print(path, img.size)
