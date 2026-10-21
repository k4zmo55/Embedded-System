/*
 * stdint_demo.c — <stdint.h> ve <inttypes.h>: tiplerin boyutları ve taşınabilir
 * printf biçimleri (Bölüm 3.5).
 *
 * arm-none-eabi-gcc'de int32_t 'long int'tir; "%d" ile yazdırmak uyarı verir.
 * Denemek için: make stdint_arm_warn
 *
 * Derleme (host): make stdint_demo
 */
#include <stdio.h>
#include <stdint.h>
#include <inttypes.h>

int main(void)
{
    int32_t  temp = -40;
    uint32_t tick = 4000000000u;
    uint8_t  reg  = 0xA5;

#ifdef SHOW_WARNING
    printf("temp = %d\n", temp);                    /* ARM'da: %d int ister, temp long */
#endif
    printf("temp = %" PRId32 "\n", temp);           /* her platformda doğru */
    printf("tick = %" PRIu32 "\n", tick);
    printf("reg  = 0x%02" PRIX8 "\n", reg);
    printf("INT32_MIN = %" PRId32 ", INT32_MAX = %" PRId32 "\n", INT32_MIN, INT32_MAX);
    printf("UINT16_MAX = %u, INT8_MIN = %d\n", UINT16_MAX, INT8_MIN);
    return 0;
}
