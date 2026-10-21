/*
 * packet.h — Bir sensör modülünün UART'tan gönderdiği ikili paket (Bölüm 7 mini proje).
 *
 * Paket düzeni (byte sırası little-endian):
 *
 *   0      1      2      3 ... 3+len-1     3+len
 *   +------+------+------+---------------+----------+
 *   | 0xA5 | type | len  |   payload     | checksum |
 *   +------+------+------+---------------+----------+
 *
 *   checksum = type, len ve payload byte'larının XOR'u
 *
 *   type 0x01 sıcaklık : int16 temp_centi (0.01 °C), uint32 time_ms          (len = 6)
 *   type 0x02 ivme     : int16 x, y, z (mg), uint32 time_ms                   (len = 10)
 */
#ifndef PACKET_H
#define PACKET_H

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define PKT_SYNC        0xA5u
#define PKT_TYPE_TEMP   0x01u
#define PKT_TYPE_ACCEL  0x02u
#define PKT_MAX_PAYLOAD 16u

/* Kablodaki düzenin birebir karşılığı: dolgu olmamalı */
struct __attribute__((packed)) pkt_header {
    uint8_t sync;
    uint8_t type;
    uint8_t len;
};

struct __attribute__((packed)) payload_temp {
    int16_t  temp_centi;
    uint32_t time_ms;
};

struct __attribute__((packed)) payload_accel {
    int16_t  x, y, z;
    uint32_t time_ms;
};

_Static_assert(sizeof(struct pkt_header) == 3, "başlık 3 byte olmalı");
_Static_assert(sizeof(struct payload_temp) == 6, "sıcaklık yükü 6 byte olmalı");
_Static_assert(sizeof(struct payload_accel) == 10, "ivme yükü 10 byte olmalı");

/* Ham byte'lar ve yapılandırılmış görünüm aynı bellekte */
typedef union {
    uint8_t raw[sizeof(struct pkt_header) + PKT_MAX_PAYLOAD + 1];
    struct __attribute__((packed)) {
        struct pkt_header hdr;
        union {
            struct payload_temp  temp;
            struct payload_accel accel;
            uint8_t              bytes[PKT_MAX_PAYLOAD + 1];   /* + checksum */
        } payload;
    } f;
} packet_t;

/* Ayrıştırılmış, platformdan bağımsız sonuç (hizalı, normal bir yapı) */
typedef struct {
    uint8_t type;
    uint32_t time_ms;
    union {
        int16_t temp_centi;
        struct { int16_t x, y, z; } accel;
    };
} sensor_event_t;

typedef enum {
    PKT_OK = 0,
    PKT_ERR_SYNC,
    PKT_ERR_LEN,
    PKT_ERR_TYPE,
    PKT_ERR_CHECKSUM,
} pkt_status_t;

/* Yöntem 1: union + packed struct ile (kısa; endianness'a bağımlı) */
pkt_status_t packet_parse_union(const uint8_t *buf, size_t n, sensor_event_t *out);

/* Yöntem 2: byte byte, taşınabilir (her işlemcide ve her byte sırasında doğru) */
pkt_status_t packet_parse_portable(const uint8_t *buf, size_t n, sensor_event_t *out);

uint8_t packet_checksum(const uint8_t *buf, size_t n);

#endif
