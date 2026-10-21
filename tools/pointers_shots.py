"""Bölüm 6 için terminal görüntüleri.

Bütün çıktılar gerçektir: host programları gcc ile derlenip çalıştırılır, ARM'a ait
bilgiler arm-none-eabi-gcc, objdump ve nm çıktısından alınır. Host'ta çalıştırılabilir
dosyaların uzantısı (.exe) görüntüde gösterilmez.

Kullanım: python tools/pointers_shots.py [çıktı klasörü]
"""
import re
import shutil
import subprocess

from term_shots import (render, run, host, t, note, set_default_out,
                        FG, DIM, GREEN, YELLOW, CYAN, RED)
from book import ROOT

set_default_out("images/pointers")

CODE = ROOT / "code" / "06_pointers"
PATH = "~/Embedded_System/code/06_pointers"
TITLE = f"mehmet@ubuntu: {PATH}"
MAKE = shutil.which("make") or "mingw32-make"


def make(target, cwd=CODE):
    r = subprocess.run([MAKE, "-B", target], cwd=cwd, capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    lines = [ln.rstrip() for ln in (r.stdout + r.stderr).replace("\r", "").split("\n") if ln.strip()]
    return [ln for ln in lines if not ln.startswith(("mingw32-make", "make:", "make["))
            and "Entering directory" not in ln and "Leaving directory" not in ln]


def exe(name, cwd=CODE, stdin=None):
    if stdin is None:
        return run([str(cwd / f"{name}.exe")], cwd=cwd)
    with open(cwd / stdin, encoding="utf-8") as f:
        r = subprocess.run([str(cwd / f"{name}.exe")], cwd=cwd, stdin=f, capture_output=True,
                           text=True, encoding="utf-8", errors="replace")
    return [ln.rstrip() for ln in r.stdout.replace("\r", "").split("\n") if ln.strip()]


def gcc_output(lines):
    """Derleyici çıktısı: komutlar sönük, uyarılar sarı, notlar ve kaynak satırları normal."""
    out = []
    for ln in lines:
        if ln.startswith(("gcc", "arm-none-eabi-")):
            out.append(t(ln, DIM))
        elif "warning:" in ln:
            k = ln.rfind(" [-W")
            head, flag = (ln[:k], ln[k + 1:]) if len(ln) > 100 and k > 0 else (ln, "")
            while len(head) > 100:
                cut = head.rfind(" ", 0, 100)
                out.append(t(head[:cut], YELLOW))
                head = "    " + head[cut + 1:]
            out.append(t(head, YELLOW))
            if flag:
                out.append(t("    " + flag, YELLOW))
        elif "error:" in ln:
            out.append(t(ln, RED))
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
        if ln.strip() == "nop" or ln.endswith("\tnop"):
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


# 1) * ve &, işaretçi aritmetiği
make("basics")
lines = [host("make basics", PATH), host("./basics", PATH)]
for ln in exe("basics"):
    if ln.startswith("=="):
        lines.append(t(ln, CYAN))
    elif "sizeof(q)" in ln:
        lines.append(note(ln, FG, "   <-- ARM'da sizeof(q) = 4"))
    else:
        lines.append(t(ln))
render("01_basics.png", TITLE, lines)

# 2) Parametredeki dizi işaretçidir
lines = [host("make decay", PATH)] + gcc_output(make("decay")) + [host("./decay", PATH)]
for ln in exe("decay"):
    lines.append(note(ln, RED if "fonksiyon" in ln else FG,
                      "   <-- dizinin değil, işaretçinin boyutu" if "fonksiyon" in ln else ""))
render("02_decay.png", TITLE, lines)

# 3) Kendi string fonksiyonlarımız
lines = [host("make mystring", PATH)] + gcc_output(make("mystring")) + [host("./mystring", PATH)]
for ln in exe("mystring"):
    lines.append(t(ln, RED if "bozuk" in ln else (GREEN if ln == "OK" else FG)))
render("03_mystring.png", TITLE, lines)

# 4) memset tuzağı
make("memset_arm.lst")
make("memset_arm_fixed.lst")
lines = [host("make memset_arm.lst && grep -A7 '<memset>:' memset_arm.lst", PATH)]
lines += show(CODE / "memset_arm.lst", [
    ("memset", {"bl": "   <-- memset kendini çağırıyor: sonsuz özyineleme"}),
    ("clear_buffer", {"b.w": "   <-- döngü yerine memset çağrısı"}),
])
lines.append(host("make memset_arm_fixed.lst   # -fno-tree-loop-distribute-patterns", PATH))
lines += show(CODE / "memset_arm_fixed.lst", [
    ("memset", {"strb.w": "   <-- gerçek döngü: byte byte yaz", "bne.n": "   <-- n bitene kadar"}),
])
render("04_memset_trap.png", TITLE, lines)

# 5) Register erişimi ve ofset tuzağı
make("regaccess.lst")
lines = [host("make regaccess.lst && less regaccess.lst", PATH)]
lines += show(CODE / "regaccess.lst", [
    ("led_on_macro", {".word": "   <-- 0x40020000 + 0xC14 = 0x40020C14 (GPIOD_ODR)",
                      "ldr.w": "   <-- oku", "orr.w": "   <-- bit 12'yi kur", "str.w": "   <-- yaz"}),
    ("led_on_wrong", {"ldr.w": "   <-- 0x40020C50: YANLIŞ adres!"}),
    ("write_aa55", {"mov.w": "   <-- adres", "movw": "   <-- değer", "strh": "   <-- 16 bit yaz"}),
])
render("05_regaccess.png", TITLE, lines)

# 6) Fonksiyon işaretçileri
make("fnptr")
lines = [host("make fnptr", PATH), host("./fnptr", PATH)]
for ln in exe("fnptr"):
    lines.append(t(ln, CYAN if ln.startswith("==") else FG))
render("06_fnptr.png", TITLE, lines)

# 7) Vektör tablosu: fonksiyon işaretçisi dizisi, Thumb biti
out = make("vectors")
lines = [host("make vectors", PATH)]
started = False
for ln in out:
    if ln.startswith(("arm-none-eabi", "C:", "/")) or "file format" in ln:
        if ln.startswith(("arm-none-eabi-objdump", "arm-none-eabi-nm")):
            lines.append(t(ln.replace("../05_keywords/systick_blink/", ""), DIM))
        continue
    if ln.startswith("Contents of section"):
        started = True
        lines.append(t(ln, FG))
        continue
    if ln.startswith(" 8000000"):
        lines.append(note(ln, YELLOW, "  <-- SP=0x20020000, Reset=0x080000D9"))
    elif ln.startswith(" 8000030"):
        lines.append(note(ln, YELLOW, "  <-- SysTick=0x08000055"))
    elif re.match(r"^[0-9a-f]{8} ", ln):
        ann = {"Reset_Handler": "   <-- tabloda 0x080000D9 (+1: Thumb)",
               "SysTick_Handler": "   <-- tabloda 0x08000055",
               "Default_Handler": "   <-- tabloda 0x080000D5",
               "_estack": "   <-- tablonun ilk kelimesi"}
        a = next((v for k, v in ann.items() if ln.endswith(k)), "")
        lines.append(note(ln, CYAN, a))
    elif started:
        lines.append(t(ln))
render("07_vectors.png", TITLE, lines)

# 8) Tehlikeli işaretçiler: GCC neyi yakalar?
lines = [host("make dangers", PATH)] + gcc_output(make("dangers")) + [host("./dangers", PATH)]
lines += [t(ln, RED) for ln in exe("dangers")]
an = [ln for ln in make("analyze") if "warning:" in ln or ln.startswith("gcc")]
lines += [host("make analyze", PATH)] + gcc_output(an)
render("08_dangers.png", TITLE, lines)

# 9) Mini proje: komut yorumlayıcı
SH = CODE / "cmd_shell"
P = f"{PATH}/cmd_shell"
build = make("all", SH)
lines = [host("make", P)]
for ln in build:
    if ln.startswith(("gcc", "arm-none-eabi-gcc")):
        cut = ln.find(" -T ")
        lines.append(t(ln if len(ln) < 100 or cut < 0 else ln[:cut] + " ...", DIM))
    elif ln.startswith("arm-none-eabi-size"):
        continue
    else:
        lines.append(t(ln.replace("\t", "  "), GREEN))
lines.append(host("./shell < demo.txt", P))
for ln in exe("shell", SH, "demo.txt"):
    if ln.startswith(">"):
        lines.append(t(ln, YELLOW))
    elif ln.startswith(("hata", "kullanım")):
        lines.append(t(ln, RED))
    elif "[PD" in ln:
        lines.append(t(ln, GREEN))
    else:
        lines.append(t(ln))
render("09_shell.png", f"mehmet@ubuntu: {P}", lines)

# 10) Komut tablosu Flash'ta: struct dizisi içinde fonksiyon işaretçileri
nm = run(["arm-none-eabi-nm", "-n", "shell.elf"], cwd=SH)
addr = next(ln.split()[0] for ln in nm if ln.endswith(" commands"))
start = int(addr, 16)
dump = run(["arm-none-eabi-objdump", "-s", "-j", ".rodata", f"--start-address=0x{start:x}",
            f"--stop-address=0x{start + 48:x}", "shell.elf"], cwd=SH)
lines = [host("arm-none-eabi-nm -n shell.elf | grep -E 'cmd_|commands'", P)]
for ln in nm:
    if re.search(r" (cmd_\w+|commands)$", ln):
        a = "   <-- const: Flash'ta (.rodata)" if ln.endswith("commands") else ""
        lines.append(note(ln, CYAN, a))
lines.append(host(f"arm-none-eabi-objdump -s -j .rodata --start-address=0x{start:x} \\", P))
lines.append(t(f"      --stop-address=0x{start + 48:x} shell.elf"))
k = 0
for ln in dump:
    if re.match(r"^ [0-9a-f]{7,8} ", ln):
        lines.append(note(ln, YELLOW, "  <-- {name, usage, handler}" if k == 0 else ""))
        k += 1
render("10_shell_table.png", f"mehmet@ubuntu: {P}", lines)

# 11-13) Lab'lar
LAB = CODE / "lab"
P = f"{PATH}/lab"
lines = [host("make predict", P)] + gcc_output(make("predict", LAB)) + [host("./predict", P)]
lines += [t(ln, CYAN) for ln in exe("predict", LAB)]
render("11_lab_predict.png", f"mehmet@ubuntu: {P}", lines)

make("list", LAB)
lines = [host("make list && ./list", P)] + [t(ln, GREEN if ln == "OK" else FG) for ln in exe("list", LAB)]
render("12_lab_list.png", f"mehmet@ubuntu: {P}", lines)

lines = [host("make ptr_bugs", P)] + gcc_output(make("ptr_bugs", LAB))
render("13_lab_bugs.png", f"mehmet@ubuntu: {P}", lines)
