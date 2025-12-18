#ifndef AHT10_H
#define AHT10_H

#include "esp_err.h"

#define AHT10_I2C_ADDR     0x38
#define AHT10_CMD_INIT     0xE1
#define AHT10_CMD_MEASURE  0xAC

esp_err_t aht10_init(void);
esp_err_t aht10_read(float *temperature, float *humidity);

#endif
