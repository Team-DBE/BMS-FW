#include "websocket_client.h"
#include "esp_websocket_client.h"
#include "esp_event.h"
#include "esp_log.h"
#include "cJSON.h"

#define SEVER_URL "??"

static const char *TAG = "websocket";

static void websocket_event_handler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
{
    esp_websocket_event_data_t *data = (esp_websocket_event_data_t *)event_data;

    switch(event_id)
    {
        case WEBSOCKET_EVENT_CONNECTED:
            ESP_LOGI(TAG, "websocket 연결 완료");
            break;

        case WEBSOCKET_EVENT_DISCONNECTED:
            ESP_LOGI(TAG, "websocket 연결 끊김");
            break;

        case WEBSOCKET_EVENT_DATA:
            ESP_LOGI(TAG, "서버에서 보낸 메시지 : [%.*s]", data->data_len, (char *)data->data_ptr);
            break;

        case WEBSOCKET_EVENT_ERROR:
            ESP_LOGI(TAG, "websocket 오류");
            break;

        default:
            break;
    }
}

void websocket_app_start(void)
{
    esp_websocket_client_config_t websocket_cfg = {
        .uri = SEVER_URL,
    };

    esp_websocket_client_handle_t client = esp_websocket_client_init(&websocket_cfg);
    esp_websocket_register_events(client, WEBSOCKET_EVENT_ANY, websocket_event_handler, (void *)client);
    
    esp_err_t ret = esp_websocket_client_start(client);
    if(ret == ESP_OK)
    {
        ESP_LOGI(TAG, "websocket client 시작");
    }
    else
    {
        ESP_LOGI(TAG, "websocket client 시작 오류");
    }
}