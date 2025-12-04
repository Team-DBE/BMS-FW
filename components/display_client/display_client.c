#include "driver/gpio.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#define DATA_PIN 4
#define CLOCK_PIN 18
#define LATCH_PIN 6

#define pin1 7
#define pin2 19
#define pin3 20

#define SEG_C 0b00111001 // 세그먼트 기준 C

const gpio_num_t pin[3] = {pin1, pin2, pin3};

const uint8_t number_table[10] = {
    0b00111111, // 0
    0b00000110, // 1
    0b01011011, // 2
    0b01001111, // 3
    0b01100110, // 4
    0b01101101, // 5
    0b01111101, // 6
    0b00000111, // 7
    0b01111111, // 8
    0b01101111  // 9
};

void shift_out(uint8_t val)
{
    for(int i = 7; i >= 0; i--) {
        gpio_set_level(CLOCK_PIN, 0);
        gpio_set_level(DATA_PIN, (val >> i) & 0x01);
        gpio_set_level(CLOCK_PIN, 1);
    }
}

void display_init(void)
{
    gpio_set_direction(DATA_PIN, GPIO_MODE_OUTPUT);
    gpio_set_direction(CLOCK_PIN, GPIO_MODE_OUTPUT);
    gpio_set_direction(LATCH_PIN, GPIO_MODE_OUTPUT);

    for(int i = 0; i < 3; i++){
        gpio_set_direction(pin[i], GPIO_MODE_OUTPUT);
        gpio_set_level(pin[i], 1);
    }
}

void display_print(int num)
{
    int tens = (num / 10) % 10;
    int units = num % 10;

    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++) gpio_set_level(pin[j], 1);
        
        shift_out(number_table[tens]);
        shift_out(number_table[units]);
        shift_out(SEG_C);

        gpio_set_level(LATCH_PIN, 0);
        gpio_set_level(LATCH_PIN, 1);

        gpio_set_level(pin[i], 0);

        vTaskDelay(pdMS_TO_TICKS(5));
    }
}