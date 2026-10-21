/*
 * cmd.c — Komut yorumlayıcı: satırı kelimelere böl, adı tabloda ara, işleyiciyi
 * fonksiyon işaretçisiyle çağır (Bölüm 6 mini proje).
 *
 * C kütüphanesine bağımlı değildir (strcmp, strtok, atoi yok): aynı dosya hem
 * bilgisayarda hem kartta (-nostdlib) derlenir. Donanım erişimi port.h'den.
 *
 * Komutlar:
 *   help                       komut listesi
 *   led <renk> on|off|toggle   bir LED'i aç/kapat/değiştir
 *   blink <renk> <n>           LED'i n kez yakıp söndür (1..20)
 *   status                     LED'lerin durumu
 */
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>
#include "cmd.h"
#include "port.h"

/* ---------- Küçük yardımcılar (kütüphane yerine) ---------- */

static bool str_eq(const char *a, const char *b)
{
    while (*a != '\0' && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;                   /* ikisi de '\0' ise eşit */
}

/* "123" -> 123. Sadece rakam kabul eder; boş metin veya taşma hatadır. */
static bool parse_u32(const char *s, uint32_t *out)
{
    uint32_t v = 0;
    if (*s == '\0') {
        return false;
    }
    for (; *s != '\0'; s++) {
        if (*s < '0' || *s > '9') {
            return false;
        }
        uint32_t digit = (uint32_t)(*s - '0');
        if (v > (UINT32_MAX - digit) / 10u) {
            return false;              /* taşma */
        }
        v = v * 10u + digit;
    }
    *out = v;
    return true;
}

/* Satırı yerinde böler: her kelimenin başını argv'ye koyar, sonuna '\0' yazar.
 * strtok'tan farkı: gizli static durumu yok (reentrant). Dönüş: kelime sayısı,
 * sığmazsa -1. */
static int split_args(char *line, char *argv[], int max)
{
    int argc = 0;
    char *p = line;
    for (;;) {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            *p++ = '\0';               /* ayırıcıları sonlandırıcıya çevir */
        }
        if (*p == '\0') {
            return argc;
        }
        if (argc == max) {
            return -1;
        }
        argv[argc++] = p;              /* kelimenin başı */
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
            p++;
        }
    }
}

static const char *const led_names[LED_COUNT] = {
    [LED_GREEN] = "green", [LED_ORANGE] = "orange", [LED_RED] = "red", [LED_BLUE] = "blue",
};

static bool parse_led(const char *s, enum led *out)
{
    for (int i = 0; i < LED_COUNT; i++) {
        if (str_eq(s, led_names[i])) {
            *out = (enum led)i;
            return true;
        }
    }
    return false;
}

/* ---------- Komut işleyicileri: hepsi aynı imzada ---------- */

static int cmd_help(int argc, char *argv[]);

static int cmd_led(int argc, char *argv[])
{
    enum led led;
    if (argc != 3 || !parse_led(argv[1], &led)) {
        return CMD_BAD_ARGS;
    }
    if (str_eq(argv[2], "on")) {
        port_led_set(led, true);
    } else if (str_eq(argv[2], "off")) {
        port_led_set(led, false);
    } else if (str_eq(argv[2], "toggle")) {
        port_led_set(led, !port_led_get(led));
    } else {
        return CMD_BAD_ARGS;
    }
    return CMD_OK;
}

static int cmd_blink(int argc, char *argv[])
{
    enum led led;
    uint32_t n;
    if (argc != 3 || !parse_led(argv[1], &led) || !parse_u32(argv[2], &n) || n < 1 || n > 20) {
        return CMD_BAD_ARGS;
    }
    while (n--) {
        port_led_set(led, true);
        port_delay_ms(250);
        port_led_set(led, false);
        port_delay_ms(250);
    }
    return CMD_OK;
}

static int cmd_status(int argc, char *argv[])
{
    (void)argv;
    if (argc != 1) {
        return CMD_BAD_ARGS;
    }
    for (int i = 0; i < LED_COUNT; i++) {
        port_puts(led_names[i]);
        port_puts(port_led_get((enum led)i) ? "=on " : "=off ");
    }
    port_puts("\n");
    return CMD_OK;
}

/* ---------- Komut tablosu: yeni komut = yeni satır ---------- */

static const struct command commands[] = {
    { "help",   "help",                      cmd_help   },
    { "led",    "led <renk> on|off|toggle",  cmd_led    },
    { "blink",  "blink <renk> <1..20>",      cmd_blink  },
    { "status", "status",                    cmd_status },
};

#define NUM_COMMANDS (sizeof(commands) / sizeof(commands[0]))

static int cmd_help(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    for (size_t i = 0; i < NUM_COMMANDS; i++) {
        port_puts("  ");
        port_puts(commands[i].usage);
        port_puts("\n");
    }
    port_puts("  renkler: green orange red blue\n");
    return CMD_OK;
}

static const struct command *find_command(const char *name)
{
    for (size_t i = 0; i < NUM_COMMANDS; i++) {
        if (str_eq(name, commands[i].name)) {
            return &commands[i];
        }
    }
    return NULL;
}

int cmd_execute(char *line)
{
    char *argv[CMD_MAX_ARGS];
    int argc = split_args(line, argv, CMD_MAX_ARGS);

    if (argc < 0) {
        port_puts("hata: çok fazla argüman\n");
        return CMD_TOO_MANY;
    }
    if (argc == 0) {
        return CMD_EMPTY;
    }

    const struct command *cmd = find_command(argv[0]);
    if (cmd == NULL) {
        port_puts("hata: bilinmeyen komut '");
        port_puts(argv[0]);
        port_puts("' (help yaz)\n");
        return CMD_UNKNOWN;
    }

    int rc = cmd->handler(argc, argv);         /* fonksiyon işaretçisi üzerinden çağrı */
    if (rc == CMD_BAD_ARGS) {
        port_puts("kullanım: ");
        port_puts(cmd->usage);
        port_puts("\n");
    }
    return rc;
}
