"""Bölüm 3 (datasheet ve reference manual okumak) için belge alıntıları.

Kullanım: python tools/datasheet_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, stack, box, row, hl, num, set_default_out

set_default_out("images/datasheet")

# ----------------------------------------------------------------- DS8626 datasheet

# Kapak sayfası: özellik özeti
crop("ds_features.png", "ds8626", 1, (65, 72, 530, 452), marks=[
    hl("frequency up to 168 MHz"),
    hl("Up to 1 Mbyte of flash memory"),
    hl("Up to 192+4 Kbytes of SRAM including 64-"),
])

# Blok şeması: çekirdek, bus'lar ve iki çevre birimi
crop("ds_block_diagram_full.png", "ds8626", 20, (65, 128, 530, 712), scale=3.5, marks=[
    box((168, 186, 222, 222)), num(1, 160, 180),
    box("AHB1 168 MHz"), num(2, 330, 289),
    box("APB2 84 MHz (max)", pad=3), num(3, 240, 548),
    box("APB1 42 MHz (max)", pad=3), num(4, 364, 562),
    box("GPIO PORT D", pad=4), num(5, 160, 376),
    box("USART2", pad=3), num(6, 432, 554),
])

# LQFP100 pin çıkışı: PD12 (pin 59) ve PA0 (pin 23)
crop("ds_pinout.png", "ds8626", 44, (118, 90, 530, 460), scale=3.5, marks=[
    box((439, 306, 484, 316)), num(1, 498, 311),
    box((186, 358, 223, 368)), num(2, 172, 363),
])

# Pin tablosu kısaltmaları
crop("ds_legend.png", "ds8626", 48, (65, 405, 530, 692), marks=[
    row("5 V tolerant I/O", 140, 528), num(1, 75, 531),
    row("Unless otherwise specified by a note", 68, 528, dy=(2, 2)), num(2, 75, 604),
])

# Pin tablosu: başlık + PD12 satırı
stack("ds_pin_pd12.png", [
    ("ds8626", 55, (65, 88, 530, 236), []),
    ("ds8626", 55, (65, 652, 530, 708), [
        box("59", pad=3), box((212, 670, 248, 690)), box((265, 670, 305, 690)),
    ]),
])

# Pin tablosu: başlık + PA0..PA2 satırları
stack("ds_pin_pa2.png", [
    ("ds8626", 51, (65, 88, 530, 236), []),
    ("ds8626", 51, (65, 372, 530, 552), [
        row("PA2", 67, 528, pad=12, dy=(4, 4)), hl("USART2_TX"),
    ]),
])

# Alternate function tablosu (yatay sayfa): AF7 sütunu ve PA2 satırı
crop("ds_af_table.png", "ds8626", 64, (95, 72, 556, 452), marks=[
    box((412, 88, 457, 434)), num(1, 435, 444),
    row("USART2_TX", 117, 554, pad=4), num(2, 105, 197),
    hl("USART2_TX"), hl("USART2_RX"),
])

# Mutlak maksimum değerler
crop("ds_abs_max.png", "ds8626", 80, (100, 300, 530, 655), marks=[
    row("Input voltage on five-volt tolerant pin", 124, 528), num(1, 112, 490),
    row("Input voltage on any other pin", 124, 528), num(2, 112, 507),
])
crop("ds_current.png", "ds8626", 81, (100, 90, 530, 245), marks=[
    row("Total current into V", 124, 528, dy=(2, 2)), num(1, 112, 134),
    row("Output current sunk by any I/O and control pin", 124, 528, dy=(1, 18)), num(2, 112, 177),
])

# Çalışma koşulları
crop("ds_operating.png", "ds8626", 81, (46, 515, 530, 712), marks=[
    row("Internal AHB clock frequency", 68, 528, dy=(12, 12)), num(1, 58, 571),
    row("Internal APB1 clock frequency", 68, 528), num(2, 58, 596),
    row("Internal APB2 clock frequency", 68, 528), num(3, 58, 613),
    row("Standard operating voltage", 68, 528), num(4, 58, 630),
])

# I/O giriş eşikleri ve çıkış akımı
crop("ds_io_static.png", "ds8626", 116, (42, 462, 535, 690), marks=[
    row("FT, TTa and NRST I/O input low", 64, 531, nth=0, dy=(4, 12)), num(1, 52, 514),
    row("FT, TTa and NRST I/O input low", 64, 531, nth=1, dy=(4, 12)), num(2, 52, 608),
])
crop("ds_output_current.png", "ds8626", 118, (120, 88, 530, 268), marks=[
    hl("can sink or source up to ±8 mA"),
])

# ----------------------------------------------------------------- RM0090 reference manual

# GPIO pininin iç yapısı
crop("rm_gpio_structure.png", "rm0090", 270, (120, 178, 530, 450), scale=3.5)

# GPIO register haritası ve reset değerleri
crop("rm_gpio_regmap.png", "rm0090", 289, (62, 135, 532, 420), marks=[
    box("GPIOA_", pad=4), num(1, 80, 199),
    row("Reset value", 104, 530, nth=0), num(2, 80, 235),
    row("Reset value", 104, 530, nth=1), num(3, 80, 300),
])

# Erişim tipleri: w (BSRR), rc_w0 (USART_SR), rc_w1 (EXTI_PR)
crop("rm_bsrr.png", "rm0090", 286, (48, 90, 535, 325), marks=[
    box("Address offset: 0x18"), num(1, 108, 116),
    box((67, 182, 530, 195)), num(2, 58, 188),
    box("Note: If both BSx and BRx are set, BSx has priority."), num(3, 140, 315),
])
crop("rm_usart_sr.png", "rm0090", 1002, (60, 432, 535, 558), marks=[
    box("rc_w0", nth=0, pad=1.5), box("rc_w0", nth=1, pad=1.5),
    box("rc_w0", nth=2, pad=1.5), box("rc_w0", nth=3, pad=1.5),
])
crop("rm_exti_pr.png", "rm0090", 388, (48, 352, 535, 600), marks=[
    box((67, 487, 530, 503)), num(1, 58, 495),
    box("This bit is cleared by programming it to ‘1’."), num(2, 150, 590),
])

# İki ayrı RCC bölümü: Bölüm 6 (F42x/43x) ve Bölüm 7 (F405/407)
stack("rm_two_rcc.png", [
    ("rm0090", 184, (44, 52, 535, 74), [box((66, 57, 532, 71)), num(1, 54, 64)]),
    ("rm0090", 184, (44, 530, 535, 552), []),
    ("rm0090", 246, (44, 52, 535, 74), [box((66, 57, 532, 71)), num(2, 54, 64)]),
    ("rm0090", 246, (44, 476, 535, 690), [box((469, 590, 494, 628)), num(3, 481, 581)]),
])

# Yonga kimliği: DBGMCU_IDCODE
stack("rm_idcode.png", [
    ("rm0090", 1676, (60, 680, 535, 716), []),
    ("rm0090", 1677, (60, 115, 535, 440), [
        hl("0x101F= Revision 5 and 6"), hl("The device ID is 0x413"),
    ]),
])

# Flash boyutu ve benzersiz kimlik
stack("rm_uid_flash.png", [
    ("rm0090", 1701, (60, 200, 535, 222), []),
    ("rm0090", 1701, (60, 385, 535, 400), [box("Base address: 0x1FFF 7A10")]),
    ("rm0090", 1702, (60, 355, 535, 545), [box("Base address: 0x1FFF 7A22")]),
])

# ----------------------------------------------------------------- PM0214, ES0182, şematik

crop("pm_core_peripherals.png", "pm0214", 193, (120, 175, 530, 365), marks=[
    row("0xE000E010-0xE000E01F", 124, 528), row("0xE000E100-0xE000E4EF", 124, 528, dy=(2, 4)),
    row("0xE000ED00-0xE000ED3F", 124, 528),
])

stack("es_summary.png", [
    ("es0182", 2, (40, 318, 556, 365), []),
    ("es0182", 2, (40, 662, 556, 700), [row("Delay after an RCC peripheral clock enabling", 44, 552, pad=4)]),
])
crop("es_rcc_delay.png", "es0182", 12, (40, 165, 556, 380), marks=[
    box((99, 281, 552, 375)),
])

crop("mb997_mcu.png", "mb997", 7, (170, 25, 392, 380), scale=3.5, marks=[
    box((285, 238.5, 380, 250)),
])
crop("mb997_crystal.png", "mb997", 7, (486, 195, 735, 318), scale=4, marks=[
    box((655, 278, 690, 302)),
])

# 5 V toleransı olmayan pinler: PA4 ve PA5 (TTa)
stack("ds_pin_pa4_tta.png", [
    ("ds8626", 52, (65, 88, 530, 236), []),
    ("ds8626", 52, (65, 270, 530, 377), [box("TTa", nth=0), box("TTa", nth=1), box("PA4"), box("PA5")]),
])

# Register sınır adresleri: USART2 (APB1) satırı
crop("rm0090_usart2_boundary.png", "rm0090", 67, (60, 88, 533, 372), marks=[
    row("0x4000 4400", 67, 529, pad=4), box("APB1"),
])
