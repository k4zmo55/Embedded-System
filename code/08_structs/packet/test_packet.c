/*
 * test_packet.c — Paket ayrıştırıcının testleri (Bölüm 8 mini proje).
 *
 * Derleme: make    Çalıştırma: ./test_packet  (bütün testler geçerse "OK")
 */
#include <stdio.h>
#include <assert.h>
#include "packet.h"

static void print_hex(const char *name, const uint8_t *b, size_t n)
{
    printf("%-10s:", name);
    for (size_t i = 0; i < n; i++) {
        printf(" %02X", b[i]);
    }
    printf("\n");
}

static void print_event(const char *how, const sensor_event_t *e)
{
    if (e->type == PKT_TYPE_TEMP) {
        printf("  %-9s -> sıcaklık %d.%02d C, t=%u ms\n", how,
               e->temp_centi / 100, (e->temp_centi < 0 ? -e->temp_centi : e->temp_centi) % 100,
               (unsigned)e->time_ms);
    } else {
        printf("  %-9s -> ivme x=%d y=%d z=%d mg, t=%u ms\n", how,
               e->accel.x, e->accel.y, e->accel.z, (unsigned)e->time_ms);
    }
}

static const char *status_name(pkt_status_t s)
{
    static const char *const names[] = { "OK", "ERR_SYNC", "ERR_LEN", "ERR_TYPE", "ERR_CHECKSUM" };
    return names[s];
}

int main(void)
{
    /* Sıcaklık: -12.34 C (= -1234 = 0xFB2E), t = 0x00012345 ms */
    uint8_t temp[] = { 0xA5, 0x01, 0x06, 0x2E, 0xFB, 0x45, 0x23, 0x01, 0x00, 0x00 };
    temp[sizeof(temp) - 1] = packet_checksum(temp, sizeof(temp));

    /* İvme: x=12, y=-3, z=1002 mg, t=500 ms */
    uint8_t accel[] = { 0xA5, 0x02, 0x0A, 0x0C, 0x00, 0xFD, 0xFF, 0xEA, 0x03,
                        0xF4, 0x01, 0x00, 0x00, 0x00 };
    accel[sizeof(accel) - 1] = packet_checksum(accel, sizeof(accel));

    sensor_event_t e1, e2;

    print_hex("temp", temp, sizeof(temp));
    assert(packet_parse_union(temp, sizeof(temp), &e1) == PKT_OK);
    assert(packet_parse_portable(temp, sizeof(temp), &e2) == PKT_OK);
    print_event("union", &e1);
    print_event("portable", &e2);
    assert(e1.temp_centi == -1234 && e1.time_ms == 0x12345u);
    assert(e2.temp_centi == -1234 && e2.time_ms == 0x12345u);

    print_hex("accel", accel, sizeof(accel));
    assert(packet_parse_union(accel, sizeof(accel), &e1) == PKT_OK);
    assert(packet_parse_portable(accel, sizeof(accel), &e2) == PKT_OK);
    print_event("union", &e1);
    print_event("portable", &e2);
    assert(e2.accel.x == 12 && e2.accel.y == -3 && e2.accel.z == 1002 && e2.time_ms == 500);

    /* Hatalı paketler */
    uint8_t bad[sizeof(temp)];
    for (size_t i = 0; i < sizeof(temp); i++) {
        bad[i] = temp[i];
    }
    bad[4] ^= 0x01;                                    /* bir bit bozuldu */
    printf("bozuk bit  -> %s\n", status_name(packet_parse_portable(bad, sizeof(bad), &e1)));
    assert(packet_parse_portable(bad, sizeof(bad), &e1) == PKT_ERR_CHECKSUM);
    printf("kısa paket -> %s\n", status_name(packet_parse_portable(temp, 7, &e1)));
    assert(packet_parse_portable(temp, 7, &e1) == PKT_ERR_LEN);
    bad[0] = 0x5A;
    printf("sync yok   -> %s\n", status_name(packet_parse_portable(bad, sizeof(bad), &e1)));
    assert(packet_parse_portable(bad, sizeof(bad), &e1) == PKT_ERR_SYNC);

    printf("sizeof(packet_t) = %zu, sizeof(sensor_event_t) = %zu\n",
           sizeof(packet_t), sizeof(sensor_event_t));
    printf("OK\n");
    return 0;
}
