"""Bölüm 5 (volatile, const, static, extern) için belge alıntıları: C11 (N1570)
tip niteleyicileri, saklama süreleri, bağlantı; PM0214 SysTick register'ları.

Kullanım: python tools/keywords_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, stack, box, hl, num, set_default_out

set_default_out("images/keywords")

# C11 6.7.3p6-7, örnek 1 ve dipnot 134: const ve volatile
stack("c11_volatile.png", [
    ("n1570", 140, (68, 126, 545, 302), [
        hl((87, 128, 545, 186)), num(1, 76, 136),
        hl((87, 196, 545, 300)), num(2, 76, 204),
    ]),
    ("n1570", 140, (68, 515, 545, 552), [box("extern const volatile int real_time_clock;"),
                                         num(3, 112, 544)]),
    ("n1570", 140, (68, 620, 545, 674), [hl((108, 624, 545, 672)), num(4, 76, 630)]),
])

# C11 6.2.4: statik ve otomatik saklama süresi
stack("c11_storage.png", [
    ("n1570", 56, (68, 262, 545, 324), [hl((87, 263, 545, 323)), num(1, 76, 270)]),
    ("n1570", 56, (68, 440, 545, 626), [hl((87, 441, 545, 625)), num(2, 76, 448)]),
])

# C11 6.2.2: bağlantı türleri
crop("c11_linkage.png", "n1570", 54, (80, 488, 545, 676), marks=[
    hl((87, 515, 545, 552)),
    hl((87, 645, 545, 674)),
])

# PM0214 4.5.1 / 4.5.2: SysTick (mini proje)
crop("pm_stk_ctrl.png", "pm0214", 247, (60, 88, 535, 560), marks=[
    box((440, 251, 529, 283)), num(1, 486, 240),
])
crop("pm_stk_load.png", "pm0214", 248, (60, 88, 535, 450), marks=[
    hl((152, 380, 528, 412)),
])
