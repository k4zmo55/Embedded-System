"""Bölüm 12 (derleme süreci ve bellek haritası) için terminal görüntüleri.

Bütün çıktılar gerçektir: kod geçici bir klasöre kopyalanıp derlenir; Windows yolları
Ubuntu'daki karşılıklarına çevrilir.

Kullanım: python tools/buildproc_shots.py [çıktı klasörü]
"""
import re
import shutil
import subprocess
import tempfile
from pathlib import Path

from term_shots import render, host, t, note, set_default_out, FG, DIM, GREEN, YELLOW, CYAN, RED
from book import ROOT

set_default_out("images/buildproc")

CODE = ROOT / "code"
BASE = "~/Embedded_System/code/12_build_process"
MAKE = shutil.which("make") or "mingw32-make"
TMP = Path(tempfile.mkdtemp(prefix="buildproc_"))
shutil.copytree(CODE / "02_build_system" / "template", TMP / "02_build_system" / "template")
WORK = TMP / "12_build_process"
shutil.copytree(CODE / "12_build_process", WORK,
                ignore=shutil.ignore_patterns("build", "*.o", "*.elf", "*.bin", "*.hex", "*.map",
                                              "*.i", "*.s", "*.lst"))


def linux(ln, cwd):
    ln = re.sub(r"C:\\Users\\[^\\]+\\AppData\\Local\\Temp\\(cc\w+)\.o", r"/tmp/\1.o", ln)
    for p in (str(cwd) + "\\", str(cwd) + "/", str(cwd).replace("\\", "/") + "/"):
        ln = ln.replace(p, "")
    return ln.replace("mingw32-make", "make").replace("\t", "  ").rstrip()


def run(cmd, cwd, ok=True):
    r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, encoding="utf-8",
                       errors="replace", shell=isinstance(cmd, str))
    if ok and r.returncode:
        raise RuntimeError(f"{cmd}:\n{r.stdout}\n{r.stderr}")
    return [linux(ln, cwd) for ln in (r.stdout + r.stderr).splitlines() if ln.strip()]


def wrap(ln, color, width=112):
    out = []
    while len(ln) > width:
        cut = ln.rfind(" ", 0, width)
        if cut <= 8:
            cut = width
        out.append(t(ln[:cut] + " \\", color))
        ln = "    " + ln[cut:].lstrip()
    out.append(t(ln, color))
    return out


def colored(lines):
    out = []
    for ln in lines:
        if ln.startswith(("arm-none-eabi-", "make")):
            out += wrap(ln, DIM)
        elif "warning" in ln or "error" in ln:
            out += wrap(ln, RED)
        elif "filename" in ln:
            out.append(t(ln, YELLOW))
        else:
            out += wrap(ln, FG)
    return out


ST = WORK / "stages"
P = f"{BASE}/stages"
TITLE = f"mehmet@ubuntu: {P}"
h = lambda c, p=P: host(c, p)

# 1) Aşamalar: -E, -S, -c
lines = [h("make stages")] + colored(run([MAKE, "stages"], ST))
lines += [h("tail -7 main.i")]
for ln in run("tail -7 main.i", ST):
    lines.append(note(ln, CYAN, "   <-- SCALE_NUM yok, include yok" if "extern" in ln else ""))
lines += [h("grep -A9 '^main:' main.s")]
src = run("grep -A9 '^main:' main.s", ST)
ann = {"bl\tscale".replace("\t", "  "): "   <-- adresi henüz bilinmiyor: sadece ad"}
for ln in src:
    lines.append(note(ln, FG, "   <-- scale'in adresi henüz yok: sadece adı" if "bl" in ln and "scale" in ln else ""))
render("01_stages.png", TITLE, lines)

# 2) Nesne dosyası: section'lar, semboller, relocation
lines = [h("arm-none-eabi-readelf -S main.o | grep -E 'Nr|text|data|bss'")]
for ln in run("arm-none-eabi-readelf -S main.o", ST):
    if re.search(r"Nr\]|\] \.(text|data|bss|rel\.text)", ln):
        lines.append(t(ln, YELLOW if "Nr" in ln else FG))
lines += [h("arm-none-eabi-nm main.o")]
for ln in run("arm-none-eabi-nm main.o", ST):
    lines.append(note(ln, CYAN, "   <-- U: tanımsız, başka dosyada" if " U " in ln else ""))
lines += [h("arm-none-eabi-objdump -dr main.o")]
for ln in run("arm-none-eabi-objdump -dr main.o", ST):
    if "file format" in ln or "Disassembly" in ln:
        continue
    if "R_ARM" in ln:
        lines.append(note(ln, RED, "   <-- linker dolduracak"))
    else:
        lines.append(t(ln, FG))
render("02_object.png", TITLE, lines)

# 3) Bağlama sonrası: adresler dolmuş
run([MAKE, "all"], ST)
lines = [h("arm-none-eabi-objdump -d prog.elf | grep -A8 '<main>:'")]
dis = run("arm-none-eabi-objdump -d prog.elf", ST)
k = next(i for i, ln in enumerate(dis) if ln.endswith("<main>:"))
for ln in dis[k:k + 8]:
    a = ""
    if "bl" in ln and "scale" in ln:
        a = "   <-- artık gerçek adres"
    elif ".word" in ln:
        a = "   <-- g_result'un adresi"
    lines.append(note(ln, CYAN if ln.endswith(":") else FG, a))
lines += [h("arm-none-eabi-nm -n prog.elf | grep -E 'main|scale|g_'")]
for ln in run("arm-none-eabi-nm -n prog.elf", ST):
    if re.search(r" (main|scale|g_result|g_calls)$", ln):
        lines.append(t(ln, FG))
render("03_linked.png", TITLE, lines)

# 4) ELF, BIN, HEX
lines = [h("ls -l prog.elf prog.bin prog.hex")]
for f in ("prog.elf", "prog.bin", "prog.hex"):
    size = (ST / f).stat().st_size
    a = {"prog.elf": "   <-- semboller, debug bilgisi, section başlıkları",
         "prog.bin": "   <-- sadece Flash'a yazılacak byte'lar",
         "prog.hex": "   <-- metin; her satırda adres ve sağlama"}[f]
    lines.append(note(f"-rw-rw-r-- 1 mehmet mehmet {size:5d} Eki 22 19:28 {f}", FG, a))
lines += [h("xxd -l 16 prog.bin")]
data = (ST / "prog.bin").read_bytes()[:16]
words = " ".join(data[i:i + 2].hex() for i in range(0, 16, 2))
lines.append(t(f"00000000: {words}  " + "".join(chr(b) if 32 <= b < 127 else "." for b in data), CYAN))
lines += [h("head -3 prog.hex")]
hexl = (ST / "prog.hex").read_text().splitlines()[:3]
lines.append(note(hexl[0], YELLOW, "   <-- üst adres: 0x0800"))
lines.append(note(hexl[1], FG, "   <-- 16 byte, adres 0x0000, veri, sağlama"))
lines.append(t(hexl[2], FG))
render("04_formats.png", TITLE, lines)

# 5) Optimizasyon seviyeleri
OP = WORK / "opt"
P2 = f"{BASE}/opt"
out = run([MAKE, "sizes"], OP)
lines = [host("make sizes", P2)]
for ln in out:
    if ln.startswith("arm-none-eabi-gcc"):
        m = re.search(r"(-O\w)", ln)
        lines.append(t(f"arm-none-eabi-gcc ... {m.group(1)} ... -o opt_{m.group(1)[1:]}.elf", DIM))
    elif "filename" in ln:
        lines.append(t(ln, YELLOW))
    elif ln.startswith("arm-none-eabi-size"):
        lines.append(t(ln, DIM))
    else:
        a = {"O0": "   <-- optimizasyon yok", "Og": "   <-- hata ayıklamaya uygun",
             "O2": "   <-- hız için büyüyebilir", "Os": "   <-- en küçük"}
        key = re.search(r"opt_(\w+)\.elf", ln).group(1)
        lines.append(note(ln, FG, a[key]))
render("05_sizes.png", f"mehmet@ubuntu: {P2}", lines)

# 6) --gc-sections
out = run([MAKE, "gc"], OP)
lines = [host("make gc", P2)] + colored([ln for ln in out if not ln.startswith("arm-none-eabi-gcc")
                                         and not ln.lstrip().startswith("-Wl")])
lines += [host("arm-none-eabi-nm nogc.elf gc.elf | grep unused", P2)]
for ln in run("arm-none-eabi-nm nogc.elf", OP):
    if "unused" in ln:
        lines.append(note(ln, FG, "   <-- nogc.elf: kullanılmadığı halde duruyor"))
if any("unused" in x for x in run("arm-none-eabi-nm gc.elf", OP)):
    raise RuntimeError("gc.elf'te unused_helper olmamalı")
lines += [host("grep -A6 'Discarded input' gc.map", P2)]
for ln in run("grep -A6 \"Discarded input\" gc.map", OP):
    lines.append(note(ln, RED if "unused" in ln else FG, "   <-- atıldı" if "unused" in ln else ""))
render("06_gc.png", f"mehmet@ubuntu: {P2}", lines)

# 7) Ek uyarılar
lines = [host("make warn", P2)] + colored(run([MAKE, "warn"], OP))
render("07_warn.png", f"mehmet@ubuntu: {P2}", lines)

# 8) Bit-banding: üç yolun komutları
BB = WORK / "bitband"
P3 = f"{BASE}/bitband"
run([MAKE, "lst"], BB)
lst = (BB / "bitband.lst").read_text().splitlines()
lines = [host("grep -A6 '<led_on_' bitband.lst", P3)]
ann = {"orr.w": "   <-- oku-değiştir-yaz: 3 komut", "4096": "",
       "#688": "   <-- 0x42418000 + 0x2B0 = 0x424182B0"}
for i, ln in enumerate(lst):
    if "<led_on_" in ln and ln.endswith(">:"):
        for x in lst[i:i + 7]:
            x = x.replace("\t", "  ").rstrip()
            if not x.strip():
                break
            a = ""
            if "orr.w" in x:
                a = "   <-- oku-değiştir-yaz"
            elif "#3096" in x:
                a = "   <-- BSRR: tek yazma"
            elif "#688" in x:
                a = "   <-- 0x42418000 + 0x2B0 = 0x424182B0"
            lines.append(note(x, CYAN if x.endswith(">:") else FG, a))
render("08_bitband.png", f"mehmet@ubuntu: {P3}", lines)

# 9) Mini proje: debug ve release
MI = WORK / "mini"
P4 = f"{BASE}/mini"
out = run([MAKE, "sizes"], MI)
lines = [host("make sizes", P4)]
k = max(i for i, ln in enumerate(out) if ln.startswith("arm-none-eabi-size build/debug"))
lines.append(t("... (debug ve release ayrı build/ klasörlerinde derleniyor)", DIM))
lines += colored(out[k:])
lines[-2] = note(lines[-2][0][0], FG, "   <-- -O0 -g3 -DDEBUG")
lines[-1] = note(lines[-1][0][0], GREEN, "   <-- -Os + --gc-sections")
lines += [host("arm-none-eabi-nm build/debug/blink.elf | grep led_off", P4)]
lines += [t(ln) for ln in run("arm-none-eabi-nm build/debug/blink.elf", MI) if "led_off" in ln]
lines += [host("arm-none-eabi-nm build/release/blink.elf | grep led_off", P4),
          t("(çıktı yok: kullanılmayan led_off atıldı)", DIM)]
render("09_mini.png", f"mehmet@ubuntu: {P4}", lines)

shutil.rmtree(TMP, ignore_errors=True)
