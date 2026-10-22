"""code/platform/startup.c'deki vektör tablosundan IRQn_t enum'ını üretir (Bölüm 16).

Çıktı code/drivers/stm32f407xx.h'deki "IRQ numaraları" bloğunun yerine yazılır; iki dosyadaki
sıra (RM0090 Table 62) böylece hep aynı kalır.

Kullanım: python tools/gen_irqn.py
"""
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
startup = (ROOT / "code/platform/startup.c").read_text(encoding="utf-8")
header = ROOT / "code/drivers/stm32f407xx.h"

irqs = re.findall(r"^\s+(\w+)_IRQHandler,\s*/\*\s*\d+: IRQ(\d+)\s*\*/", startup, re.M)
assert len(irqs) == 82, len(irqs)

lines = [
    "/* ------------------------------------------------------------------ */",
    "/* IRQ numaraları (PM0214 Table 17, RM0090 Table 62) — Bölüm 16       */",
    "/* tools/gen_irqn.py ile startup.c'deki vektör tablosundan üretilir.   */",
    "/* ------------------------------------------------------------------ */",
    "typedef enum {",
    "    /* Cortex-M istisnaları: negatif */",
]
CORE = [("NonMaskableInt", -14), ("HardFault", -13), ("MemoryManagement", -12),
        ("BusFault", -11), ("UsageFault", -10), ("SVCall", -5), ("DebugMonitor", -4),
        ("PendSV", -2), ("SysTick", -1)]
for name, n in CORE:
    lines.append(f"    {name + '_IRQn':<29} = {n},")
lines += [
    "    /* STM32F407 çevre birimi kesmeleri */",
]
for name, n in irqs:
    lines.append(f"    {name + '_IRQn':<29} = {n},")
lines[-1] = lines[-1].rstrip(",")
lines += ["} IRQn_t;", ""]
block = "\n".join(lines)

text = header.read_text(encoding="utf-8")
begin = "/* IRQ_BEGIN */"
end = "/* IRQ_END */"
a, b = text.index(begin) + len(begin), text.index(end)
header.write_text(text[:a] + "\n" + block + text[b:], encoding="utf-8")
print(f"{header}: {len(irqs)} IRQ")
