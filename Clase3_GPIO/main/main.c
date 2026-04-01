#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"
#include "esp_err.h"

void app_main(void)
{         
      printf("Configuración inicial\n");

      //Primera forma
      //ESP_ERROR_CHECK(gpio_set_direction(GPIO_NUM_2, GPIO_MODE_OUTPUT));
      
      //Segunda forma
      gpio_config_t io2_conf = {    
            .pin_bit_mask = ((1ULL << GPIO_NUM_2) | (1ULL << GPIO_NUM_13)),
            .mode = GPIO_MODE_OUTPUT,
            .pull_up_en = GPIO_PULLUP_DISABLE,
            .pull_down_en = GPIO_PULLDOWN_DISABLE,
            .intr_type = GPIO_INTR_DISABLE
      };
-
      ESP_ERROR_CHECK(gpio_config(&io2_conf));

      printf("Configuración finalizada\n");

     while(1)
     {
         gpio_set_level(GPIO_NUM_2, 1);
         gpio_set_level(GPIO_NUM_13, 0);
         printf("LED2 encendido\n");
         vTaskDelay(1000/portTICK_PERIOD_MS);
         
         gpio_set_level(GPIO_NUM_2, 0);
         gpio_set_level(GPIO_NUM_13, 1);
         printf("LED2 apagado\n");
         vTaskDelay(1000/portTICK_PERIOD_MS);
         
     }
}
