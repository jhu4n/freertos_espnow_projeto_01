#pragma once
#include "driver/i2c.h"

#define I2C_MASTER_NUM       I2C_NUM_0
#define I2C_MASTER_SDA_IO    13
#define I2C_MASTER_SCL_IO    14
#define I2C_MASTER_FREQ_HZ   100000

void i2c_master_init(void);
