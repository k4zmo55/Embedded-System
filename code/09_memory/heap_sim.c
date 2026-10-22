/*
 * heap_sim.c — Basit bir first-fit heap ile parçalanmayı (fragmentation) görmek (Bölüm 8.4).
 *
 * 512 byte'lık bir dizi heap olarak kullanılır. Her bloğun önünde 8 byte'lık bir başlık
 * (boyut + dolu/boş) vardır. malloc ilk sığan boş bloğu böler, free bloğu boşaltır ve
 * komşu boş bloklarla birleştirir.
 *
 * Derleme: make heap_sim    Çalıştırma: ./heap_sim
 */
#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#define HEAP_SIZE 512u
#define ALIGN     8u

typedef struct {
    uint32_t size;          /* başlık hariç kullanılabilir byte */
    uint32_t used;          /* 0: boş, aksi halde bloğun etiketi ('A', 'B'...) */
} header_t;

static _Alignas(8) uint8_t s_heap[HEAP_SIZE];

static header_t *first(void) { return (header_t *)s_heap; }

static header_t *next(header_t *h)
{
    uint8_t *p = (uint8_t *)h + sizeof(header_t) + h->size;
    return (p < s_heap + HEAP_SIZE) ? (header_t *)p : NULL;
}

static void heap_init(void)
{
    first()->size = HEAP_SIZE - sizeof(header_t);
    first()->used = 0;
}

static void *sim_malloc(size_t n, char tag)
{
    n = (n + ALIGN - 1u) & ~(size_t)(ALIGN - 1u);           /* 8'in katına yuvarla */
    for (header_t *h = first(); h != NULL; h = next(h)) {
        if (h->used == 0 && h->size >= n) {
            if (h->size >= n + sizeof(header_t) + ALIGN) {   /* kalan parça işe yarar mı? */
                header_t *rest = (header_t *)((uint8_t *)h + sizeof(header_t) + n);
                rest->size = h->size - (uint32_t)n - (uint32_t)sizeof(header_t);
                rest->used = 0;
                h->size = (uint32_t)n;
            }
            h->used = (uint32_t)tag;
            return h + 1;                                    /* başlığın hemen arkası */
        }
    }
    return NULL;                                             /* sığan boş blok yok */
}

static void sim_free(void *p)
{
    if (p == NULL) {
        return;
    }
    header_t *h = (header_t *)p - 1;
    h->used = 0;
    /* komşu boş blokları birleştir (baştan bir tur) */
    for (header_t *b = first(); b != NULL; b = next(b)) {
        header_t *n;
        while (b->used == 0 && (n = next(b)) != NULL && n->used == 0) {
            b->size += (uint32_t)sizeof(header_t) + n->size;
        }
    }
}

static void show(const char *title)
{
    size_t free_total = 0, largest = 0;
    printf("%s\n  ", title);
    for (header_t *h = first(); h != NULL; h = next(h)) {
        if (h->used) {
            printf("[%c %3u]", (char)h->used, (unsigned)h->size);
        } else {
            printf("[. %3u]", (unsigned)h->size);
            free_total += h->size;
            largest = (h->size > largest) ? h->size : largest;
        }
    }
    printf("\n  boş toplam %u byte, en büyük boş blok %u byte\n",
           (unsigned)free_total, (unsigned)largest);
}

int main(void)
{
    heap_init();
    show("başlangıç");

    void *p[7];
    for (int i = 0; i < 7; i++) {                            /* 7 x (64 + 8) = 504: heap dolu */
        p[i] = sim_malloc(64, (char)('A' + i));
    }
    show("7 x malloc(64)");

    sim_free(p[1]);
    sim_free(p[3]);
    sim_free(p[5]);
    show("B, D, F serbest");

    void *big = sim_malloc(128, 'X');
    printf("malloc(128) -> %s\n", big ? "başarılı" : "NULL: yeterli boş bellek var ama parçalı!");

    sim_free(p[2]);                                          /* C de gidince B-C-D birleşir */
    show("C de serbest");
    big = sim_malloc(128, 'X');
    printf("malloc(128) -> %s\n", big ? "başarılı" : "NULL");
    show("son durum");
    return 0;
}
