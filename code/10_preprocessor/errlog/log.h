/*
 * log.h — Derleme anında filtrelenen log makroları (Bölüm 10 mini proje).
 *
 *   LOG_LEVEL: 0 kapalı, 1 hata, 2 uyarı, 3 bilgi, 4 debug (varsayılan 3)
 *   -DLOG_LEVEL=1 ile derlenen bir dosyada LOG_INF/LOG_DBG satırları ve metinleri
 *   ikili dosyaya hiç girmez: koşul derleme anında yanlış olduğu için kod silinir.
 */
#ifndef LOG_H
#define LOG_H

#define LOG_LEVEL_OFF  0
#define LOG_LEVEL_ERR  1
#define LOG_LEVEL_WRN  2
#define LOG_LEVEL_INF  3
#define LOG_LEVEL_DBG  4

#ifndef LOG_LEVEL
#define LOG_LEVEL LOG_LEVEL_INF
#endif

/* Sadece dosya adı (yol olmadan): GCC 12+ __FILE_NAME__ verir; yoksa __FILE__ */
#ifdef __FILE_NAME__
#define LOG_FILE __FILE_NAME__
#else
#define LOG_FILE __FILE__
#endif

/* printf biçim denetimi: yanlış %d/%s kullanımı derleme uyarısı versin */
void log_write(int level, const char *file, int line, const char *fmt, ...)
    __attribute__((format(printf, 4, 5)));

#define LOG_AT(level, ...)                                            \
    do {                                                              \
        if ((level) <= LOG_LEVEL) {                                   \
            log_write((level), LOG_FILE, __LINE__, __VA_ARGS__);      \
        }                                                             \
    } while (0)

#define LOG_ERR(...)  LOG_AT(LOG_LEVEL_ERR, __VA_ARGS__)
#define LOG_WRN(...)  LOG_AT(LOG_LEVEL_WRN, __VA_ARGS__)
#define LOG_INF(...)  LOG_AT(LOG_LEVEL_INF, __VA_ARGS__)
#define LOG_DBG(...)  LOG_AT(LOG_LEVEL_DBG, __VA_ARGS__)

#endif
