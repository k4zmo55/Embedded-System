/*
 * array_size.c — Lab 9.3: İşaretçi verilince derlenmeyen ARRAY_SIZE.
 *
 * sizeof(a) / sizeof(a[0]) bir işaretçiye uygulanırsa sessizce yanlış sonuç verir
 * (Bölüm 6.2). Linux çekirdeğinin __must_be_array tekniği bunu derleme hatasına çevirir:
 * a bir diziyse tipi &a[0]'ın tipinden farklıdır; aynıysa a bir işaretçidir.
 *
 *   make array_size       doğru kullanım derlenir ve çalışır
 *   make array_size_bad   işaretçiyle kullanım derleme hatası verir
 */
#include <stdio.h>
#include <stdint.h>

/* Koşul doğruysa genişliği -1 olan bir bit-field: derleme hatası. Yanlışsa 0 değerli ifade. */
#define BUILD_BUG_ON_ZERO(cond)  ((int)(sizeof(struct { int must_be_array : (cond) ? -1 : 1; }) * 0))
#define MUST_BE_ARRAY(a) \
    BUILD_BUG_ON_ZERO(__builtin_types_compatible_p(__typeof__(a), __typeof__(&(a)[0])))

#define ARRAY_SIZE(a)  (sizeof(a) / sizeof((a)[0]) + MUST_BE_ARRAY(a))

static const uint16_t s_table[] = { 100, 200, 400, 800, 1600 };

static unsigned sum(const uint16_t *t)
{
#ifdef SHOW_BAD
    return (unsigned)ARRAY_SIZE(t);      /* t bir işaretçi: derlenmemeli */
#else
    (void)t;
    return 0;
#endif
}

int main(void)
{
    printf("ARRAY_SIZE(s_table) = %zu\n", ARRAY_SIZE(s_table));
    return (int)sum(s_table);
}
