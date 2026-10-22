/*
 * test_pool.c — Blok havuzunun birim testleri (Bölüm 9 mini proje).
 *
 * Her test bir fonksiyon; CHECK başarısız olursa dosya/satır yazılır ve sayaç artar.
 * Derleme: make    Çalıştırma: ./test_pool  (hata yoksa "0 hata")
 */
#include <stdio.h>
#include <string.h>
#include "pool.h"

static int s_checks, s_failures;

#define CHECK(cond)                                                      \
    do {                                                                 \
        s_checks++;                                                      \
        if (!(cond)) {                                                   \
            s_failures++;                                                \
            printf("  HATA %s:%d: %s\n", __FILE__, __LINE__, #cond);     \
        }                                                                \
    } while (0)

#define BLOCK 20u
#define COUNT 4u

static _Alignas(POOL_ALIGN) uint8_t s_mem[POOL_STORAGE_SIZE(BLOCK, COUNT)];
static pool_t s_pool;

static void test_init(void)
{
    CHECK(pool_init(&s_pool, s_mem, sizeof(s_mem), BLOCK) == COUNT);
    CHECK(s_pool.block_size == 24u);                     /* 20 -> 8'in katı */
    CHECK(pool_free_count(&s_pool) == COUNT);
    CHECK(pool_init(&s_pool, s_mem + 1, sizeof(s_mem) - 1, BLOCK) == 0u);   /* hizasız bellek */
}

static void test_alloc_until_empty(void)
{
    void *b[COUNT];
    pool_init(&s_pool, s_mem, sizeof(s_mem), BLOCK);
    for (unsigned i = 0; i < COUNT; i++) {
        b[i] = pool_alloc(&s_pool);
        CHECK(b[i] != NULL);
        CHECK(((uintptr_t)b[i] % POOL_ALIGN) == 0u);    /* hizalı */
        memset(b[i], 0xA0 + (int)i, BLOCK);              /* bütün bloğu kullanabilmeli */
    }
    CHECK(b[1] == (uint8_t *)b[0] + 24);                 /* ardışık, çakışmayan bloklar */
    CHECK(pool_alloc(&s_pool) == NULL);                  /* havuz boş */
    CHECK(pool_free_count(&s_pool) == 0u);
    CHECK(pool_min_free(&s_pool) == 0u);
    for (unsigned i = 0; i < COUNT; i++) {
        CHECK(((uint8_t *)b[i])[BLOCK - 1] == 0xA0 + i); /* bloklar birbirini ezmedi */
    }
}

static void test_free_and_reuse(void)
{
    pool_init(&s_pool, s_mem, sizeof(s_mem), BLOCK);
    void *a = pool_alloc(&s_pool);
    void *b = pool_alloc(&s_pool);
    CHECK(pool_free(&s_pool, a));
    CHECK(pool_alloc(&s_pool) == a);                     /* son serbest bırakılan önce verilir */
    CHECK(pool_free(&s_pool, b));
    CHECK(pool_free_count(&s_pool) == COUNT - 1u);
    CHECK(pool_min_free(&s_pool) == COUNT - 2u);         /* su seviyesi en düşük noktada kalır */
}

static void test_invalid_free(void)
{
    uint32_t outside;
    pool_init(&s_pool, s_mem, sizeof(s_mem), BLOCK);
    void *a = pool_alloc(&s_pool);
    CHECK(!pool_free(&s_pool, NULL));
    CHECK(!pool_free(&s_pool, &outside));                /* havuz dışı */
    CHECK(!pool_free(&s_pool, (uint8_t *)a + 4));        /* blok başı değil */
    CHECK(pool_free(&s_pool, a));
    CHECK(!pool_free(&s_pool, a));                       /* iki kez */
    CHECK(pool_free_count(&s_pool) == COUNT);
}

int main(void)
{
    struct { const char *name; void (*fn)(void); } tests[] = {
        { "init",               test_init },
        { "alloc_until_empty",  test_alloc_until_empty },
        { "free_and_reuse",     test_free_and_reuse },
        { "invalid_free",       test_invalid_free },
    };
    for (size_t i = 0; i < sizeof(tests) / sizeof(tests[0]); i++) {
        int before = s_failures;
        tests[i].fn();
        printf("%-20s %s\n", tests[i].name, s_failures == before ? "geçti" : "KALDI");
    }
    printf("%d kontrol, %d hata\n", s_checks, s_failures);
    return s_failures != 0;
}
