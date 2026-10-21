/*
 * bugs.c — Lab 3.4: Bu dosyadaki üç fonksiyonun her birinde bir tip hatası var.
 * Programı çalıştır, beklenenle karşılaştır, hatayı bul. Çözüm: bugs_fixed.c
 *
 * Derleme: make bugs   (uyarıları da oku!)
 */
#include <stdio.h>
#include <stdint.h>

/* (A) 30 günü milisaniyeye çevirir. Beklenen: 2592000000 */
uint64_t month_in_ms(void)
{
    uint64_t ms = 1000 * 60 * 60 * 24 * 30;
    return ms;
}

/* (B) 300 elemanlı tamponu sıfırlar ve kaç eleman sildiğini döndürür.
   Beklenen: 300. (Döngüde sonsuza kalmasın diye en fazla 1000 tur.) */
unsigned clear_buffer(uint8_t *buf)
{
    unsigned count = 0;
    for (uint8_t i = 0; i < 300 && count < 1000; i++) {
        buf[i] = 0;
        count++;
    }
    return count;
}

/* (C) Ortalama sıcaklık. Örnek veride beklenen: -4 */
int16_t average(const int16_t *t, uint16_t n)
{
    uint32_t sum = 0;
    for (uint16_t i = 0; i < n; i++) {
        sum += t[i];
    }
    return sum / n;
}

int main(void)
{
    static uint8_t buf[300];
    const int16_t temps[3] = { -10, -5, 3 };

    printf("(A) month_in_ms()  = %llu\n", (unsigned long long)month_in_ms());
    printf("(B) clear_buffer() = %u\n", clear_buffer(buf));
    printf("(C) average()      = %d\n", average(temps, 3));
    return 0;
}
