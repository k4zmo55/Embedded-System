"""Bölüm 1 için belge alıntıları (UM1472, DS8626, RM0090).

Kullanım: python tools/intro_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, box, hl, num, set_default_out

set_default_out("images/intro")

# Kartın fotoğrafı
crop("um1472_board_photo.png", "um1472", 1, (219, 357, 434, 693), scale=3)

# Kartın blok şeması
crop("um1472_block_diagram.png", "um1472", 12, (122, 260, 530, 675), scale=2.5)

# Üstten yerleşim: kullanıcı LED'leri ve buton
crop("um1472_top_layout.png", "um1472", 13, (64, 88, 532, 504), marks=[
    box((107, 380.5, 172, 391.5)),     # (green LED) LD4
    box((112, 402, 171, 413)),         # (blue LED) LD6
    box((432, 330, 482, 351.5)),       # LD3 (orange LED)
    box((431, 357.5, 486, 368.5)),     # LD5 (red LED)
    box("B1 user button"),
])

# Parça numarasının çözümü
crop("ds8626_ordering.png", "ds8626", 186, (70, 138, 525, 600), marks=[
    hl("407= STM32F40xxx, connectivity, camera interface, Ethernet"),
    hl("V = 100 pins"),
    hl("G = 1024 Kbytes of flash memory"),
    hl("T = LQFP"),
    hl("6 = Industrial temperature range, –40 to 85 °C."),
])

# Register sınır adresleri tablosu: RCC ve GPIOD satırları
crop("rm0090_boundary.png", "rm0090", 65, (40, 88, 533, 600), marks=[
    box((69, 372, 527, 389)), num(1, 54, 380),
    box((69, 525, 527, 542)), num(2, 54, 533),
    box("AHB1"), num(3, 272, 406),
])

# RCC_AHB1ENR: adres ofseti, reset değeri ve GPIODEN biti
crop("rm0090_ahb1enr.png", "rm0090", 243, (60, 88, 535, 288), marks=[
    box("Address offset: 0x30"), num(1, 108, 116),
    box("Reset value: 0x0010 0000"), num(2, 108, 135),
    box((421, 249, 450, 284)), num(3, 436, 238),
])

# GPIOx_MODER: MODER12 alanı ve 01 = çıkış
crop("rm0090_moder.png", "rm0090", 283, (60, 166, 535, 458), marks=[
    box("Address offset: 0x00"), num(1, 108, 195),
    box((233, 293, 292, 325)), num(2, 262, 283),
    box("01: General purpose output mode"), num(3, 150, 429),
])

# Kartın şematiği: kullanıcı LED'leri (aktif high) ve kullanıcı butonu
crop("mb997_leds.png", "mb997", 4, (468, 272, 664, 402), scale=3.5, marks=[
    box((500, 294, 640, 312)),
])
crop("mb997_button.png", "mb997", 4, (125, 52, 350, 205), scale=3.5)
