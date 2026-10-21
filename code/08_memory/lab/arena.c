/*
 * arena.c — Lab 8.2: Arena (bump) ayırıcı.
 *
 * Bir arena, büyük bir bellek bloğundan sırayla parça verir; tek tek serbest bırakma yoktur.
 * Bütün parçalar birlikte, arena_reset ile geri alınır. Bir mesajı işlemek, bir JSON/komut
 * satırını ayrıştırmak gibi "başla - kullan - hepsini bırak" işleri için idealdir.
 *
 * Derleme: make arena    Çalıştırma: ./arena
 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <assert.h>

typedef struct {
    uint8_t *base;
    size_t   size;
    size_t   used;
    size_t   peak;          /* en yüksek kullanım: arena'nın boyutunu ayarlamak için */
} arena_t;

static void arena_init(arena_t *a, void *mem, size_t size)
{
    a->base = mem;
    a->size = size;
    a->used = 0;
    a->peak = 0;
}

/* align: 2'nin kuvveti olmalı */
static void *arena_alloc(arena_t *a, size_t n, size_t align)
{
    uintptr_t cur = (uintptr_t)(a->base + a->used);
    uintptr_t aligned = (cur + (align - 1u)) & ~(uintptr_t)(align - 1u);
    size_t pad = (size_t)(aligned - cur);
    if (n > a->size - a->used || pad > a->size - a->used - n) {
        return NULL;                                  /* yer yok (taşmasız kontrol) */
    }
    a->used += pad + n;
    if (a->used > a->peak) {
        a->peak = a->used;
    }
    return (void *)aligned;
}

static void arena_reset(arena_t *a)
{
    a->used = 0;
}

int main(void)
{
    static _Alignas(8) uint8_t mem[64];
    arena_t a;
    arena_init(&a, mem, sizeof(mem));

    char *name = arena_alloc(&a, 5, 1);
    memcpy(name, "LED1", 5);
    uint32_t *vals = arena_alloc(&a, 4 * sizeof(uint32_t), _Alignof(uint32_t));
    double *d = arena_alloc(&a, sizeof(double), _Alignof(double));
    printf("name ofset %td, vals ofset %td, d ofset %td, kullanım %zu/%zu\n",
           (uint8_t *)name - mem, (uint8_t *)vals - mem, (uint8_t *)d - mem, a.used, a.size);
    assert(((uintptr_t)vals % 4u) == 0u && ((uintptr_t)d % 8u) == 0u);

    void *too_big = arena_alloc(&a, 64, 1);
    printf("64 byte daha -> %s\n", too_big ? "verildi" : "NULL (yer yok)");
    assert(too_big == NULL);

    arena_reset(&a);
    printf("reset sonrası kullanım %zu, en yüksek %zu\n", a.used, a.peak);
    assert(arena_alloc(&a, 64, 1) == mem);            /* bütün alan yeniden kullanılabilir */
    printf("OK\n");
    return 0;
}
