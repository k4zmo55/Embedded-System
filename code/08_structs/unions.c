/*
 * unions.c — Birlikler (union): aynı belleğe farklı bakış (Bölüm 7.4).
 *
 * Derleme: make unions    Çalıştırma: ./unions
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

/* 1) Tip dönüştürme (type punning): float'ın bitleri */
typedef union {
    float    f;
    uint32_t u;
} float_bits_t;

/* 2) Byte dizisi ile 32 bitlik kelime: little-endian'ı görmek */
typedef union {
    uint32_t word;
    uint8_t  bytes[4];
} word_bytes_t;

/* 3) Etiketli birlik (tagged union): hangi alanın geçerli olduğunu bir enum söyler */
typedef enum { MSG_TEMP, MSG_ACCEL, MSG_TEXT } msg_kind_t;

typedef struct {
    msg_kind_t kind;
    union {                                    /* anonim birlik (C11) */
        int16_t temp_centi;                    /* MSG_TEMP: 0.01 °C */
        struct { int16_t x, y, z; } accel;     /* MSG_ACCEL: mg */
        char    text[12];                      /* MSG_TEXT */
    };
} msg_t;

static void print_msg(const msg_t *m)
{
    switch (m->kind) {
    case MSG_TEMP:
        printf("  sıcaklık: %d.%02d C\n", m->temp_centi / 100, m->temp_centi % 100);
        break;
    case MSG_ACCEL:
        printf("  ivme: x=%d y=%d z=%d mg\n", m->accel.x, m->accel.y, m->accel.z);
        break;
    case MSG_TEXT:
        printf("  metin: %s\n", m->text);
        break;
    }
}

int main(void)
{
    printf("== 1) float'ın bitleri ==\n");
    float_bits_t fb = { .f = 1.0f };
    printf("  1.0f  -> 0x%08X\n", (unsigned)fb.u);
    fb.f = -2.5f;
    printf("  -2.5f -> 0x%08X (işaret=%u üs=%u kesir=0x%06X)\n", (unsigned)fb.u,
           (unsigned)(fb.u >> 31), (unsigned)((fb.u >> 23) & 0xFFu), (unsigned)(fb.u & 0x7FFFFFu));
    float f = 1.0f;
    uint32_t u;
    memcpy(&u, &f, sizeof(u));                 /* aynı iş, memcpy ile */
    printf("  memcpy ile 1.0f -> 0x%08X\n", (unsigned)u);

    printf("\n== 2) kelime ve byte'ları ==\n");
    word_bytes_t wb = { .word = 0x11223344u };
    printf("  word=0x%08X bytes = %02X %02X %02X %02X\n", (unsigned)wb.word,
           wb.bytes[0], wb.bytes[1], wb.bytes[2], wb.bytes[3]);

    printf("\n== 3) etiketli birlik ==\n");
    msg_t m1 = { .kind = MSG_TEMP, .temp_centi = 2345 };
    msg_t m2 = { .kind = MSG_ACCEL, .accel = { 12, -3, 1002 } };
    msg_t m3 = { .kind = MSG_TEXT, .text = "PD12 ON" };
    print_msg(&m1);
    print_msg(&m2);
    print_msg(&m3);
    printf("  sizeof(msg_t) = %zu (kind 4 + en büyük üye 12)\n", sizeof(msg_t));
    return 0;
}
