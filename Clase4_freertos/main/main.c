#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_err.h"

TaskHandle_t task1 = NULL;
TaskHandle_t task2 = NULL;
TaskHandle_t task3 = NULL;
TaskHandle_t task4 = NULL;

void blink_led1(void *pvParameters);
void blink_led2(void *pvParameters);
void blink_led3(void *pvParameters);    
void Send_Counter(void *pvParameters);

void app_main(void)
{   
    portBASE_TYPE status;

    printf("Creating task1\n");
    status = xTaskCreate(blink_led1, "blink1", 2048, NULL, 1, &task1);
    while(status != pdPASS)
    {
        printf("Error creating task1\n");
    }

    printf("Creating task2\n");
    status = xTaskCreate(blink_led2, "blink2", 2048, NULL, 1, &task2);
    while(status != pdPASS)
    {
        printf("Error creating task2\n");
    }

    printf("Creating task3\n");
    status = xTaskCreate(blink_led3, "blink3", 2048, NULL, 1, &task3);
    while(status != pdPASS)
    {
        printf("Error creating task3\n");
    }

    printf("Creating task4\n");
    status = xTaskCreate(Send_Counter, "Send_Counter", 2048 , NULL, 1, &task4);
    while(status != pdPASS)
    {
        printf("Error creating task4\n");
    }

    //while(1) vTaskDelay(portMAX_DELAY); Aquí la tarea principal se bloquea par siempre.
    //while(1) Aquí la tarea principal de elimina de la memoria
}

void blink_led1(void *pvParameters)
{   
    ESP_ERROR_CHECK(gpio_set_direction(GPIO_NUM_2, GPIO_MODE_OUTPUT));

    while(1)
    {
        gpio_set_level(GPIO_NUM_2, 1);
        vTaskDelay(pdMS_TO_TICKS(1000));
        gpio_set_level(GPIO_NUM_2, 0);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void blink_led2(void *pvParameters)
{   
    ESP_ERROR_CHECK(gpio_set_direction(GPIO_NUM_18, GPIO_MODE_OUTPUT));

    while(1)
    {
        gpio_set_level(GPIO_NUM_18, 1);
        vTaskDelay(pdMS_TO_TICKS(500));
        gpio_set_level(GPIO_NUM_18, 0); 
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void blink_led3(void *pvParameters)
{   
    ESP_ERROR_CHECK(gpio_set_direction(GPIO_NUM_19, GPIO_MODE_OUTPUT));

    while(1)
    {
        gpio_set_level(GPIO_NUM_19, 1);
        vTaskDelay(pdMS_TO_TICKS(250));
        gpio_set_level(GPIO_NUM_19, 0); 
        vTaskDelay(pdMS_TO_TICKS(250));
    }
}

void Send_Counter(void *pvParameters)
{
    uint8_t i = 0;

    while (true)
    {
        printf("Sending counter %u\n", i);
        i++;
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
    
}

