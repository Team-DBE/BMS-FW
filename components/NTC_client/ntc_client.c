#include <stdio.h>
#include <math.h>
#include "display_client.h"
#include "buzzer_client.h"
#include "led_client.h"
#include "ntc_client.h"
#include "driver/adc.h"
#include "esp_adc_cal.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"

#define CHANNEL ADC1_CHANNEL_3
#define ATTEN ADC_ATTEN_DB_12
#define WIDTH ADC_WIDTH_BIT_12
#define DEFAULT_VREF 1100

#define R_FIXED 10000.0f
#define R0 10000.0f
#define T0 298.15f
#define BETA 3950.0f

#define SAMPLES 20

#define critical_point_high 60.0
#define critical_point_low -5.0

static const char *TAG = "ntc";

void measurement(void)
{
    bool situation = false;

    esp_adc_cal_characteristics_t chars;
    esp_adc_cal_characterize(ADC_UNIT_1, ATTEN, WIDTH, DEFAULT_VREF, &chars); // 기준전압(vref) 자동 보정

    adc1_config_width(WIDTH);
    adc1_config_channel_atten(CHANNEL, ATTEN); // 감쇠 설정

    display_init();

    while(1) {
        uint32_t sum = 0;
        for(int i = 0; i < SAMPLES; i++) {
            sum += adc1_get_raw(CHANNEL);
            vTaskDelay(pdMS_TO_TICKS(10));
        }

        uint32_t raw = sum / SAMPLES; // row 값
        uint32_t mv = esp_adc_cal_raw_to_voltage(raw, &chars); // row값을 mv로 변환
        float vout = mv / 1000.0f; // v 단위
        float vcc = 3.3f; // 공급 전압

        float r_ntc = R_FIXED * (vout / (vcc - vout)); // 저항 계산

        float invt = (1.0f / T0) + (1.0f / BETA) * logf(r_ntc / R0); // BETA 공식
        float K = 1.0f / invt; // 켈빈 온도 계산
        float C = K - 273.15f; // 섭씨 온도 계산

        ESP_LOGI(TAG, "온도 : %0.1fC", C);

        display_print((int)C);

        if(C >= critical_point_high || C <= critical_point_low) situation = true;

        blink_led(situation);
        ring_buzzer(situation);

        vTaskDelay(pdMS_TO_TICKS(1000));

        situation = false;
        blink_led(situation);
        ring_buzzer(situation);
    }
}
