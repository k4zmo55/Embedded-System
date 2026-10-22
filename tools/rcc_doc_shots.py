"""Bölüm 14 (RCC) için belge alıntıları: RM0090 saat ağacı, RCC_CR, RCC_PLLCFGR,
RCC_CFGR, Flash bekleme durumu tablosu ve ES0182 errata 2.2.13.

Kullanım: python tools/rcc_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, box, hl, num, set_default_out

set_default_out("images/rcc")

# RM0090 Figure 21: saat ağacının üst yarısı (Ethernet/USB HS kısmı dışarıda)
crop("rm_clock_tree.png", "rm0090", 217, (60, 140, 540, 500), marks=[
    box((186, 256, 217, 272)), num(1, 178, 264),           # HSI 16 MHz RC
    box((128, 341, 163, 369)), num(2, 170, 345),           # HSE OSC
    box((126, 384, 212, 440)), num(3, 120, 412),           # /M + PLL
    box((244, 270, 281, 318)), num(4, 250, 264),           # SW, SYSCLK
    box((295, 279, 348, 338)), num(5, 357, 300),           # AHB, APB bölücüleri
    box((330, 346, 392, 362)), num(6, 324, 368),           # APB x2 kuralı
    box((95, 186, 152, 227)), num(7, 88, 206),             # MCO1, MCO2
])

# RM0090 7.3.1 RCC_CR: register şekli
crop("rm_cr.png", "rm0090", 225, (65, 145, 532, 330), marks=[
    box((468, 248, 529, 283)), num(1, 462, 240),           # HSERDY, HSEON
    box((236, 248, 298, 283)), num(2, 230, 240),           # PLLRDY, PLLON
    box((410, 248, 441, 283)), num(3, 404, 240),           # CSSON
])

# RM0090 7.3.2 RCC_PLLCFGR: formüller ve register şekli
crop("rm_pllcfgr.png", "rm0090", 227, (65, 140, 532, 326), marks=[
    hl((140, 178, 400, 225)), num(1, 116, 200),            # formüller
    box((354, 296, 529, 324)), num(2, 360, 290),           # PLLM
    box((96, 296, 354, 324)), num(3, 102, 290),            # PLLN
    box((468, 249, 529, 283)), num(4, 474, 243),           # PLLP
    box((324, 249, 354, 283)), num(5, 330, 243),           # PLLSRC
    box((180, 249, 298, 283)), num(6, 186, 243),           # PLLQ
])

# RM0090 7.3.3 RCC_CFGR: register şekli
crop("rm_cfgr.png", "rm0090", 229, (65, 190, 532, 280), marks=[
    box((66, 250, 151, 276)), num(1, 72, 245),             # PPRE2
    box((151, 250, 237, 276)), num(2, 157, 245),           # PPRE1
    box((298, 250, 411, 276)), num(3, 304, 245),           # HPRE
    box((411, 250, 529, 276)), num(4, 417, 245),           # SWS, SW
    box((66, 206, 210, 236)), num(5, 72, 201),             # MCO2, MCO2PRE
])

# RM0090 3.5.1 Table 11: Flash bekleme durumları
crop("rm_flash_ws.png", "rm0090", 81, (52, 100, 532, 336), marks=[
    hl((161, 150, 257, 197)), num(1, 154, 174),            # 2.7-3.6 V sütunu
    box((67, 283, 258, 298)), num(2, 60, 291),             # 5 WS: 150 < HCLK <= 168
])

# ES0182 2.2.13: saat açıldıktan sonra gecikme
crop("es_rcc_delay.png", "es0182", 12, (38, 165, 560, 388), marks=[
    hl((40, 196, 560, 230)), num(1, 60, 213),
    hl((185, 352, 560, 366)), num(2, 60, 359),
])
