#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
#include "esp_system.h"
#include "esp_log.h"
#include "driver/gpio.h" //GPIO
#include "driver/uart.h" //UART

#define GPIO_LED GPIO_NUM_2
#define UARTx    UART_NUM_0

void task_uart_send(void *pvParameters);
void task_uart_read(void *pvParameters);

TaskHandle_t task_uart_send_handle;
TaskHandle_t task_uart_read_handle;

void app_main(void)
{
    //Create tasks
    xTaskCreate(task_uart_send, "task_uart_send", 2048, NULL, 1, &task_uart_send_handle);
    xTaskCreate(task_uart_read, "task_uart_read", 2048, NULL, 1, &task_uart_read_handle);

    return;
}

void task_uart_send(void *pvParameters)
{
    static uint8_t contador = 0;

    //Configure GPIO LED
    ESP_ERROR_CHECK(gpio_set_direction(GPIO_LED, GPIO_MODE_OUTPUT));
    ESP_ERROR_CHECK(gpio_set_level(GPIO_LED, 0));
    vTaskDelay(pdMS_TO_TICKS(100)); //Para asegurar configuración del UART
    while(1)
    {
        //message
        printf("Contador: %u\n", contador);
        //cont up
        contador++;
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void task_uart_read(void *pvParameters)
{
    char buff[10];

    //Configure UART
    uart_config_t uartx_config = {
        .baud_rate = 115200,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT
    };

    ESP_ERROR_CHECK(uart_param_config(UARTx, &uartx_config));
    ESP_ERROR_CHECK(uart_driver_install(UARTx, 256, 256, 0, NULL, 0));

    while(1)
    {
        int val = uart_read_bytes(UARTx, buff, 1, pdMS_TO_TICKS(100));
        if(val == 1)
        {
            if(*buff == 'a')
            {
                //printf("a\n");
                gpio_set_level(GPIO_LED, 1);
            }
            else if(*buff == 'b')
            {
                //printf("b\n");
                gpio_set_level(GPIO_LED, 0);
            }
            else
            {
                //nothing
            }

        }
        else if(val > 1)
        {   
            //A pesar de que buff es solo de 1 byte, es mejor colocar este en caso
            //de utilizar un arreglo más grande
            //nothing
        }
    }
}