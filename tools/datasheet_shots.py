"""Bölüm 3 için terminal görüntüleri.

pdfgrep çıktısı, belgelerin gerçek metninden (sources/text/) üretilir; metin yoksa
görüntü atlanır. GDB oturumu temsilidir; adresler ve alan adları RM0090'dan.

Kullanım: python tools/datasheet_shots.py [çıktı klasörü]
"""
from term_shots import (render, run, host, gdb, t, note, set_default_out,
                        FG, DIM, GREEN, YELLOW, CYAN, MAGENTA)
from book import ROOT

set_default_out("images/datasheet")

TEXT = ROOT / "sources" / "text" / "rm0090.txt"
DOCS = "~/docs"


def pdfgrep(pattern, limit=8):
    """'sayfa: satır' biçiminde eşleşmeler (pdfgrep -n gibi)."""
    out, page = [], 0
    for line in TEXT.read_text(encoding="utf-8").split("\n"):
        if line.startswith("===== PAGE "):
            page = int(line.split()[2])
        elif pattern in line and ". . ." not in line:
            out.append(f"{page}: {line.strip()}")
    return out[:limit]


# 1) Reference manual'da register aramak
if TEXT.exists():
    lines = [host('pdfgrep -n "RCC APB1 peripheral clock enable register" RM0090.pdf', DOCS)]
    for ln in pdfgrep("RCC APB1 peripheral clock enable register"):
        if ln.startswith("184"):
            lines.append(note(ln, FG, "   <-- Bölüm 6: STM32F42x/43x"))
        elif ln.startswith("246"):
            lines.append(note(ln, CYAN, "                  <-- Bölüm 7: STM32F405/407"))
        else:
            lines.append(note(ln, DIM, "                       <-- içindekiler sayfası"))
    lines.append(host('pdfgrep -n "Address: 0xE004 2000" RM0090.pdf', DOCS))
    lines += [t(ln) for ln in pdfgrep("Address: 0xE004 2000")]
    lines.append(host('pdfgrep -n "Base address: 0x1FFF 7A" RM0090.pdf', DOCS))
    lines += [t(ln) for ln in pdfgrep("Base address: 0x1FFF 7A")]
    render("01_pdfgrep.png", f"mehmet@ubuntu: {DOCS}", lines)
else:
    print("  atlandı (sources/text yok): 01_pdfgrep.png")

# 2) GDB ile kimlik register'larını okumak (temsili; satır ve adres gerçek ELF'ten)
PATH = "~/Embedded_System/code/03_reading_datasheets/chip_id"
CHIP = ROOT / "code" / "03_reading_datasheets" / "chip_id"
src = (CHIP / "main.c").read_text(encoding="utf-8").splitlines()
LINE = next(i + 1 for i, ln in enumerate(src) if "RCC_AHB1ENR |= (1u << 3);" in ln)
dis = run(["arm-none-eabi-objdump", "-dl", "chip_id.elf"], cwd=CHIP)
k = next(i for i, ln in enumerate(dis) if ln.endswith(f"main.c:{LINE}"))
ADDR = dis[k + 1].split(":")[0].strip()
render("02_gdb_chip_id.png", f"mehmet@ubuntu: {PATH} — arm-none-eabi-gdb", [
    host("make debug", PATH),
    t("...", DIM),
    gdb("x/wx 0xE0042000"),
    note("0xe0042000:     0x101f6413", CYAN, "     <-- REV_ID = 0x101F, DEV_ID = 0x413"),
    gdb("x/hx 0x1FFF7A22"),
    note("0x1fff7a22:     0x0400", CYAN, "         <-- 0x400 = 1024 KB Flash"),
    gdb("x/3wx 0x1FFF7A10"),
    note("0x1fff7a10:     0x00330029      0x3137470d      0x34393932", CYAN, "  <-- 96 bit UID"),
    gdb(f"break main.c:{LINE}"),
    t(f"Breakpoint 1 at 0x{ADDR}: file main.c, line {LINE}."),
    gdb("continue"),
    t("Continuing."),
    t(""),
    t(f"Breakpoint 1, main () at main.c:{LINE}", YELLOW),
    t(f"{LINE}          {src[LINE - 1].strip()}"),
    gdb("print/x info"),
    note("$1 = {dev_id = 0x413, rev_id = 0x101f, flash_kb = 0x400, uid = {0x330029,",
         GREEN),
    t("  0x3137470d, 0x34393932}}", GREEN),
])
