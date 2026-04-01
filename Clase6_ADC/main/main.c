/*ADC One shot*/

#include <stdio.h>
#include <stdint.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"
#include "driver\adc.h"

int val_adc = 0; //"int" es de 4 bytes
float volt_adc = 0;

int val2_adc = 0;
float volt2_adc = 0;

void app_main(void)
{      
    /*ADC Config*/
    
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

    //Config channel 7 - GPIO35
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL_7, &config));

    while (true)
    {
        adc_oneshot_read(adc1_handle, ADC_CHANNEL_6, &val_adc);
        adc_oneshot_read(adc1_handle, ADC_CHANNEL_7, &val2_adc);

        volt_adc = (3.3f*(float)val_adc) / 4095.0f;
        volt2_adc = (3.3f*(float)val2_adc) / 4095.0f;

        printf("Pot val: %d ** Volt val: %.2f \n", val_adc, volt_adc);
        printf("Pot val 2: %d ** Volt val 2: %.2f \n", val2_adc, volt2_adc);

        vTaskDelay(pdMS_TO_TICKS(500));
    }
    

}
