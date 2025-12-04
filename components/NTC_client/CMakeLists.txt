idf_component_register(
    SRCS "ntc_client.c"
    INCLUDE_DIRS "."
    REQUIRES driver LED_client esp_adc_cal BUZZER_client display_client
)