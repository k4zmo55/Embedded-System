/*
 * errors.h — X-macro ile tek yerden tanımlanan hata kodları (Bölüm 10 mini proje).
 *
 * Yeni bir hata eklemek için ERROR_LIST'e bir satır eklemek yeter: enum, ad tablosu
 * ve açıklama tablosu aynı listeden üretilir, birbirinden kayamaz.
 */
#ifndef ERRORS_H
#define ERRORS_H

/*       ad              kod  açıklama */
#define ERROR_LIST(X)                                  \
    X(ERR_OK,             0,  "başarılı")              \
    X(ERR_TIMEOUT,        1,  "zaman aşımı")           \
    X(ERR_BUSY,           2,  "meşgul")                \
    X(ERR_PARAM,          3,  "geçersiz parametre")    \
    X(ERR_NO_MEMORY,      4,  "bellek yok")            \
    X(ERR_CRC,            5,  "CRC hatası")            \
    X(ERR_HW,             6,  "donanım hatası")

typedef enum {
#define X_ENUM(name, code, text) name = (code),
    ERROR_LIST(X_ENUM)
#undef X_ENUM
    ERR_COUNT
} err_t;

const char *err_name(err_t e);     /* "ERR_TIMEOUT" */
const char *err_text(err_t e);     /* "zaman aşımı" */

/* İfade bir hata döndürürse logla ve aynı hatayla çık. #expr: ifadenin metni */
#define TRY(expr)                                                         \
    do {                                                                  \
        err_t e_ = (expr);                                                \
        if (e_ != ERR_OK) {                                               \
            LOG_ERR("%s -> %s (%s)", #expr, err_text(e_), err_name(e_));  \
            return e_;                                                    \
        }                                                                 \
    } while (0)

#endif
