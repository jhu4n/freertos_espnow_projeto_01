#include "app_logic.h"
#include "espnow_comm.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

static const char *TAG = "APP_LOGIC";

// MAC do escravo
static uint8_t SLAVE_MAC[6] = {0xC8, 0x2E, 0x18, 0x8D, 0xBD, 0x28};

//****** TASK PARA ENVIAR O REQUERIMENTO PARA O ESCRAVO ******
static void task_auto_send(void *param)
{
    uint8_t state = 0;
    espnow_cmd_msg_t msg;

    while (1) {
        msg.cmd = state;

        ESP_LOGI(TAG, "Enviando comando %d", state);
        espnow_comm_send(SLAVE_MAC,
                         (uint8_t *)&msg,
                         sizeof(msg));

        state = (state + 1) % 3;
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}


void app_logic_start(void)
{
    xTaskCreate(task_auto_send, "task_auto_send", 2048, NULL, 5, NULL);
}
