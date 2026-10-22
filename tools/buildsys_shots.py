"""Bölüm 2 (proje dosyaları: make, CMake, linker script, startup) için terminal görüntüleri.

Derleme, make, cmake, objdump, nm çıktıları ve linker hataları gerçektir. Kod geçici bir
klasöre kopyalanıp orada derlenir; Windows yolları Ubuntu'daki karşılıklarına çevrilir
(mesajların kendisi değişmez).

Kullanım: python tools/buildsys_shots.py [çıktı klasörü]
"""
import os
import re
import shutil
import subprocess
import tempfile
import time
from pathlib import Path

from term_shots import (render, host, t, note, set_default_out,
                        FG, DIM, GREEN, YELLOW, CYAN, RED)
from book import ROOT

set_default_out("images/buildsys")

CODE = ROOT / "code" / "02_build_system"
BASE = "~/Embedded_System/code/02_build_system"
MAKE = shutil.which("make") or "mingw32-make"
TMP = Path(tempfile.mkdtemp(prefix="buildsys_"))


def linux(ln, cwd):
    """Windows'a özgü yolları ve program adlarını Ubuntu'daki karşılıklarına çevirir."""
    ln = re.sub(r"C:/Program Files \(x86\)/Arm GNU Toolchain arm-none-eabi/14\.2 rel1/bin/\.\./lib/gcc/"
                r"arm-none-eabi/14\.2\.1/\.\./\.\./\.\./\.\./arm-none-eabi/bin/ld\.exe",
                "/opt/arm-gnu-toolchain/bin/../arm-none-eabi/bin/ld", ln)
    ln = ln.replace("C:/Program Files (x86)/Arm GNU Toolchain arm-none-eabi/14.2 rel1/bin/arm-none-eabi-gcc.exe",
                    "/opt/arm-gnu-toolchain/bin/arm-none-eabi-gcc")
    for p in (str(cwd) + "\\", str(cwd) + "/", str(cwd).replace("\\", "/") + "/"):
        ln = ln.replace(p, "")
    ln = ln.replace(str(TMP).replace("\\", "/"), "/home/mehmet/Embedded_System/code/02_build_system")
    ln = ln.replace("collect2.exe", "collect2").replace("mingw32-make", "make")
    return ln.replace("\t", "  ")


def run(cmd, cwd, ok=True):
    r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, encoding="utf-8",
                       errors="replace", shell=isinstance(cmd, str))
    if ok and r.returncode:
        raise RuntimeError(f"{cmd}:\n{r.stdout}\n{r.stderr}")
    return [linux(ln.rstrip(), cwd) for ln in (r.stdout + r.stderr).splitlines() if ln.strip()]


def wrap(ln, color, width=120):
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
    """Komut satırları sönük, hatalar kırmızı, size başlığı sarı."""
    out = []
    for ln in lines:
        if ln.startswith(("arm-none-eabi-", "rm ")):
            out += wrap(ln, DIM)
        elif "error" in ln or "Error" in ln or "***" in ln or "undefined" in ln or "yetmiyor" in ln:
            out += wrap(ln, RED)
        elif "filename" in ln:
            out.append(t(ln, YELLOW))
        else:
            out += wrap(ln, FG)
    return out


def copy(src, name):
    dst = TMP / name
    shutil.copytree(src, dst, ignore=shutil.ignore_patterns("build", "*.o", "*.elf", "*.bin", "*.map"))
    return dst


def touch(path):
    time.sleep(1.1)                               # make saniye çözünürlüğüyle karşılaştırabilir
    os.utime(path)


# 1) Elle derleme: dört komut
steps = copy(CODE / "steps", "steps_manual")
P = f"{BASE}/steps"
cmds = [
    "arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -c main.c -o main.o",
    "arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -c led.c -o led.o",
    "arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -c startup.c -o startup.o",
    "arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -nostdlib -T linker.ld main.o led.o startup.o -o blink.elf",
    "arm-none-eabi-objcopy -O binary blink.elf blink.bin",
]
lines = [host("ls", P), t("led.c  led.h  linker.ld  main.c  Makefile  Makefile.1  Makefile.2  startup.c")]
for c in cmds:
    run(c, steps)
    lines += [host(c, P)] if len(c) < 90 else [host(c[:c.index(" -T")] + " \\", P), t("    " + c[c.index("-T"):])]
files = sorted(p.name for p in steps.iterdir() if p.suffix in (".o", ".elf", ".bin"))
lines += [host("ls *.o *.elf *.bin", P), note("  ".join(files), GREEN, "   <-- üç nesne dosyası, ELF ve BIN")]
render("01_manual.png", f"mehmet@ubuntu: {P}", lines)

# 2) Makefile.1: ilk derleme, ikinci çağrı, led.c değişince
steps = copy(CODE / "steps", "steps_make1")
lines = [host("make -f Makefile.1", P)] + colored(run([MAKE, "-f", "Makefile.1"], steps))
lines += [host("make -f Makefile.1", P)]
lines += [note(ln, CYAN, "   <-- hiçbir şey değişmedi") for ln in run([MAKE, "-f", "Makefile.1"], steps)]
touch(steps / "led.c")
lines += [host("touch led.c", P), host("make -f Makefile.1", P)]
out = run([MAKE, "-f", "Makefile.1"], steps)
lines += [note(out[0], DIM, "   <-- sadece led.c derlendi")] + colored(out[1:])
render("02_make1.png", f"mehmet@ubuntu: {P}", lines)

# 3) Son Makefile: build/ klasörü, led.h değişince
steps = copy(CODE / "steps", "steps_final")
lines = [host("make", P)] + colored(run([MAKE], steps))
touch(steps / "led.h")
lines += [host("touch led.h", P), host("make", P)]
out = run([MAKE], steps)
lines += colored(out[:2])
lines[-1] = note(lines[-1][0][0], DIM, "  <-- led.h'yi ekleyen iki dosya")
lines += colored(out[2:])
lines += [host("ls build", P), t("  ".join(sorted(p.name for p in (steps / "build").iterdir())), CYAN)]
render("03_make_final.png", f"mehmet@ubuntu: {P}", lines)

# 4) CMake: yapılandır ve derle
tpl = copy(CODE / "template", "template")
P = f"{BASE}/template"
cfg = "cmake -B build -G Ninja --toolchain cmake/arm-none-eabi.cmake"
lines = [host(cfg, P)]
for ln in run(cfg, tpl):
    if "Check for working" in ln:
        lines.append(note(ln.replace(" - skipped", ""), FG, ""))
        lines.append(note("   - skipped", FG, "   <-- toolchain dosyasındaki TRY_COMPILE ayarı"))
    elif ln.startswith("-- Build files"):
        lines += wrap("-- Build files have been written to: /home/mehmet" + P[1:] + "/build", GREEN)
    else:
        lines.append(t(ln, DIM if ln.startswith("--") else FG))
lines.append(host("cmake --build build", P))
for ln in run("cmake --build build", tpl):
    ln = ln.replace("/home/mehmet/Embedded_System/code/02_build_system/template/", "")
    lines.append(t(ln, YELLOW if "filename" in ln else (GREEN if "Linking" in ln else FG)))
render("04_cmake.png", f"mehmet@ubuntu: {P}", lines)

# 5) Bölümler ve semboller: .data RAM'de yaşar, Flash'tan yüklenir
run([MAKE], tpl)
hdr = run("arm-none-eabi-objdump -h build/blink.elf", tpl)
k = next(i for i, ln in enumerate(hdr) if ln.startswith("Idx"))
ann = {".isr_vector": "  <-- Flash'ın en başı",
       ".text": "  <-- kod + sabitler: Flash",
       ".data": "  <-- VMA RAM'de, LMA Flash'ta!",
       ".bss": "  <-- sadece RAM (CONTENTS yok)"}
lines = [host("arm-none-eabi-objdump -h build/blink.elf", P), t(hdr[k], YELLOW)]
for ln in hdr[k + 1:k + 9]:
    name = ln.split()[1] if ln.split()[0].isdigit() else ""
    lines.append(note(ln, CYAN if name else DIM, ann.get(name, "")))
syms = run("arm-none-eabi-nm -n build/blink.elf", tpl)
want = ("_sidata", "_sdata", "delay_count", "_edata", "_sbss", "toggle_count", "_ebss", "_estack")
lines.append(host("arm-none-eabi-nm -n build/blink.elf | grep -E '_s|_e|count'", P))
ann = {"_sidata": "  <-- .data'nın Flash'taki kopyası", "delay_count": "  <-- = 500000 (.data)",
       "toggle_count": "  <-- = 0 (.bss)", "_estack": "  <-- RAM'in sonu: ilk SP"}
for ln in syms:
    if ln.split()[-1] in want:
        lines.append(note(ln, FG, ann.get(ln.split()[-1], "")))
render("05_sections.png", f"mehmet@ubuntu: {P}", lines)

# 6) Lab 2.1: bozuk Makefile'ın iki hatası
lab = copy(CODE / "steps", "steps_lab")
shutil.copy(CODE / "lab" / "Makefile.broken", lab)
P = f"{BASE}/steps"
lines = [host("make -f Makefile.broken", P)] + colored(run([MAKE, "-f", "Makefile.broken"], lab, ok=False))
txt = (lab / "Makefile.broken").read_text(encoding="utf-8").replace("    $(CC) $(LDFLAGS)", "\t$(CC) $(LDFLAGS)")
(lab / "Makefile.broken").write_text(txt, encoding="utf-8")
lines += [t("# 11. satırın başındaki dört boşluk TAB yapıldı", DIM), host("make -f Makefile.broken", P)]
lines += colored(run([MAKE, "-f", "Makefile.broken"], lab, ok=False))
render("06_lab_broken.png", f"mehmet@ubuntu: {P}", lines)

# 7) Lab 2.4: stack payı kontrolü
P = f"{BASE}/template"
shutil.copytree(CODE / "lab", TMP / "lab")
cmd = ("arm-none-eabi-gcc -mcpu=cortex-m4 -mthumb -nostdlib -Iinc -T ../lab/linker_stack.ld "
       "src/main.c src/led.c startup.c ../lab/big_array.c -o big.elf")
lines = [host(cmd[:cmd.index(" -T")] + " \\", P), t("    " + cmd[cmd.index("-T"):cmd.index(" src/")] + " \\"),
         t("    " + cmd[cmd.index("src/"):])]
lines += colored(run(cmd, tpl, ok=False))
render("07_lab_stack.png", f"mehmet@ubuntu: {P}", lines)

shutil.rmtree(TMP, ignore_errors=True)
