#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_err.h"

TaskHandle_t task1;
TaskHandle_t task2;

volatile int g_in1 = 0;
volatile int g_in2 = 0;

void task_inputs(void *pvParameters);
void task_outputs(void *pvParameters);

void app_main(void)
{   
    xTaskCreate(task_inputs, "task_inputs", 2048, NULL, 1, &task1);
    xTaskCreate(task_outputs, "task_outputs", 2048, NULL, 1, &task2);

    //while(1);
}

void task_inputs(void *pvParameters)
{   
    gpio_config_t io_conf = {   .pin_bit_mask = (1ULL<<GPIO_NUM_22) | (1ULL<<GPIO_NUM_23),
                                .mode = GPIO_MODE_INPUT,
                                .pull_up_en = GPIO_PULLUP_ENABLE,
                                .pull_down_en = GPIO_PULLDOWN_DISABLE,
                                .intr_type = GPIO_INTR_DISABLE };

    ESP_ERROR_CHECK(gpio_config(&io_conf));

    while(1)
    {
        g_in1 = gpio_get_level(GPIO_NUM_22);
        g_in2 = gpio_get_level(GPIO_NUM_23);
        vTaskDelay(pdMS_TO_TICKS(100));   
    }


}

void task_outputs(void *pvParameters)
{
    ESP_ERROR_CHECK(gpio_set_direction(GPIO_NUM_19, GPIO_MODE_OUTPUT));
    ESP_ERROR_CHECK(gpio_set_direction(GPIO_NUM_18, GPIO_MODE_OUTPUT));

    while(1)
    {
        if(!g_in1)
        {
            printf("Botton 1 pressed\n");
            gpio_set_level(GPIO_NUM_18, 1);
        }
        else
        {
            gpio_set_level(GPIO_NUM_18, 0);
        }

        if(!g_in2)
        {
            printf("Botton 2 pressed\n");
            gpio_set_level(GPIO_NUM_19, 1);
        }
        else
        {   
            gpio_set_level(GPIO_NUM_19, 0);
        }

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}