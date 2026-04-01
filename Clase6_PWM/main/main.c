/*ESP32 PWM*/

#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "driver/ledc.h"


void app_main(void)
{   
    //Inicializamos el timer
    ledc_timer_config_t ledc_timer_t = {    .speed_mode = LEDC_LOW_SPEED_MODE,
                                            .duty_resolution = LEDC_TIMER_10_BIT, // 0 - 1024
                                            .timer_num = LEDC_TIMER_0,
                                            .freq_hz = 500,
                                            .clk_cfg = LEDC_AUTO_CLK
                                        };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer_t));

    //Configuramos en salida PWM
    ledc_channel_config_t ledc_channel_t = {    .gpio_num = GPIO_NUM_19, //Puede ser cualquier pin permitido
                                                .speed_mode = LEDC_LOW_SPEED_MODE,
                                                .channel = LEDC_CHANNEL_0,
                                                .intr_type = LEDC_INTR_DISABLE,
                                                .timer_sel = LEDC_TIMER_0,
                                                .duty = 0,
                                                .hpoint = 0
                                            };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel_t));
    
    //Led Config
    //gpio_set_direction(GPIO_NUM_19, GPIO_MODE_OUTPUT);
    //gpio_set_level(GPIO_NUM_19, 1);

    while (true)
    {
        for(uint16_t i = 0; i < 1024; i++)
        {
            ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0,i);
            ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
            vTaskDelay(pdMS_TO_TICKS(50));
        }

        for(uint16_t i = 1023; i > 0; i--)
        {
            ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0,i);
            ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
            vTaskDelay(pdMS_TO_TICKS(50));
        }
        
    }
    
}
