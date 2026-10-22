/*
 * dangers.c — Tehlikeli işaretçiler: sarkan (dangling), başıboş (wild) ve
 * serbest bırakıldıktan sonra kullanılan işaretçi (Bölüm 6.9).
 *
 * Bu dosyada BİLEREK hata var. -Wall -Wextra ile derleyince GCC'nin hangilerini
 * yakaladığına, hangilerini yakalayamadığına bak:  make dangers
 */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>

/* 1) Sarkan işaretçi: yerel dizinin adresi fonksiyon bitince geçersizdir */
static char *make_label(int n)
{
    char label[16];
    snprintf(label, sizeof(label), "LED%d", n);
    return label;                     /* HATA: label'ın ömrü burada biter */
}

/* 2) Başıboş işaretçi: hiç ilk değer verilmemiş */
static void wild(int use)
{
    uint32_t *p;
    if (use) {
        *p = 0xDEADBEEF;              /* HATA: p rastgele bir adresi gösteriyor */
    }
}

int main(void)
{
    char *s = make_label(12);
    printf("make_label(12) %s\n", s == NULL ? "NULL döndürdü!" : "bir adres döndürdü");

    wild(0);

    /* 3) free sonrası kullanım: GCC derleme anında yakalamayabilir */
    uint8_t *buf = malloc(16);
    if (buf == NULL) {
        return 1;
    }
    free(buf);
    buf[0] = 1;                       /* HATA: serbest bırakılmış bellek */

    return 0;
}
