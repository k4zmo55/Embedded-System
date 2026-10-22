/*
 * pool.c — Sabit boyutlu blok havuzu (Bölüm 9 mini proje).
 */
#include "pool.h"

size_t pool_init(pool_t *p, void *mem, size_t mem_size, size_t block_size)
{
    p->mem = mem;
    p->block_size = POOL_BLOCK_SIZE(block_size);
    p->num_blocks = (mem != NULL && ((uintptr_t)mem % POOL_ALIGN) == 0u)
                  ? mem_size / p->block_size : 0u;
    p->free_list = NULL;

    /* Blokları sondan başa listeye ekle: ilk pool_alloc en düşük adresi versin */
    for (size_t i = p->num_blocks; i-- > 0u;) {
        void **blk = (void **)(p->mem + i * p->block_size);
        *blk = p->free_list;                  /* bloğun ilk kelimesi = sonraki boş blok */
        p->free_list = blk;
    }
    p->free_count = p->num_blocks;
    p->min_free = p->num_blocks;
    return p->num_blocks;
}

void *pool_alloc(pool_t *p)
{
    void **blk = p->free_list;
    if (blk == NULL) {
        return NULL;                          /* havuz boş */
    }
    p->free_list = *blk;                      /* listenin başını çıkar: O(1) */
    p->free_count--;
    if (p->free_count < p->min_free) {
        p->min_free = p->free_count;
    }
    return blk;
}

static bool is_valid_block(const pool_t *p, const void *block)
{
    const uint8_t *b = block;
    if (b < p->mem || b >= p->mem + p->num_blocks * p->block_size) {
        return false;                         /* havuzun dışında */
    }
    return ((size_t)(b - p->mem) % p->block_size) == 0u;   /* bir bloğun başı mı? */
}

#if POOL_CHECK_DOUBLE_FREE
static bool is_in_free_list(const pool_t *p, const void *block)
{
    for (void *const *it = p->free_list; it != NULL; it = *it) {
        if ((const void *)it == block) {
            return true;
        }
    }
    return false;
}
#endif

bool pool_free(pool_t *p, void *block)
{
    if (block == NULL || !is_valid_block(p, block)) {
        return false;
    }
#if POOL_CHECK_DOUBLE_FREE
    if (is_in_free_list(p, block)) {
        return false;                         /* iki kez serbest bırakma */
    }
#endif
    void **blk = block;
    *blk = p->free_list;                      /* listenin başına ekle: O(1) */
    p->free_list = blk;
    p->free_count++;
    return true;
}

size_t pool_free_count(const pool_t *p)
{
    return p->free_count;
}

size_t pool_min_free(const pool_t *p)
{
    return p->min_free;
}
