#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_err.h"

void app_main(void)
{

    printf("Clase GPIO Input\n");

    /*Configuración y lectura de un GPIO
    gpio_set_direction(GPIO_NUM_5, GPIO_MODE_INPUT);

    while (1)
    {
        int gpio_state = gpio_get_level(GPIO_NUM_5);

        if(gpio_state != 1)
        {
            printf("Button1 is pressed\n");
        } 

        vTaskDelay(100 / portTICK_PERIOD_MS);

    }
    */

    /*Configuración y lectura de varios GPIO*/
    int a, b;

    //GPIO set input
    gpio_set_direction(GPIO_NUM_4, GPIO_MODE_INPUT);

    //GPIO set input with pullup
    gpio_config_t io_conf = {   .pin_bit_mask = (1ULL<<GPIO_NUM_18) | (1ULL<<GPIO_NUM_19),
                                .mode = GPIO_MODE_INPUT,
                                .pull_up_en = GPIO_PULLUP_ENABLE,
                                .pull_down_en = GPIO_PULLDOWN_DISABLE,
                                .intr_type = GPIO_INTR_DISABLE};
    
    gpio_config(&io_conf);

    //GPIO set output
    gpio_set_direction(GPIO_NUM_2, GPIO_MODE_OUTPUT);

    while (true)
    {
        a = gpio_get_level(GPIO_NUM_18) & gpio_get_level(GPIO_NUM_19); //internall Pull up
        b = gpio_get_level(GPIO_NUM_4); //No pull up
        
        //State machine: if a = 0 -> state1, if b = 1 -> state2, else state3
        if(a == 0)
        {   
            printf("State1\n");
            gpio_set_level(GPIO_NUM_2, 1);
            vTaskDelay(500 / portTICK_PERIOD_MS);
            gpio_set_level(GPIO_NUM_2, 0);
            vTaskDelay(500 / portTICK_PERIOD_MS);
        }
        else if(b == 1)
        {   
            printf("State2\n");
            gpio_set_level(GPIO_NUM_2, 1);
            vTaskDelay(100 / portTICK_PERIOD_MS);
            gpio_set_level(GPIO_NUM_2, 0);
            vTaskDelay(100 / portTICK_PERIOD_MS);
        }
        else
        {   
            printf("State3\n");
            gpio_set_level(GPIO_NUM_2, 1);
            vTaskDelay(1000 / portTICK_PERIOD_MS);
            gpio_set_level(GPIO_NUM_2, 0);
            vTaskDelay(1000 / portTICK_PERIOD_MS);
        }

    }
}

