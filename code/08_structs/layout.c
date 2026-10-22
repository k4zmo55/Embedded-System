/*
 * layout.c — Yapıların bellekteki yerleşimi: hizalama ve dolgu (Bölüm 7.2-7.3).
 *
 * Sadece ARM için derlenir (-g ile). Yerleşimi GDB'ye sorarız; kart gerekmez:
 *   make layout      her yapının alan alan ofsetini ve boşluklarını gösterir
 *   make padded      GCC'nin -Wpadded uyarıları
 */
#include <stdint.h>

/* Kötü sıralama: küçük, büyük, küçük */
struct sample_bad {
    uint8_t  channel;
    uint32_t timestamp;
    uint8_t  flags;
};

/* Aynı alanlar, büyükten küçüğe */
struct sample_good {
    uint32_t timestamp;
    uint8_t  channel;
    uint8_t  flags;
};

/* 8 byte'lık alan yapının hizasını 8 yapar */
struct with_double {
    uint8_t  id;
    double   value;
};

/* İç içe yapı ve dizi */
struct reading {
    uint16_t raw[3];
    struct sample_good s;
};

/* Paketlenmiş: dolgu yok, alanlar hizasız olabilir */
struct __attribute__((packed)) sample_packed {
    uint8_t  channel;
    uint32_t timestamp;
    uint8_t  flags;
};

/* Tiplerin hata ayıklama bilgisine girmesi için birer nesne */
struct sample_bad    g_bad;
struct sample_good   g_good;
struct with_double   g_dbl;
struct reading       g_rd;
struct sample_packed g_packed;
