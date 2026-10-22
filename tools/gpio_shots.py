"""Bölüm 15 (GPIO ve sürücü tasarımı) için terminal görüntüleri.

Bütün çıktılar gerçektir: kod geçici bir klasöre kopyalanıp derlenir ve host programları
çalıştırılır; .exe uzantıları ve Windows yolları Ubuntu'daki karşılıklarına çevrilir.

Kullanım: python tools/gpio_shots.py [çıktı klasörü]
"""
import shutil
import subprocess
import tempfile
from pathlib import Path

from term_shots import render, host, t, note, set_default_out, FG, DIM, GREEN, YELLOW, CYAN
from book import ROOT

set_default_out("images/gpio")

BASE = "~/Embedded_System/code/15_gpio"
MAKE = shutil.which("make") or "mingw32-make"
TMP = Path(tempfile.mkdtemp(prefix="gpio_"))
for d in ("15_gpio", "drivers", "platform"):
    shutil.copytree(ROOT / "code" / d, TMP / d,
                    ignore=shutil.ignore_patterns("*.o", "*.elf", "*.exe", "*.map"))
WORK = TMP / "15_gpio"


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
run([MAKE, "debounce_test", "rcc_config_test"], LB)

# 1) Debounce testi
lines = [host("make debounce_test", P),
         t("gcc -O2 -std=c11 -Wall -Wextra -I../../drivers debounce_test.c ../../drivers/debounce.c "
           "-o debounce_test", DIM),
         host("./debounce_test", P)]
for ln in run([str(LB / "debounce_test")], LB):
    if "PRESSED" in ln:
        lines.append(note(ln, CYAN, "   <-- 20 ms kararlı 1'den sonra"))
    elif "RELEASED" in ln:
        lines.append(note(ln, CYAN, "   <-- 20 ms kararlı 0'dan sonra"))
    elif ln.startswith("ham"):
        lines.append(note(ln, FG, "   <-- süzülmeseydi 8 basış"))
    else:
        lines.append(t(ln, GREEN))
render("01_debounce.png", TITLE, lines)

# 2) RCC yapılandırma testi
lines = [host("make rcc_config_test", P),
         t("gcc -O2 -std=c11 -Wall -Wextra -I../../drivers rcc_config_test.c ../../drivers/rcc_calc.c "
           "-o rcc_config_test", DIM),
         host("./rcc_config_test", P)]
for ln in run([str(LB / "rcc_config_test")], LB):
    if ln.startswith("ayar"):
        lines.append(t(ln, YELLOW))
    elif "ERR" in ln:
        lines.append(t(ln, CYAN))
    elif "geçti" in ln:
        lines.append(t(ln, GREEN))
    else:
        lines.append(t(ln, FG))
render("02_rcc_config.png", TITLE, lines)

# 3) Mini proje: boyutlar ve inline gpio_write
MI = WORK / "mini"
P2 = f"{BASE}/mini"
out = run([MAKE], MI)
lines = [host("make", P2), t("arm-none-eabi-gcc ... main.c gpio.c rcc.c rcc_calc.c debounce.c startup.c "
                             "-o led_modes.elf", DIM)]
for ln in out:
    if ln.startswith("arm-none-eabi-") or ln.lstrip().startswith(("-I", "$", "../")):
        continue
    lines.append(t(ln, YELLOW if "filename" in ln else FG))
lines.append(host("arm-none-eabi-nm --size-sort -S led_modes.elf | grep -E 'gpio|rcc|debounce'", P2))
for ln in run("arm-none-eabi-nm --size-sort -S led_modes.elf", MI):
    if any(k in ln for k in (" gpio", " rcc", " debounce")):
        lines.append(t(ln, FG))
lines.append(host("arm-none-eabi-objdump -dS led_modes.elf | grep -A6 'gpio_write(leds\\[step'", P2))
src = run("arm-none-eabi-objdump -dS led_modes.elf", MI)
k = next(i for i, ln in enumerate(src) if "gpio_write(leds[step" in ln)
for ln in src[k:k + 7]:
    if "gpio_write" in ln:
        lines.append(t(ln.strip(), CYAN))
    elif "#24]" in ln:
        lines.append(note(ln, FG, "   <-- BSRR (ofset 0x18): tek yazma"))
    else:
        lines.append(t(ln, FG))
render("03_mini.png", f"mehmet@ubuntu: {P2}", lines)

shutil.rmtree(TMP, ignore_errors=True)
