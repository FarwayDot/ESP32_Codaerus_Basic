
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"

#include "esp_wifi.h"
#include "esp_log.h"
#include "esp_event.h"
#include "esp_system.h"
#include "esp_wifi.h"
#include "esp_err.h"

#include "user_wifi.h"

/* global variables */

extern EventGroupHandle_t s_wifi_event_group;

/* static variables */

static const char *TAG1 = "wifi station";

/*Definiciones de funciones*/

static void wifi_event_handler(void* arg, esp_event_base_t event_base,
                          int32_t event_id, void* event_data)
{
    if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_START) {
        esp_wifi_connect(); // Si el driver arrancó, mandamos a conectar
    } else if (event_base == WIFI_EVENT && event_id == WIFI_EVENT_STA_DISCONNECTED) {
        // Si se desconecta, podríamos poner el bit de FALLA
        xEventGroupSetBits(s_wifi_event_group, WIFI_FAIL_BIT);
    } else if (event_base == IP_EVENT && event_id == IP_EVENT_STA_GOT_IP) {
        //Se puede activar un evento
        xEventGroupSetBits(s_wifi_event_group, WIFI_CONNECTED_BIT);
    }
}

void wifi_init_station(void)
{
    s_wifi_event_group = xEventGroupCreate();

    //Se inicializa el stack
    ESP_ERROR_CHECK(esp_netif_init()); 
    //Se crean la tarea de eventos
    ESP_ERROR_CHECK(esp_event_loop_create_default()); //Acá se crean l
    //Se asigna el rol de API Station
    esp_netif_create_default_wifi_sta();
    //Inicializar estructura wifi
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    //Inicializar driver
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));

    //Revisar wifi connection
    esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL, NULL);
    esp_event_handler_instance_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_event_handler, NULL, NULL);

    //Indicar parametros de wifi
    wifi_config_t wifi_config = {
        .sta = {
            .ssid = WIFI_SSID,
            .password = WIFI_PASS,
        }
    };
    //Configurar modo wifi
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
    //Asociamos la configuracion de wifi al esp32
    ESP_ERROR_CHECK(esp_wifi_set_config(ESP_IF_WIFI_STA, &wifi_config));
    //Inicializar modulo wifi
    ESP_ERROR_CHECK(esp_wifi_start());

    //
    EventBits_t bits = xEventGroupWaitBits(s_wifi_event_group,
            WIFI_CONNECTED_BIT | WIFI_FAIL_BIT,
            pdFALSE,
            pdFALSE,
            portMAX_DELAY);

    if (bits & WIFI_CONNECTED_BIT) {
        ESP_LOGI(TAG1, "connected to ap SSID:%s password:%s",
                 WIFI_SSID, WIFI_PASS);
    } else if (bits & WIFI_FAIL_BIT) {
        ESP_LOGI(TAG1, "Failed to connect to SSID:%s, password:%s",
                 WIFI_SSID, WIFI_PASS);
    } else {
        ESP_LOGE(TAG1, "UNEXPECTED EVENT");
    }       
    //Conectar
    ESP_ERROR_CHECK(esp_wifi_connect());

    return;
}

