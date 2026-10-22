"""Bölüm 15 (GPIO) için belge alıntıları: dört yapılandırma register'ının alan açıklamaları.

GPIO'nun iç yapısı, BSRR, register haritası ve AF tablosu Bölüm 3'te alıntılandı
(images/datasheet/).

Kullanım: python tools/gpio_doc_shots.py [çıktı klasörü]
"""
from doc_shots import stack, num, set_default_out

set_default_out("images/gpio")

# RM0090 8.4.1-8.4.4: MODER, OTYPER, OSPEEDR, PUPDR alan açıklamaları
stack("rm_gpio_cfg.png", [
    ("rm0090", 283, (70, 385, 532, 456), [num(1, 84, 393)]),
    ("rm0090", 283, (70, 650, 532, 700), [num(2, 84, 659)]),
    ("rm0090", 284, (70, 323, 532, 416), [num(3, 84, 330)]),
    ("rm0090", 285, (70, 95, 532, 168), [num(4, 84, 104)]),
])
