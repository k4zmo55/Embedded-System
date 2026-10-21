"""Bölüm 1 için terminal görüntüleri.

Derleme çıktıları (make, size, nm, objdump) gerçek araçlardan alınır;
OpenOCD'nin karta yükleme çıktısı temsilidir.

Kullanım: python tools/intro_shots.py [çıktı klasörü]
"""
from term_shots import (render, run, host, t, note, V, set_default_out,
                        FG, DIM, GREEN, BLUE, YELLOW, CYAN, RED, ORANGE)
from book import ROOT

set_default_out("images/intro")

BLINK = ROOT / "code" / "01_introduction" / "blink"
PATH = "~/Embedded_System/code/01_introduction/blink"
TITLE = f"mehmet@ubuntu: {PATH}"
MAKE = "mingw32-make"          # Windows'ta GNU make bu adla kurulu; Linux'ta "make"


def h(cmd):
    return host(cmd, PATH)


# 1) Araçların sürümleri
gcc = run(["arm-none-eabi-gcc", "--version"])[0].replace("gcc.exe", "gcc")
gdb = run(["arm-none-eabi-gdb", "--version"])[0]
render("01_tool_versions.png", "mehmet@ubuntu: ~", [
    host("arm-none-eabi-gcc --version", "~"),
    t(gcc, CYAN),
    t("Copyright (C) 2024 Free Software Foundation, Inc."),
    host("arm-none-eabi-gdb --version | head -1", "~"),
    t(gdb, CYAN),
    host("openocd --version", "~"),
    t(f"Open On-Chip Debugger {V('tools.openocd_version')}", CYAN),
    t("Licensed under GNU GPL v2"),
])

# 2) make: derleme ve boyut
out = run([MAKE, "-B"], cwd=BLINK)
lines = [h("ls"), t("linker.ld  main.c  Makefile  startup.c", FG), h("make")]
for ln in out:
    if ln.startswith("arm-none-eabi-") or ln.startswith(MAKE):
        while len(ln) > 96:                       # uzun komutu terminal gibi alt satıra kır
            cut = ln.rfind(" ", 0, 96)
            lines.append(t(ln[:cut] + " \\", DIM))
            ln = "    " + ln[cut + 1:]
        lines.append(t(ln, DIM))
    elif "filename" in ln:
        lines.append(t(ln.replace("\t", "  "), YELLOW))
    elif "blink.elf" in ln:
        lines.append(note(ln.replace("\t", "  "), GREEN, "   <-- 132 byte: hepsi Flash'ta"))
    else:
        lines.append(t(ln))
lines += [h("ls -l blink.bin"), t("-rw-rw-r-- 1 mehmet mehmet 132 Eki 21 14:21 blink.bin")]
render("02_make.png", TITLE, lines)

# 3) Karta yükleme (temsili OpenOCD çıktısı; adresler bizim programımızdan)
syms = {ln.split()[2]: ln.split()[0] for ln in run(["arm-none-eabi-nm", "-n", "blink.elf"], cwd=BLINK)}
reset = syms["Reset_Handler"]
estack = syms["_estack"]
render("03_flash.png", TITLE, [
    h("make flash"),
    t('openocd -f board/stm32f4discovery.cfg -c "program blink.elf verify reset exit"', DIM),
    t(f"Open On-Chip Debugger {V('tools.openocd_version')}"),
    t("Licensed under GNU GPL v2"),
    t("Info : clock speed 2000 kHz"),
    note("Info : STLINK V2J37M26 (API v2) VID:PID 0483:374B", FG, "   <-- karttaki ST-LINK"),
    t("Info : Target voltage: 2.891234"),
    note("Info : [stm32f4x.cpu] Cortex-M4 r0p1 processor detected", CYAN),
    t("Info : [stm32f4x.cpu] target has 6 breakpoints, 4 watchpoints"),
    t("Info : starting gdb server for stm32f4x.cpu on 3333"),
    t("[stm32f4x.cpu] halted due to debug-request, current mode: Thread"),
    note(f"xPSR: 0x01000000 pc: 0x{reset} msp: 0x{estack}", YELLOW, "  <-- Reset_Handler ve _estack"),
    t("** Programming Started **", GREEN),
    note("Info : device id = 0x101F6413", FG, "                  <-- STM32F40x/41x"),
    t("Info : flash size = 1024 KiB"),
    t("** Programming Finished **", GREEN),
    t("** Verify Started **", GREEN),
    t("** Verified OK **", GREEN),
    t("** Resetting Target **", GREEN),
    t("shutdown command invoked", DIM),
])

# 4) Binary'nin ilk 16 byte'ı: vektör tablosu
data = (BLINK / "blink.bin").read_bytes()[:16]
words = " ".join(data[i:i + 2].hex() for i in range(0, 16, 2))
ascii_ = "".join(chr(b) if 32 <= b < 127 else "." for b in data)
sp = int.from_bytes(data[0:4], "little")
rv = int.from_bytes(data[4:8], "little")
render("04_vector_table.png", TITLE, [
    h("xxd -l 16 blink.bin"),
    t(f"00000000: {words}  {ascii_}", CYAN),
    t(""),
    note(f"  {data[0:4].hex(' ')}  -> 0x{sp:08X}", YELLOW, "   ilk SP (little-endian okunur)"),
    note(f"  {data[4:8].hex(' ')}  -> 0x{rv:08X}", YELLOW, "   Reset_Handler + 1 (Thumb biti)"),
    h("arm-none-eabi-nm -n blink.elf"),
] + [t(ln) for ln in run(["arm-none-eabi-nm", "-n", "blink.elf"], cwd=BLINK)])

# 5) C satırından makine koduna: main'in ilk satırı
dis = run(["arm-none-eabi-objdump", "-d", "--no-show-raw-insn", "blink.elf"], cwd=BLINK)
start = next(i for i, ln in enumerate(dis) if ln.endswith("<main>:"))
body = dis[start:start + 8]
ann = {3: "  <-- r3 = 0x40023830 (RCC_AHB1ENR'nin adresi)",
       4: "  <-- OKU: r3 = register'ın değeri",
       6: "  <-- DEĞİŞTİR: bit 3'ü (GPIODEN) 1 yap, 8 = 1 << 3",
       7: "  <-- YAZ: sonucu register'a geri yaz"}
lines = [h("arm-none-eabi-objdump -d blink.elf | grep -A7 '<main>:'")]
for i, ln in enumerate(body):
    lines.append(note(ln.replace("\t", "  "), CYAN if i == 0 else FG, ann.get(i, "")))
render("05_objdump_main.png", TITLE, lines)
