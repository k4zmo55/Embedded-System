"""Bölüm 7 (struct, union, bit-field) için belge alıntıları: C11 yapı/birlik kuralları,
bit-field yerleşimi, union ile tip dönüştürme; AAPCS32 bileşik tipler; RM0090 GPIO ve
RCC register haritaları.

Kullanım: python tools/structs_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, stack, box, hl, num, set_default_out

set_default_out("images/structs")

# C11 6.7.2.1p14-17: üyeler bildirim sırasıyla, dolgu var ama başta yok
crop("c11_struct_layout.png", "n1570", 133, (62, 228, 548, 425), marks=[
    hl((105, 268, 548, 296)), num(1, 70, 272),
    hl((105, 308, 548, 335)), num(2, 70, 316),
    hl((105, 409, 548, 423)), num(3, 70, 412),
])

# C11 6.7.2.1p11 + dipnot 125: bit-field yerleşimi gerçeklemeye bağlı
stack("c11_bitfields.png", [
    ("n1570", 132, (50, 444, 545, 551), [hl((87, 488, 545, 550)), num(1, 58, 495)]),
    ("n1570", 132, (50, 668, 545, 697), [hl((87, 669, 545, 696)), num(2, 58, 678)]),
])

# C11 6.5.2.3 dipnot 95: union ile tip dönüştürme ("type punning")
crop("c11_union_punning.png", "n1570", 101, (95, 598, 548, 648), marks=[
    hl((105, 600, 548, 646)),
])

# AAPCS32 5.3.1-5.3.2: bileşik tiplerin hizası ve boyutu
crop("aapcs_aggregates.png", "aapcs32", 15, (50, 296, 545, 465), marks=[
    hl((76, 323, 545, 339)), num(1, 62, 331),
    hl((76, 342, 545, 367)), num(2, 62, 351),
    hl((76, 438, 545, 462)), num(3, 62, 446),
])

# RM0090 Tablo 40 (devamı): GPIO register haritası, 0x0C-0x24
crop("rm_gpio_map.png", "rm0090", 290, (42, 85, 532, 430), marks=[
    box((66, 130, 100, 426)), num(1, 52, 150),
    box((101, 232, 530, 271)), num(2, 52, 252),
])

# RM0090 Tablo 35: RCC register haritası, ayrılmış satırlar ve AHB1ENR
crop("rm_rcc_map_full.png", "rm0090", 266, (42, 135, 532, 715), marks=[
    box((68, 530, 528, 540)), num(1, 52, 535),
    box((68, 632, 528, 648)), num(2, 52, 640),
    box((68, 650, 528, 713)), num(3, 52, 682),
    box((480, 652, 495, 708)),
])
