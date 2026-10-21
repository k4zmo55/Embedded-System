"""Bölüm 10 (ARM Cortex-M4 mimarisi) için belge alıntıları: PM0214 blok şeması, çekirdek
register'ları, PSR, IPSR, CONTROL, EXC_RETURN, CPACR/FPCCR; DUI 0553 FPCCR; AAPCS32
register kullanımı.

Kullanım: python tools/cortex_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, stack, box, hl, num, set_default_out

set_default_out("images/cortex")

# PM0214 Figure 1: STM32 Cortex-M4 gerçeklemesi
crop("pm_block.png", "pm0214", 13, (120, 435, 532, 712), marks=[
    box((240, 492, 276, 516)), num(1, 226, 500),
    box((291, 460, 372, 543)), num(2, 380, 470),
    box((296, 559, 375, 590)), num(3, 382, 574),
    box((247, 644, 418, 681)), num(4, 236, 662),
])

# PM0214 Table 2 + Figure 2: modlar ve çekirdek register'ları
crop("pm_core_regs_full.png", "pm0214", 18, (100, 90, 532, 575), marks=[
    box((125, 139, 528, 172)), num(1, 112, 150),
    box((216, 436, 419, 452)), num(2, 428, 428),
    box((216, 452, 288, 481)), num(3, 300, 466),
    box((216, 482, 288, 556)), num(4, 300, 520),
])

# PM0214 2.1.3: SP, LR, PC'nin reset değerleri
crop("pm_sp_lr_pc.png", "pm0214", 19, (100, 395, 532, 615), marks=[
    hl((124, 480, 528, 492)), num(1, 112, 486),
    hl((124, 532, 528, 545)), num(2, 112, 538),
    hl((124, 597, 528, 612)), num(3, 112, 604),
])

# PM0214 Figure 3 + Table 6: APSR/IPSR/EPSR ve istisna numaraları
stack("pm_psr.png", [
    ("pm0214", 20, (120, 120, 532, 252), [
        box((160, 156, 217, 186)), num(1, 150, 150),
        box((422, 185, 523, 213)), num(2, 412, 180),
        box((239, 213, 251, 242)), num(3, 256, 236),
    ]),
    ("pm0214", 22, (120, 155, 532, 502), [
        hl((182, 237, 330, 250)), num(4, 170, 243),
        hl((182, 367, 330, 380)), num(5, 170, 373),
        hl((182, 419, 330, 445)), num(6, 170, 432),
    ]),
])

# PM0214 Table 11: CONTROL register
crop("pm_control.png", "pm0214", 25, (100, 418, 532, 708), marks=[
    box((125, 535, 528, 600)), num(1, 112, 566),
    box((125, 601, 528, 665)), num(2, 112, 632),
    hl((197, 637, 524, 651)),
    box((125, 666, 528, 706)), num(3, 112, 686),
])

# PM0214 Table 18: EXC_RETURN değerleri
crop("pm_exc_return.png", "pm0214", 44, (100, 248, 532, 516), marks=[
    hl((124, 253, 528, 287)),
    box((125, 365, 528, 394)), num(1, 112, 378),
    box((125, 395, 528, 424)), num(2, 112, 408),
    box((125, 425, 528, 514)), num(3, 112, 468),
])

# PM0214 4.6.1 CPACR: CP10/CP11 tam erişim
crop("pm_cpacr.png", "pm0214", 253, (60, 88, 532, 375), marks=[
    box((294, 204, 411, 229)), num(1, 420, 212),
    hl((161, 349, 236, 361)),
])

# FPCCR: PM0214'ün kendi şekli LSPACT'ı bit 0'da gösteriyor, tablosu "Bit 1" diyor;
# Arm'ın DUI 0553'ü [0] diyor
stack("fpccr_lspact.png", [
    ("pm0214", 253, (46, 392, 532, 596), [
        box((67, 505, 123, 532)), num(1, 58, 498),
        box((500, 544, 530, 595)), num(2, 512, 536),
    ]),
    ("pm0214", 254, (110, 598, 532, 652), [box((128, 600, 152, 614)), num(3, 118, 607)]),
    ("dui0553", 266, (100, 128, 560, 192), [box((117, 151, 135, 166)), num(4, 106, 158)]),
])

# AAPCS32 6.1.1: çekirdek register'ların çağrı kuralındaki rolleri
crop("aapcs_regs.png", "aapcs32", 17, (40, 340, 545, 733), marks=[
    box((57, 649, 539, 731)), num(1, 46, 690),
    box((57, 458, 539, 648)), num(2, 46, 552),
    box((57, 440, 539, 457)), num(3, 46, 448),
    box((57, 376, 539, 438)), num(4, 46, 406),
])
