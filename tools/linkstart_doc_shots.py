"""Bölüm 13 (linker script ve startup: ileri konular) için belge alıntıları: RM0090 vektör
tablosu (Table 62) ve PM0214 VTOR. BOOT pinleri alıntısı tools/pointers_doc_shots.py'den
(images/pointers/rm_boot_alias.png).

Kullanım: python tools/linkstart_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, box, hl, num, set_default_out

set_default_out("images/linkstart")

# RM0090 Table 62'nin ilk sayfası: Cortex-M istisnaları ve ilk IRQ'lar
crop("rm_vector_table.png", "rm0090", 374, (50, 88, 532, 708), marks=[
    box((67, 222, 528, 237)), num(1, 58, 229),
    box((67, 453, 528, 469)), num(2, 58, 461),
    box((67, 470, 528, 485)), num(3, 58, 477),
])

# PM0214 4.4.4: VTOR; TBLOFF alanı ve hizalama kuralı
crop("pm_vtor.png", "pm0214", 227, (48, 85, 532, 432), marks=[
    box((66, 186, 530, 266)), num(1, 60, 226),
    hl((150, 312, 528, 352)), num(2, 140, 330),
])
