/*
 * pool.h — Sabit boyutlu blok havuzu (memory pool) ayırıcısı (Bölüm 8 mini proje).
 *
 * - Bellek dışarıdan verilir (genellikle statik bir dizi): heap yok, _sbrk yok.
 * - Bütün bloklar aynı boyutta: parçalanma (fragmentation) olamaz.
 * - pool_alloc ve pool_free O(1): boş bloklar, blokların kendi içinden geçen tek yönlü
 *   bir listeye (free list) bağlıdır.
 * - pool_free geçersiz işaretçiyi (havuz dışı, blok başı olmayan) ve POOL_CHECK_DOUBLE_FREE
 *   açıksa iki kez serbest bırakmayı reddeder.
 * - Kesme ile ana kod arasında paylaşılacaksa çağrılar kritik bölgeye alınmalıdır (Bölüm 17).
 */
#ifndef POOL_H
#define POOL_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifndef POOL_CHECK_DOUBLE_FREE
#define POOL_CHECK_DOUBLE_FREE 1        /* O(n) kontrol; üretimde 0 yapılabilir */
#endif

#define POOL_ALIGN 8u                   /* her blok 8 byte hizalı (double/uint64_t için) */

/* Blok boyutunu hizalamaya ve en az bir işaretçi boyutuna yuvarlar */
#define POOL_BLOCK_SIZE(n) \
    ((((n) < sizeof(void *) ? sizeof(void *) : (n)) + POOL_ALIGN - 1u) & ~(size_t)(POOL_ALIGN - 1u))

/* N blokluk havuz için gereken bellek (statik dizi boyutu) */
#define POOL_STORAGE_SIZE(block, count) (POOL_BLOCK_SIZE(block) * (count))

typedef struct {
    uint8_t *mem;           /* blokların başladığı adres */
    size_t   block_size;    /* yuvarlanmış blok boyutu */
    size_t   num_blocks;
    void    *free_list;     /* ilk boş blok; her boş bloğun ilk kelimesi sonrakini gösterir */
    size_t   free_count;
    size_t   min_free;      /* şimdiye kadarki en düşük boş blok sayısı (su seviyesi) */
} pool_t;

/* mem: en az POOL_STORAGE_SIZE(block_size, n) byte, POOL_ALIGN hizalı. Dönüş: blok sayısı. */
size_t pool_init(pool_t *p, void *mem, size_t mem_size, size_t block_size);

void  *pool_alloc(pool_t *p);                 /* boş blok yoksa NULL */
bool   pool_free(pool_t *p, void *block);     /* geçersizse false, hiçbir şey yapmaz */

size_t pool_free_count(const pool_t *p);
size_t pool_min_free(const pool_t *p);

#endif
