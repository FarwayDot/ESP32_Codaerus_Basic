#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_err.h"

#define LED1 GPIO_NUM_13
#define LED2 GPIO_NUM_12
#define LED3 GPIO_NUM_14    
#define LED4 GPIO_NUM_27    

gpio_num_t led[] = {LED1, LED2, LED3, LED4};

void state_init(void);
void state_forward(void);
void state_backward(void);
void state_pause(void);

typedef void (*state_function)(void);
state_function state = state_init;

void app_main(void)
{
    while(1)
    {
        state();
    }
}

void state_init(void)
{   
    uint8_t mask = 0;    

    printf("State: Init\n");

    for(uint8_t i = 0; i < 4; i++)
    {
        mask = 1ULL << led[i];
    }

    gpio_config_t io_conf = {
            .pin_bit_mask = mask,
            .mode = GPIO_MODE_OUTPUT
        };

    ESP_ERROR_CHECK(gpio_config(&io_conf));
    
    state = state_forward;
    printf("State: Init Finished\n");
}   

void state_forward(void)
{
    printf("State: Forward\n");
    
    for(uint8_t i = 0; i < 4; i++)
    {   
        gpio_set_level(led[i], 1);
        vTaskDelay(1000 / portTICK_PERIOD_MS);
        gpio_set_level(led[i], 0);  
    }
    state = state_backward;
    printf("State: Forward Finished\n");
}

void state_backward(void)
{
    printf("State: Backward\n");
    
    for(uint8_t i = 3; i >= 0; i--)
    {   
        gpio_set_level(led[i], 1);
        vTaskDelay(1000 / portTICK_PERIOD_MS);
        gpio_set_level(led[i], 0);  
    }
    state = state_pause;
    printf("State: Backward Finished\n");
}

void state_pause(void)
{
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    vTaskDelay(1000 / portTICK_PERIOD_MS);
    state = state_forward;
}