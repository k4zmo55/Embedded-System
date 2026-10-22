/*
 * syscalls.c — C kütüphanesinin (newlib) işletim sisteminden beklediği fonksiyonlar (Bölüm 13).
 *
 * code/platform/: Bölüm 14'ten itibaren bütün kart projelerinin ortak dosyası.
 * Bölüm 13'teki code/13_linker_startup/common/ ile aynı.
 *
 * newlib, belleği ve dosyaları kendisi yönetmez; bunları "sistem çağrısı" adıyla bu küçük
 * fonksiyonlara bırakır. İşletim sistemi olmadığı için onları biz yazarız:
 *   _sbrk   malloc'a heap'ten bellek verir (linker.ld'deki _sheap.._eheap)
 *   _write  printf'in çıktısı buraya gelir; şimdilik atılır, Bölüm 22'de UART'a gidecek
 *   diğerleri: dosya sistemi yok; "desteklenmiyor" döndürür
 *
 * Derleme: --specs=nano.specs ile birlikte bağlanır (nosys.specs gerekmez).
 */
#include <errno.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/stat.h>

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

int _write(int fd, const char *buf, int len)
{
    (void)fd;
    (void)buf;
    return len;                             /* şimdilik çıktıyı at (Bölüm 22: UART) */
}

int _read(int fd, char *buf, int len)
{
    (void)fd;
    (void)buf;
    (void)len;
    return 0;                               /* girdi yok */
}

int _close(int fd)
{
    (void)fd;
    return -1;
}

int _fstat(int fd, struct stat *st)
{
    (void)fd;
    st->st_mode = S_IFCHR;                  /* "karakter aygıtı": printf satır satır tamponlar */
    return 0;
}

int _isatty(int fd)
{
    (void)fd;
    return 1;
}

int _lseek(int fd, int ptr, int dir)
{
    (void)fd;
    (void)ptr;
    (void)dir;
    return 0;
}

int _getpid(void)
{
    return 1;
}

int _kill(int pid, int sig)
{
    (void)pid;
    (void)sig;
    errno = EINVAL;
    return -1;
}

void _exit(int status)
{
    (void)status;
    for (;;) {
    }
}
