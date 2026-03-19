#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define BUTTON_GPIO 4

void app_main(void)
{
    gpio_reset_pin(BUTTON_GPIO);
    gpio_set_direction(BUTTON_GPIO, GPIO_MODE_INPUT);
    gpio_pullup_en(BUTTON_GPIO);

    int tempo = 0;

    while (1) {

        if (gpio_get_level(BUTTON_GPIO) == 0) { // botão pressionado
            tempo++;

            if (tempo == 1) {
                printf("Botão pressionado\n");
            }

            if (tempo >= 30) { // ~3 segundos
                printf("BOTÃO SEGURADO (EMERGENCIA)\n");
            }

        } else {
            if (tempo > 0) {
                printf("Botão solto\n");
            }
            tempo = 0;
        }

        vTaskDelay(pdMS_TO_TICKS(100));
    }
}