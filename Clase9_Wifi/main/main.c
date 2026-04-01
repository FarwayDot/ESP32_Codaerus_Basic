/*Config Wifi as station*/

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_err.h"
#include "esp_system.h"
#include "esp_log.h"
#include "driver/gpio.h"
#include "nvs_flash.h"
#include "esp_wifi.h"
#include "esp_system.h"

static const char *TAG = "MAIN";

//Wifi defines
#define WIFI_SSID "yoshiro"
#define WIFI_PASS "advincula"

void wifi_init_station(void);

void app_main(void)
{
    esp_err_t ret = nvs_flash_init();
    if(ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }

    ret = nvs_flash_init();

    wifi_init_station();
    
}

void wifi_init_station(void)
{
    //Inicializar pila de red
    ESP_ERROR_CHECK(esp_netif_init());
    //Inicializar bucle de eventos
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    //Inicializar API Station
    esp_netif_create_default_wifi_sta();
    //Inicializar estructura wifi
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    //Inicializar driver
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    //Indicar parametros de wifi
    wifi_config_t wifi_config = {
        .sta = {
            .ssid = WIFI_SSID,
            .password = WIFI_PASS,
        },
    };
    //Configurar modo wifi
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    //Asociamos la configuracion de wifi al esp32
    ESP_ERROR_CHECK(esp_wifi_set_config(ESP_IF_WIFI_STA, &wifi_config));
    //Inicializar modulo wifi
    ESP_ERROR_CHECK(esp_wifi_start());
    //Conectar
    ESP_ERROR_CHECK(esp_wifi_connect());

    return;
}