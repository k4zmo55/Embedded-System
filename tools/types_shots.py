"""Bölüm 4 için terminal görüntüleri.

Bütün çıktılar gerçektir: host programları gcc ile derlenip çalıştırılır, ARM'a ait
bilgiler arm-none-eabi-gcc ve objdump çıktısından alınır. Host'ta çalıştırılabilir
dosyaların uzantısı (.exe) görüntüde gösterilmez.

Kullanım: python tools/types_shots.py [çıktı klasörü]
"""
import shutil
import subprocess

from term_shots import (render, run, host, t, note, set_default_out,
                        FG, DIM, GREEN, YELLOW, CYAN, RED, MAGENTA)
from book import ROOT

set_default_out("images/types")

CODE = ROOT / "code" / "04_data_types"
PATH = "~/Embedded_System/code/04_data_types"
TITLE = f"mehmet@ubuntu: {PATH}"
MAKE = shutil.which("make") or "mingw32-make"


def h(cmd, path=PATH):
    return host(cmd, path)


def make(target, cwd=CODE):
    """make çalıştırır, (komut satırları, diğer satırlar) döndürür; hata olsa da çıktıyı verir."""
    r = subprocess.run([MAKE, "-B", target], cwd=cwd, capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    lines = [ln.rstrip() for ln in (r.stdout + r.stderr).replace("\r", "").split("\n") if ln.strip()]
    return [ln for ln in lines if not ln.startswith(("mingw32-make", "make:", "make["))]


def exe(name, cwd=CODE):
    return run([str(cwd / f"{name}.exe")], cwd=cwd)


def wrap(ln, color=DIM, width=100):
    out = []
    while len(ln) > width:
        cut = ln.rfind(" ", 0, width)
        out.append(t(ln[:cut] + " \\", color))
        ln = "    " + ln[cut + 1:]
    out.append(t(ln, color))
    return out


def gcc_output(lines, cmd_prefixes=("gcc", "arm-none-eabi-", "echo")):
    """Derleyici çıktısını renklendirir: komutlar sönük, uyarılar sarı."""
    out = []
    for ln in lines:
        if ln.startswith(cmd_prefixes):
            out += wrap(ln)
        elif "warning:" in ln:
            # uzun uyarıyı " [-W...]" bayrağından önce böl (kaynak satırları ve ^ işaretleri bozulmasın)
            k = ln.rfind(" [-W")
            if len(ln) > 96 and k > 0:
                head, flag = ln[:k], ln[k + 1:]
                while len(head) > 96:
                    cut = head.rfind(" ", 0, 96)
                    out.append(t(head[:cut], YELLOW))
                    head = "    " + head[cut + 1:]
                out.append(t(head + " " + flag, YELLOW))
            else:
                out.append(t(ln, YELLOW))
        elif "error:" in ln:
            out.append(t(ln, RED))
        else:
            out.append(t(ln))
    return out


# 1) ARM derleyicisine tiplerin boyutlarını sormak
lines = [h("make arm-types")]
for ln in make("arm-types"):
    if ln.startswith(("echo", "grep")) or ln.startswith("  grep"):
        continue
    if "__SIZEOF_LONG__" in ln:
        lines.append(note(ln, CYAN, "      <-- long 4 byte (x86-64 Linux'ta 8)"))
    elif "__CHAR_UNSIGNED__" in ln:
        lines.append(note(ln, CYAN, "    <-- ARM'da char işaretsiz!"))
    elif "__INT32_TYPE__" in ln:
        lines.append(note(ln, CYAN, "  <-- int32_t = long int"))
    else:
        lines.append(t(ln, CYAN))
render("01_arm_types.png", TITLE, lines)

# 2) int32_t'yi %d ile yazdırmak ARM'da uyarı verir
render("02_stdint_warn.png", TITLE, [h("make stdint_arm_warn")] + gcc_output(make("stdint_arm_warn")))

# 3) İşaretli taşma: -O0 ile -O2 farklı sonuç
make("overflow-O0")
make("overflow-O2")
lines = [h("make overflow-O0 overflow-O2"), t("gcc -std=c11 -O0 overflow.c -o overflow-O0", DIM),
         t("gcc -std=c11 -O2 overflow.c -o overflow-O2", DIM), h("./overflow-O0")]
lines += [note(ln, FG, "   <-- toplama yapıldı, sardı" if "will_grow(" in ln else "")
          for ln in exe("overflow-O0")]
lines.append(h("./overflow-O2"))
lines += [note(ln, RED if "will_grow(" in ln else FG,
               "   <-- derleyici 'her zaman 1' dedi" if "will_grow(" in ln else "")
          for ln in exe("overflow-O2")]
render("03_overflow.png", TITLE, lines)

# 4) Aynı fonksiyon Cortex-M4 için -O2: tek komut
make("overflow_arm.lst")
dis = (CODE / "overflow_arm.lst").read_text(encoding="utf-8").splitlines()
k = next(i for i, ln in enumerate(dis) if ln.endswith("<will_grow>:"))
lines = [h("make overflow_arm.lst"),
         h("grep -A2 '<will_grow>:' overflow_arm.lst"),
         t(dis[k], CYAN),
         note(dis[k + 1].replace("\t", "  "), FG, "   <-- return 1;"),
         t(dis[k + 2].replace("\t", "  "))]
render("04_overflow_arm.png", TITLE, lines)

# 5) UBSan tanımsız davranışı yakalar
make("ub_mul")
lines = [h("make ub_mul ub_mul-san"), t("gcc -std=c11 -O2 -Wall -Wextra ub_mul.c -o ub_mul", DIM),
         t("gcc -std=c11 -O2 -fsanitize=undefined -fsanitize-undefined-trap-on-error ub_mul.c -o ub_mul-san",
           DIM),
         h("./ub_mul")]
lines += [note(ln, FG, "        <-- 'doğru' görünüyor") for ln in exe("ub_mul")]
lines += [h("./ub_mul-san"),
          note("Illegal instruction (core dumped)", RED, "   <-- UBSan: işaretli taşma!")]
render("05_ub_san.png", TITLE, lines)

# 6) Terfi ve dönüşüm tuzakları: çıktı
make("promotions")
render("06_promotions.png", TITLE, [h("make promotions"), h("./promotions")]
       + [t(ln, CYAN) for ln in exe("promotions")])

# 7) -Wall -Wextra uyarıları (size_t'nin adı platforma göre değiştiği için sizeof satırı alınmadı)
warn = make("warnings")
keep, skip = [], False
for ln in warn:
    if "promotions.c:31" in ln:
        skip = True
        continue
    if skip and (ln.startswith("promotions.c:") and "promotions.c:31" not in ln):
        skip = False
    if not skip:
        keep.append(ln)
render("07_warnings.png", TITLE, [h("make warnings")] + gcc_output(keep), min_cols=90)

# 8) Endianness: x86 ve ARM ikisi de little-endian
make("endian")
render("08_endian.png", TITLE, [h("make endian"), h("./endian")] + [t(ln, CYAN) for ln in exe("endian")])

make("endian_arm.lst")
lst = (CODE / "endian_arm.lst").read_text(encoding="utf-8").replace("\r", "").split("\n")
lines = [h("make endian_arm.lst"), h("grep -A3 -E '<(swap32|swap16|load_be32)>:' endian_arm.lst")]
for name, ann in (("swap32", "  <-- 4 satırlık C kodu = tek REV komutu"),
                  ("swap16", "  <-- REV16"),
                  ("load_be32", "  <-- 4 byte oku + REV")):
    k = next(i for i, ln in enumerate(lst) if ln.endswith(f"<{name}>:"))
    lines.append(t(lst[k], CYAN))
    body = []
    for ln in lst[k + 1:]:
        if not ln.strip():
            break
        if "nop" not in ln:
            body.append(ln)
    for j, ln in enumerate(body):
        lines.append(note(ln.replace("\t", "  "), FG, ann if j == 0 else ""))
render("09_endian_arm.png", TITLE, lines)

# 9) double, float ve FPU
make("fpu_arm.lst")
lst = (CODE / "fpu_arm.lst").read_text(encoding="utf-8").replace("\r", "").split("\n")
lines = [h("make fpu_arm.lst"), h("cat fpu_arm.lst")]
for name in ("scale_slow", "scale_fast"):
    k = next(i for i, ln in enumerate(lst) if ln.endswith(f"<{name}>:"))
    lines.append(t(lst[k], CYAN))
    for ln in lst[k + 1:]:
        if not ln.strip():
            break
        s = ln.replace("\t", "  ")
        if "__aeabi" in ln:
            lines.append(note(s, YELLOW, "   <-- yazılımla double işlem"))
        elif "vmul.f32" in ln:
            lines.append(note(s, GREEN, "         <-- FPU: tek komut"))
        elif ".word" in ln or "nop" in ln:
            continue
        else:
            lines.append(t(s))
render("10_fpu_arm.png", TITLE, lines)

# 10) Sensör verisi
make("sensor")
render("11_sensor.png", TITLE, [h("make sensor"), h("./sensor")] + [t(ln, CYAN) for ln in exe("sensor")])

# 11) Mini proje: hexdump
HEX = CODE / "hexdump"
make("hexdump", cwd=HEX)
render("12_hexdump.png", f"mehmet@ubuntu: {PATH}/hexdump",
       [h("make run", f"{PATH}/hexdump"), t("./hexdump", DIM)] + [t(ln, CYAN) for ln in exe("hexdump", HEX)])

# 12) Lab 3.4: hatalı kod, uyarılar ve çıktı
LAB = CODE / "lab"
lines = [h("make bugs", f"{PATH}/lab")] + gcc_output(make("bugs", cwd=LAB)) + [h("./bugs", f"{PATH}/lab")]
lines += [t(ln, RED) for ln in exe("bugs", LAB)]
render("13_lab_bugs.png", f"mehmet@ubuntu: {PATH}/lab", lines)
