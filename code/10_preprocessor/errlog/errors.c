/*
 * errors.c — Hata kodu tabloları, ERROR_LIST'ten üretilir (Bölüm 10 mini proje).
 */
#include "errors.h"

static const char *const s_names[ERR_COUNT] = {
#define X_NAME(name, code, text) [name] = #name,
    ERROR_LIST(X_NAME)
#undef X_NAME
};

static const char *const s_texts[ERR_COUNT] = {
#define X_TEXT(name, code, text) [name] = text,
    ERROR_LIST(X_TEXT)
#undef X_TEXT
};

/* Kodlar 0'dan başlayıp boşluksuz artmalı: tablo indeksi = kod */
#define X_CHECK(name, code, text) _Static_assert((code) < ERR_COUNT, #name " kodu tablonun dışında");
ERROR_LIST(X_CHECK)
#undef X_CHECK

const char *err_name(err_t e)
{
    return ((unsigned)e < ERR_COUNT) ? s_names[e] : "ERR_?";
}

const char *err_text(err_t e)
{
    return ((unsigned)e < ERR_COUNT) ? s_texts[e] : "bilinmeyen hata";
}
