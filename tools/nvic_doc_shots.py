"""Bölüm 16 (istisnalar, kesmeler, NVIC) için belge alıntıları: PM0214'ten istisna durumları,
istisna tipleri tablosu, NVIC register özeti, öncelik alanı, öncelik gruplama ve
tail-chaining/late-arriving tanımları.

Kullanım: python tools/nvic_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, box, hl, num, set_default_out

set_default_out("images/nvic")

# PM0214 2.3.1: istisna durumları
crop("pm_exc_states.png", "pm0214", 37, (105, 180, 532, 330), marks=[
    box((122, 207, 528, 243)), num(1, 113, 216),            # Pending
    box((122, 250, 528, 299)), num(2, 113, 258),            # Active (+ iç içe notu)
    hl((246, 280, 526, 298)),
])

# PM0214 Table 17: istisna numarası, IRQ numarası, öncelik
crop("pm_exc_table.png", "pm0214", 38, (50, 475, 532, 715), marks=[
    box((255, 520, 320, 570)), num(1, 262, 512),            # -3, -2, -1: sabit öncelik
    box((68, 488, 172, 712)), num(2, 60, 600),              # exception number / IRQ number
])

# PM0214 Table 45: NVIC register özeti
crop("pm_nvic_regs.png", "pm0214", 208, (52, 305, 532, 552), marks=[
    box((67, 353, 529, 409)), num(1, 59, 381),              # ISER, ICER
    box((67, 409, 529, 466)), num(2, 59, 437),              # ISPR, ICPR
    box((67, 466, 529, 494)), num(3, 59, 480),              # IABR
    box((67, 494, 529, 522)), num(4, 59, 508),              # IPR
])

# PM0214 4.3.7 Table 47: öncelik alanı, sadece bit 7:4
crop("pm_ipr.png", "pm0214", 215, (120, 425, 532, 530), marks=[
    hl((266, 492, 526, 514)), num(1, 505, 509),
])

# PM0214 Table 51: öncelik gruplama
crop("pm_prigroup.png", "pm0214", 229, (120, 125, 532, 300), marks=[
    box((125, 193, 528, 207)), num(1, 132, 186),            # 0b0xx: 16 grup, alt öncelik yok
])

# PM0214 2.3.7: tail-chaining ve late-arriving
crop("pm_tailchain.png", "pm0214", 42, (110, 310, 532, 476), marks=[
    num(1, 116, 320),
    num(2, 116, 374),
])
