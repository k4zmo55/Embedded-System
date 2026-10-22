"""Bölüm 10 için terminal görüntüleri.

Bütün çıktılar gerçektir: önişlemci çıktısı gcc -E ile, host programları gcc ile derlenip
çalıştırılarak, ARM'a ait bilgiler arm-none-eabi-gcc, nm ve objdump ile alınır.

Kullanım: python tools/preproc_shots.py [çıktı klasörü]
"""
import re
import shutil
import subprocess

from term_shots import (render, run, host, t, note, set_default_out,
                        FG, DIM, GREEN, YELLOW, CYAN, RED)
from book import ROOT

set_default_out("images/preproc")

CODE = ROOT / "code" / "10_preprocessor"
PATH = "~/Embedded_System/code/10_preprocessor"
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


def wrap(ln, color, width=100, cont="    "):
    out = []
    while len(ln) > width:
        cut = ln.rfind(" ", 0, width - 2)
        if cut <= len(cont):
            cut = width - 2
        out.append(t(ln[:cut] + (" \\" if color == DIM else ""), color))
        ln = cont + ln[cut:].lstrip()
    out.append(t(ln, color))
    return out


def gcc_output(lines, skip_cmd=False):
    out = []
    for ln in lines:
        if ln.startswith(("gcc", "arm-none-eabi-", "echo", "  grep", "cat ")):
            if not skip_cmd:
                out += wrap(ln, DIM)
        elif "warning:" in ln:
            k = ln.rfind(" [-W")
            head, flag = (ln[:k], ln[k + 1:]) if len(ln) > 100 and k > 0 else (ln, "")
            out += wrap(head, YELLOW)
            if flag:
                out.append(t("    " + flag, YELLOW))
        elif "error:" in ln or "error " in ln:
            out += wrap(ln, RED)
        elif re.match(r"^\s*\d* \|", ln):
            out.append(t(ln))                     # kaynak satırı ve ^ işareti: bölme
        else:
            out += wrap(ln, FG, cont="      ")
    return out


def listing(lst, name):
    lines = lst.read_text(encoding="utf-8").splitlines()
    k = next(i for i, ln in enumerate(lines) if ln.endswith(f"<{name}>:"))
    body = []
    for ln in lines[k + 1:]:
        if not ln.strip():
            break
        body.append(ln.replace("\t", "  "))
    return lines[k], body


# 1) Önişlemci çıktısı ve kart seçimi
lines = [host("make pre_demo.i", PATH)]
for ln in make("pre_demo.i"):
    if ln.startswith(("gcc", "cat")):
        lines.append(t(ln, DIM))
    elif "return (1u" in ln:
        lines.append(note(ln, YELLOW, "   <-- LED_MASK ve LED_PIN açıldı"))
    elif "return" in ln:
        lines.append(note(ln, YELLOW, "   <-- CPU_HZ board.h'den, #else dalı seçildi"))
    else:
        lines.append(t(ln))
lines.append(host("make pre_nucleo", PATH))
for ln in make("pre_nucleo"):
    if ln.startswith("gcc"):
        lines.append(t(ln, DIM))
    elif "* 10u" in ln:
        lines.append(note(ln, YELLOW, "   <-- DEBUG_BUILD=1"))
    else:
        lines.append(t(ln))
lines.append(host("make pre_none", PATH))
pre_none = [ln for ln in make("pre_none") if "Error 1" not in ln]
lines += gcc_output(pre_none[:4])
render("01_pre_demo.png", TITLE, lines)

# 2) Makro tuzakları: açılım ve çalışma
lines = [host("make macro_traps.i", PATH)]
for ln in make("macro_traps.i"):
    if ln.startswith("gcc"):
        lines += wrap(ln, DIM)
        continue
    s = ln.strip()
    bad = ("1 + 2 * 1 + 2" in s) or ("10 * 3 + 3" in s) or ("read_sensor()) <" in s) or ("(i++) * (i++)" in s)
    lines.append(t("  " + s, RED if bad else CYAN))
make("macro_traps")
lines.append(host("./macro_traps", PATH))
for ln in exe("macro_traps"):
    if ln.startswith("=="):
        lines.append(t(ln, CYAN))
    elif "beklenen" in ln or "2 kez" in ln or "tanımsız" in ln:
        lines.append(t(ln, RED))
    else:
        lines.append(t(ln, GREEN))
render("02_macro_traps.png", TITLE, lines)

# 3) -Wsequence-point uyarısı
warn = [ln for ln in make("macro_traps") if not ln.startswith("gcc")]
render("03_seqpoint.png", TITLE, [host("make macro_traps", PATH), t("gcc -std=c11 -Wall -Wextra -O2 macro_traps.c -o macro_traps", DIM)]
       + gcc_output(warn))

# 4) do { } while (0)
lines = [host("make dowhile_bad", PATH)] + gcc_output([ln for ln in make("dowhile_bad") if "Error 1" not in ln])
make("dowhile")
lines += [host("make dowhile && ./dowhile", PATH)] + [t(ln, GREEN) for ln in exe("dowhile")]
render("04_dowhile.png", TITLE, lines)

# 5) # ve ##
make("stringify")
lines = [host("make stringify && ./stringify", PATH)]
for ln in exe("stringify"):
    lines.append(note(ln, RED if "açılmadan" in ln else CYAN, ""))
render("05_stringify.png", TITLE, lines)

# 6) ARM derleyicisinin hazır makroları
lines = [host("make arm_macros", PATH)]
ann = {"__ARM_ARCH ": "  <-- Armv7", "__ARM_ARCH_7EM__": "  <-- Armv7E-M (Cortex-M4)",
       "__ARM_FEATURE_DSP": "  <-- DSP komutları var", "__ARM_FP ": "  <-- FPU: tek duyarlık (4 = 32 bit)",
       "__ARMEL__": "  <-- little-endian", "__thumb2__": "  <-- Thumb-2", "__GNUC__": "  <-- GCC 14"}
for ln in make("arm_macros"):
    if ln.startswith(("echo", "  grep")):
        lines += wrap(ln, DIM)
        continue
    a = next((v for k, v in ann.items() if k in ln + " "), "")
    lines.append(note(ln, CYAN, a))
render("06_arm_macros.png", TITLE, lines)

# 7) Makro ve inline: aynı kod, farklı tip denetimi
make("inline_vs_macro.lst")
lines = [host("make inline_vs_macro.lst", PATH)]
for name in ("clamp_macro", "clamp_inline"):
    head, body = listing(CODE / "inline_vs_macro.lst", name)
    lines.append(t(head, CYAN))
    lines += [t(b, YELLOW if "cmp" in b or "movcs" in b else FG) for b in body]
lines += [host("make inline_warn", PATH)] + gcc_output(make("inline_warn"))
render("07_inline.png", TITLE, lines)

# 8) GCC öznitelikleri
lines = [host("make attrs", PATH)]
ann = {" W board_init_hook": "     <-- W: weak",
       " B dma_buffer": "          <-- .bss, 32 byte hizalı (2**5)",
       " T fast_crc_step": "       <-- .ramfunc bölümünde",
       " r fw_version": "          <-- used: kullanılmasa da kaldı",
       " T get_msp": "             <-- naked: prolog/epilog yok",
       "  3 .ramfunc": "  <-- section(\".ramfunc\")",
       "  2 .bss": "  <-- hiza 2**5 = 32"}
for ln in make("attrs"):
    if ln.startswith("arm-none-eabi-gcc"):
        lines += wrap(ln, DIM)
        continue
    if ln.startswith("arm-none-eabi-"):
        lines.append(t(ln.replace("\t", "  "), DIM))
        continue
    a = next((v for k, v in ann.items() if k in ln), "")
    lines.append(note(ln.replace("\t", "  "), YELLOW if a else CYAN, a))
render("08_attrs.png", TITLE, lines)

# 9-10) Mini proje
EL = CODE / "errlog"
P = f"{PATH}/errlog"
make("errlog", EL)
lines = [host("make && ./errlog", P)]
for ln in exe("errlog", EL):
    if ln.startswith("--"):
        lines.append(t(ln, DIM))
    elif ln.startswith("[E]"):
        lines.append(t(ln, RED))
    elif ln.startswith("[I]"):
        lines.append(t(ln, GREEN))
    else:
        lines.append(t(ln, CYAN))
make("debug", EL)
lines.append(host("make debug && ./errlog_debug | head -12 | tail -3", P))
dbg = exe("errlog_debug", EL)
for ln in dbg[9:12]:
    lines.append(t(ln, YELLOW if ln.startswith("[D]") else GREEN))
render("09_errlog.png", f"mehmet@ubuntu: {P}", lines)

lines = [host("make arm_sizes", P)]
for ln in make("arm_sizes", EL):
    if ln.startswith("arm-none-eabi-gcc"):
        lines += wrap(ln, DIM)
    elif ln.startswith("arm-none-eabi-size"):
        lines.append(t(ln, DIM))
    else:
        a = {"sensor_dbg.o": "   <-- LOG_LEVEL=4: debug + bilgi + hata",
             "sensor_inf.o": "   <-- LOG_LEVEL=3: bilgi + hata",
             "sensor_err.o": "   <-- LOG_LEVEL=1: sadece hata"}
        k = next((v for kk, v in a.items() if ln.endswith(kk)), "")
        lines.append(note(ln.replace("\t", "  "), GREEN if k else DIM, k))
render("10_errlog_sizes.png", f"mehmet@ubuntu: {P}", lines)

# 11-14) Lab'lar
LAB = CODE / "lab"
P = f"{PATH}/lab"
make("min_safe", LAB)
lines = [host("make min_safe && ./min_safe", P)]
lines += [t(ln, RED if "2 kez" in ln else GREEN) for ln in exe("min_safe", LAB)]
render("11_lab_min.png", f"mehmet@ubuntu: {P}", lines)

lines = [host("make seconds && ./seconds", P)] + gcc_output(make("seconds", LAB))
lines += [t(ln, RED if "BAD" in ln else GREEN) for ln in exe("seconds", LAB)]
render("12_lab_seconds.png", f"mehmet@ubuntu: {P}", lines)

make("array_size", LAB)
lines = [host("make array_size && ./array_size", P)] + [t(ln, GREEN) for ln in exe("array_size", LAB)]
bad = [ln for ln in make("array_size_bad", LAB) if "Error 1" not in ln]
keep = []
for i, ln in enumerate(bad):
    if "error:" in ln:
        keep = bad[i:i + 3]
        break
lines += [host("make array_size_bad", P)] + gcc_output([bad[0]]) + gcc_output(keep)
render("13_lab_array_size.png", f"mehmet@ubuntu: {P}", lines)

make("regdump", LAB)
lines = [host("make regdump && ./regdump", P)]
lines += [t(ln, YELLOW if ln.strip().startswith(("MODER", "ODR ")) else CYAN) for ln in exe("regdump", LAB)]
render("14_lab_regdump.png", f"mehmet@ubuntu: {P}", lines)
