/*
 * attrs.c — Gömülü yazılımda sık kullanılan GCC öznitelikleri (Bölüm 9.8).
 *
 * Sadece ARM için derlenir; sonuçlar nm/objdump ile incelenir (kart gerekmez):
 *   make attrs     attrs.o'nun sembolleri ve bölümleri
 */
#include <stdint.h>

/* weak: başka bir dosya aynı adla güçlü bir tanım verirse o kullanılır (startup.c, Bölüm 5) */
__attribute__((weak)) void board_init_hook(void)
{
}

/* section: nesneyi adı verilen bölüme koy (ör. RAM'de çalışacak kod, Bölüm 12) */
__attribute__((section(".ramfunc"))) uint32_t fast_crc_step(uint32_t crc, uint8_t b)
{
    crc ^= b;
    for (int i = 0; i < 8; i++) {
        crc = (crc >> 1) ^ (0xEDB88320u & (0u - (crc & 1u)));
    }
    return crc;
}

/* aligned: DMA tamponları ve MPU bölgeleri hizalı olmalıdır (Bölüm 27 ve 28) */
__attribute__((aligned(32))) uint8_t dma_buffer[64];

/* used: hiçbir yerden referans verilmese de silinmesin (ör. sürüm bilgisi) */
__attribute__((used)) static const char fw_version[] = "FW 2.7";

/* unused: kullanılmıyor uyarısını sustur (ör. sadece debug derlemede kullanılan) */
__attribute__((unused)) static int debug_counter;

/* noreturn: fonksiyon geri dönmez; derleyici çağırandan sonra kod üretmez */
__attribute__((noreturn)) void system_halt(void)
{
    for (;;) {
        __asm__ volatile("wfi");
    }
}

/* naked: derleyici giriş/çıkış kodu (prolog/epilog) üretmez; gövde sadece asm olmalı */
__attribute__((naked)) uint32_t get_msp(void)
{
    __asm__ volatile("mrs r0, msp\n\tbx lr");
}

/* always_inline / noinline: derleyicinin inline kararını zorla */
static inline __attribute__((always_inline)) uint32_t rotl(uint32_t x, unsigned n)
{
    return (x << (n & 31u)) | (x >> ((32u - n) & 31u));
}

__attribute__((noinline)) uint32_t hash_step(uint32_t h, uint32_t v)
{
    return rotl(h ^ v, 5u) * 0x9E3779B1u;
}

/* packed ve aligned birlikte: kablodaki düzen (Bölüm 7) */
struct __attribute__((packed)) wire_hdr {
    uint8_t  type;
    uint16_t len;
};
_Static_assert(sizeof(struct wire_hdr) == 3, "wire_hdr 3 byte olmalı");
