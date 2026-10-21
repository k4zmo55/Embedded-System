"""Bölüm 6 (işaretçiler) için belge alıntıları: C11 (N1570) dizi/işaretçi kuralları,
memcpy/memmove, strict aliasing; RM0090 GPIOD adresi ve açılış; PM0214 vektör
tablosu ve hizasız erişim.

Kullanım: python tools/pointers_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, stack, box, hl, num, set_default_out

set_default_out("images/pointers")

# C11 6.3.2.1p3 (dizi -> işaretçi) ve 6.5.2.1p2 (E1[E2] = *((E1)+(E2)))
stack("c11_arrays.png", [
    ("n1570", 72, (50, 464, 545, 538), [hl((87, 492, 545, 522)), num(1, 58, 470)]),
    ("n1570", 98, (50, 160, 545, 345), [hl((88, 287, 338, 301)), num(2, 58, 266)]),
])

# C11 6.5.6p8-9: işaretçi + tamsayı, dizinin bir ötesi, ptrdiff_t
crop("c11_pointer_arith.png", "n1570", 111, (62, 385, 548, 679), marks=[
    hl((105, 447, 548, 493)), num(1, 70, 456),
    hl((105, 583, 548, 612)), num(2, 70, 592),
    hl((105, 664, 548, 678)), num(3, 70, 671),
])

# C11 6.3.2.3: void * dönüşümü, null işaretçi, tamsayıdan işaretçiye
crop("c11_pointers.png", "n1570", 73, (62, 310, 548, 585), marks=[
    hl((105, 334, 548, 378)), num(1, 70, 342),
    hl((105, 440, 548, 490)), num(2, 70, 448),
    hl((105, 539, 548, 581)), num(3, 70, 547),
])

# C11 7.24.2.1 memcpy ve 7.24.2.2 memmove: çakışan bölgeler
stack("c11_memcpy_memmove.png", [
    ("n1570", 380, (50, 428, 545, 650), [hl((87, 575, 545, 604)), num(1, 58, 580)]),
    ("n1570", 381, (62, 105, 548, 320), [hl((105, 222, 548, 278)), num(2, 70, 226)]),
])

# C11 6.5p7 ve dipnot 88: strict aliasing
stack("c11_aliasing.png", [
    ("n1570", 95, (62, 262, 548, 470), [hl((105, 266, 548, 294)), num(1, 70, 270),
                                        hl((120, 453, 210, 467)), num(2, 70, 460)]),
    ("n1570", 95, (62, 612, 548, 630), [hl((105, 615, 548, 628))]),
])

# RM0090: GPIOD sınır adresi (Tablo 1) + GPIOx_ODR ofseti (8.4.6)
stack("rm_gpiod_odr.png", [
    ("rm0090", 65, (60, 90, 532, 125), []),
    ("rm0090", 65, (60, 507, 532, 558), [box((68, 526, 285, 542)), num(1, 300, 534)]),
    ("rm0090", 285, (60, 400, 532, 625), [box((123, 425, 216, 440)), num(2, 228, 432)]),
])

# RM0090 2.4: kod alanı 0x0000 0000'dan başlar, Flash buraya eşlenir
stack("rm_boot_alias.png", [
    ("rm0090", 69, (60, 440, 532, 690), [box((124, 633, 528, 651)), num(1, 112, 642)]),
    ("rm0090", 70, (100, 160, 532, 214), [hl((122, 185, 528, 210)), num(2, 110, 197)]),
])

# PM0214 2.3.4: vektör tablosu, her vektörün en düşük biti 1 (Thumb)
stack("pm_vector_table.png", [
    ("pm0214", 40, (100, 108, 530, 162), [hl((316, 135, 525, 148)), hl((122, 147, 370, 160)),
                                          num(1, 109, 152)]),
    ("pm0214", 40, (100, 301, 530, 545), [box((335, 506, 449, 536)), num(2, 462, 520)]),
])

# PM0214 3.3.5: hizasız erişim
crop("pm_unaligned.png", "pm0214", 65, (60, 88, 530, 350), marks=[
    box((140, 166, 226, 240)), num(1, 238, 200),
    hl((122, 245, 512, 270)), num(2, 112, 250),
    hl((122, 322, 512, 347)), num(3, 112, 328),
])
