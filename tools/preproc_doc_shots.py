"""Bölüm 10 (önişlemci) için belge alıntıları: C11 __VA_ARGS__, # ve ## operatörleri,
hazır makrolar (__FILE__, __LINE__), inline'ın metin değiştirme olmadığı.

Kullanım: python tools/preproc_doc_shots.py [çıktı klasörü]
"""
from doc_shots import crop, stack, hl, num, set_default_out

set_default_out("images/preproc")

# C11 6.10.3.1p2 (__VA_ARGS__) ve 6.10.3.2 (# operatörü)
stack("c11_stringize.png", [
    ("n1570", 186, (42, 288, 530, 337), [hl((86, 290, 525, 335)), num(1, 52, 300)]),
    ("n1570", 186, (42, 340, 530, 665), [hl((86, 444, 525, 484)), num(2, 52, 452)]),
])

# C11 6.10.3.3: ## operatörü
crop("c11_paste.png", "n1570", 187, (62, 105, 545, 435), marks=[
    hl((105, 293, 542, 345)), num(1, 72, 300),
])

# C11 6.10.8.1: hazır makrolar
crop("c11_predefined.png", "n1570", 193, (80, 395, 545, 640), marks=[
    hl((105, 528, 542, 580)), num(1, 90, 540),
])

# C11 6.7.4 dipnot 138: inline yerleştirme metin değiştirme değildir
crop("c11_inline.png", "n1570", 144, (60, 560, 530, 650), marks=[
    hl((88, 576, 525, 594)),
])
