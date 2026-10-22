/*
 * cmd.h — Fonksiyon işaretçisi tablosuyla komut yorumlayıcı (Bölüm 7 mini proje).
 */
#ifndef CMD_H
#define CMD_H

#define CMD_MAX_ARGS  4

/* Her komut: adı, kullanım metni ve onu işleyen fonksiyonun adresi */
typedef int (*cmd_handler_t)(int argc, char *argv[]);

struct command {
    const char    *name;
    const char    *usage;
    cmd_handler_t  handler;
};

enum cmd_status {
    CMD_OK        =  0,
    CMD_EMPTY     =  1,        /* boş satır: hata değil */
    CMD_UNKNOWN   = -1,
    CMD_BAD_ARGS  = -2,
    CMD_TOO_MANY  = -3,
};

/* line'ı yerinde böler (boşlukların yerine '\0' yazar) ve komutu çalıştırır */
int cmd_execute(char *line);

#endif
