"""Kontrol PDF sayfalarını 6 sayfalık özet görüntülere çevirir: python tools/contact_sheet.py N -> build/.cache/chN_sheetK.png"""
import sys
from pathlib import Path

import pypdfium2 as pdfium
from PIL import Image

n = int(sys.argv[1])
root = Path(__file__).resolve().parent.parent
pdf = pdfium.PdfDocument(str(root / "build" / "review" / f"Embedded_System_Bolum_{n:02d}.pdf"))
out = root / "build" / ".cache"
pages = len(pdf)
print("pages", pages)
per = 6
for k in range(0, pages, per):
    imgs = [pdf[i].render(scale=1.1).to_pil() for i in range(k, min(k + per, pages))]
    w, h = imgs[0].size
    sheet = Image.new("RGB", (w * 3, h * 2), "white")
    for j, im in enumerate(imgs):
        sheet.paste(im, ((j % 3) * w, (j // 3) * h))
    path = out / f"ch{n}_sheet{k // per + 1}.png"
    sheet.save(path)
    print(path)
