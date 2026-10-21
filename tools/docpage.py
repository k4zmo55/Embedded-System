"""sources/text/<belge>.txt içinde regex arar, PDF sayfa numarasıyla yazar: python tools/docpage.py rm0090 "GPIOx_ODR" [en çok]"""
import re
import sys
sys.stdout.reconfigure(encoding="utf-8", errors="replace")
from pathlib import Path

doc, pat = sys.argv[1], sys.argv[2]
mx = int(sys.argv[3]) if len(sys.argv) > 3 else 30
p = Path(__file__).resolve().parent.parent / "sources" / "text" / f"{doc}.txt"
page = 0
hits = 0
for i, ln in enumerate(p.read_text(encoding="utf-8", errors="replace").splitlines(), 1):
    m = re.match(r"===== PAGE (\d+) =====", ln)
    if m:
        page = int(m.group(1))
        continue
    if re.search(pat, ln):
        print(f"p{page} L{i}: {ln.strip()[:150]}")
        hits += 1
        if hits >= mx:
            break
