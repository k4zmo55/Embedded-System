"""Bölüm 16 (istisnalar, kesmeler, NVIC) için terminal görüntüleri.

Bütün çıktılar gerçektir: kod geçici bir klasöre kopyalanıp derlenir.

Kullanım: python tools/nvic_shots.py [çıktı klasörü]
"""
import re
import shutil
import subprocess
import tempfile
from pathlib import Path

from term_shots import render, host, t, note, set_default_out, FG, DIM, YELLOW, CYAN, RED
from book import ROOT

set_default_out("images/nvic")

BASE = "~/Embedded_System/code/16_nvic"
MAKE = shutil.which("make") or "mingw32-make"
TMP = Path(tempfile.mkdtemp(prefix="nvic_"))
for d in ("16_nvic", "drivers", "platform"):
    shutil.copytree(ROOT / "code" / d, TMP / d,
                    ignore=shutil.ignore_patterns("*.o", "*.elf", "*.lst", "*.exe"))
WORK = TMP / "16_nvic"


def run(cmd, cwd):
    r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, encoding="utf-8",
                       errors="replace", shell=isinstance(cmd, str))
    if r.returncode:
        raise RuntimeError(f"{cmd}:\n{r.stdout}\n{r.stderr}")
    return [ln.replace("\t", "  ").rstrip() for ln in (r.stdout + r.stderr).splitlines() if ln.strip()]


def func(lst, name):
    """objdump listesinden bir fonksiyonun satırları (.word satırları hariç)."""
    out, on = [], False
    for ln in lst:
        if ln.endswith(f"<{name}>:"):
            on = True
            out.append(ln)
            continue
        if on:
            if re.match(r"^[0-9a-f]+ <", ln):
                break
            if ".word" in ln or re.search(r"\bnop\b", ln):
                continue
            out.append(re.sub(r"\s+@.*$", "", ln))
    return out


# 1) Mini proje: kendi işleyicilerimiz ve weak olanlar
MI = WORK / "mini"
P = f"{BASE}/mini"
out = run([MAKE], MI)
lines = [host("make", P), t("arm-none-eabi-gcc ... main.c nvic.c gpio.c rcc.c rcc_calc.c startup.c "
                            "-o nesting.elf", DIM)]
for ln in out:
    if ln.startswith(("arm-none-eabi-", "$", "-I")) or ln.lstrip().startswith(("-I", "$(")):
        continue
    lines.append(t(ln, YELLOW if "filename" in ln else FG))
lines.append(host("arm-none-eabi-nm -n nesting.elf | grep -E 'EXTI[0-3]_IRQ|Default_Handler'", P))
for ln in run("arm-none-eabi-nm -n nesting.elf", MI):
    if re.search(r" (EXTI[0-3]_IRQHandler|Default_Handler)$", ln):
        a = ""
        if " T EXTI" in ln:
            a = "   <-- bizim işleyicimiz (güçlü)"
        elif " W " in ln:
            a = "   <-- yazılmadı: Default_Handler'a takma ad"
        lines.append(note(ln, FG, a))
render("01_handlers.png", f"mehmet@ubuntu: {P}", lines)

# 2) 64 bitlik sayaç
LB = WORK / "lab"
P2 = f"{BASE}/lab"
run([MAKE], LB)
m4 = (LB / "ticks64.lst").read_text().splitlines()
m0 = (LB / "ticks64_m0.lst").read_text().splitlines()
m4 = [ln.replace("\t", "  ").rstrip() for ln in m4]
m0 = [ln.replace("\t", "  ").rstrip() for ln in m0]
lines = [host("make ticks64.lst ticks64_m0.lst", P2),
         host("grep -A8 '<ticks_add_unsafe>:' ticks64.lst", P2)]
for ln in func(m4, "ticks_add_unsafe"):
    a = ""
    if "ldrd" in ln:
        a = "   <-- oku"
    elif "strd" in ln:
        a = "   <-- yaz: arada kesme gelirse artışı kaybolur"
    lines.append(note(ln, CYAN if ln.endswith(">:") else (RED if "strd" in ln else FG), a))
lines.append(host("grep -A3 '<ticks_get_unsafe>:' ticks64_m0.lst", P2))
for ln in func(m0, "ticks_get_unsafe"):
    a = ""
    if "[r3, #0]" in ln:
        a = "   <-- alt 32 bit"
    elif "[r3, #4]" in ln:
        a = "   <-- üst 32 bit: Cortex-M0'da ayrı okuma"
    lines.append(note(ln, CYAN if ln.endswith(">:") else FG, a))
lines.append(host("grep -A6 '<ticks_get>:' ticks64.lst", P2))
for ln in func(m4, "ticks_get"):
    a = ""
    if "mrs" in ln:
        a = "   <-- eski PRIMASK"
    elif "cpsid" in ln:
        a = "   <-- kesmeler kapalı"
    elif "msr" in ln:
        a = "   <-- eski duruma dön"
    lines.append(note(ln, CYAN if ln.endswith(">:") else FG, a))
render("02_ticks.png", f"mehmet@ubuntu: {P2}", lines)

# 3) BASEPRI
bp = [ln.replace("\t", "  ").rstrip() for ln in (LB / "basepri.lst").read_text().splitlines()]
lines = [host("make basepri.lst", P2), host("grep -A9 '<update_shared>:' basepri.lst", P2)]
for ln in func(bp, "update_shared"):
    a = ""
    if "mrs" in ln:
        a = "   <-- eski BASEPRI"
    elif "#80" in ln:
        a = "   <-- 5 << 4 = 0x50"
    elif "BASEPRI_MAX" in ln:
        a = "   <-- sadece sıkılaştırır"
    elif "msr" in ln:
        a = "   <-- eski değer"
    lines.append(note(ln, CYAN if ln.endswith(">:") else FG, a))
render("03_basepri.png", f"mehmet@ubuntu: {P2}", lines)

shutil.rmtree(TMP, ignore_errors=True)
