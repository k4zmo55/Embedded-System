/*
 * asm_sum.S — Bölüm 11 mini proje: AAPCS'e uyan, elle yazılmış bir assembly fonksiyonu.
 *
 *   int32_t asm_sum(const int32_t *a, uint32_t n);
 *     R0 = a (dizi adresi), R1 = n (eleman sayısı), dönüş R0'da.
 *     R0..R3 ve R12 serbestçe bozulabilir; R4..R11 kullanılırsa saklanmalı.
 *
 * .S (büyük S): önce C önişlemcisinden geçer (#define, yorumlar kullanılabilir).
 */
    .syntax unified
    .cpu    cortex-m4
    .thumb

    .text
    .global asm_sum
    .type   asm_sum, %function
asm_sum:
    movs    r2, #0              /* r2 = toplam */
    cbz     r1, 2f              /* n == 0 ise doğrudan dön */
1:
    ldr     r3, [r0], #4        /* r3 = *a; a += 4 (post-index) */
    adds    r2, r2, r3          /* toplam += r3 */
    subs    r1, r1, #1          /* n-- ve bayrakları ayarla */
    bne     1b                  /* n != 0 ise başa */
2:
    mov     r0, r2              /* dönüş değeri R0'da */
    bx      lr                  /* LR'deki adrese dön (Thumb biti LR'de) */
    .size   asm_sum, . - asm_sum
