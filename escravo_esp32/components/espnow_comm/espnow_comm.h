#ifndef ESPNOW_COMM_H
#define ESPNOW_COMM_H

#include "esp_err.h"

typedef struct {
    float temperature;
    float humidity;
} sensor_msg_t;

void espnow_comm_init(void);
esp_err_t espnow_comm_send_sensor_data(float temp, float hum);

#endif
