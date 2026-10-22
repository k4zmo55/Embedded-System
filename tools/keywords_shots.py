"""Bölüm 6 için terminal görüntüleri.

Derleme, nm, size, objdump çıktıları ve linker hataları gerçektir. Linker hata
mesajlarındaki Windows yolları ve geçici dosya adları Ubuntu'daki karşılıklarına
çevrilir (mesajın kendisi değişmez). OpenOCD/kart davranışı anlatımı metindedir.

Kullanım: python tools/keywords_shots.py [çıktı klasörü]
"""
import re
import shutil
import subprocess

from term_shots import (render, host, t, note, set_default_out,
                        FG, DIM, GREEN, YELLOW, CYAN, RED)
from book import ROOT

set_default_out("images/keywords")

CODE = ROOT / "code" / "06_keywords"
PATH = "~/Embedded_System/code/06_keywords"
MAKE = shutil.which("make") or "mingw32-make"


def make(target, cwd):
    r = subprocess.run([MAKE, "-B", target], cwd=cwd, capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    lines = [ln.rstrip() for ln in (r.stdout + r.stderr).splitlines() if ln.strip()]
    return [ln for ln in lines if not ln.startswith(("mingw32-make", "make:", "make["))]


def linux_paths(ln):
    """Windows'a özgü yolları Ubuntu'daki karşılıklarına çevirir."""
    ln = re.sub(r"C:/Program Files \(x86\)/Arm GNU Toolchain arm-none-eabi/14\.2 rel1/bin/\.\./lib/gcc/"
                r"arm-none-eabi/14\.2\.1/\.\./\.\./\.\./\.\./arm-none-eabi/bin/ld\.exe",
                "/opt/arm-gnu-toolchain/bin/../arm-none-eabi/bin/ld", ln)
    ln = re.sub(r"C:\\Users\\mehme\\AppData\\Local\\Temp\\(cc\w+)\.o", r"/tmp/\1.o", ln)
    ln = ln.replace("C:\\Users\\mehme\\Desktop\\Embedded_System\\code\\06_keywords\\linkage/",
                    "").replace("collect2.exe", "collect2")
    return ln


def wrap(ln, color, width=98):
    out = []
    while len(ln) > width:
        cut = ln.rfind(" ", 0, width)
        if cut <= 0:
            cut = width
        out.append(t(ln[:cut], color))
        ln = "    " + ln[cut:].lstrip()
    out.append(t(ln, color))
    return out


def listing(lst_path, name):
    lines = lst_path.read_text(encoding="utf-8").splitlines()
    k = next(i for i, ln in enumerate(lines) if re.search(rf"<{re.escape(name)}>:$", ln))
    body = []
    for ln in lines[k + 1:]:
        if not ln.strip():
            break
        if "nop" in ln or ".word" in ln:
            continue
        body.append(ln.replace("\t", "  "))
    return lines[k], body


def show(lst_path, plan):
    out = []
    for name, notes in plan:
        head, body = listing(lst_path, name)
        out.append(t(head, CYAN))
        for ln in body:
            ann = next((a for key, a in notes.items() if key in ln), "")
            out.append(note(ln, YELLOW if ann else FG, ann))
    return out


# 1) Değişkenler nereye yerleşti?
SEC = CODE / "sections"
P = f"{PATH}/sections"
lines = [host("make", P)]
for ln in make("sections.elf", SEC):
    if ln.startswith("arm-none-eabi-gcc"):
        continue
    if ln.startswith("arm-none-eabi-size"):
        lines.append(t(ln, DIM))
    elif "filename" in ln:
        lines.append(t(ln.replace("\t", "  "), YELLOW))
    else:
        lines.append(t(ln.replace("\t", "  "), GREEN))
ann = {"next_id": "  .text  (kod, Flash)", " main": "  .text",
       "crc_table": "  .rodata (const, Flash)", "_sidata": "  .data'nın Flash'taki kopyası",
       "boot_count": "  .data  (ilk değerli, RAM)", "banner": "  .data  (işaretçinin kendisi)",
       "id.0": "  .bss   (fonksiyon içi static)", "error_count": "  .bss   (ilk değersiz)",
       "zero_init": "  .bss   (= 0 ile başlayan)", "_estack": "  RAM'in sonu"}
lines.append(host("make nm", P))
for ln in make("nm", SEC):
    if ln.startswith(("arm-none-eabi", "  ")) or "grep" in ln:
        continue
    a = next((v for k, v in ann.items() if ln.endswith(k.strip()) or k in ln), "")
    color = CYAN if " 2000" in ln[:9] or ln.startswith("2000") else FG
    lines.append(note(ln, color, ("  <--" + a) if a else ""))
render("01_sections.png", f"mehmet@ubuntu: {P}", lines)

lines = [host("make headers", P)]
started = False
for ln in make("headers", SEC):
    started = started or ln.lstrip().startswith("0 .isr_vector")
    if not started or ln.startswith(("arm-none-eabi", "--")):
        continue
    if ".data" in ln:
        lines.append(note(ln, YELLOW, "  <-- VMA RAM, LMA Flash"))
    else:
        lines.append(t(ln, CYAN if ln.lstrip()[0].isdigit() else DIM))
render("02_headers.png", f"mehmet@ubuntu: {P}", lines)

# 2) volatile'sız ve volatile'lı kod
VOL = CODE / "volatile"
make("volatile_demo.lst", VOL)
lst = VOL / "volatile_demo.lst"
P = f"{PATH}/volatile"
render("03_wait_flag.png", f"mehmet@ubuntu: {P}", [host("make", P), host("less volatile_demo.lst", P)] + show(lst, [
    ("wait_plain", {"ldr  r3, [r3, #0]": "    <-- bayrak BİR KEZ okunur",
                    "b.n": "    <-- kendine dallan: sonsuz döngü"}),
    ("wait_vol", {"ldr  r3, [r2, #4]": "    <-- her turda yeniden okunur"}),
]))
render("04_dead_store.png", f"mehmet@ubuntu: {P}", show(lst, [
    ("unlock_plain", {"str.w": "  <-- sadece İKİNCİ yazma kaldı!"}),
    ("unlock_vol", {"str.w  r1": "  <-- KEY1", "str.w  r2": "  <-- KEY2"}),
    ("delay_plain", {"bx": "  <-- döngü tamamen silindi"}),
    ("read_twice_plain", {"lsls": "  <-- bir okuma x 2"}),
    ("read_twice_vol", {"ldr.w  r0": "  <-- 1. okuma", "ldr.w  r3": "  <-- 2. okuma"}),
]))

# 3) Mini proje: volatile'lı ve volatile'sız wait_ms
BL = CODE / "systick_blink"
P = f"{PATH}/systick_blink"
out = make("all", BL)
make("lst", BL)
lines = [host("make", P)]
for ln in out:
    if ln.startswith("arm-none-eabi-gcc"):
        lines += wrap(ln, DIM)
    elif ln.startswith("arm-none-eabi-size"):
        continue
    elif "filename" in ln:
        continue
    else:
        lines.append(t(ln.replace("\t", "  "), GREEN))
render("05_blink_build.png", f"mehmet@ubuntu: {P}", lines)

lines = [host("grep -A8 '<wait_ms' blink_ok.lst", P)]
lines += show(BL / "blink_ok.lst", [("wait_ms.constprop.0", {
    "ldr  r1": "        <-- start = g_ticks", "ldr  r3": "        <-- g_ticks'i yeniden oku",
    "bcc.n": "        <-- 500 olmadıysa tekrar"})])
lines += [host("grep -A2 '<wait_ms' blink_bug.lst", P)]
lines += show(BL / "blink_bug.lst", [("wait_ms.constprop.0", {
    "b.n": "        <-- g_ticks hiç okunmuyor: sonsuz döngü"})])
render("06_blink_wait.png", f"mehmet@ubuntu: {P}", lines)

# 4) Bağlantı: semboller ve linker hataları
LK = CODE / "linkage"
P = f"{PATH}/linkage"
make("app.elf", LK)
lines = [host("make nm", P)]
nm_ann = {"update_peak": "  <-- t: static fonksiyon (dosyaya özel)",
          "counter_add": "  <-- T: global fonksiyon",
          "counter_peak": "  <-- T", "g_event_count": "  <-- B: global (extern ile paylaşılır)",
          "s_peak": "  <-- b: static global", "calls.0": "  <-- b: fonksiyon içi static"}
for ln in make("nm", LK):
    if ln.startswith("arm-none-eabi"):
        continue
    a = next((v for k, v in nm_ann.items() if ln.endswith(k)), "")
    lines.append(note(ln, CYAN, a))
lines.append(host("make try_private", P))
for ln in make("try_private", LK):
    if ln.startswith("arm-none-eabi-gcc"):
        continue
    ln = linux_paths(ln)
    lines += wrap(ln, RED if "undefined" in ln or "error" in ln else FG)
lines.append(host("make bad", P))
for ln in make("bad", LK):
    if ln.startswith("arm-none-eabi-gcc"):
        continue
    ln = linux_paths(ln)
    for part in re.split(r"(?<=; )", ln):
        lines += wrap(part, RED if "multiple" in part or "error" in part else FG)
render("07_linkage.png", f"mehmet@ubuntu: {P}", lines)

# 5) Lab'lar
LAB = CODE / "lab"
P = f"{PATH}/lab"
make("all", LAB)
lines = [host("make square.lst && grep -A4 '<square' square.lst", P)]
lines += show(LAB / "square.lst", [
    ("square", {"ldr  r3": "   <-- 1. okuma", "ldr  r0, [r0": "   <-- 2. okuma (arada değişebilir)"}),
    ("square_fixed", {"ldr": "   <-- tek okuma"}),
])
render("08_lab_square.png", f"mehmet@ubuntu: {P}", lines)

lines = [host("grep -A4 '<ticks_read_bad>' ticks64.lst ticks64_m0.lst", P)]
head, body = listing(LAB / "ticks64.lst", "ticks_read_bad")
lines.append(t("ticks64.lst (Cortex-M4):", DIM))
lines.append(t(head, CYAN))
lines += [note(b, YELLOW if "ldrd" in b else FG, "   <-- tek LDRD" if "ldrd" in b else "") for b in body]
head, body = listing(LAB / "ticks64_m0.lst", "ticks_read_bad")
lines.append(t("ticks64_m0.lst (Cortex-M0):", DIM))
lines.append(t(head, CYAN))
for b in body:
    a = "   <-- alt 32 bit" if "[r3, #0]" in b else ("   <-- üst 32 bit: arada kesme gelebilir" if "[r3, #4]" in b else "")
    lines.append(note(b, YELLOW if a else FG, a))
render("09_lab_ticks64.png", f"mehmet@ubuntu: {P}", lines)

lines = [host("make qual_errors", P)]
for ln in make("qual_errors", LAB):
    if ln.startswith("arm-none-eabi-gcc"):
        continue
    lines += wrap(ln, RED if "error" in ln else FG)
render("10_lab_qualifiers.png", f"mehmet@ubuntu: {P}", lines)
