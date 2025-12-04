#include "driver/gpio.h"

#define BUZZER_GPIO 2

void ring_buzzer(bool emergency)
{
    gpio_reset_pin(BUZZER_GPIO);
    gpio_set_direction(BUZZER_GPIO, GPIO_MODE_OUTPUT);

    if(emergency) gpio_set_level(BUZZER_GPIO, 1);
    else gpio_set_level(BUZZER_GPIO, 0);
}