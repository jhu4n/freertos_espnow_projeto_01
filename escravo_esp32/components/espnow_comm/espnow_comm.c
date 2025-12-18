#include "espnow_comm.h"
#include <string.h>
#include "esp_now.h"
#include "esp_wifi.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include "esp_log.h"
#include "led_pwm.h"

#define ESPNOW_CHANNEL 1

static const char *TAG = "ESPNOW_SLAVE";

// 🔴 MAC DO MESTRE (AJUSTE!)
static uint8_t master_mac[6] = {0x64, 0xE8, 0x33, 0xBB, 0x30, 0x94};

static void recv_cb(const esp_now_recv_info_t *info,
                    const uint8_t *data, int len)
{
    if (len < 1) return;

    uint8_t cmd = data[0];
    ESP_LOGI(TAG, "Comando recebido: %d", cmd);

    if (cmd == 0 || cmd == 1) {
        led_pwm_set(cmd);
    }
}

void espnow_comm_init(void)
{
    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    // Modo STA
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));

    // START PRIMEIRO
    ESP_ERROR_CHECK(esp_wifi_start());

    // Desativa power save (obrigatório p/ ESPNOW estável)
    ESP_ERROR_CHECK(esp_wifi_set_ps(WIFI_PS_NONE));

    // AGORA SIM pode setar canal
    ESP_ERROR_CHECK(
        esp_wifi_set_channel(ESPNOW_CHANNEL, WIFI_SECOND_CHAN_NONE)
    );

    // ESPNOW
    ESP_ERROR_CHECK(esp_now_init());
    ESP_ERROR_CHECK(esp_now_register_recv_cb(recv_cb));

    // Cadastro do mestre
    esp_now_peer_info_t peer = {0};
    memcpy(peer.peer_addr, master_mac, 6);
    peer.channel = ESPNOW_CHANNEL;
    peer.ifidx   = ESP_IF_WIFI_STA;
    peer.encrypt = false;

    ESP_ERROR_CHECK(esp_now_add_peer(&peer));

    ESP_LOGI(TAG, "ESPNOW escravo inicializado");
}



esp_err_t espnow_comm_send_sensor_data(float temp, float hum)
{
    sensor_msg_t msg = {
        .temperature = temp,
        .humidity = hum
    };

    return esp_now_send(master_mac, (uint8_t *)&msg, sizeof(msg));
}
