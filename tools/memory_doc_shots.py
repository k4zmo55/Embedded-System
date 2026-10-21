"""Bölüm 8 (bellek yönetimi) için belge alıntıları: DS8626 bellek haritası, RM0090 SRAM
blokları, PM0214 stack ve istisna çerçevesi, AAPCS32 stack hizalaması.

Kullanım: python tools/memory_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, box, hl, num, set_default_out

set_default_out("images/memory")

# DS8626 Figure 18: bellek haritası; SRAM, CCM ve Flash satırları
crop("ds_memory_map_full.png", "ds8626", 73, (65, 150, 532, 725), marks=[
    box((184, 545, 356, 591)), num(1, 172, 568),
    box((184, 641, 356, 663)), num(2, 172, 652),
    box((184, 667, 356, 683)), num(3, 172, 676),
])

# RM0090 2.3.1: 192 KB SRAM: SRAM1 + SRAM2 ve sadece CPU'nun eriştiği CCM
crop("rm_sram.png", "rm0090", 68, (60, 88, 532, 292), marks=[
    hl((122, 110, 528, 134)), num(1, 112, 118),
    hl((140, 210, 528, 234)), num(2, 112, 218),
    hl((140, 264, 528, 289)), num(3, 112, 272),
])

# PM0214 2.1.2: tam azalan (full descending) stack
crop("pm_stack.png", "pm0214", 17, (60, 528, 532, 612), marks=[
    hl((122, 553, 528, 592)), num(1, 112, 560),
])

# PM0214 2.3.7 Figure 12: istisna girişinde stack'e yazılan çerçeve
crop("pm_stack_frame.png", "pm0214", 43, (115, 125, 532, 520), marks=[
    box((330, 336, 415, 450)), num(1, 422, 393),
    box((140, 140, 225, 450)), num(2, 125, 300),
    hl((122, 485, 528, 498)),
])

# AAPCS32 6.2.1.2: genel arayüzde SP 8'in katı
crop("aapcs_stack_align.png", "aapcs32", 21, (50, 72, 545, 128), marks=[
    hl((76, 112, 340, 126)),
])
