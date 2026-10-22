"""Bölüm 12 (derleme süreci ve bellek haritası) için belge alıntıları: PM0214 Cortex-M4
bellek haritası, RM0090 sistem mimarisi (bus matrisi). Bit-banding alıntıları
tools/bitwise_doc_shots.py'den (images/bitwise/pm_bitband.png, rm_bitband_example.png).

Kullanım: python tools/buildproc_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, box, num, set_default_out

set_default_out("images/buildproc")

# PM0214 2.2 Figure 8: 4 GB'lık adres uzayı; Code, SRAM, Peripheral ve özel çevre birimi bus'ı
crop("pm_memory_map.png", "pm0214", 28, (120, 160, 532, 553), marks=[
    box((339, 492, 445, 532)), num(1, 352, 512),
    box((339, 452, 445, 492)), num(2, 352, 472),
    box((339, 412, 445, 452)), num(3, 352, 432),
    box((339, 229, 445, 252)), num(4, 352, 240),
])

# RM0090 Figure 1: sistem mimarisi; çekirdeğin üç bus'ı, Flash'a giden ICODE/DCODE, AHB1 ve APB köprüleri
crop("rm_system_arch.png", "rm0090", 60, (65, 88, 532, 392), marks=[
    box((138, 140, 205, 198)), num(1, 128, 168),
    box((378, 212, 472, 248)), num(2, 486, 230),
    box((418, 296, 522, 340)), num(3, 408, 318),
])
