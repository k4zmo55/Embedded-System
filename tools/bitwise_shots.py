"""Bölüm 5 için terminal görüntüleri.

Bütün çıktılar gerçektir: host programları gcc ile derlenip çalıştırılır, Cortex-M4
kodu arm-none-eabi-gcc ve objdump çıktısından alınır.

Kullanım: python tools/bitwise_shots.py [çıktı klasörü]
"""
import shutil
import subprocess

from term_shots import (render, run, host, t, note, set_default_out,
                        FG, DIM, GREEN, YELLOW, CYAN, RED)
from book import ROOT

set_default_out("images/bitwise")

CODE = ROOT / "code" / "05_bitwise"
PATH = "~/Embedded_System/code/05_bitwise"
TITLE = f"mehmet@ubuntu: {PATH}"
MAKE = shutil.which("make") or "mingw32-make"


def h(cmd, path=PATH):
    return host(cmd, path)


def make(target, cwd=CODE):
    r = subprocess.run([MAKE, "-B", target], cwd=cwd, capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    lines = [ln.rstrip() for ln in (r.stdout + r.stderr).splitlines() if ln.strip()]
    return [ln for ln in lines if not ln.startswith(("mingw32-make", "make:", "make["))]


def exe(name, cwd=CODE, args=()):
    return run([str(cwd / f"{name}.exe"), *args], cwd=cwd)


def listing(lst_name, funcs, cwd=CODE):
    """objdump listesinden istenen fonksiyonların komutlarını (nop ve .word hariç) döndürür."""
    lines = (cwd / lst_name).read_text(encoding="utf-8").splitlines()
    out = {}
    for name in funcs:
        k = next(i for i, ln in enumerate(lines) if ln.endswith(f"<{name}>:"))
        body = []
        for ln in lines[k + 1:]:
            if not ln.strip():
                break
            if "nop" in ln or ".word" in ln:
                continue
            body.append(ln.replace("\t", "  "))
        out[name] = (lines[k], body)
    return out


def annotate(lst_name, plan, cmd):
    """plan: [(fonksiyon, {komut_parçası: açıklama})]"""
    funcs = listing(lst_name, [f for f, _ in plan])
    lines = [h(cmd)]
    for name, notes in plan:
        head, body = funcs[name]
        lines.append(t(head, CYAN))
        for ln in body:
            ann = next((a for key, a in notes.items() if key in ln), "")
            lines.append(note(ln, GREEN if ann else FG, ann))
    return lines


# 1) Sahte register üzerinde dört işlem ve alanlar
make("bitops_demo")
lines = [h("make bitops_demo"), h("./bitops_demo")]
for ln in exe("bitops_demo"):
    lines.append(t(ln, CYAN if ln.startswith(("MODER", "FIELD")) else FG))
render("01_bitops_demo.png", TITLE, lines)

# 2) Cortex-M4 komutları
make("bitops_arm.lst")
render("02_bitops_arm.png", TITLE, annotate("bitops_arm.lst", [
    ("set_bit", {"orr": "   <-- SET: OR"}),
    ("clear_bit", {"bic": "   <-- CLEAR: BIC = AND NOT"}),
    ("toggle_bit", {"eor": "   <-- TOGGLE: XOR"}),
    ("check_bit", {"ubfx": "   <-- CHECK: 1 bitlik alanı çıkar"}),
    ("field_write", {"bfi": "   <-- temizle + yaz: tek BFI"}),
    ("field_read", {"ubfx": "   <-- alanı oku: tek UBFX"}),
], "grep -A2 -E '_bit>|field_' bitops_arm.lst"))

# 3) GPIO'ya yazmanın üç yolu
render("03_gpio_arm.png", TITLE, annotate("bitops_arm.lst", [
    ("led_on_odr", {"ldr.w": "   <-- 1. OKU", "orr": "   <-- 2. DEĞİŞTİR",
                    "str.w": "   <-- 3. YAZ"}),
    ("led_on_bsrr", {"str.w": "   <-- tek yazma (atomik)"}),
    ("led_on_bb", {"str.w": "   <-- tek yazma: 0x424182B0 = 1"}),
], "grep -A5 '<led_on_' bitops_arm.lst"))

# 4) Kaydırma tuzakları
make("shifts")
make("shifts-san")
lines = [h("make shifts shifts-san"), h("./shifts")] + [t(ln) for ln in exe("shifts")]
lines += [h("./shifts-san"), note("Illegal instruction (core dumped)", RED, "   <-- UBSan: 1 << 31")]
render("04_shifts.png", TITLE, lines)

# 5) Bulmacalar
make("puzzles")
render("05_puzzles.png", TITLE, [h("make puzzles"), h("./puzzles")]
       + [t(ln, GREEN if ln == "OK" else CYAN) for ln in exe("puzzles")])

# 6) Bulmacaların Cortex-M4 hali
make("puzzles_arm.lst")
render("06_puzzles_arm.png", TITLE, annotate("puzzles_arm.lst", [
    ("reverse_bits", {"rbit": "      <-- RBIT (inline asm)"}),
    ("highest_set_bit", {"clz": "      <-- CLZ: baştaki 0'ları say"}),
    ("rotate_left", {"rors": "      <-- ROR: sağa döndür"}),
    ("lowest_set_bit", {"negs": "      <-- -x", "ands": "      <-- x & -x"}),
], "grep -A4 -E 'bits?>|left>' puzzles_arm.lst"))

# 7) Mini proje: regdecode
RD = CODE / "regdecode"
make("regdecode", cwd=RD)
lines = [h("./regdecode RCC_PLLCFGR 0x24003010", f"{PATH}/regdecode")]
lines += [t(ln, CYAN if ln.startswith("RCC") else FG) for ln in exe("regdecode", RD, ["RCC_PLLCFGR", "0x24003010"])]
lines += [h("./regdecode RCC_PLLCFGR 0x27402A04", f"{PATH}/regdecode")]
lines += [t(ln, CYAN if ln.startswith("RCC") else FG) for ln in exe("regdecode", RD, ["RCC_PLLCFGR", "0x27402A04"])]
lines += [h("./regdecode USART_SR 0xC0", f"{PATH}/regdecode")]
for ln in exe("regdecode", RD, ["USART_SR", "0xC0"]):
    lines.append(t(ln, CYAN if ln.startswith("USART") else (GREEN if "= 1" in ln else FG)))
render("07_regdecode.png", f"mehmet@ubuntu: {PATH}/regdecode", lines)

lines = [h("./regdecode GPIOx_MODER 0xA8000000", f"{PATH}/regdecode")]
lines += [t(ln, CYAN if ln.startswith("GPIO") else FG) for ln in exe("regdecode", RD, ["GPIOx_MODER", "0xA8000000"])]
render("08_regdecode_moder.png", f"mehmet@ubuntu: {PATH}/regdecode", lines)

# 8) Lab 4.2: hatalı maskeler
LAB = CODE / "lab"
out = make("mask_bugs", cwd=LAB)
lines = [h("make mask_bugs", f"{PATH}/lab")]
for ln in out:
    if ln.startswith("gcc"):
        lines.append(t(ln, DIM))
    elif "warning:" in ln:
        k = ln.find(" warning:")
        lines += [t(ln[:k + 9], YELLOW), t("    " + ln[k + 10:], YELLOW)]
    else:
        lines.append(t(ln))
r = subprocess.run([str(LAB / "mask_bugs.exe")], cwd=LAB, capture_output=True, text=True)
lines.append(h("./mask_bugs", f"{PATH}/lab"))
lines += [t(ln, RED if "FAIL" in ln or "hata" in ln else FG) for ln in r.stdout.splitlines()]
render("09_lab_mask.png", f"mehmet@ubuntu: {PATH}/lab", lines)

# 9) Lab 4.3: RCC_PLLCFGR
make("pllcfgr", cwd=LAB)
lines = [h("./pllcfgr", f"{PATH}/lab")]
for ln in exe("pllcfgr", LAB):
    if ln == "OK":
        lines.append(t(ln, GREEN))
    else:
        head, rest = ln.split(": ", 1)
        lines += [t(head + ":", CYAN), t("    " + rest)]
render("10_lab_pllcfgr.png", f"mehmet@ubuntu: {PATH}/lab", lines)
