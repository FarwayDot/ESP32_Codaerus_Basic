/*
Enviamos un mensaje de 3 números más un asterisco que indica el fin del mensaje.
El número se actualiza dentro de la función que actualiza la salida de PWM
*/

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_log.h"
#include "driver/gpio.h" //GPIO
#include "driver/uart.h" //UART
#include "driver/ledc.h" //PWM
#include "esp_adc/adc_oneshot.h" //ADC

//USART
#define UARTx               UART_NUM_0
#define UARTx_TX            GPIO_NUM_17
#define UARTx_RX            GPIO_NUM_16
/*
int uart_read_return = 0;
uint32_t pwm_value = 0;
char buff[] = {0};*/

#define buffer_size 1024
char buffer[20];
uint8_t idx = 0;
uint8_t data = 0;
int duty = 0;

int val_adc = 0;

void app_main(void)
{   
    //Inicializamos el UART
    uart_config_t uart_config = {.baud_rate = 115200,
                             .data_bits = UART_DATA_8_BITS,
                             .parity = UART_PARITY_DISABLE,
                             .stop_bits = UART_STOP_BITS_1,
                             .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
                            };
    ESP_ERROR_CHECK(uart_param_config(UARTx, &uart_config));
    //ESP_ERROR_CHECK(uart_set_pin(UARTx, UARTx_TX, UARTx_RX, -1, -1));
    ESP_ERROR_CHECK(uart_driver_install(UARTx, 256, 256, 0, NULL, 0));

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
    

    /*while (true)
    {
        uart_read_return = uart_read_bytes(UARTx, &buff, 4, pdMS_TO_TICKS(100));

        if (uart_read_return>=0)
        {
            //Verificamos que el mensaje termine con el asterisco
            if(buff[uart_read_return-1]=='*')
            {
                //Leemos los números

                //Actualizamos salida PWM
                ledc_set_duty
            }
        }
        else
        {
            //Nada
        }

        

    }*/
                                            /*
    while(1){
     

        if(uart_read_bytes(UART_NUM_0,&data,1,1000)){


            if (data == '*')
            {

                buffer[idx] = '\0';
                duty = atoi(buffer);
                if (duty >=0 && duty <=1023){
                    ledc_set_duty(LEDC_LOW_SPEED_MODE,LEDC_CHANNEL_0,(uint32_t)duty);
                    ledc_update_duty(LEDC_LOW_SPEED_MODE,LEDC_CHANNEL_0);
                    printf("Duty Recibido: %d\n",duty);

                }else{
                    printf("Valor invalido\n");
                }

                idx = 0;
                    
            }else{
                buffer[idx++] = data;
            }
       
        }

          
    }*/

        //Config ADC
    adc_oneshot_unit_handle_t adc1_handle;
    adc_oneshot_unit_init_cfg_t adc1_init_t =   {   .unit_id = ADC_UNIT_1
                                                    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&adc1_init_t, &adc1_handle));
    
    //Config channel 6 - GPIO34
    adc_oneshot_chan_cfg_t config = {   .bitwidth = ADC_BITWIDTH_12, //Resolución
                                        .atten = ADC_ATTEN_DB_12, //
                                    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL_6, &config));

    while(1){
        
        adc_oneshot_read(adc1_handle, ADC_CHANNEL_6, &val_adc);
        printf("Potenciometro: %u\n",val_adc);
        
        ledc_set_duty(LEDC_LOW_SPEED_MODE,LEDC_CHANNEL_0,(uint32_t)(val_adc/4.0));
        ledc_update_duty(LEDC_LOW_SPEED_MODE,LEDC_CHANNEL_0);
        vTaskDelay(100 / portTICK_PERIOD_MS);   
    }

    
}
