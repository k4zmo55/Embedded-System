/*
 * sensor.h — Bölüm 10 mini projesinin örnek sürücüsü.
 */
#ifndef SENSOR_H
#define SENSOR_H

#include <stdint.h>
#include "errors.h"

err_t sensor_init(void);
void  sensor_sim_fail(uint8_t step, err_t e);   /* test için: step 1 yazma, 2 okuma */

#endif
