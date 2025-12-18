#include "aht10.h"
#include "driver/i2c.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "i2c_config.h"

static const char *TAG = "AHT10";

esp_err_t aht10_init(void)
{
    uint8_t cmd[] = {AHT10_CMD_INIT, 0x08, 0x00};

    esp_err_t ret = i2c_master_write_to_device(
        I2C_MASTER_NUM,
        AHT10_I2C_ADDR,
        cmd,
        sizeof(cmd),
        pdMS_TO_TICKS(100)
    );

    if (ret == ESP_OK) {
        ESP_LOGI(TAG, "AHT10 inicializado");
        vTaskDelay(pdMS_TO_TICKS(40));
    } else {
        ESP_LOGE(TAG, "Falha ao inicializar AHT10");
    }

    return ret;
}

esp_err_t aht10_read(float *temperature, float *humidity)
{
    uint8_t cmd[] = {AHT10_CMD_MEASURE, 0x33, 0x00};
    uint8_t data[6];

    esp_err_t ret = i2c_master_write_to_device(
        I2C_MASTER_NUM,
        AHT10_I2C_ADDR,
        cmd,
        sizeof(cmd),
        pdMS_TO_TICKS(100)
    );

    if (ret != ESP_OK) return ret;

    vTaskDelay(pdMS_TO_TICKS(80));

    ret = i2c_master_read_from_device(
        I2C_MASTER_NUM,
        AHT10_I2C_ADDR,
        data,
        sizeof(data),
        pdMS_TO_TICKS(100)
    );

    if (ret != ESP_OK) return ret;

    uint32_t raw_hum = (data[1] << 12) | (data[2] << 4) | (data[3] >> 4);
    uint32_t raw_temp = ((data[3] & 0x0F) << 16) | (data[4] << 8) | data[5];

    *humidity = ((float)raw_hum / 1048576.0f) * 100.0f;
    *temperature = ((float)raw_temp / 1048576.0f) * 200.0f - 50.0f;

    return ESP_OK;
}
