#include <stdio.h>
#include "string.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_err.h"
#include "esp_log.h"
#include "nvs_flash.h"

#include "driver/gpio.h"
#include "driver/uart.h"

/* Defines */

//GPIO
#define GPIO_NUM_LED1       GPIO_NUM_1
#define GPIO_NUM_BUTTON1    GPIO_NUM_18

//USART
#define UARTx               UART_NUM_2
#define UARTx_TX            GPIO_NUM_17
#define UARTx_RX            GPIO_NUM_16
 
/* Global Variables */

static const char *TAG = "main";

TaskHandle_t task1;
TaskHandle_t task2;

char Msg_Alarma[] = "Estado: Alarma Activa\r\n";
char buff[] = {0};

/* Prototype function */
void task_led(void *pvParameters);
void task_btn(void *pvParameters);


void app_main(void)
{
    //init nvs
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    //USART
    printf("Configuración USART2\n");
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

    printf("Configuración GPIOS\n");
    //LED
    ESP_ERROR_CHECK(gpio_set_direction(GPIO_NUM_LED1, GPIO_MODE_OUTPUT));
    //BUTTON
    ESP_ERROR_CHECK(gpio_set_direction(GPIO_NUM_BUTTON1, GPIO_MODE_INPUT));


    xTaskCreate(task_led, "task led", 2048, NULL, 1, &task1);
    xTaskCreate(task_btn, "task button", 2048, NULL, 1, &task2);

}

void task_led(void *pvParameters)
{
    int past_level = 1;

    while(true)
    {   
        int actual_level = gpio_get_level(GPIO_NUM_BUTTON1);

        //Si detectamos pull up activarse Y anteriormente ya se había activado
        if((!actual_level) == 1 && past_level == 1)
        {   
            uart_write_bytes(UARTx, Msg_Alarma, strlen(Msg_Alarma));
            ESP_LOGI(TAG, "Button pulsado\n");
            vTaskDelay(pdMS_TO_TICKS(10));
        }
        past_level = actual_level;
        vTaskDelay(pdMS_TO_TICKS(100));
    } 
}

void task_btn(void *pvParameters)
{
    gpio_set_level(GPIO_NUM_LED1, 1);
    while (true)
    {   
        int val = uart_read_bytes(UARTx, buff, 1, pdMS_TO_TICKS(100));

        if(val == 1)
        {
            if(*buff == 'H')
            {
                ESP_LOGI(TAG, "Led ON\n");
                gpio_set_level(GPIO_NUM_LED1, 1);
            }
            else if(*buff == 'L')
            {
                ESP_LOGI(TAG, "Led OFF\n");
                gpio_set_level(GPIO_NUM_LED1, 0);
            }
            else
            {
                ESP_LOGI(TAG, "Caracter no válido\n");
            }

        }
        else if(val > 1)
        {   
            //A pesar de que buff es solo de 1 byte, es mejor colocar este en caso
            //de utilizar un arreglo más grande
            ESP_LOGI(TAG, "Recibió más de 1 caracter\n");
        }

        //uart_flush(UARTx); //No es totalmente necesario a menos que ocurra un error de lectura
    }
    
}

  
    

