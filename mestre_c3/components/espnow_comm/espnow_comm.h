#ifndef ESPNOW_COMM_H
#define ESPNOW_COMM_H

#include <stdint.h>
#include "esp_err.h"

// ===== COMANDO (mestre → escravo) =====
typedef struct {
    uint8_t cmd;   // 0=OFF, 1=ON, 2=PING
} espnow_cmd_msg_t;

// ===== SENSOR (escravo → mestre) =====
typedef struct {
    float temperature;
    float humidity;
} espnow_sensor_msg_t;

void espnow_comm_init(void);
esp_err_t espnow_comm_send(const uint8_t *mac,
                           const uint8_t *data,
                           int len);

#endif
