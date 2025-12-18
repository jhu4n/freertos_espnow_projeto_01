#include "app_logic.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#include "i2c_config.h"
#include "aht10.h"
#include "espnow_comm.h"
#include "led_pwm.h"

static const char *TAG = "APP_LOGIC";

static void aht10_task(void *arg)
{
    float temp, hum;

    while (1) {
        if (aht10_read(&temp, &hum) == ESP_OK) {
            ESP_LOGI(TAG, "Temp: %.2f °C | Umid: %.2f %%", temp, hum);

            espnow_comm_send_sensor_data(temp, hum);
        }

        vTaskDelay(pdMS_TO_TICKS(2000)); // leitura periódica
    }
}

void app_logic_start(void)
{
    ESP_LOGI(TAG, "Inicializando sistema");

    i2c_master_init();
    espnow_comm_init();
    led_pwm_init();

    ESP_ERROR_CHECK(aht10_init());

    xTaskCreate(
        aht10_task,
        "aht10_task",
        4096,
        NULL,
        5,
        NULL
    );
}