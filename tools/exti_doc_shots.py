"""Bölüm 17 (EXTI) için belge alıntıları: RM0090 EXTI blok şeması, GPIO-hat eşlemesi,
SYSCFG_EXTICR1 ve EXTI_PR.

Kullanım: python tools/exti_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, box, hl, num, set_default_out

set_default_out("images/exti")

# RM0090 Figure 41: EXTI blok şeması (bir hattın yolu)
crop("rm_exti_block.png", "rm0090", 382, (120, 132, 532, 452), marks=[
    box((365, 251, 466, 300)), num(1, 470, 262),            # RTSR, FTSR
    box((317, 251, 366, 300)), num(2, 342, 244),            # SWIER
    box((269, 251, 318, 300)), num(3, 293, 244),            # IMR
    box((214, 251, 264, 300)), num(4, 239, 244),            # PR
    box((140, 306, 208, 334)), num(5, 134, 320),            # NVIC'e
    box((260, 403, 302, 444)), num(6, 254, 412),            # EMR
])

# RM0090 Figure 42: 16 GPIO hattı, her hatta bir multiplexer
crop("rm_exti_mapping.png", "rm0090", 384, (120, 180, 532, 565), marks=[
    hl((245, 194, 428, 207)), num(1, 238, 200),             # EXTI0[3:0] bits in SYSCFG_EXTICR1
    box((255, 212, 340, 312)), num(2, 352, 290),            # PA0..PI0 -> EXTI0
])

# RM0090 9.2.3 SYSCFG_EXTICR1
crop("rm_exticr1.png", "rm0090", 293, (65, 170, 532, 404), marks=[
    box((411, 207, 529, 236)), num(1, 405, 200),            # EXTI0[3:0]
    hl((208, 303, 272, 401)), num(2, 200, 309),             # 0000: PA ... 1000: PI
])

# RM0090 12.3.6 EXTI_PR: rc_w1
crop("rm_exti_pr.png", "rm0090", 388, (65, 350, 532, 600), marks=[
    box((499, 470, 529, 506)), num(1, 494, 463),            # PR0, rc_w1
    hl((160, 582, 332, 596)), num(2, 152, 589),             # 1 yazılarak temizlenir
])
