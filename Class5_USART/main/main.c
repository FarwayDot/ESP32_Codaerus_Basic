/*Clase de UART*/

#include <stdio.h>
#include <stdint.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "driver/uart.h"
#include "esp_err.h"
#include "string.h"

char cx;

void app_main(void)
{

    //Ejemplo utilizando UART0


    // gpio_set_direction(GPIO_NUM_18, GPIO_MODE_OUTPUT);

    // while (true)
    // {
    //     if(scanf("%c", &cx)>0)
    //     {
    //         if (cx == 'A')
    //         {
    //             gpio_set_level(GPIO_NUM_18, 1);
    //         }
    //         if (cx == 'B')
    //         {
    //             gpio_set_level(GPIO_NUM_18, 0);
    //         }
    //     }
    //     vTaskDelay(pdMS_TO_TICKS(10));
    // }


    //Ejemplo utilizando UART1

    uart_config_t uart_config = {
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .baud_rate = 9600
    };
    
    uart_driver_install(UART_NUM_0, 256, 256, 0, NULL, 0);
    uart_param_config(UART_NUM_0, &uart_config);
    gpio_set_direction(GPIO_NUM_18, GPIO_MODE_OUTPUT);

    while (true)
    {
        if(uart_read_bytes(UART_NUM_0, &cx, 1, pdMS_TO_TICKS(100)))
        {
            if (cx == 'A')
            {
                gpio_set_level(GPIO_NUM_18, 1);
                const char *str = "Len ON";
                uart_write_bytes(UART_NUM_0, str, strlen(str));
            }
            if (cx == 'B')
            {
                gpio_set_level(GPIO_NUM_18, 0);
                const char *str = "Len OFF";
                uart_write_bytes(UART_NUM_0, str, strlen(str));
            }
        }
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}
