#include "espnow_comm.h"
#include <string.h>
#include "esp_now.h"
#include "esp_wifi.h"
#include "esp_netif.h"
#include "esp_event.h"
#include "nvs_flash.h"
#include "esp_log.h"

static const char *TAG = "ESPNOW_MASTER";

// MAC DO ESCRAVO
static uint8_t slave_mac[6] = {0xC8, 0x2E, 0x18, 0x8D, 0xBD, 0x28};

//Callback de recebimento (resposta do escravo)
static void on_recv(const esp_now_recv_info_t *info,
                    const uint8_t *data, int len)
{
    if (len != sizeof(espnow_sensor_msg_t)) {
        ESP_LOGW(TAG,
                 "Payload inesperado: %d bytes (esperado %d)",
                 len,
                 sizeof(espnow_sensor_msg_t));
        return;
    }

    espnow_sensor_msg_t msg;
    memcpy(&msg, data, sizeof(msg));

    ESP_LOGI(TAG,
        "🌡 Temp: %.2f °C | 💧 Umid: %.2f %%",
        msg.temperature,
        msg.humidity
    );
}


// Callback de envio
static void on_send(const uint8_t *mac, esp_now_send_status_t status)
{
    ESP_LOGI(TAG, "Status do envio: %s",
             status == ESP_NOW_SEND_SUCCESS ? "OK" : "FAIL");
}

void espnow_comm_init(void)
{
    // ===== MESMA SEQUÊNCIA DO CÓDIGO ANTIGO =====
    ESP_ERROR_CHECK(nvs_flash_init());
    ESP_ERROR_CHECK(esp_netif_init());
    ESP_ERROR_CHECK(esp_event_loop_create_default());

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    ESP_ERROR_CHECK(esp_wifi_start());

    ESP_ERROR_CHECK(esp_now_init());
    ESP_ERROR_CHECK(esp_now_register_send_cb(on_send));
    ESP_ERROR_CHECK(esp_now_register_recv_cb(on_recv));

    // Cadastro do escravo
    esp_now_peer_info_t peer = {0};
    memcpy(peer.peer_addr, slave_mac, 6);
    peer.channel = 0;              
    peer.encrypt = false;

    ESP_ERROR_CHECK(esp_now_add_peer(&peer));

    ESP_LOGI(TAG, "ESPNOW mestre inicializado");
}

esp_err_t espnow_comm_send(const uint8_t *mac,
                           const uint8_t *data,
                           int len)
{
    return esp_now_send(mac, data, len);
}
