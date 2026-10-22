"""Bölüm 9 için terminal görüntüleri.

Bütün çıktılar gerçektir: host programları gcc ile derlenip çalıştırılır; stack kullanımı
GCC'nin -fstack-usage çıktısından, boyutlar arm-none-eabi-size'dan, kod objdump'tan alınır.

Kullanım: python tools/memory_shots.py [çıktı klasörü]
"""
import re
import shutil
import subprocess

from term_shots import (render, run, host, t, note, set_default_out,
                        FG, DIM, GREEN, YELLOW, CYAN, RED)
from book import ROOT

set_default_out("images/memory")

CODE = ROOT / "code" / "09_memory"
PATH = "~/Embedded_System/code/09_memory"
TITLE = f"mehmet@ubuntu: {PATH}"
MAKE = shutil.which("make") or "mingw32-make"


def make(target, cwd=CODE):
    r = subprocess.run([MAKE, "-B", target], cwd=cwd, capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    lines = [ln.rstrip() for ln in (r.stdout + r.stderr).replace("\r", "").split("\n") if ln.strip()]
    return [ln for ln in lines if not ln.startswith(("mingw32-make", "make:", "make["))]


def exe(name, cwd=CODE):
    r = subprocess.run([str(cwd / f"{name}.exe")], cwd=cwd, capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    return [ln.rstrip() for ln in r.stdout.replace("\r", "").split("\n") if ln.strip()]


def wrap_cmd(ln, width=100):
    out = []
    while len(ln) > width:
        cut = ln.rfind(" ", 0, width - 2)
        out.append(t(ln[:cut] + " \\", DIM))
        ln = "    " + ln[cut + 1:]
    out.append(t(ln, DIM))
    return out


def gcc_output(lines):
    out = []
    for ln in lines:
        if ln.startswith(("gcc", "arm-none-eabi-")):
            out += wrap_cmd(ln)
        elif ln.startswith("  ") and out and out[-1][0][0].endswith("\\"):
            out += wrap_cmd(ln)
        elif "warning:" in ln:
            out.append(t(ln, YELLOW))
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
        if ln.rstrip().endswith("nop"):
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


# 1) -fstack-usage
lines = [host("make stack_usage.su", PATH)] + gcc_output(make("stack_usage.su"))
lines.append(host("cat stack_usage.su", PATH))
ann = {"leaf": "      <-- yaprak: hiç stack yok", "with_buffer": "  <-- 64 byte dizi + LR + hiza",
       "big_local": "  <-- 1 KB dizi", "sum_rec": "     <-- ÇAĞRI BAŞINA; derinlikle çarp",
       "sum_iter": "     <-- döngü: sabit", "vla": "      <-- dynamic: boyut çalışma anında"}
for ln in (CODE / "stack_usage.su").read_text(encoding="utf-8").splitlines():
    name = ln.split(":")[3].split("\t")[0]
    color = RED if "dynamic" in ln else (YELLOW if name in ("big_local", "sum_rec") else CYAN)
    lines.append(note(ln.replace("\t", "  "), color, ann.get(name, "")))
render("01_stack_usage.png", TITLE, lines)

# 2) Stack çerçevesi
make("stack_usage.lst")
lines = [host("make stack_usage.lst", PATH)]
lines += show(CODE / "stack_usage.lst", [
    ("with_buffer", {"push": "   <-- LR'yi sakla (4 byte)", "sub  sp, #68": "   <-- 64 byte dizi + 4 hiza",
                     "mov  r0, sp": "   <-- buf = SP", "add  sp, #68": "   <-- çerçeveyi kaldır",
                     "ldr.w  pc": "   <-- LR'yi PC'ye yükle: dön"}),
    ("sum_rec", {"push": "   <-- r4 + LR: 8 byte", "sub  sp, #8": "   <-- rest için 8 byte (hiza)",
                 "bl  5c": "   <-- kendini çağır: yeni 16 byte'lık çerçeve"}),
])
render("02_stack_frame.png", TITLE, lines)

# 3) -Wstack-usage
render("03_stack_warn.png", TITLE, [host("make stack_warn", PATH)] + gcc_output(make("stack_warn")))

# 4) Stack boyama: bilgisayarda test
make("watermark_test")
lines = [host("make watermark_test && ./watermark_test", PATH)]
lines += [t(ln, GREEN if ln == "OK" else (RED if "taşma" in ln else FG)) for ln in exe("watermark_test")]
render("04_watermark_test.png", TITLE, lines)

# 5) Kart programı: semboller ve özyineleme çerçevesi
out = make("watermark.elf")
lines = [host("make watermark.elf", PATH)]
for ln in out:
    if ln.startswith("arm-none-eabi-gcc") or ln.startswith("  watermark_main"):
        continue
    if ln.startswith("arm-none-eabi-size"):
        lines.append(t(ln, DIM))
    else:
        lines.append(t(ln.replace("\t", "  "), GREEN))
lines.append(host("arm-none-eabi-nm -n watermark.elf | grep -E 'heap|stack|_ebss'", PATH))
nm_ann = {"_ebss": "  <-- .data + .bss'in sonu", "_sheap": "  <-- heap başı", "_eheap": "  <-- heap sonu (4 KB)",
          "_sstack": "  <-- stack için ayrılan alanın altı", "_estack": "  <-- stack tepesi (RAM sonu)",
          "g_stack_used": "  <-- ölçülen değer burada (GDB)"}
for ln in run(["arm-none-eabi-nm", "-n", "watermark.elf"], cwd=CODE):
    name = ln.split()[-1]
    if name in nm_ann:
        lines.append(note(ln, CYAN, nm_ann[name]))
render("05_watermark_elf.png", TITLE, lines)

# 6) Heap parçalanması
make("heap_sim")
lines = [host("make heap_sim && ./heap_sim", PATH)]
for ln in exe("heap_sim"):
    if ln.startswith("  ["):
        lines.append(t(ln, CYAN))
    elif "NULL" in ln:
        lines.append(t(ln, RED))
    elif "başarılı" in ln:
        lines.append(t(ln, GREEN))
    elif ln.startswith("  boş"):
        lines.append(t(ln, DIM))
    else:
        lines.append(t(ln, YELLOW))
render("06_heap_sim.png", TITLE, lines)

# 7) malloc'un bedeli
HC = CODE / "heap_cost"
P = f"{PATH}/heap_cost"
lines = [host("make", P)]
for ln in make("all", HC):
    if ln.startswith("arm-none-eabi-gcc"):
        lines += wrap_cmd(ln)
    elif ln.startswith("arm-none-eabi-size"):
        continue
    elif "filename" in ln:
        lines.append(t(ln.replace("\t", "  "), DIM))
    else:
        lines.append(t(ln.replace("\t", "  "), GREEN))
lines.append(host("make syms", P))
for ln in make("syms", HC):
    if not re.match(r"^[0-9a-f]{8} [0-9a-f]{8} ", ln):
        continue
    a = "   <-- newlib-nano" if re.search(r"_malloc_r|_free_r|sbrk_aligned|_impure_data", ln) else (
        "   <-- bizim" if "_sbrk" in ln else "")
    lines.append(note(ln, CYAN, a))
render("07_heap_cost.png", f"mehmet@ubuntu: {P}", lines)

# 8-9) Mini proje: blok havuzu
MP = CODE / "mempool"
P = f"{PATH}/mempool"
make("test_pool", MP)
lines = [host("make && ./test_pool", P)]
lines += [t(ln, GREEN if "geçti" in ln or ", 0 hata" in ln else (RED if "HATA" in ln or "KALDI" in ln else FG))
          for ln in exe("test_pool", MP)]
render("08_pool_test.png", f"mehmet@ubuntu: {P}", lines)

out = make("pool_arm.lst", MP)
lines = [host("make pool_arm.lst", P)]
for ln in out:
    if ln.startswith("arm-none-eabi-gcc"):
        continue
    if ln.startswith("arm-none-eabi-"):
        lines.append(t(ln, DIM))
    else:
        lines.append(t(ln.replace("\t", "  "), GREEN))
lines += show(MP / "pool_arm.lst", [
    ("pool_alloc", {"ldr  r0, [r0, #12]": "   <-- free_list", "cbz": "   <-- boşsa NULL",
                    "ldr.w  ip, [r0]": "   <-- sonraki boş blok",
                    "strd": "   <-- free_list ve free_count'u yaz", "strcc": "   <-- min_free"}),
])
render("09_pool_arm.png", f"mehmet@ubuntu: {P}", lines)

# 10-11) Lab'lar
LAB = CODE / "lab"
P = f"{PATH}/lab"
make("arena", LAB)
lines = [host("make arena && ./arena", P)]
lines += [t(ln, GREEN if ln == "OK" else (YELLOW if "NULL" in ln else FG)) for ln in exe("arena", LAB)]
render("10_lab_arena.png", f"mehmet@ubuntu: {P}", lines)

make("leak", LAB)
make("leak_fixed", LAB)
lines = [host("make leak && ./leak", P)]
lines += [t(ln, RED if "açık blok: 1" in ln else FG) for ln in exe("leak", LAB)]
lines += [host("make leak_fixed && ./leak_fixed", P)]
lines += [t(ln, GREEN if "açık blok: 0" in ln else FG) for ln in exe("leak_fixed", LAB)]
render("11_lab_leak.png", f"mehmet@ubuntu: {P}", lines)
