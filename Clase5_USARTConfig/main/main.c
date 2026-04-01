/* USART 2 example */

#include <stdio.h>
#include "string.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_err.h"
#include "esp_log.h"

#include "driver/gpio.h"
#include "driver/uart.h"

static const char *TAG = "main";
char Msg[] = "Led encendido\r\n";

#define UARTx               UART_NUM_2
#define UARTx_TX            GPIO_NUM_17
#define UARTx_RX            GPIO_NUM_16
#define GPIO_NUM_LED1       GPIO_NUM_12

void app_main(void)
{        
    /* UART Config */

    //U2TXD 17 - U2RXD 16
    ESP_LOGI(TAG, "Inicializando UART");

    uart_config_t uart_config = {   .baud_rate = 115200,
                                    .data_bits = UART_DATA_8_BITS,
                                    .stop_bits = UART_STOP_BITS_1,
                                    .parity = UART_PARITY_DISABLE,
                                    .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
                                    .source_clk = UART_SCLK_DEFAULT
                    };

    ESP_ERROR_CHECK(uart_param_config(UARTx, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(UARTx, UARTx_TX, UARTx_RX, -1, -1));
    ESP_ERROR_CHECK(uart_driver_install(UARTx, 256, 256, 0, NULL, 0));

    /* GPIO Outputs */
    ESP_LOGI(TAG, "Inicializando GPIO");

    gpio_set_direction(GPIO_NUM_LED1, GPIO_MODE_OUTPUT);

    /* GPIO Inputs */ 

    while(true)
    {   

        //uart_tx_chars no es bloqueante
        //uart_write_bytes es bloqueante y sirve para menos de 128 bytes

        //strlen es mucho más efectivo ya que envía solo los caractéres
        //sizeof tomaría el tamaño del buffer y no directamente el espacio que ocupa el mensaje
        gpio_set_level(GPIO_NUM_LED1, 1);
        ESP_LOGI(TAG, "Led on");
        printf("Led on\r\n");
        uart_write_bytes(UARTx, Msg, strlen(Msg));
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
