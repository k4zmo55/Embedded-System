"""Bölüm 3 (veri tipleri) için belge alıntıları: C11 standardı (N1570), AAPCS32,
PM0214, LIS3DSH ve RM0090.

Kullanım: python tools/types_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, stack, box, row, hl, num, set_default_out

set_default_out("images/types")

# AAPCS32: C tiplerinin Arm'daki karşılıkları
crop("aapcs_c_types.png", "aapcs32", 30, (52, 256, 546, 538), marks=[
    box((60, 295, 539, 313)), hl("is unsigned"),
    box((60, 442, 539, 477)),
])
crop("aapcs_fundamental.png", "aapcs32", 13, (44, 196, 552, 612), marks=[
    box((46, 568, 550, 607)),
])

# C11: char'ın işareti uygulamaya bağlıdır
crop("c11_char.png", "n1570", 59, (80, 352, 545, 404), marks=[
    hl((105, 383, 545, 402)),
])

# C11: işaretsiz aritmetik taşmaz, işaretli taşma tanımsızdır
crop("c11_unsigned_wrap.png", "n1570", 58, (80, 400, 545, 494), marks=[
    hl((194, 433.5, 522, 447.5)), hl((86, 447.5, 545, 493)),
])
crop("c11_signed_ub.png", "n1570", 94, (80, 375, 545, 428), marks=[
    hl((86, 380, 545, 426)),
])

# C11: tamsayı terfisi ve olağan aritmetik dönüşümler
crop("c11_promotion.png", "n1570", 69, (95, 95, 545, 280), marks=[
    hl((105, 181, 545, 237)),
    box((104, 247, 545, 278)),
])
crop("c11_usual_conv.png", "n1570", 71, (130, 228, 545, 500), marks=[
    box((162, 339, 545, 400)),
])

# PM0214: Cortex-M4 little-endian
crop("pm_data_types.png", "pm0214", 26, (120, 425, 535, 545), marks=[
    hl("manages all memory accesses as little-endian"),
])
crop("pm_little_endian.png", "pm0214", 34, (120, 195, 535, 480))
crop("pm_rev.png", "pm0214", 92, (120, 90, 535, 478), marks=[
    hl("REV: Reverse byte order in a word."),
    hl((144, 345, 455, 380)),
])

# LIS3DSH: hassasiyet tablosu ve OUT_X register'ları
crop("lis3dsh_sensitivity.png", "lis3dsh", 12, (64, 178, 530, 378), marks=[
    box((66, 296, 528, 312)),
])
stack("lis3dsh_out_x.png", [
    ("lis3dsh", 32, (60, 88, 535, 180), [hl("expressed as two's complement.")]),
    ("lis3dsh", 43, (60, 88, 535, 335), []),
])

# RM0090: ADC verisinin 12 bit sağa hizalanması
crop("rm_adc_align.png", "rm0090", 398, (120, 205, 535, 330))
