/*
 * hexdump.c — Bölüm 3 mini projesi: belleğin herhangi bir bölgesini xxd biçiminde
 * döken fonksiyon ve onunla değişkenlerin bellekteki gösterimini inceleyen program.
 *
 *   0000: 78 56 34 12 00 00 80 3f  xV4....?
 *
 * hexdump() bilgisayarda printf ile çalışır; Bölüm 21'de aynı fonksiyonu
 * UART üzerinden kartın belleğini dökmek için kullanacağız.
 *
 * Derleme: make        Çalıştırma: ./hexdump
 */
#include <stdio.h>
#include <stdint.h>
#include <string.h>

void hexdump(const void *data, size_t len)
{
    const uint8_t *p = (const uint8_t *)data;

    for (size_t off = 0; off < len; off += 8) {
        printf("%04zx: ", off);
        for (size_t i = 0; i < 8; i++) {
            if (off + i < len) {
                printf("%02x ", p[off + i]);
            } else {
                printf("   ");                 /* son satırı hizala */
            }
        }
        printf(" ");
        for (size_t i = 0; i < 8 && off + i < len; i++) {
            uint8_t c = p[off + i];
            putchar((c >= 0x20 && c < 0x7F) ? c : '.');   /* yazdırılabilir ASCII */
        }
        putchar('\n');
    }
}

int is_little_endian(void)
{
    uint16_t probe = 0x0001;
    return *(const uint8_t *)&probe == 0x01;
}

int main(void)
{
    uint32_t word = 0x12345678u;
    int16_t  neg  = -2;
    float    one  = 1.0f;
    float    tenth = 0.1f;
    char     text[] = "STM32F4";

    printf("Bu sistem %s-endian.\n\n", is_little_endian() ? "little" : "big");

    printf("uint32_t 0x12345678:\n");
    hexdump(&word, sizeof word);
    printf("int16_t -2:\n");
    hexdump(&neg, sizeof neg);
    printf("float 1.0f ve 0.1f:\n");
    hexdump(&one, sizeof one);
    hexdump(&tenth, sizeof tenth);
    printf("char text[] = \"STM32F4\" (%zu byte, sondaki 0 dahil):\n", sizeof text);
    hexdump(text, sizeof text);

    /* Bir float'ın bit desenini güvenle (tanımlı davranışla) okumak: memcpy */
    uint32_t bits;
    memcpy(&bits, &tenth, sizeof bits);
    printf("\n0.1f'nin bit deseni: 0x%08lx\n", (unsigned long)bits);
    return 0;
}
