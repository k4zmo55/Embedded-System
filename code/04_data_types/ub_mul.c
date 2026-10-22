/*
 * ub_mul.c — uint16_t * uint16_t neden tanımsız davranış olabilir? (Bölüm 3.6)
 *
 * İki uint16_t çarpılmadan önce int'e terfi eder; 65535 * 65535 int'e sığmaz.
 * Sonuç çoğu zaman "doğru görünür", ama standart bunu garanti etmez.
 * UBSan (Undefined Behavior Sanitizer) hatayı çalışırken yakalar:
 *
 *   make ub_mul      normal derleme: sonuç doğru görünür
 *   make ub_mul-san  -fsanitize=undefined ile: program tanımsız davranışta durur
 */
#include <stdio.h>
#include <stdint.h>

int main(void)
{
    volatile uint16_t m = 0xFFFF;      /* volatile: derleyici sonucu önceden hesaplamasın */
    uint32_t p = m * m;                /* int * int: işaretli taşma */
    printf("m * m = %lu\n", (unsigned long)p);
    return 0;
}
