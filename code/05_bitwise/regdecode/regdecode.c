/*
 * regdecode.c — Bölüm 4 mini projesi: bir register değerini RM0090'daki alanlarına
 * ayırıp her alanın anlamını yazan komut satırı aracı.
 *
 *   ./regdecode GPIOx_MODER 0xA8000000
 *   ./regdecode RCC_PLLCFGR 0x24003010
 *   ./regdecode USART_SR    0x000000C0
 *   ./regdecode             (desteklenen register'ları listeler)
 *
 * Register tanımları tablo halinde: yeni bir register eklemek için sadece
 * aşağıdaki dizilere bir satır eklemek yeter (koda dokunmadan).
 *
 * Derleme: make    Çalıştırma: ./regdecode RCC_PLLCFGR 0x24003010
 */
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

struct field {
    const char *name;
    unsigned hi, lo;                 /* bit aralığı [hi:lo] */
    const char *const *values;       /* değer adları; NULL ise sayı olarak yaz */
    unsigned nvalues;
};

struct reg {
    const char *name;
    const char *source;              /* belgedeki yeri */
    const struct field *fields;
    unsigned nfields;
    unsigned repeat;                 /* >1 ise ilk alan pin başına tekrarlanır (MODER gibi) */
};

/* ---- GPIOx_MODER: 16 x 2 bit ---------------------------------------------- */
static const char *const moder_values[] = { "giris", "cikis", "alternate function", "analog" };
static const struct field moder_fields[] = {
    { "MODER", 1, 0, moder_values, 4 },
};

/* ---- RCC_PLLCFGR ---------------------------------------------------------- */
static const char *const pllsrc_values[] = { "HSI", "HSE" };
static const char *const pllp_values[] = { "/2", "/4", "/6", "/8" };
static const struct field pllcfgr_fields[] = {
    { "PLLQ",   27, 24, NULL, 0 },
    { "PLLSRC", 22, 22, pllsrc_values, 2 },
    { "PLLP",   17, 16, pllp_values, 4 },
    { "PLLN",   14,  6, NULL, 0 },
    { "PLLM",    5,  0, NULL, 0 },
};

/* ---- USART_SR -------------------------------------------------------------- */
static const struct field usart_sr_fields[] = {
    { "CTS",  9, 9, NULL, 0 }, { "LBD",  8, 8, NULL, 0 }, { "TXE",  7, 7, NULL, 0 },
    { "TC",   6, 6, NULL, 0 }, { "RXNE", 5, 5, NULL, 0 }, { "IDLE", 4, 4, NULL, 0 },
    { "ORE",  3, 3, NULL, 0 }, { "NF",   2, 2, NULL, 0 }, { "FE",   1, 1, NULL, 0 },
    { "PE",   0, 0, NULL, 0 },
};

#define COUNT(a) (sizeof(a) / sizeof((a)[0]))

static const struct reg regs[] = {
    { "GPIOx_MODER", "RM0090 8.4.1",  moder_fields,    COUNT(moder_fields),    16 },
    { "RCC_PLLCFGR", "RM0090 7.3.2",  pllcfgr_fields,  COUNT(pllcfgr_fields),  1 },
    { "USART_SR",    "RM0090 30.6.1", usart_sr_fields, COUNT(usart_sr_fields), 1 },
};

static uint32_t extract(uint32_t value, unsigned hi, unsigned lo)
{
    unsigned width = hi - lo + 1u;
    uint32_t mask = (width == 32u) ? 0xFFFFFFFFu : ((1u << width) - 1u);
    return (value >> lo) & mask;
}

static void print_field(const char *name, unsigned hi, unsigned lo, uint32_t v,
                        const struct field *f)
{
    char bits[12];
    if (hi == lo) {
        snprintf(bits, sizeof bits, "[%u]", lo);
    } else {
        snprintf(bits, sizeof bits, "[%u:%u]", hi, lo);
    }
    printf("  %-8s %-8s = %-5lu", name, bits, (unsigned long)v);
    if (f->values != NULL && v < f->nvalues) {
        printf("  %s", f->values[v]);
    }
    putchar('\n');
}

static void decode(const struct reg *r, uint32_t value)
{
    printf("%s = 0x%08lX   (%s)\n", r->name, (unsigned long)value, r->source);
    if (r->repeat > 1u) {
        /* pin başına tekrarlanan alan: genişlik w, pin y için bitler [y*w+w-1 : y*w] */
        const struct field *f = &r->fields[0];
        unsigned w = f->hi - f->lo + 1u;
        for (int y = (int)r->repeat - 1; y >= 0; y--) {
            char name[16];
            snprintf(name, sizeof name, "%s%d", f->name, y);
            unsigned lo = (unsigned)y * w;
            print_field(name, lo + w - 1u, lo, extract(value, lo + w - 1u, lo), f);
        }
        return;
    }
    for (unsigned i = 0; i < r->nfields; i++) {
        const struct field *f = &r->fields[i];
        print_field(f->name, f->hi, f->lo, extract(value, f->hi, f->lo), f);
    }
}

int main(int argc, char **argv)
{
    if (argc != 3) {
        printf("Kullanim: %s REGISTER DEGER\nRegister'lar:", argv[0]);
        for (unsigned i = 0; i < COUNT(regs); i++) {
            printf(" %s", regs[i].name);
        }
        putchar('\n');
        return 1;
    }
    uint32_t value = (uint32_t)strtoul(argv[2], NULL, 0);   /* 0x.. veya onluk */
    for (unsigned i = 0; i < COUNT(regs); i++) {
        if (strcmp(argv[1], regs[i].name) == 0) {
            decode(&regs[i], value);
            return 0;
        }
    }
    printf("Bilinmeyen register: %s\n", argv[1]);
    return 1;
}
