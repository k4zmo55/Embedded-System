/*
 * leak.c — Lab 8.3: Bellek sızıntısını bul.
 *
 * process_frame() her çağrıldığında bir tampon ayırıyor. 1000 çerçeveden sonra kaç blok
 * açık kalıyor? Sızıntıyı bulmak için malloc/free'yi sayan basit sarmalayıcılar kullanılıyor.
 *
 * Derleme: make leak    Çalıştırma: ./leak        Düzeltilmiş hali: make leak_fixed
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

/* Sayan sarmalayıcılar: gerçek projede bir RTOS'un heap istatistikleri bu işi görür */
static long s_live_blocks, s_live_bytes;

static void *tracked_malloc(size_t n)
{
    void *p = malloc(n);
    if (p != NULL) {
        s_live_blocks++;
        s_live_bytes += (long)n;
    }
    return p;
}

static void tracked_free(void *p, size_t n)
{
    if (p != NULL) {
        s_live_blocks--;
        s_live_bytes -= (long)n;
        free(p);
    }
}

#define FRAME_MAX 32

/* Çerçeveyi kontrol et: ilk byte 0xA5 olmalı. Dönüş: 0 başarı, -1 hata */
static int process_frame(const uint8_t *data, size_t len)
{
    uint8_t *copy = tracked_malloc(FRAME_MAX);
    if (copy == NULL) {
        return -1;
    }
    if (len > FRAME_MAX) {
        tracked_free(copy, FRAME_MAX);
        return -1;
    }
    memcpy(copy, data, len);
    if (copy[0] != 0xA5) {
#ifdef FIXED
        tracked_free(copy, FRAME_MAX);
#endif
        return -1;                                  /* HATA: bu yolda copy serbest bırakılmıyor */
    }
    /* ... çerçeveyi işle ... */
    tracked_free(copy, FRAME_MAX);
    return 0;
}

int main(void)
{
    uint8_t good[8] = { 0xA5, 1, 2, 3 }, bad[8] = { 0x00, 1, 2, 3 };
    int errors = 0;
    for (int i = 0; i < 1000; i++) {
        const uint8_t *f = (i % 10 == 0) ? bad : good;   /* her 10 çerçeveden biri bozuk */
        errors += process_frame(f, sizeof(good)) != 0;
    }
    printf("1000 çerçeve, %d hatalı\n", errors);
    printf("açık blok: %ld, açık byte: %ld\n", s_live_blocks, s_live_bytes);
    return s_live_blocks != 0;
}
