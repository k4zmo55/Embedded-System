"""Bölüm 18 (SysTick) için terminal görüntüleri.

Bütün çıktılar gerçektir: kod geçici bir klasöre kopyalanıp derlenir ve host programları
çalıştırılır.

Kullanım: python tools/systick_shots.py [çıktı klasörü]
"""
import re
import shutil
import subprocess
import tempfile
from pathlib import Path

from term_shots import render, host, t, note, set_default_out, FG, DIM, GREEN, YELLOW, CYAN, RED
from book import ROOT

set_default_out("images/systick")

BASE = "~/Embedded_System/code/18_systick"
MAKE = shutil.which("make") or "mingw32-make"
TMP = Path(tempfile.mkdtemp(prefix="systick_"))
for d in ("18_systick", "drivers", "platform"):
    shutil.copytree(ROOT / "code" / d, TMP / d,
                    ignore=shutil.ignore_patterns("*.o", "*.elf", "*.lst", "*.exe"))
WORK = TMP / "18_systick"


def run(cmd, cwd):
    r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, encoding="utf-8",
                       errors="replace", shell=isinstance(cmd, str))
    if r.returncode:
        raise RuntimeError(f"{cmd}:\n{r.stdout}\n{r.stderr}")
    return [ln.replace("\t", "  ").replace(".exe", "").rstrip()
            for ln in (r.stdout + r.stderr).splitlines() if ln.strip()]


LB = WORK / "lab"
P = f"{BASE}/lab"
TITLE = f"mehmet@ubuntu: {P}"
run([MAKE], LB)

# 1) RELOAD hesabı
lines = [host("make reload_test && ./reload_test", P)]
for ln in run([str(LB / "reload_test")], LB):
    if "kaynak" in ln:
        lines.append(t(ln, YELLOW))
    elif "ERR" in ln:
        a = {"ERR_RANGE": "   <-- 24 bite sığmıyor", "ERR_PARAM": "   <-- 1000'i bölmüyor",
             "ERR_INEXACT": "   <-- tam bölünmüyor: saat kayar"}[ln.split()[-1]]
        lines.append(note(ln, RED, a))
    else:
        lines.append(t(ln, FG))
render("01_reload.png", TITLE, lines)

# 2) Taşmaya dayanıklı zaman aşımı
lines = [host("make timeout_test && ./timeout_test", P)]
for ln in run([str(LB / "timeout_test")], LB):
    if ln.startswith(("start", "geçen")):
        lines.append(t(ln, YELLOW))
    elif "yanlış sonuç" in ln:
        lines.append(t(ln, RED))
    elif "geçti" in ln:
        lines.append(t(ln, GREEN))
    else:
        lines.append(t(ln, FG))
render("02_timeout.png", TITLE, lines)

# 3) Görev zamanlayıcısı
lines = [host("make sched_test && ./sched_test", P)]
for ln in run([str(LB / "sched_test")], LB):
    if ln.startswith("Deney"):
        lines.append(t(ln, YELLOW))
    elif "geçti" in ln:
        lines.append(t(ln, GREEN))
    elif "skipped   8" in ln:
        lines.append(note(ln, FG, "   <-- bekleyen görev yüzünden kaçırılan periyotlar"))
    else:
        lines.append(t(ln, FG))
render("03_sched.png", TITLE, lines)

# 4) Mini proje: boyut ve SysTick_Handler
MI = WORK / "mini"
P2 = f"{BASE}/mini"
out = run([MAKE], MI)
lines = [host("make", P2), t("arm-none-eabi-gcc ... main.c systick.c sched.c gpio.c nvic.c rcc.c "
                             "rcc_calc.c debounce.c startup.c -o superloop.elf", DIM)]
for ln in out:
    if ln.startswith("arm-none-eabi-") or ln.lstrip().startswith(("-I", "$(", "../")):
        continue
    lines.append(t(ln, YELLOW if "filename" in ln else FG))
lines.append(host("arm-none-eabi-objdump -d superloop.elf | grep -A9 '<SysTick_Handler>:'", P2))
dis = run("arm-none-eabi-objdump -d superloop.elf", MI)
k = next(i for i, ln in enumerate(dis) if ln.endswith("<SysTick_Handler>:"))
for ln in dis[k:k + 12]:
    if ".word" in ln:
        continue
    if re.match(r"^[0-9a-f]+ <", ln) and not ln.endswith("<SysTick_Handler>:"):
        break
    ln = re.sub(r"\s+@.*$", "", ln)
    a = ""
    if re.search(r"\badds?\b", ln):
        a = "   <-- s_ms += s_ms_per_tick"
    elif "cbz" in ln or "cmp" in ln:
        a = "   <-- on_tick NULL mı?"
    lines.append(note(ln, CYAN if ln.endswith(">:") else FG, a))
render("04_mini.png", f"mehmet@ubuntu: {P2}", lines)

shutil.rmtree(TMP, ignore_errors=True)
