/*
 * decay.c — Fonksiyon parametresindeki dizi aslında bir işaretçidir (Bölüm 6.2).
 *
 * Derleme: make decay   (GCC -Wall ile uyarı verir)    Çalıştırma: ./decay
 */
#include <stdio.h>
#include <stddef.h>

static void print_size(int arr[10])          /* derleyici bunu int *arr diye okur */
{
    printf("fonksiyon içinde sizeof(arr) = %zu\n", sizeof(arr));
}

/* Doğrusu: eleman sayısını ayrıca ver */
static int sum(const int *arr, size_t n)
{
    int total = 0;
    for (size_t i = 0; i < n; i++) {
        total += arr[i];
    }
    return total;
}

int main(void)
{
    int buf[10] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

    printf("main içinde sizeof(buf)     = %zu\n", sizeof(buf));
    print_size(buf);
    printf("sum(buf, 10) = %d\n", sum(buf, sizeof(buf) / sizeof(buf[0])));
    return 0;
}
