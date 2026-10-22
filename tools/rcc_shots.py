"""Bölüm 14 (RCC) için terminal görüntüleri.

Bütün çıktılar gerçektir: kod geçici bir klasöre kopyalanıp derlenir ve host programları
çalıştırılır; Windows yolları ve .exe uzantıları Ubuntu'daki karşılıklarına çevrilir.

Kullanım: python tools/rcc_shots.py [çıktı klasörü]
"""
import re
import shutil
import subprocess
import tempfile
from pathlib import Path

from term_shots import render, host, t, note, set_default_out, FG, DIM, GREEN, YELLOW, CYAN
from book import ROOT

set_default_out("images/rcc")

BASE = "~/Embedded_System/code/14_rcc"
MAKE = shutil.which("make") or "mingw32-make"
TMP = Path(tempfile.mkdtemp(prefix="rcc_"))
for d in ("14_rcc", "drivers", "platform"):
    shutil.copytree(ROOT / "code" / d, TMP / d,
                    ignore=shutil.ignore_patterns("*.o", "*.elf", "*.exe", "*.map"))
WORK = TMP / "14_rcc"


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
run([MAKE, "pll_search", "clock_test"], LB)

# 1) PLL ayar arayıcı
lines = [host("make pll_search", P), t("gcc -O2 -std=c11 -Wall -Wextra -I../../drivers pll_search.c -o pll_search", DIM)]
for arg in (("8", "168"), ("25", "168")):
    lines.append(host(f"./pll_search {arg[0]} {arg[1]}", P))
    for ln in run([str(LB / "pll_search"), *arg], LB):
        if ln.lstrip().startswith("M"):
            lines.append(t(ln, YELLOW))
        elif "önerilen" in ln:
            lines.append(t(ln, GREEN))
        else:
            lines.append(t(ln, FG))
render("01_pll_search.png", TITLE, lines)

# 2) Saat hesabının birim testi
lines = [host("make clock_test", P),
         t("gcc -O2 -std=c11 -Wall -Wextra -I../rcc_v1 -I../../drivers clock_test.c ../rcc_v1/rcc_calc.c -o clock_test", DIM),
         host("./clock_test", P)]
for ln in run([str(LB / "clock_test")], LB):
    lines.append(t(ln, GREEN if ln.endswith(("OK", "geçti.")) else FG))
render("02_clock_test.png", TITLE, lines)

# 3) Mini proje: boyut ve derleyicinin ürettiği sabitler
MI = WORK / "mini"
P2 = f"{BASE}/mini"
out = run([MAKE], MI)
lines = [host("make", P2), t("arm-none-eabi-gcc ... main.c ../rcc_v1/rcc.c ../rcc_v1/rcc_calc.c "
                             "../../platform/startup.c -o rcc_demo.elf", DIM)]
for ln in out:
    if ln.startswith("arm-none-eabi-"):
        continue
    lines.append(t(ln, YELLOW if "filename" in ln else FG))
lines.append(host("arm-none-eabi-objdump -d rcc_demo.elf | grep -E '0x7402a04|#1797|0x9400'", P2))
ann = {"0x07402a04": "   <-- RCC_PLLCFGR: M=4 N=168 P=/2 HSE Q=7",
       "#1797": "   <-- FLASH_ACR: LATENCY=5, PRFTEN, ICEN, DCEN",
       "0x9400": "   <-- RCC_CFGR: PPRE1=101 (/4), PPRE2=100 (/2)"}
dis = run("arm-none-eabi-objdump -d rcc_demo.elf", MI)
for key, a in ann.items():
    ln = next(x for x in dis if key in x)
    ln = re.sub(r"\s+@.*$", "", ln) if key == "#1797" else ln
    lines.append(note(ln, FG, a))
render("03_mini.png", f"mehmet@ubuntu: {P2}", lines)

shutil.rmtree(TMP, ignore_errors=True)
