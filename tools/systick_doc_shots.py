"""Bölüm 18 (SysTick) için belge alıntıları: PM0214 SysTick özeti, RELOAD aralığı ve VAL.

STK_CTRL ve STK_LOAD register şekilleri Bölüm 6'da alıntılandı (images/keywords/).

Kullanım: python tools/systick_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, stack, box, hl, num, set_default_out

set_default_out("images/systick")

# PM0214 4.5: 24 bit aşağı sayıcı, debug'da durur, register özeti
crop("pm_systick.png", "pm0214", 246, (65, 92, 532, 357), marks=[
    hl((124, 113, 527, 149)), num(1, 112, 120),             # 24-bit, aşağı sayar, yeniden yükler
    hl((124, 173, 466, 185)), num(2, 112, 179),             # debug'da durur
    box((266, 272, 326, 326)), num(3, 296, 262),            # LOAD, VAL: reset değeri bilinmiyor
])

# PM0214 4.5.5: doğru başlatma sırası
crop("pm_systick_init.png", "pm0214", 250, (65, 455, 532, 600), marks=[
    hl((124, 527, 527, 597)), num(1, 116, 533),
])

# PM0214 4.5.2 ve 4.5.3: RELOAD aralığı, VAL'e yazmak sıfırlar
stack("pm_stk_reload_val.png", [
    ("pm0214", 248, (105, 284, 532, 368), [hl((152, 334, 527, 345)), num(1, 146, 340)]),
    ("pm0214", 249, (105, 284, 532, 348), [hl((152, 323, 488, 346)), num(2, 146, 329)]),
])
