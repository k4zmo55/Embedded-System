"""Bölüm 2 (proje dosyaları) için belge alıntıları: DS8626 bellek haritasında Flash ve SRAM,
PM0214 vektör tablosu.

Kullanım: python tools/buildsys_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, box, hl, num, set_default_out

set_default_out("images/buildsys")

# DS8626 Figure 18'in alt kısmı: SRAM, Flash ve 0x0000 0000'daki eşleme
crop("ds_memory_flash_sram.png", "ds8626", 73, (70, 516.5, 365, 716), marks=[
    box((184, 556, 356, 590)), num(1, 172, 573),
    box((184, 670.5, 356, 679.5)), num(2, 172, 675),
    box((184, 688.5, 356, 712.5)), num(3, 172, 700),
])

# PM0214 2.3.4 Figure 11: vektör tablosu; ilk iki giriş ve Thumb biti kuralı
crop("pm_vector_table.png", "pm0214", 40, (100, 105, 532, 560), marks=[
    hl((122, 138, 528, 158)), num(3, 110, 148),
    box((334, 507, 449, 536)), num(1, 458, 528), num(2, 458, 513),
])
