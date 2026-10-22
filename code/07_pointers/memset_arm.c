/*
 * memset_arm.c — Kendi memset'imizi yazarken derleyicinin tuzağı (Bölüm 6.3).
 *
 * -O2'de GCC "bu döngü bir memset" diye tanır ve döngüyü memset çağrısına çevirir.
 * Fonksiyonun adı memset ise bu kendini sonsuza kadar çağırmak demektir.
 *
 *   make memset_arm.lst          döngü memset çağrısına dönüşür
 *   make memset_arm_fixed.lst    -fno-tree-loop-distribute-patterns ile döngü kalır
 */
#include <stddef.h>
#include <stdint.h>

void *memset(void *dst, int c, size_t n)
{
    uint8_t *d = dst;
    while (n--) {
        *d++ = (uint8_t)c;
    }
    return dst;
}

/* Bir buffer'ı temizleyen sıradan bir fonksiyon: o da memset çağırır */
void clear_buffer(uint8_t *buf, size_t n)
{
    for (size_t i = 0; i < n; i++) {
        buf[i] = 0;
    }
}
