/*
 * main_host.c — Komut yorumlayıcıyı bilgisayarda çalıştırır: satırları stdin'den okur.
 *
 * Derleme: make shell    Çalıştırma: ./shell   veya   ./shell < demo.txt
 */
#include <stdio.h>
#include "cmd.h"

int main(void)
{
    char line[64];

    for (;;) {
        fputs("> ", stdout);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            break;                              /* dosya sonu */
        }
        fputs(line, stdout);                    /* girdi dosyadan gelince ekranda görünsün */
        cmd_execute(line);
    }
    fputs("\n", stdout);
    return 0;
}
