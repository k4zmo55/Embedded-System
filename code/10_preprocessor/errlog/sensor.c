/*
 * sensor.c — Hata kodlarını ve logları kullanan örnek bir "sürücü" (Bölüm 10 mini proje).
 *
 * Donanım yok; sensor_sim_fail() ile bir sonraki adımda hangi hatanın olacağı seçilir.
 */
#include <stddef.h>
#include <stdint.h>
#include "errors.h"
#include "log.h"
#include "sensor.h"

static err_t s_next_fail = ERR_OK;
static uint8_t s_fail_step;

void sensor_sim_fail(uint8_t step, err_t e)
{
    s_fail_step = step;
    s_next_fail = e;
}

static err_t bus_write(uint8_t reg, uint8_t val)
{
    LOG_DBG("bus_write reg=0x%02X val=0x%02X", reg, val);
    return (s_fail_step == 1) ? s_next_fail : ERR_OK;
}

static err_t bus_read(uint8_t reg, uint8_t *val)
{
    if (val == NULL) {
        return ERR_PARAM;
    }
    *val = (reg == 0x0F) ? 0x3F : 0x12;           /* 0x0F: WHO_AM_I */
    LOG_DBG("bus_read  reg=0x%02X -> 0x%02X", reg, *val);
    return (s_fail_step == 2) ? s_next_fail : ERR_OK;
}

err_t sensor_init(void)
{
    uint8_t id;
    TRY(bus_read(0x0F, &id));
    if (id != 0x3F) {
        LOG_WRN("beklenmeyen kimlik 0x%02X", id);
        return ERR_HW;
    }
    TRY(bus_write(0x20, 0x67));                   /* 100 Hz, üç eksen */
    LOG_INF("sensör hazır (kimlik 0x%02X)", id);
    return ERR_OK;
}
