"""Yeni bölümü book.toml'e ekler ve önceki bölümlerdeki düz 'Bölüm N' referanslarını linke çevirir.

Kullanım: python tools/link_chapter.py N dosya.md "Kısım başlığı (mevcut)"
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
n, fname, part = int(sys.argv[1]), sys.argv[2], sys.argv[3]

# book.toml: kısmın chapters listesine ekle
toml = (ROOT / "book.toml").read_bytes().decode("utf-8")
m = re.search(r'title = "' + re.escape(part) + r'"\nchapters = \[([^\]]*)\]', toml)
if m and fname not in m.group(1):
    new = m.group(1) + f', "{fname}"'
    toml = toml[:m.start(1)] + new + toml[m.end(1):]
    (ROOT / "book.toml").write_bytes(toml.encode("utf-8"))
    print("book.toml güncellendi")

link = f"[Bölüm {n}]({fname})"
pat = re.compile(rf"(?<!\[)(?<![\w/])Bölüm {n}(?![0-9\]]|\.\d)")
for p in sorted((ROOT / "chapters").glob("*.md")):
    if p.name == fname:
        continue
    s = p.read_bytes().decode("utf-8")
    out, count = [], 0
    in_code = False
    for line in s.split("\n"):
        if line.lstrip().startswith("```"):
            in_code = not in_code
        if not in_code and not line.startswith("#") and "Kaynakça" not in line:
            # kaynakça satırlarındaki "Bölüm 4" (başka belgelerin bölümleri) atlanır
            if not re.search(r"<i>.*</i>|Yiu|Noviello|White|Gbati|Kernighan|Linden|Datasheet|Manual|RM0090|PM0214|DS8626|UM1472|AAPCS|N1570|docs\.|Reset and clock|Tablo makine tiplerini", line):
                line, k = pat.subn(link, line)
                count += k
        out.append(line)
    if count:
        p.write_bytes("\n".join(out).encode("utf-8"))
        print(p.name, count)

# önsöz haritası: "| | N. Başlık |" satırını linke çevir
pre = ROOT / "chapters" / "00_preface.md"
s = pre.read_bytes().decode("utf-8")
s2 = re.sub(rf"\| ({n}\. [^|\[]+?) \|", lambda mm: f"| [{mm.group(1)}]({fname}) |", s, count=1)
if s2 != s:
    pre.write_bytes(s2.encode("utf-8"))
    print("önsöz haritası güncellendi")
