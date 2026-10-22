/*
 * main_host.c — Hata kodu ve log sisteminin bilgisayarda denenmesi (Bölüm 10 mini proje).
 *
 * Derleme: make    Çalıştırma: ./errlog
 */
#include <stdio.h>
#include "errors.h"
#include "log.h"
#include "sensor.h"

int main(void)
{
    printf("-- hata tablosu (ERROR_LIST'ten) --\n");
    for (int e = 0; e < ERR_COUNT; e++) {
        printf("  %d %-14s %s\n", e, err_name((err_t)e), err_text((err_t)e));
    }

    printf("-- normal açılış --\n");
    sensor_init();

    printf("-- okuma zaman aşımı --\n");
    sensor_sim_fail(2, ERR_TIMEOUT);
    sensor_init();

    printf("-- yazma CRC hatası --\n");
    sensor_sim_fail(1, ERR_CRC);
    sensor_init();
    return 0;
}
