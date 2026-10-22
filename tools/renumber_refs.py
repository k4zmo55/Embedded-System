"""Plan değişince (bölümler birleşince/kayınca) düz metin "Bölüm N" ileri referanslarını
yeni numaralara çevirir. Link verilmiş referanslar ([Bölüm N](...)) için book.py renumber kullan.

Kullanım:
  python tools/renumber_refs.py            değişiklikleri sadece listeler
  python tools/renumber_refs.py --apply    uygular

Eşleme aşağıdaki MAP'te: eski numara -> yeni numara. "Bölüm 4.5" gibi noktalı (alt bölüm
veya başka belgenin bölümü) referanslar ve kitap/belge künyesi satırları atlanır.
"""
import re
import sys
sys.stdout.reconfigure(encoding="utf-8", errors="replace")
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

# 2026-10-22: Bölüm 2 (proje dosyaları: make, CMake, linker, startup) eklendi; eski 2..32 bir
# kaydı. Eski 33 (Make/CMake) kaldırıldı: GCC bayrakları yeni 12'ye (derleme süreci) taşındı.
# (Önceki eşleme, 2026-10-21: eski 11+12 -> 11, eski 13+14 -> 12, 15.. -> 13..)
MAP = {1: 1}
MAP.update({n: n + 1 for n in range(2, 33)})
MAP.update({33: 12, 34: 34, 35: 35, 36: 36})
SKIP_FILES = ("02_build_system", "buildsys")      # yeni bölümün dosyaları zaten yeni numaralı

NUM = r"\d+(?![.\d])"
SEP = r"(?:\s*(?:,|ve|–|-)\s*)"
PAT = re.compile(rf"(?<!\[)Bölüm ({NUM}(?:{SEP}{NUM})*)('\w+)?")
SKIP_LINE = re.compile(r"<i>.*</i>|Yiu|Kernighan|Linden|Reek|Barr|Beningo|Noviello|White|"
                       r"RM0090|PM0214|DS8626|UM1472|AAPCS|IHI 0042|N1570|docs\.|belgenin|F42x|STM32F405/407")

# Sayının okunuşunun son kelimesi: (son ünlü kalın mı, sert ünsüzle mi bitiyor, ünlüyle mi bitiyor)
_ONES = {1: "bir", 2: "iki", 3: "üç", 4: "dört", 5: "beş", 6: "altı", 7: "yedi", 8: "sekiz", 9: "dokuz"}
_TENS = {1: "on", 2: "yirmi", 3: "otuz", 4: "kırk", 5: "elli"}


def _last_word(n):
    return _ONES[n % 10] if n % 10 else _TENS[n // 10 % 10]


def inflect(n, suffix):
    """'de, 'da, 'te, 'ta, 'den..., 'deki..., 'e/'a/'ye/'ya eklerini n'nin okunuşuna uydurur."""
    w = _last_word(n)
    back = [c for c in w if c in "aeıioöuü"][-1] in "aıou"
    hard = w[-1] in "çfhkpsşt"
    vowel_end = w[-1] in "aeıioöuü"
    a = "a" if back else "e"
    body = suffix[1:]
    m = re.match(r"^[dt][ae](n|ki)?(.*)$", body)
    if m:                                             # bulunma / ayrılma / -ki
        ki = m.group(1) or ""
        if ki == "ki":
            return "'" + ("t" if hard else "d") + a + "ki" + m.group(2)
        return "'" + ("t" if hard else "d") + a + ki + m.group(2)
    m = re.match(r"^y?[ae]$", body)
    if m:                                             # yönelme
        return "'" + ("y" if vowel_end else "") + a
    return suffix


def convert(m):
    text = m.group(1)
    parts = re.split(rf"({SEP})", text)              # sayı, ayraç, sayı, ...
    nums = [int(p) for p in parts[0::2]]
    seps = parts[1::2]
    groups = []                                      # [(a, b)] aralık ya da tek sayı (a == b)
    i = 0
    while i < len(nums):
        if i < len(seps) and seps[i].strip() in ("–", "-"):
            groups.append((MAP.get(nums[i], nums[i]), MAP.get(nums[i + 1], nums[i + 1])))
            i += 2
        else:
            groups.append((MAP.get(nums[i], nums[i]),) * 2)
            i += 1
    uniq = []
    for g in groups:
        if g not in uniq:
            uniq.append(g)
    fmt = [f"{a}" if a == b else f"{a}–{b}" for a, b in uniq]
    body = fmt[0] if len(fmt) == 1 else ", ".join(fmt[:-1]) + " ve " + fmt[-1]
    suffix = m.group(2) or ""
    if suffix:
        suffix = inflect(uniq[-1][1], suffix)
    out = f"Bölüm {body}{suffix}"
    if len(uniq) == len(groups) and [x for g in groups for x in ([g[0]] if g[0] == g[1] else list(g))] == nums:
        return m.group(0)                            # numaralar değişmedi
    return out


def files():
    yield from sorted((ROOT / "chapters").glob("*.md"))
    for ext in ("*.c", "*.h", "*.S", "Makefile", "*.ld"):
        yield from sorted((ROOT / "code").rglob(ext))
    yield from sorted((ROOT / "tools").glob("*_shots.py"))


def main():
    apply = "--apply" in sys.argv
    total = 0
    for p in files():
        if any(k in str(p) for k in SKIP_FILES):
            continue
        text = p.read_text(encoding="utf-8")
        out, changed = [], 0
        in_code = False
        for line in text.split("\n"):
            if p.suffix == ".md" and line.lstrip().startswith("```"):
                in_code = not in_code
            heading = p.suffix == ".md" and line.startswith("#")   # başlıkları renumber düzeltti
            if not SKIP_LINE.search(line) and not heading:
                new = PAT.sub(convert, line)
                if new != line:
                    changed += 1
                    print(f"{p.relative_to(ROOT)}: {line.strip()[:110]}\n    -> {new.strip()[:110]}")
                    line = new
            out.append(line)
        if changed and apply:
            p.write_text("\n".join(out), encoding="utf-8")
        total += changed
    print(f"{total} satır {'değişti' if apply else 'değişecek'}")


if __name__ == "__main__":
    main()
