/*
 * square.c — Lab 5.3 (Nigel Jones'un klasik sorusu): bu fonksiyonun hatası ne?
 *
 *   int square(volatile int *ptr) { return *ptr * *ptr; }
 *
 * *ptr volatile olduğu için derleyici iki ayrı okuma yapmak ZORUNDADIR. Arada
 * değer değişirse (ISR, donanım) sonuç bir sayının karesi olmayabilir.
 * square_fixed değeri bir kez okuyup yerel kopyayla çalışır.
 *
 * Derleme ve karşılaştırma: make square.lst
 */
int square(volatile int *ptr)
{
    return *ptr * *ptr;
}

int square_fixed(volatile int *ptr)
{
    int value = *ptr;               /* tek okuma */
    return value * value;
}
