"""Bölüm 10 için terminal görüntüleri.

Derleme, objdump ve nm çıktıları gerçektir. GDB oturumu (09_gdb_modes.png) temsilidir:
kart bağlı değilken üretildi; adresler modes.elf'in gerçek sembol adreslerinden ve
kodun akışından hesaplandı.

Kullanım: python tools/cortex_shots.py [çıktı klasörü]
"""
import shutil
import subprocess

from term_shots import (render, run, host, gdb, t, note, set_default_out,
                        FG, DIM, GREEN, YELLOW, CYAN, RED)
from book import ROOT

set_default_out("images/cortex")

CODE = ROOT / "code" / "10_cortex_m4"
PATH = "~/Embedded_System/code/10_cortex_m4"
TITLE = f"mehmet@ubuntu: {PATH}"
MAKE = shutil.which("make") or "mingw32-make"


def make(target, cwd=CODE):
    r = subprocess.run([MAKE, "-B", target], cwd=cwd, capture_output=True, text=True,
                       encoding="utf-8", errors="replace")
    lines = [ln.rstrip() for ln in (r.stdout + r.stderr).replace("\r", "").split("\n") if ln.strip()]
    return [ln for ln in lines if not ln.startswith(("mingw32-make", "make:", "make["))]


def wrap_cmd(ln, width=100):
    out = []
    while len(ln) > width:
        cut = ln.rfind(" ", 0, width - 2)
        out.append(t(ln[:cut] + " \\", DIM))
        ln = "    " + ln[cut + 1:]
    out.append(t(ln, DIM))
    return out


def listing(lst, name, keep_nop=False):
    lines = lst.read_text(encoding="utf-8").splitlines()
    k = next(i for i, ln in enumerate(lines) if ln.endswith(f"<{name}>:"))
    body = []
    for ln in lines[k + 1:]:
        if not ln.strip() or ln.strip() == "...":
            break
        if not keep_nop and (ln.rstrip().endswith("nop") or "(mov r8, r8)" in ln):
            continue
        body.append(ln.replace("\t", "  "))
    return lines[k], body


def show(lst, plan, **kw):
    out = []
    for name, notes in plan:
        head, body = listing(lst, name, **kw)
        out.append(t(head, CYAN))
        for ln in body:
            ann = next((a for key, a in notes.items() if key in ln), "")
            out.append(note(ln, YELLOW if ann else FG, ann))
    return out


# 1) Özel register'lar: MRS/MSR
make("special_regs.lst")
lines = [host("make special_regs.lst", PATH)]
lines += show(CODE / "special_regs.lst", [
    ("read_control", {"mrs": "   <-- özel register sadece MRS ile okunur"}),
    ("read_xpsr", {"mrs": "   <-- APSR + IPSR + EPSR birlikte"}),
    ("write_psp", {"msr": "   <-- MSR ile yazılır"}),
    ("use_psp", {"orr.w": "   <-- SPSEL = 1", "isb": "   <-- yeni ayar sonraki komutlarda geçerli"}),
    ("counter_add_atomic", {"mrs": "   <-- PRIMASK'ı sakla", "cpsid": "   <-- kesmeleri kapat",
                            "msr": "   <-- eski değeri geri yükle"}),
    ("mask_low_priority", {"msr": "   <-- öncelik >= 0x50 maskeli"}),
])
render("01_special_regs.png", TITLE, lines)

# 2) AAPCS: argümanlar ve dönüş
make("aapcs.lst")
lines = [host("make aapcs.lst", PATH)]
lines += show(CODE / "aapcs.lst", [
    ("add4", {"add  r0, r1": "   <-- a=R0 b=R1 c=R2 d=R3, sonuç R0"}),
    ("add6", {"ldr  r1, [sp, #0]": "   <-- 5. argüman stack'te", "ldr  r2, [sp, #4]": "   <-- 6. argüman"}),
    ("mul64", {"umull": "   <-- 64 bit sonuç: R0 alt, R1 üst"}),
    ("mix", {"adds": "   <-- b R2:R3'te; R1 kullanılmadı (çift hiza)"}),
    ("make_vec", {"strd": "   <-- R0: çağıranın verdiği yapı adresi"}),
    ("keep_alive", {"push": "   <-- korunan R4-R6 + LR sakla", "bl  0 <sink>": "   <-- R0-R3 bozulabilir",
                    "pop": "   <-- geri yükle, LR -> PC: dön"}),
])
render("02_aapcs.png", TITLE, lines)

head, body = listing(CODE / "aapcs.lst", "caller")
lines = [host("grep -A40 '<caller>:' aapcs.lst", PATH), t(head, CYAN)]
ann = {"add  r0, sp, #12": "   <-- make_vec: gizli argüman = yapının adresi",
       "str  r6, [sp, #4]": "   <-- add6'nın 6. argümanı", "str  r5, [sp, #0]": "   <-- 5. argüman",
       "movs  r3, #0": "   <-- mix: b'nin üst yarısı R3", "movs  r2, #2": "",
       "bl": "", "pop": "   <-- dönüş adresi doğrudan PC'ye"}
for ln in body:
    a = ann.get(next((k for k in ann if k in ln), ""), "")
    color = YELLOW if a else (CYAN if " bl" in ln else FG)
    lines.append(note(ln, color, a))
render("03_aapcs_caller.png", TITLE, lines)

# 3) Thumb-2 komut uzunlukları
make("thumb.lst")
lines = [host("make thumb.lst", PATH)]
for name in ("sum", "pack"):
    head, body = listing(CODE / "thumb.lst", name)
    lines.append(t(head, CYAN))
    for ln in body:
        parts = ln.split("  ")
        code = ln.split(":")[1].strip().split("  ")[0] if ":" in ln else ""
        is32 = " " in code.strip()
        lines.append(note(ln, YELLOW if is32 else FG, "   <-- 32 bit" if is32 else "   <-- 16 bit"))
render("04_thumb.png", TITLE, lines)

# 4) FPU: donanım ve yazılım kayan nokta
make("fpu_hard.lst")
make("fpu_soft.lst")
lines = [host("make fpu_hard.lst fpu_soft.lst", PATH), t("fpu_hard.lst (-mfloat-abi=hard -mfpu=fpv4-sp-d16):", DIM)]
lines += show(CODE / "fpu_hard.lst", [
    ("fpu_enable", {"orr.w": "   <-- CPACR |= 0xF << 20 (CP10, CP11)", "dsb": "", "isb": "   <-- bariyerler"}),
    ("lowpass", {"vsub": "   <-- argümanlar S0, S1, S2'de", "vadd.f32  s0": "   <-- sonuç S0'da"}),
])
lines.append(t("fpu_soft.lst (-mfloat-abi=soft):", DIM))
lines += show(CODE / "fpu_soft.lst", [
    ("lowpass", {"bl": "   <-- yazılımla kayan nokta: kütüphane çağrısı"}),
])
render("05_fpu.png", TITLE, lines)

# 5) Mini proje: derleme ve semboller
MD = CODE / "modes"
P = f"{PATH}/modes"
out = make("modes.elf", MD)
lines = [host("make", P)]
for ln in out:
    if ln.startswith("arm-none-eabi-gcc"):
        lines += wrap_cmd(ln)
    elif ln.startswith("arm-none-eabi-size"):
        lines.append(t(ln, DIM))
    else:
        lines.append(t(ln.replace("\t", "  "), GREEN))
lines.append(host("arm-none-eabi-nm -n modes.elf | grep -E 'task|SVC|start_on|g_report|s_task|_estack'", P))
ann = {" T task": "            <-- PSP üzerinde çalışan görev", " T SVC_Handler": "     <-- vektör tablosu 11. giriş",
       " T start_on_psp": "    <-- MSP -> PSP geçişi", " B g_report": "      <-- sonuçlar (GDB ile okunur)",
       " b s_task_stack": "  <-- 1 KB görev stack'i: tepesi 0x20000438",
       " R _estack": "        <-- MSP'nin başlangıç değeri"}
for ln in run(["arm-none-eabi-nm", "-n", "modes.elf"], cwd=MD):
    a = next((v for k, v in ann.items() if ln.endswith(k.split()[-1]) and k.split()[0] in ln.split()[1:2]), "")
    if a:
        lines.append(note(ln, CYAN, a))
render("06_modes_build.png", f"mehmet@ubuntu: {P}", lines)

make("lst", MD)
lines = [host("make lst && less modes.lst", P)]
lines += show(MD / "modes.lst", [
    ("start_on_psp", {"msr  PSP": "   <-- PSP = görev stack'inin tepesi", "msr  CONTROL": "   <-- SPSEL = 1",
                      "isb": "   <-- yeni SP sonraki komuttan itibaren", "bx  r1": "   <-- task()'a atla"}),
    ("SVC_Handler", {"tst.w": "   <-- EXC_RETURN bit 2: hangi stack?", "mrseq": "   <-- 0: MSP",
                     "mrsne": "   <-- 1: PSP", "mov  r1, lr": "   <-- EXC_RETURN'ü C'ye ver",
                     "b.w": "   <-- LR değişmeden C fonksiyonuna"}),
], keep_nop=False)
head, body = listing(MD / "modes.lst", "svc_handler_c")
lines.append(t(head, CYAN))
for ln in body[:3]:
    a = {"ldr  r3, [r0, #24]": "   <-- frame[6]: yığılmış PC", "ldrb.w": "   <-- PC-2: svc komutunun imm8'i"}
    k = next((x for x in a if x in ln), "")
    lines.append(note(ln, YELLOW if k else FG, a.get(k, "")))
lines.append(t("  ...", DIM))
render("07_modes_lst.png", f"mehmet@ubuntu: {P}", lines)

head, body = listing(MD / "modes.lst", "task")
lines = [host("grep -A24 '<task>:' modes.lst", P), t(head, CYAN)]
ann = {"svc  0": "   <-- 3) SVCall, argüman R0 = 0x1234", "orr.w  r2, r2, #1": "   <-- 4) nPRIV = 1",
       "movs  r2, #0": "   <-- CONTROL'e 0 yazmayı dene", "svc  1": "   <-- 5) yetkiyi geri iste",
       "mov  r2, sp": "   <-- 2) SP okunuyor (PSP olmalı)"}
for ln in body[:23]:
    k = next((x for x in ann if x in ln), "")
    lines.append(note(ln, YELLOW if k else FG, ann.get(k, "")))
render("08_modes_task.png", f"mehmet@ubuntu: {P}", lines)

# 6) Temsili GDB oturumu (kart gerekli)
lines = [host("make debug   # ayrı terminalde OpenOCD", P), host("make gdb", P),
         gdb("break SVC_Handler"),
         t("Breakpoint 1 at 0x8000118: file main.c, line 51."),
         gdb("continue"),
         t("Breakpoint 1, SVC_Handler () at main.c:51", CYAN),
         gdb("info registers lr msp psp control xpsr"),
         note("lr             0xfffffffd          -3", YELLOW, "     <-- EXC_RETURN: Thread, PSP, FPU yok"),
         t("msp            0x2001fff0          0x2001fff0"),
         note("psp            0x20000418          0x20000418", YELLOW, "  <-- 0x20000438 - 32: istisna çerçevesi"),
         note("control        0x0                 0", FG, "       <-- Handler: SPSEL 0 okunur"),
         note("xpsr           0x0100000b          16777227", YELLOW, "  <-- T=1, IPSR=11 (SVCall)"),
         gdb("x/8wx $psp"),
         note("0x20000418:  0x00001234  0x08000041  0x20000438  0x20000000", FG, "  <-- R0 R1 R2 R3"),
         note("0x20000428:  0x00000000  0x0800019f  0x08000058  0x01000000", FG, "  <-- R12 LR PC xPSR"),
         gdb("delete"), gdb("continue"),
         t("^C", DIM), t("Program received signal SIGINT, Interrupt.", DIM),
         gdb("set print pretty on"), gdb("print/x g_report"),
         t("$1 = {"), t("  control_reset = 0x0,"), t("  msp_reset = 0x2001fff0,"),
         t("  control_task = 0x2,"), t("  sp_task = 0x20000438,"), t("  psp_task = 0x20000438,"),
         t("  svc_ipsr = 0xb,"), t("  svc_exc_return = 0xfffffffd,"), t("  svc_arg = 0x1234,"),
         t("  svc_number = 0x0,"), t("  control_unpriv = 0x3,"), t("  control_after_try = 0x3,"),
         t("  control_repriv = 0x2,"), note("  ok = 0x1", GREEN, "                <-- yeşil LED yanar"), t("}")]
render("09_gdb_modes.png", "gdb: modes.elf (temsili)", lines)

# 7-9) Lab'lar
LAB = CODE / "lab"
P = f"{PATH}/lab"
make("aapcs_quiz.lst", LAB)
lines = [host("make aapcs_quiz.lst", P)]
lines += show(LAB / "aapcs_quiz.lst", [
    ("q1", {"ldrd": "   <-- c ve d stack'te: [sp], [sp+4]", "add  r0, r2": "   <-- a R0, b'nin alt yarısı R2"}),
])
head, body = listing(LAB / "aapcs_quiz.lst", "quiz_caller")
lines.append(t(head, CYAN))
ann = {"strd": "   <-- c=5 ve d=6 stack'e", "mov.w  r0, #4294967295": "   <-- a = -1",
       "movs  r3, #1": "   <-- b üst = 1", "movs  r2, #2": "   <-- b alt = 2",
       "bl  0 <q1>": "", "#1048576000": "   <-- y = 0.25f (soft: R2'de bit deseni)",
       "#1069547520": "   <-- x = 1.5f (R0)", "movs  r1, #2": "   <-- n = 2 (R1)",
       ".word": "   <-- struct pair {3, 4} tek register'da"}
for ln in body[:13] + body[-1:]:
    k = next((x for x in ann if x in ln), "")
    lines.append(note(ln, YELLOW if ann.get(k) else FG, ann.get(k, "")))
render("10_lab_aapcs.png", f"mehmet@ubuntu: {P}", lines)

out = make("asm_test.lst", LAB)
lines = [host("make asm_test.lst", P)]
for ln in out:
    if ln.startswith("arm-none-eabi-gcc") or ln.startswith("  asm_test"):
        continue
    if ln.startswith("arm-none-eabi-"):
        lines.append(t(ln, DIM))
    else:
        lines.append(t(ln.replace("\t", "  "), GREEN))
lines += show(LAB / "asm_test.lst", [
    ("main", {"movs  r1, #5": "   <-- n = 5 (R1); dizi adresi R0", "bl": "   <-- asm_sum'u çağır",
              "str  r0": "   <-- dönüş R0 -> g_sum"}),
    ("asm_sum", {"ldr.w": "   <-- elle yazdığımız döngü", "bx": "   <-- dön"}),
])
render("11_lab_asm.png", f"mehmet@ubuntu: {P}", lines)

make("basepri.lst", LAB)
lines = [host("make basepri.lst", P)]
lines += show(LAB / "basepri.lst", [
    ("update_shared", {"mrs": "   <-- eski BASEPRI'yi sakla", "movs  r3, #80": "   <-- 5 << 4 = 0x50",
                       "BASEPRI_MAX": "   <-- sadece yükseltir", "msr  BASEPRI,": "   <-- geri yükle"}),
])
render("12_lab_basepri.png", f"mehmet@ubuntu: {P}", lines)
