/*
 * container_of.c — Lab 7.4: Bir üyenin adresinden onu içeren yapıyı bulmak.
 *
 * Linux çekirdeğinin ve birçok RTOS'un "gömülü liste düğümü" tekniği: liste kodu sadece
 * struct list_node'u bilir; düğüm hangi yapının içindeyse container_of onu geri verir.
 *
 * Derleme: make container_of    Çalıştırma: ./container_of
 */
#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <assert.h>

#define container_of(ptr, type, member) \
    ((type *)((char *)(ptr) - offsetof(type, member)))

struct list_node {
    struct list_node *next;
};

struct timer {
    uint32_t         period_ms;
    const char      *name;
    struct list_node node;           /* listeye bu alanla bağlanır */
};

int main(void)
{
    struct timer t1 = { 100, "led", { NULL } };
    struct timer t2 = { 250, "adc", { NULL } };
    struct timer t3 = { 1000, "log", { NULL } };
    t1.node.next = &t2.node;
    t2.node.next = &t3.node;

    printf("offsetof(struct timer, node) = %zu\n", offsetof(struct timer, node));
    for (struct list_node *n = &t1.node; n != NULL; n = n->next) {
        struct timer *t = container_of(n, struct timer, node);
        printf("  %-4s %4u ms\n", t->name, (unsigned)t->period_ms);
    }
    assert(container_of(&t2.node, struct timer, node) == &t2);
    printf("OK\n");
    return 0;
}
