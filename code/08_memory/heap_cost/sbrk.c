/*
 * sbrk.c — newlib'in malloc'unun bellek istemek için çağırdığı _sbrk (Bölüm 8.4).
 *
 * Masaüstünde bu işi işletim sistemi yapar. Bare-metal'de heap'in nerede başlayıp
 * nerede bittiğini linker script söyler (_sheap, _eheap); _sbrk o aralıktan parça verir.
 */
#include <stddef.h>
#include <stdint.h>
#include <errno.h>

extern uint8_t _sheap[], _eheap[];          /* linker.ld */

void *_sbrk(ptrdiff_t incr)
{
    static uint8_t *brk = _sheap;           /* heap'in şu anki sonu */
    uint8_t *prev = brk;

    if (incr > _eheap - brk) {              /* heap bitti */
        errno = ENOMEM;
        return (void *)-1;
    }
    brk += incr;
    return prev;
}
