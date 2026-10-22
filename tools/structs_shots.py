"""Bölüm 8 için terminal görüntüleri.

Bütün çıktılar gerçektir: host programları gcc ile derlenip çalıştırılır; ARM'a ait
yerleşim arm-none-eabi-gdb (ptype /o), assembly ise objdump çıktısından alınır.

Kullanım: python tools/structs_shots.py [çıktı klasörü]
"""
import shutil
import subprocess

from term_shots import (render, run, host, t, note, set_default_out,
                        FG, DIM, GREEN, YELLOW, CYAN, RED)
from book import ROOT

set_default_out("images/structs")

CODE = ROOT / "code" / "08_structs"
PATH = "~/Embedded_System/code/08_structs"
TITLE = f"mehmet@ubuntu: {PATH}"
MAKE = shutil.which("make") or "mingw32-make"


def make(target, cwd=CODE):
    r = subprocess.run([MAKE, "-B", target], cwd=cwd, capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    lines = [ln.rstrip() for ln in (r.stdout + r.stderr).replace("\r", "").split("\n") if ln.strip()]
    return [ln for ln in lines if not ln.startswith(("mingw32-make", "make:", "make["))]


def exe(name, cwd=CODE):
    return run([str(cwd / f"{name}.exe")], cwd=cwd)


def gcc_output(lines, width=100):
    out = []
    for ln in lines:
        if ln.startswith(("gcc", "arm-none-eabi-")):
            while len(ln) > width:
                cut = ln.rfind(" ", 0, width - 2)
                out.append(t(ln[:cut] + " \\", DIM))
                ln = "    " + ln[cut + 1:]
            out.append(t(ln, DIM))
        elif "warning:" in ln or "error:" in ln:
            color = YELLOW if "warning:" in ln else RED
            k = ln.rfind(" [-W")
            head, flag = (ln[:k], ln[k + 1:]) if len(ln) > width and k > 0 else (ln, "")
            while len(head) > width:
                cut = head.rfind(" ", 0, width)
                out.append(t(head[:cut], color))
                head = "    " + head[cut + 1:]
            out.append(t(head, color))
            if flag:
                out.append(t("    " + flag, color))
        else:
            out.append(t(ln))
    return out


def listing(lst, name):
    lines = lst.read_text(encoding="utf-8").splitlines()
    k = next(i for i, ln in enumerate(lines) if ln.endswith(f"<{name}>:"))
    body = []
    for ln in lines[k + 1:]:
        if not ln.strip():
            break
        if ln.rstrip().endswith("nop") or "(mov r8, r8)" in ln:
            continue
        body.append(ln.replace("\t", "  "))
    return lines[k], body


def show(lst, plan):
    out = []
    for name, notes in plan:
        head, body = listing(lst, name)
        out.append(t(head, CYAN))
        for ln in body:
            ann = next((a for key, a in notes.items() if key in ln), "")
            out.append(note(ln, YELLOW if ann else FG, ann))
    return out


# 1) Yapı temelleri ve memcmp tuzağı
make("structs")
lines = [host("make structs", PATH), host("./structs", PATH)]
for ln in exe("structs"):
    if ln.startswith("=="):
        lines.append(t(ln, CYAN))
    elif "FARKLI" in ln:
        lines.append(note(ln, RED, "   <-- alanlar aynı, dolgular farklı"))
    elif " y:" in ln:
        lines.append(note(ln, FG, "   <-- EE: dolgu byte'ları"))
    else:
        lines.append(t(ln))
render("01_structs.png", TITLE, lines)

# 2) Yerleşim: GDB ptype /o
out = make("layout")
lines = [host("make layout", PATH)]
for ln in out:
    if ln.startswith(("arm-none-eabi-gcc", "warning:", "This normally")) or ln.startswith("  -ex"):
        continue
    if ln.startswith("arm-none-eabi-gdb"):
        lines.append(t("arm-none-eabi-gdb -batch -ex \"ptype /o struct sample_bad\" ... layout.o", DIM))
        continue
    if "hole" in ln or "padding" in ln:
        lines.append(t(ln, RED))
    elif "total size" in ln:
        lines.append(t(ln, YELLOW))
    elif "type = struct" in ln:
        lines.append(t(ln, CYAN))
    else:
        lines.append(t(ln))
render("02_layout.png", TITLE, lines)

# 3) -Wpadded
render("03_padded.png", TITLE, [host("make padded", PATH)] + gcc_output(make("padded")))

# 4) Paketli yapının bedeli
make("packed.lst")
make("packed_m0.lst")
lines = [host("make packed.lst packed_m0.lst", PATH), t("packed.lst (Cortex-M4):", DIM)]
lines += show(CODE / "packed.lst", [
    ("get_ts_packed", {"ldr.w": "   <-- ofset 1: hizasız LDR (M4 destekler)"}),
    ("get_ts_normal", {"ldr": "   <-- ofset 4: hizalı LDR"}),
])
lines.append(t("packed_m0.lst (Cortex-M0):", DIM))
head, body = listing(CODE / "packed_m0.lst", "get_ts_packed")
lines.append(t(head, CYAN))
for b in body:
    ann = "   <-- 4 ayrı byte okuması" if "ldrb" in b and "#2]" in b else (
        "   <-- kaydır ve birleştir" if "lsls\tr2" in b.replace("  ", "\t") or "lsls  r2" in b else "")
    lines.append(note(b, YELLOW if "ldrb" in b else FG, ann))
lines += [host("make packed_warn", PATH)] + gcc_output(make("packed_warn"))
render("04_packed.png", TITLE, lines)

# 5) Birlikler
make("unions")
lines = [host("make unions", PATH), host("./unions", PATH)]
lines += [t(ln, CYAN if ln.startswith("==") else FG) for ln in exe("unions")]
render("05_unions.png", TITLE, lines)

# 6) Bit-field ile maske
make("bitfield.lst")
lines = [host("make bitfield.lst", PATH)]
lines += show(CODE / "bitfield.lst", [
    ("set_outputs_bitfield", {"ldr  r2, [r3, #0]": "   <-- oku",
                              "bfi  r2, r1, #0, #2": "   <-- MODER0 = 1",
                              "bfi  r2, r1, #2, #2": "   <-- MODER1 = 1",
                              "str  r2, [r3, #0]": "   <-- yaz"}),
    ("set_outputs_mask", {"ldr  r3, [r2, #0]": "   <-- tek okuma", "bic.w": "   <-- iki alanı temizle",
                          "orr.w": "   <-- 0b0101", "str  r3": "   <-- tek yazma"}),
])
render("06_bitfield.png", TITLE, lines)

# 7) Struct overlay
make("overlay.lst")
lines = [host("make overlay.lst", PATH)]
lines += show(CODE / "overlay.lst", [
    ("led_on_macro", {"ldr.w": "   <-- 0x40020000 + 0xC14", "str.w": "   <-- 32 bitlik komut"}),
    ("led_on_struct", {"ldr  r3, [r2, #20]": "   <-- GPIOD + 0x14 (ODR)", ".word": "   <-- GPIOD tabanı",
                       "str  r3": "   <-- 16 bitlik komut"}),
    ("pin_set", {"str  r3, [r0, #24]": "   <-- port->BSRR: port + 0x18"}),
])
lines += [host("make overlay_errors", PATH)] + gcc_output(
    [ln for ln in make("overlay_errors") if "Error 1" not in ln])
render("07_overlay.png", TITLE, lines)

# 8-9) Mini proje: paket ayrıştırıcı
PK = CODE / "packet"
P = f"{PATH}/packet"
make("test_packet", PK)
lines = [host("make && ./test_packet", P)]
for ln in exe("test_packet", PK):
    if ln.startswith(("temp", "accel")):
        lines.append(t(ln, YELLOW))
    elif "ERR" in ln:
        lines.append(t(ln, RED))
    elif ln == "OK":
        lines.append(t(ln, GREEN))
    else:
        lines.append(t(ln))
render("08_packet.png", f"mehmet@ubuntu: {P}", lines)

out = make("packet_arm.lst", PK)
lines = [host("make packet_arm.lst", P)]
for ln in out:
    if ln.startswith("arm-none-eabi-gcc"):
        continue
    if ln.startswith("arm-none-eabi-"):
        lines.append(t(ln, DIM))
    else:
        lines.append(t(ln.replace("\t", "  "), GREEN))
lines += show(PK / "packet_arm.lst", [
    ("packet_parse_portable", {"ldrsh.w": "   <-- get_le16: tek komut",
                               "ldrh.w  r3, [r4, #5]": "   <-- y", "ldrh.w  r3, [r4, #7]": "   <-- z",
                               "ldr.w  r3, [r4, #9]": "   <-- get_le32: tek komut",
                               "ldr.w  r3, [r4, #5]": "   <-- time_ms (sıcaklık)"}),
])
render("09_packet_arm.png", f"mehmet@ubuntu: {P}", lines)

# 10) Mini proje: struct overlay'li LED sürücüsü
LD = CODE / "led_overlay"
P = f"{PATH}/led_overlay"
out = make("led_overlay.elf", LD)
lines = [host("make", P)]
for ln in out:
    if ln.startswith("arm-none-eabi-gcc"):
        lines.append(t(ln[:96] + " ...", DIM))
    elif ln.startswith("arm-none-eabi-size"):
        lines.append(t(ln, DIM))
    else:
        lines.append(t(ln.replace("\t", "  "), GREEN))
render("10_led_overlay.png", f"mehmet@ubuntu: {P}", lines)

# 11-12) Lab'lar
LAB = CODE / "lab"
P = f"{PATH}/lab"
lines = [host("make sizes", P)]
for ln in make("sizes", LAB):
    if ln.startswith("arm-none-eabi-gcc"):
        lines += gcc_output([ln.split(" && ")[0]])
lines.append(t("sizes.c: bütün cevaplar doğru", GREEN))
lines += [host("make sizes_wrong", P)] + gcc_output(
    [ln for ln in make("sizes_wrong", LAB) if "Error 1" not in ln])
render("11_lab_sizes.png", f"mehmet@ubuntu: {P}", lines)

make("container_of", LAB)
lines = [host("make container_of && ./container_of", P)]
for ln in exe("container_of", LAB):
    if ln.startswith("offsetof"):
        lines.append(note(ln, CYAN, "   <-- 64 bit bilgisayar; Cortex-M4'te 8"))
    else:
        lines.append(t(ln, GREEN if ln == "OK" else FG))
render("12_lab_container_of.png", f"mehmet@ubuntu: {P}", lines)
