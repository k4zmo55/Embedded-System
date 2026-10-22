/*
 * list.c — Lab 6.4: Tek yönlü bağlı liste. Ters çevirme (mülakat klasiği) ve
 * işaretçinin işaretçisiyle özel durumsuz silme.
 *
 * Gömülü sistemde düğümler genellikle malloc ile değil, statik bir diziden gelir
 * (Bölüm 9); burada da öyle.
 *
 * Derleme: make list    Çalıştırma: ./list
 */
#include <stdio.h>
#include <stddef.h>
#include <assert.h>

struct node {
    int          value;
    struct node *next;
};

static void print(const char *title, const struct node *head)
{
    printf("%-22s:", title);
    for (const struct node *n = head; n != NULL; n = n->next) {
        printf(" %d", n->value);
    }
    printf("\n");
}

/* Üç işaretçiyle yerinde ters çevirme: O(n) zaman, O(1) ek bellek */
static struct node *reverse(struct node *head)
{
    struct node *prev = NULL;
    while (head != NULL) {
        struct node *next = head->next;   /* 1) sonrakini kaybetme */
        head->next = prev;                /* 2) bağı ters çevir */
        prev = head;                      /* 3) ikisini de bir adım ilerlet */
        head = next;
    }
    return prev;                          /* yeni baş: eski son */
}

/* value'ya eşit bütün düğümleri listeden çıkarır.
 * pp, "değiştirilecek bağın adresi"dir: başta &head, sonra &n->next.
 * Böylece baş düğümü silmek özel bir durum olmaktan çıkar. */
static void remove_all(struct node **pp, int value)
{
    while (*pp != NULL) {
        if ((*pp)->value == value) {
            *pp = (*pp)->next;            /* bağı atla: düğüm listeden çıktı */
        } else {
            pp = &(*pp)->next;            /* sonraki bağa geç */
        }
    }
}

int main(void)
{
    static struct node pool[6];
    const int values[6] = { 3, 1, 4, 1, 5, 3 };
    struct node *head = NULL;

    for (int i = 5; i >= 0; i--) {        /* başa ekleyerek kur: 3 1 4 1 5 3 */
        pool[i].value = values[i];
        pool[i].next = head;
        head = &pool[i];
    }
    print("liste", head);

    head = reverse(head);
    print("reverse", head);

    remove_all(&head, 3);                 /* baştaki ve sondaki 3 */
    print("remove_all(3)", head);

    remove_all(&head, 1);
    print("remove_all(1)", head);

    assert(reverse(NULL) == NULL);        /* kenar durumlar */
    struct node one = { 7, NULL };
    assert(reverse(&one) == &one && one.next == NULL);
    printf("OK\n");
    return 0;
}
