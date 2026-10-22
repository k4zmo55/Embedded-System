"""Bölüm 17 (EXTI) için terminal görüntüleri.

Bütün çıktılar gerçektir: kod geçici bir klasöre kopyalanıp derlenir ve host programı
çalıştırılır.

Kullanım: python tools/exti_shots.py [çıktı klasörü]
"""
import re
import shutil
import subprocess
import tempfile
from pathlib import Path

from term_shots import render, host, t, note, set_default_out, FG, DIM, GREEN, YELLOW, CYAN
from book import ROOT

set_default_out("images/exti")

BASE = "~/Embedded_System/code/17_exti"
MAKE = shutil.which("make") or "mingw32-make"
TMP = Path(tempfile.mkdtemp(prefix="exti_"))
for d in ("17_exti", "drivers", "platform"):
    shutil.copytree(ROOT / "code" / d, TMP / d,
                    ignore=shutil.ignore_patterns("*.o", "*.elf", "*.lst", "*.exe"))
WORK = TMP / "17_exti"


def run(cmd, cwd):
    r = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, encoding="utf-8",
                       errors="replace", shell=isinstance(cmd, str))
    if r.returncode:
        raise RuntimeError(f"{cmd}:\n{r.stdout}\n{r.stderr}")
    return [ln.replace("\t", "  ").replace(".exe", "").rstrip()
            for ln in (r.stdout + r.stderr).splitlines() if ln.strip()]


# 1) Hat -> kesme / EXTICR testi
LB = WORK / "lab"
P = f"{BASE}/lab"
run([MAKE, "exti_map_test"], LB)
lines = [host("make exti_map_test", P),
         t("gcc -O2 -std=c11 -Wall -Wextra -I../../drivers exti_map_test.c -o exti_map_test", DIM),
         host("./exti_map_test", P)]
for ln in run([str(LB / "exti_map_test")], LB):
    if ln.startswith("hat"):
        lines.append(t(ln, YELLOW))
    elif "geçti" in ln:
        lines.append(t(ln, GREEN))
    elif re.match(r"\s+(5|10)\s", ln):
        lines.append(note(ln, CYAN, "  <-- ortak vektör başlıyor"))
    else:
        lines.append(t(ln, FG))
render("01_map.png", f"mehmet@ubuntu: {P}", lines)

# 2) Mini proje: işleyiciler sürücüde
MI = WORK / "mini"
P2 = f"{BASE}/mini"
out = run([MAKE], MI)
lines = [host("make", P2), t("arm-none-eabi-gcc ... main.c exti.c gpio.c nvic.c rcc.c rcc_calc.c "
                             "debounce.c startup.c -o button_irq.elf", DIM)]
for ln in out:
    if ln.startswith("arm-none-eabi-") or ln.lstrip().startswith(("-I", "$(", "../")):
        continue
    lines.append(t(ln, YELLOW if "filename" in ln else FG))
lines.append(host("arm-none-eabi-nm -n button_irq.elf | grep -E 'EXTI|dispatch|on_button'", P2))
for ln in run("arm-none-eabi-nm -n button_irq.elf", MI):
    if re.search(r" (EXTI\w+_IRQHandler|dispatch|on_button)$", ln):
        a = ""
        if ln.endswith("EXTI0_IRQHandler"):
            a = "   <-- B1 (PA0) buraya gelir"
        elif ln.endswith("dispatch"):
            a = "   <-- PR'yi okur, temizler, callback'i çağırır"
        elif ln.endswith("on_button"):
            a = "   <-- uygulamanın callback'i (main.c)"
        lines.append(note(ln, FG, a))
lines.append(host("arm-none-eabi-objdump -d button_irq.elf | grep -A3 '<EXTI9_5_IRQHandler>:'", P2))
dis = run("arm-none-eabi-objdump -d button_irq.elf", MI)
k = next(i for i, ln in enumerate(dis) if ln.endswith("<EXTI9_5_IRQHandler>:"))
for ln in dis[k:k + 4]:
    a = ""
    if "movs" in ln and "#5" in ln:
        a = "   <-- first = 5"
    elif "movs" in ln and "#9" in ln:
        a = "   <-- last = 9"
    elif re.search(r"\bb(\.w)?\b", ln):
        a = "   <-- dispatch'e atla (dönüşü o yapar)"
    lines.append(note(re.sub(r"\s+@.*$", "", ln), CYAN if ln.endswith(">:") else FG, a))
render("02_mini.png", f"mehmet@ubuntu: {P2}", lines)

shutil.rmtree(TMP, ignore_errors=True)
