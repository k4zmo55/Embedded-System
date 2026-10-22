/*
 * packet.c — Sensör paketini iki yöntemle ayrıştırır (Bölüm 8 mini proje).
 */
#include <string.h>
#include "packet.h"

/* type, len ve payload byte'larının XOR'u (sync ve checksum hariç) */
uint8_t packet_checksum(const uint8_t *buf, size_t n)
{
    uint8_t x = 0;
    for (size_t i = 1; i + 1 < n; i++) {
        x ^= buf[i];
    }
    return x;
}

/* Ortak doğrulama: sync, uzunluk, tip ve checksum */
static pkt_status_t validate(const uint8_t *buf, size_t n)
{
    if (n < 4 || buf[0] != PKT_SYNC) {
        return PKT_ERR_SYNC;
    }
    uint8_t type = buf[1], len = buf[2];
    if (len > PKT_MAX_PAYLOAD || n != (size_t)len + 4u) {
        return PKT_ERR_LEN;
    }
    if (!((type == PKT_TYPE_TEMP && len == sizeof(struct payload_temp)) ||
          (type == PKT_TYPE_ACCEL && len == sizeof(struct payload_accel)))) {
        return PKT_ERR_TYPE;
    }
    if (packet_checksum(buf, n) != buf[n - 1]) {
        return PKT_ERR_CHECKSUM;
    }
    return PKT_OK;
}

pkt_status_t packet_parse_union(const uint8_t *buf, size_t n, sensor_event_t *out)
{
    pkt_status_t st = validate(buf, n);
    if (st != PKT_OK) {
        return st;
    }
    packet_t pkt;
    memcpy(pkt.raw, buf, n);               /* byte'ları union'a kopyala */

    out->type = pkt.f.hdr.type;
    if (out->type == PKT_TYPE_TEMP) {      /* aynı byte'lara yapı gözüyle bak */
        out->temp_centi = pkt.f.payload.temp.temp_centi;
        out->time_ms    = pkt.f.payload.temp.time_ms;
    } else {
        out->accel.x = pkt.f.payload.accel.x;
        out->accel.y = pkt.f.payload.accel.y;
        out->accel.z = pkt.f.payload.accel.z;
        out->time_ms = pkt.f.payload.accel.time_ms;
    }
    return PKT_OK;
}

/* Little-endian okuma yardımcıları: işlemcinin byte sırasından bağımsız */
static uint16_t get_le16(const uint8_t *p)
{
    return (uint16_t)(p[0] | (p[1] << 8));
}

static uint32_t get_le32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

pkt_status_t packet_parse_portable(const uint8_t *buf, size_t n, sensor_event_t *out)
{
    pkt_status_t st = validate(buf, n);
    if (st != PKT_OK) {
        return st;
    }
    const uint8_t *p = &buf[3];            /* payload'ın başı */
    out->type = buf[1];
    if (out->type == PKT_TYPE_TEMP) {
        out->temp_centi = (int16_t)get_le16(&p[0]);
        out->time_ms    = get_le32(&p[2]);
    } else {
        out->accel.x = (int16_t)get_le16(&p[0]);
        out->accel.y = (int16_t)get_le16(&p[2]);
        out->accel.z = (int16_t)get_le16(&p[4]);
        out->time_ms = get_le32(&p[6]);
    }
    return PKT_OK;
}
