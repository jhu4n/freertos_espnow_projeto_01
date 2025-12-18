#include "esp_log.h"
#include "espnow_comm.h"
#include "app_logic.h"

static const char *TAG = "MAIN";

void app_main(void) {
    
    espnow_comm_init();
    
    app_logic_start();

    ESP_LOGI(TAG, "Mestre iniciado com sucesso!");
}