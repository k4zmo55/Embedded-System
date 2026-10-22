/*
 * sensor.c — Sensör ve ADC verisini doğru tiplerle çözmek (Bölüm 3.8).
 *
 *   - LIS3DSH: OUT_X_L / OUT_X_H, 16 bit ikiye tümleyen, low byte önce
 *   - 12 bitlik ikiye tümleyen bir değeri 32 bite işaret genişletmek
 *   - ADC: 12 bit sağa hizalı (RM0090 Figure 48) okumayı gerilime çevirmek
 *
 * Derleme: make sensor
 */
#include <stdio.h>
#include <stdint.h>

/* İki byte'ı işaretli 16 bitlik değere birleştirir. */
int16_t combine_le16(uint8_t lo, uint8_t hi)
{
    return (int16_t)(((uint16_t)hi << 8) | lo);
}

/* 12 bitlik ikiye tümleyen değeri işaret genişletir (bit 11 işaret biti). */
int32_t sign_extend12(uint32_t raw)
{
    raw &= 0xFFFu;
    return (raw & 0x800u) ? (int32_t)raw - 4096 : (int32_t)raw;
}

/* 12 bitlik ADC okumasını milivolta çevirir. VREF = 3000 mV. */
uint32_t adc_to_mv(uint16_t raw)
{
    return ((uint32_t)raw * 3000u) / 4095u;    /* önce çarp, sonra böl; 32 bitte taşmaz */
}

int main(void)
{
    /* LIS3DSH: OUT_X_L = 0x30, OUT_X_H = 0xFF  ->  0xFF30 */
    int16_t x_raw = combine_le16(0x30, 0xFF);
    printf("combine_le16(0x30, 0xFF) = %d\n", x_raw);
    /* 0.06 mg/digit = 6/100 mg. float kullanmadan, yüzde birler cinsinden hesapla.
       Negatif sayıda % işlecinin sonucu da negatiftir; bu yüzden mutlak değerle çalış. */
    int32_t mg_x100 = (int32_t)x_raw * 6;
    int32_t mag = (mg_x100 < 0) ? -mg_x100 : mg_x100;
    printf("  0.06 mg/digit ile: %s%ld.%02ld mg\n", (mg_x100 < 0) ? "-" : "",
           (long)(mag / 100), (long)(mag % 100));

    printf("sign_extend12(0x7FF) = %ld\n", (long)sign_extend12(0x7FFu));
    printf("sign_extend12(0x800) = %ld\n", (long)sign_extend12(0x800u));
    printf("sign_extend12(0xFFF) = %ld\n", (long)sign_extend12(0xFFFu));

    printf("adc_to_mv(2048) = %lu mV\n", (unsigned long)adc_to_mv(2048));
    printf("adc_to_mv(4095) = %lu mV\n", (unsigned long)adc_to_mv(4095));
    return 0;
}
