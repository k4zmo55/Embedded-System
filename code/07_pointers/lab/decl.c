/*
 * decl.c — Lab 6.2: Bildirimleri okumak ve yazmak. Her satırda Türkçe tarifi verilen
 * bildirimi yaz; derleyici, typedef'lerle adım adım kurulmuş doğru tiple karşılaştırır.
 * Yanlış yazarsan _Static_assert derlemeyi durdurur.
 *
 * __builtin_types_compatible_p ve typeof GCC eklentisidir (C23'te typeof standart).
 *
 * Derleme: make decl  (hata yoksa bütün bildirimler doğru)
 */
#define SAME(a, T) _Static_assert(__builtin_types_compatible_p(__typeof__(a), T), #a " yanlış")

/* Yapı taşları */
typedef int (*int_fn_int)(int);               /* int alıp int döndüren fonksiyona işaretçi */
typedef void (*handler_t)(void);              /* parametresiz, değer döndürmeyen fonksiyona işaretçi */

/* (a) int'e işaretçi dizisi, 4 eleman */
int *a[4];
SAME(a, int *[4]);

/* (b) 4 elemanlı int dizisine işaretçi */
int (*b)[4];
SAME(b, int (*)[4]);

/* (c) 4 elemanlı, her biri int alıp int döndüren fonksiyon işaretçisi dizisi */
int (*c[4])(int);
SAME(c, int_fn_int[4]);

/* (d) int alıp, "int alıp int döndüren fonksiyon işaretçisi" döndüren fonksiyona işaretçi */
int (*(*d)(int))(int);
typedef int_fn_int (*d_type)(int);
SAME(d, d_type);

/* (e) Sabit adresli, salt okunur 32 bitlik register'a sabit işaretçi */
volatile const unsigned *const e = (volatile const unsigned *)0x40021010u;
SAME(e, volatile const unsigned *const);

/* (f) 16 elemanlı, Flash'ta duran sabit vektör tablosu */
handler_t const f[16];
SAME(f, void (*const[16])(void));

/* (g) char işaretçisine işaretçi (argv gibi) */
char **g;
SAME(g, char **);

int main(void)
{
    return 0;
}
