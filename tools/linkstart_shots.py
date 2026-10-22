"""Bölüm 13 (linker script ve startup: ileri konular) için terminal görüntüleri.

Bütün çıktılar gerçektir: kod geçici bir klasöre kopyalanıp derlenir; Windows yolları
Ubuntu'daki karşılıklarına çevrilir.

Kullanım: python tools/linkstart_shots.py [çıktı klasörü]
"""
import re
import shutil
import subprocess
import tempfile
from pathlib import Path

from term_shots import render, host, t, note, set_default_out, FG, DIM, GREEN, YELLOW, CYAN, RED
from book import ROOT

set_default_out("images/linkstart")

BASE = "~/Embedded_System/code/13_linker_startup"
MAKE = shutil.which("make") or "mingw32-make"
TMP = Path(tempfile.mkdtemp(prefix="linkstart_"))
WORK = TMP / "13_linker_startup"
shutil.copytree(ROOT / "code" / "13_linker_startup", WORK,
                ignore=shutil.ignore_patterns("*.o", "*.elf", "*.map"))

LD = "/usr/lib/gcc/arm-none-eabi/13.2.1/../../../arm-none-eabi/bin/ld"


def linux(ln, cwd):
    ln = re.sub(r"^.*?ld\.exe:", LD + ":", ln)
    for p in (str(cwd) + "\\", str(cwd) + "/", str(cwd).replace("\\", "/") + "/"):
        ln = ln.replace(p, "")
    return ln.replace("collect2.exe", "collect2").replace("mingw32-make", "make") \
             .replace("makefile:", "Makefile:").replace("\t", "  ").rstrip()


def run(cmd, cwd, ok=True):
    r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, encoding="utf-8",
                       errors="replace", shell=isinstance(cmd, str))
    if ok and r.returncode:
        raise RuntimeError(f"{cmd}:\n{r.stdout}\n{r.stderr}")
    return [linux(ln, cwd) for ln in (r.stdout + r.stderr).splitlines() if ln.strip()]


def objnames(lines):
    """Map dosyasındaki geçici nesne adlarını (ccXXXX.o) sırasıyla main.o, startup.o yap."""
    names, out = {}, []
    for ln in lines:
        for m in re.finditer(r"\S*\\Temp\\(cc\w+\.o)|/tmp/(cc\w+\.o)", ln):
            key = m.group(0)
            if key not in names:
                names[key] = ("main.o", "startup.o", "syscalls.o")[len(names)]
            ln = ln.replace(key, names[key])
        out.append(ln)
    return out


def size_lines(out):
    res = []
    for ln in out:
        if ln.startswith(("arm-none-eabi-", "make")):
            continue
        if ln.startswith(("section", "Memory region")):
            res.append(t(ln, YELLOW))
            continue
        if ln.lstrip().startswith(("FLASH:", "SRAM:", "CCMRAM:")):
            res.append(note(ln, GREEN, "   <-- --print-memory-usage" if "FLASH" in ln else ""))
            continue
        a = {".isr_vector": "   <-- Flash başı: vektör tablosu",
             ".data": "   <-- RAM; .ramfunc burada",
             ".noinit": "   <-- reset'te dokunulmaz",
             ".ccmram": "   <-- CCM RAM: 0x1000 0000"}.get(ln.split()[0], "")
        res.append(note(ln, FG, a))
    return res


PL = WORK / "placement"
P = f"{BASE}/placement"
TITLE = f"mehmet@ubuntu: {P}"

# 1) Yerleşim: size ve nm
out = run([MAKE], PL)
lines = [host("make", P), t("arm-none-eabi-gcc ... -T ../common/linker.ld -Wl,-Map=placement.map ...", DIM)]
lines += size_lines(out)
lines += [host("make syms", P)]
for ln in run([MAKE, "syms"], PL):
    if ln.startswith(("arm-none-eabi-", "make")):
        continue
    a = ""
    if ln.endswith(" led_toggle_ram"):
        a = "   <-- fonksiyon RAM'de"
    elif "veneer" in ln:
        a = "   <-- linker'ın eklediği köprü"
    elif ln.endswith("_sidata"):
        a = "   <-- .data'nın Flash'taki kopyası"
    elif ln.endswith("s_boot_count"):
        a = "   <-- .noinit"
    lines.append(note(ln, FG, a))
render("01_placement.png", TITLE, lines)

# 2) Map dosyası
mp = objnames((PL / "placement.map").read_text(encoding="utf-8", errors="replace").splitlines())
lines = [host("grep -A5 'Memory Configuration' placement.map", P)]
k = next(i for i, ln in enumerate(mp) if ln.startswith("Memory Configuration"))
for ln in mp[k:k + 6]:
    if ln.strip():
        lines.append(t(ln.rstrip(), YELLOW if ln.startswith("Name") else FG))
lines += [host("grep -A12 '^.data' placement.map", P)]
k = next(i for i, ln in enumerate(mp) if ln.startswith(".data "))
for ln in mp[k:k + 13]:
    ln = ln.rstrip()
    if not ln.strip():
        break
    a = ""
    if ln.startswith(".data"):
        a = "   <-- çalışma ve yükleme adresi"
    elif ln.strip().startswith(".ramfunc"):
        a = "   <-- hangi dosyadan, kaç byte"
    elif ln.endswith("led_toggle_ram"):
        a = "   <-- sembol"
    lines.append(note(ln, CYAN if ln.startswith(".data") else FG, a))
render("02_map.png", TITLE, lines)

# 3) Köprü (veneer) ve section bayrakları
dis = run("arm-none-eabi-objdump -d placement.elf", PL)
lines = [host("arm-none-eabi-objdump -d placement.elf | grep -A3 'veneer>:'", P)]
k = next(i for i, ln in enumerate(dis) if ln.endswith("veneer>:"))
for ln in dis[k:k + 3]:
    a = ""
    if "ldr.w" in ln:
        a = "   <-- pc = hedef adres"
    elif ".word" in ln:
        a = "   <-- 0x2000 0000 | 1 (Thumb biti)"
    lines.append(note(ln, CYAN if ln.endswith(">:") else FG, a))
lines += [host("arm-none-eabi-readelf -S placement.elf | grep -E 'Nr|isr|data|bss|noinit|ccm'", P)]
for ln in run("arm-none-eabi-readelf -S placement.elf", PL):
    if re.search(r"Nr\]|\] \.(isr_vector|data|bss|noinit|ccmram) ", ln):
        a = ""
        if "PROGBITS" in ln and ".data" in ln:
            a = "   <-- Flash'ta içeriği var"
        elif "NOBITS" in ln:
            a = "   <-- dosyada içerik yok"
        lines.append(note(ln.rstrip(), YELLOW if "Nr" in ln else FG, a))
render("03_veneer.png", TITLE, lines)

# 4) ASSERT: stack'e yer kalmadı
run([MAKE, "clean"], PL)
out = run([MAKE, "HEAP=125K"], PL, ok=False)
lines = [host("make clean; make HEAP=125K", P),
         t("arm-none-eabi-gcc ... -Wl,--defsym=HEAP_SIZE=125K ...", DIM)]
for ln in out:
    if ln.startswith("arm-none-eabi-") or ln.lstrip().startswith("-Wl"):
        continue
    if "RAM yetmiyor" in ln:
        head, msg = ln.split(": ", 1)
        lines.append(t(head + ":", RED))
        lines.append(note("  " + msg, RED, "   <-- linker.ld'deki ASSERT"))
    else:
        lines.append(t(ln, RED))
render("04_assert.png", TITLE, lines)

# 5) C kütüphanesi: tam newlib ve newlib-nano
LC = WORK / "libc"
P2 = f"{BASE}/libc"
out = run([MAKE, "sizes"], LC)
lines = [host("make sizes", P2),
         t("arm-none-eabi-gcc ... -nostartfiles ... -o libc_full.elf", DIM),
         t("arm-none-eabi-gcc ... -nostartfiles ... --specs=nano.specs ... -o libc_nano.elf", DIM)]
for ln in out:
    if ln.startswith(("arm-none-eabi-", "make")) or ln.lstrip().startswith("-"):
        continue
    if "filename" in ln:
        lines.append(t(ln, YELLOW))
    elif "full" in ln:
        lines.append(note(ln, FG, "   <-- tam newlib"))
    elif "nano" in ln:
        lines.append(note(ln, GREEN, "   <-- newlib-nano"))
render("05_libc.png", f"mehmet@ubuntu: {P2}", lines)

# 6) Mini proje
MI = WORK / "mini"
P3 = f"{BASE}/mini"
out = run([MAKE], MI)
lines = [host("make", P3), t("arm-none-eabi-gcc ... main.c ../common/startup.c -o resetcount.elf", DIM)]
for ln in out:
    if ln.startswith(("arm-none-eabi-", "make")):
        continue
    if "filename" in ln:
        lines.append(t(ln, YELLOW))
    elif "g_boot" in ln:
        lines.append(note(ln, FG, "   <-- RAM'in başı"))
    else:
        lines.append(t(ln, FG))
lines += [host("grep -A3 '^.noinit' resetcount.map", P3)]
mp = objnames((MI / "resetcount.map").read_text(encoding="utf-8", errors="replace").splitlines())
k = next(i for i, ln in enumerate(mp) if ln.startswith(".noinit"))
for ln in mp[k:k + 4]:
    lines.append(note(ln.rstrip(), CYAN if ln.startswith(".noinit") else FG,
                      "   <-- 8 byte: magic + count" if ln.startswith(".noinit") else ""))
render("06_mini.png", f"mehmet@ubuntu: {P3}", lines)

# 7) Lab: VTOR ile RAM'deki tablo
LB = WORK / "lab"
P4 = f"{BASE}/lab"
out = run([MAKE, "vtor_ram.elf"], LB)
lines = [host("make vtor_ram.elf", P4), t("arm-none-eabi-gcc ... vtor_ram.c ../common/startup.c -o vtor_ram.elf", DIM)]
for ln in out:
    if ln.startswith(("arm-none-eabi-", "make")):
        continue
    if "filename" in ln:
        lines.append(t(ln, YELLOW))
    elif "s_ram_vectors" in ln:
        lines.append(note(ln, FG, "   <-- RAM'deki kopya, 512'nin katı"))
    elif "vector_table" in ln:
        lines.append(note(ln, FG, "   <-- Flash'taki asıl tablo"))
    else:
        lines.append(note(ln, FG, "   <-- bss 392: RAM'deki tablo"))
render("07_vtor.png", f"mehmet@ubuntu: {P4}", lines)

shutil.rmtree(TMP, ignore_errors=True)
