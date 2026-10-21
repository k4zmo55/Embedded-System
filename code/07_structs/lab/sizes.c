/*
 * sizes.c — Lab 7.1: "Bu struct'ın sizeof'u kaç?" Her ANSWER_x değerini kendi tahminine
 * göre değiştir, sonra ARM derleyicisine kontrol ettir:
 *
 *   make sizes      (sessiz geçerse bütün cevaplar Cortex-M4 için doğru)
 *
 * Aşağıdaki değerler doğru cevaplardır; önce kâğıt üzerinde çöz, sonra bak.
 * Yanlış bir cevabın nasıl yakalandığını görmek için:  make sizes_wrong  (ANSWER_A=6)
 */
#include <stdint.h>

struct a { char a; int b; char c; };
struct b { char a; char c; int b; };
struct c { char a; double d; };
struct d { short s; char c; };
struct e { int i; char c[5]; };
struct f { char c; struct { char x; int y; } in; };
union  g { char c[5]; int i; };
struct __attribute__((packed)) h { char a; int b; };
struct i { uint8_t a : 3; uint8_t b : 6; };
struct j { uint32_t a : 3; uint32_t b : 6; };
struct k { char c; uint64_t x; };

#ifndef ANSWER_A
#define ANSWER_A 12
#endif
#ifndef ANSWER_B
#define ANSWER_B 8
#endif
#ifndef ANSWER_C
#define ANSWER_C 16
#endif
#ifndef ANSWER_D
#define ANSWER_D 4
#endif
#ifndef ANSWER_E
#define ANSWER_E 12
#endif
#ifndef ANSWER_F
#define ANSWER_F 12
#endif
#ifndef ANSWER_G
#define ANSWER_G 8
#endif
#ifndef ANSWER_H
#define ANSWER_H 5
#endif
#ifndef ANSWER_I
#define ANSWER_I 2
#endif
#ifndef ANSWER_J
#define ANSWER_J 4
#endif
#ifndef ANSWER_K
#define ANSWER_K 16
#endif

_Static_assert(sizeof(struct a) == ANSWER_A, "cevap (a) tutmadi");
_Static_assert(sizeof(struct b) == ANSWER_B, "cevap (b) tutmadi");
_Static_assert(sizeof(struct c) == ANSWER_C, "cevap (c) tutmadi");
_Static_assert(sizeof(struct d) == ANSWER_D, "cevap (d) tutmadi");
_Static_assert(sizeof(struct e) == ANSWER_E, "cevap (e) tutmadi");
_Static_assert(sizeof(struct f) == ANSWER_F, "cevap (f) tutmadi");
_Static_assert(sizeof(union g)  == ANSWER_G, "cevap (g) tutmadi");
_Static_assert(sizeof(struct h) == ANSWER_H, "cevap (h) tutmadi");
_Static_assert(sizeof(struct i) == ANSWER_I, "cevap (i) tutmadi");
_Static_assert(sizeof(struct j) == ANSWER_J, "cevap (j) tutmadi");
_Static_assert(sizeof(struct k) == ANSWER_K, "cevap (k) tutmadi");
