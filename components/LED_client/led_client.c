#include "led_client.h"
#include "driver/gpio.h"

#define LED_GPIO 5

void blink_led(bool emergency)
{
    gpio_reset_pin(LED_GPIO);
    gpio_set_direction(LED_GPIO, GPIO_MODE_OUTPUT);

    if(emergency) gpio_set_level(LED_GPIO, 1);
    else gpio_set_level(LED_GPIO, 0);
}