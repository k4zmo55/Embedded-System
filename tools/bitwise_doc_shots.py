"""Bölüm 4 (bit işlemleri) için belge alıntıları: C11 kaydırma kuralları, RM0090
(GPIO atomikliği, bit-banding, RCC_PLLCFGR) ve PM0214 (BFI, bit-banding).

Kullanım: python tools/bitwise_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, stack, box, hl, num, set_default_out

set_default_out("images/bitwise")

# C11 6.5.7: kaydırma işleçlerinin tanımsız ve uygulamaya bağlı durumları
stack("c11_shift.png", [
    ("n1570", 112, (80, 568, 562, 604), [hl((268, 588, 545, 602))]),
    ("n1570", 113, (80, 106, 562, 272), [
        hl("greater than or equal to the width of the promoted left operand, the behavior is undefined."),
        num(1, 553, 117),
        hl("otherwise, the behavior is undefined."), num(2, 553, 197),
        hl("resulting value is implementation-defined."), num(3, 553, 264),
    ]),
])

# RM0090 8.3: GPIO register'larında BSRR'nin amacı
crop("rm_gpio_atomic.png", "rm0090", 270, (120, 86, 535, 142), marks=[
    hl((123, 114, 530, 138)),
])

# PM0214 3.9.1: BFC ve BFI komutları
crop("pm_bfi.png", "pm0214", 139, (120, 140, 535, 530), marks=[
    hl("BFI copies a bitfield into one register from another register."),
])

# Bit-banding: PM0214 tablo + formül, RM0090 örnek
crop("pm_bitband.png", "pm0214", 32, (60, 370, 545, 632), marks=[
    box((110, 714 / 1.6 - 2, 541, 778 / 1.6 + 2)),
    hl("bit_word_offset = (byte_offset x 32) + (bit_number x 4)"),
    hl("bit_word_addr = bit_band_base + bit_word_offset"),
])
crop("rm_bitband_example.png", "rm0090", 69, (120, 268, 535, 388), marks=[
    hl("0x22006008 = 0x22000000 + (0x300*32) + (2*4)"),
])

# RM0090 7.3.2: RCC_PLLCFGR (lab ve mini proje)
crop("rm_pllcfgr.png", "rm0090", 227, (40, 88, 545, 352), marks=[
    box("Reset value: 0x2400 3010"), num(1, 108, 135),
    box((66, 249, 177, 290)), num(2, 52, 270),
    box("Bits 31:28 Reserved, must be kept at reset value."), num(3, 98, 344),
])
