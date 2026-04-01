#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"  
#include "esp_system.h"
//#include "esp_event_loop.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "driver/uart.h"

#define UARTx               UART_NUM_2
#define UARTx_TX            GPIO_NUM_17
#define UARTx_RX            GPIO_NUM_16

void app_main(void)
{
    char buffer[20];

    //config as output
    //gpio_set_direction(GPIO_NUM_16 , GPIO_MODE_OUTPUT);
    //gpio_set_direction(GPIO_NUM_17 , GPIO_MODE_OUTPUT);
    
    uart_config_t uart_config = {   .baud_rate = 115200,
                                    .data_bits = UART_DATA_8_BITS,
                                    .stop_bits = UART_STOP_BITS_1,
                                    .parity = UART_PARITY_DISABLE,
                                    .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
                                    .source_clk = UART_SCLK_DEFAULT
                    };

    ESP_ERROR_CHECK(uart_param_config(UARTx, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(UARTx, 17, 16, -1, -1)); //Only USART2
    ESP_ERROR_CHECK(uart_driver_install(UARTx, 256, 256, 0, NULL, 0));   

    while (1)
    {
        sprintf(buffer, "Hola\n");
        uart_write_bytes(UART_NUM_2, buffer, strlen(buffer));
        /*gpio_set_level(GPIO_NUM_16 , 1);
        gpio_set_level(GPIO_NUM_17 , 1);
        vTaskDelay(pdMS_TO_TICKS(200));
        gpio_set_level(GPIO_NUM_16 , 0);
        gpio_set_level(GPIO_NUM_17 , 0);*/
        vTaskDelay(pdMS_TO_TICKS(200));
    }
    
    
    
}
