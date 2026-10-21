/*
 * min_safe.c — Lab 9.1: Argümanlarını bir kez değerlendiren MIN.
 *
 * GCC'nin iki eklentisi kullanılır: ifade-deyim ({ ... }) ve __typeof__.
 * Linux çekirdeğinin min() makrosu da bu fikirle yazılmıştır (tip denetimiyle birlikte).
 *
 * Derleme: make min_safe    Çalıştırma: ./min_safe
 */
#include <stdio.h>

#define MIN_NAIVE(a, b)  ((a) < (b) ? (a) : (b))

#define MIN_SAFE(a, b)                         \
    ({                                         \
        __typeof__(a) a_ = (a);                \
        __typeof__(b) b_ = (b);                \
        a_ < b_ ? a_ : b_;                     \
    })

static int s_calls;

static int next_sample(void)
{
    return 10 * ++s_calls;                     /* 10, 20, 30, ... */
}

static inline int min_int(int a, int b)        /* standart C çözümü */
{
    return a < b ? a : b;
}

int main(void)
{
    s_calls = 0;
    int a = MIN_NAIVE(next_sample(), 25);
    printf("MIN_NAIVE: %d, next_sample %d kez çağrıldı\n", a, s_calls);

    s_calls = 0;
    int b = MIN_SAFE(next_sample(), 25);
    printf("MIN_SAFE : %d, next_sample %d kez çağrıldı\n", b, s_calls);

    s_calls = 0;
    int c = min_int(next_sample(), 25);
    printf("min_int  : %d, next_sample %d kez çağrıldı\n", c, s_calls);
    return 0;
}
