/* Proyecto Final Libre del curso de ESP32 de Codearus */

/* Autor: Jean Franco Requejo Rosales */ 
 
/* Standard includes */

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/event_groups.h"
#include "nvs_flash.h"
#include "esp_log.h"
#include "esp_err.h"
#include "driver/gpio.h"
#include "esp_adc/adc_oneshot.h"
#include "driver/uart.h"
#include "driver/ledc.h"
#include "mqtt_client.h"
#include "cJSON.h"

/* User includes */

#include "user_wifi.h"

/* Defines */

#define CONFIG_BROKER_URL   "mqtt://192.168.0.101" //IP de la PC
#define CONFIG_BROKER_PORT  1883 //Puerto por defecto

#define UARTx               UART_NUM_2
#define UARTx_TX            GPIO_NUM_17
#define UARTx_RX            GPIO_NUM_16

#define PIN_REMOTE_LED      GPIO_NUM_13
#define PIN_PANEL_LED       GPIO_NUM_12

#define PIN_REMOTE_BUTTON   GPIO_NUM_18
#define PIN_PANEL_BUTTON    GPIO_NUM_19

#define PIN_PWM             GPIO_NUM_5  

/* Definiciones de constantes */

static const char *TAG = "wifi station";
char buff[] = {0};

/* Variables globales */

//Task
TaskHandle_t handle_sys;            //Task de sistema
TaskHandle_t handle_adc;            //Task de ADC
SemaphoreHandle_t xSemaphore_adc;   //Semaforo de ADC

//Wifi
EventGroupHandle_t s_wifi_event_group;

//MQTT
esp_mqtt_client_handle_t client;

typedef struct {
    float temp;         //Temperatura
    float pot;          //Potenciometro
    uint16_t slider;    //Slider from remote control
    uint16_t angle;     //Ángulo
    uint8_t control;    //Machine control
    uint8_t ev_nr;      //evento para node red
    uint8_t ev_ret;
} sensor_data_t;

typedef enum {
    REMOTE,
    PANEL
}status_machine_t;

sensor_data_t sensor_data;
status_machine_t machine_state = 1; //Panel default

uint8_t ev_flag = 0;

/* Prototipos de funciones */

//normal
static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data);
void publish_json_data(esp_mqtt_client_handle_t client_t, sensor_data_t *data);
float convert_data_to_a_range(float val, float in_min, float in_max, float out_min, float out_max);

//freertos
void task_system(void *pvParameters);
void task_adc_measure(void *pvParameters);

/* main */

void app_main(void)
{
    BaseType_t status = 0;

    esp_err_t ret = nvs_flash_init();
    if(ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ret = nvs_flash_init();

    xSemaphore_adc = xSemaphoreCreateBinary();

    //Create task
    status = xTaskCreate(task_system, "task_mqtt", 1024 * 6, NULL, 2, &handle_sys);
    if(status != pdPASS) ESP_LOGE(TAG, "xTaskCreate failed");

    status = xTaskCreate(task_adc_measure, "task_adc", 1024 * 2, NULL, 2, &handle_adc);
    if(status != pdPASS) ESP_LOGE(TAG, "xTaskCreate failed");
}

/* definiciones de funciones */

/*
 * @brief Systema Task
 */

void task_system(void *pvParameters)
{   
    char buff_temp[60];

    //Wifi
    wifi_init_station();   

    //MQTT
    ESP_LOGI("MQTT", "Esperando conexión Wi-Fi...");
    xEventGroupWaitBits(s_wifi_event_group, WIFI_CONNECTED_BIT, pdFALSE, pdTRUE, portMAX_DELAY);

    ESP_LOGI("MQTT", "Wi-Fi conectado. Iniciando MQTT...");
    esp_mqtt_client_config_t mqtt_cfg = {
        .broker.address.uri = CONFIG_BROKER_URL,
        .broker.address.port = CONFIG_BROKER_PORT,
    };

    client = esp_mqtt_client_init(&mqtt_cfg);
    esp_mqtt_client_register_event(client, MQTT_EVENT_ANY, mqtt_event_handler, NULL);  //Se pueden crear más clientes
    esp_mqtt_client_start(client);

    //UART
    uart_config_t uart_config = {   .baud_rate = 115200,
                                    .data_bits = UART_DATA_8_BITS,
                                    .stop_bits = UART_STOP_BITS_1,
                                    .parity = UART_PARITY_DISABLE,
                                    .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
                                    .source_clk = UART_SCLK_DEFAULT
                    };

    ESP_ERROR_CHECK(uart_param_config(UARTx, &uart_config));
    ESP_ERROR_CHECK(uart_set_pin(UARTx, 17, 16, -1, -1));
    ESP_ERROR_CHECK(uart_driver_install(UARTx, 256, 2048, 0, NULL, 0));

    vTaskDelay(pdMS_TO_TICKS(1000));

    //PWM
    ledc_timer_config_t ledc_timer_t = {    .speed_mode = LEDC_LOW_SPEED_MODE,
                                            .duty_resolution = LEDC_TIMER_10_BIT, // 0 - 1024
                                            .timer_num = LEDC_TIMER_0,
                                            .freq_hz = 50,
                                            .clk_cfg = LEDC_AUTO_CLK
                                        };
    ESP_ERROR_CHECK(ledc_timer_config(&ledc_timer_t));

    //Configuramos en salida PWM
    ledc_channel_config_t ledc_channel_t = {    .gpio_num = PIN_PWM, 
                                                .speed_mode = LEDC_LOW_SPEED_MODE,
                                                .channel = LEDC_CHANNEL_0,
                                                .intr_type = LEDC_INTR_DISABLE,
                                                .timer_sel = LEDC_TIMER_0,
                                                .duty = 0,
                                                .hpoint = 0
                                            };
    ESP_ERROR_CHECK(ledc_channel_config(&ledc_channel_t));

    //GPIO BUTTON
    gpio_config_t io_conf_button = {    .pin_bit_mask = (1ULL << PIN_PANEL_BUTTON) | (1ULL << PIN_REMOTE_BUTTON),
                                        .mode = GPIO_MODE_INPUT,
                                        .pull_up_en = GPIO_PULLUP_DISABLE,
                                        .pull_down_en = GPIO_PULLDOWN_DISABLE,
                                        .intr_type = GPIO_INTR_DISABLE
                                    };
    ESP_ERROR_CHECK(gpio_config(&io_conf_button));
    
    //GPIO LED
    gpio_config_t io_conf_led = {    .pin_bit_mask = (1ULL << PIN_PANEL_LED) | (1ULL << PIN_REMOTE_LED),
                                    .mode = GPIO_MODE_OUTPUT,
                                    .pull_up_en = GPIO_PULLUP_DISABLE,
                                    .pull_down_en = GPIO_PULLDOWN_DISABLE,
                                    .intr_type = GPIO_INTR_DISABLE
                                };

    ESP_ERROR_CHECK(gpio_config(&io_conf_led));
    
    //machine state indicator in Panel
    gpio_set_level(PIN_PANEL_LED, 1);
    gpio_set_level(PIN_REMOTE_LED, 0);

    while (1)
    {   
        //Check if button is pressed
        if(!gpio_get_level(PIN_REMOTE_BUTTON))
        {
            gpio_set_level(PIN_PANEL_LED, 0);
            gpio_set_level(PIN_REMOTE_LED, 1);
            //Change state to REMOTE
            sensor_data.control = 0; //To realease state machine
            sensor_data.ev_nr = 1; //To realease in node-red
        }
        if (!gpio_get_level(PIN_PANEL_BUTTON))
        {
            gpio_set_level(PIN_PANEL_LED, 1);
            gpio_set_level(PIN_REMOTE_LED, 0);
            //Change state to PANEL
            sensor_data.control = 1; //To realease state machine
            sensor_data.ev_nr = 1; //To realease in node-red
        }
        
        //Check ev returned
        if (ev_flag == 1)
        {
            if(sensor_data.ev_ret == 0)
            {
                gpio_set_level(PIN_PANEL_LED, 0);
                gpio_set_level(PIN_REMOTE_LED, 1);
                //Change state to REMOTE
                sensor_data.control = 0; //To realease state machine
            }
            else if (sensor_data.ev_ret == 1)
            {
                gpio_set_level(PIN_PANEL_LED, 1);
                gpio_set_level(PIN_REMOTE_LED, 0);
                //Change state to PANEL
                sensor_data.control = 1; //To realease state machine
            }
            ev_flag = 0;
        }
        
        switch (sensor_data.control)
        {
            case REMOTE:
                uint16_t val_pwm_from_slider = (uint16_t)convert_data_to_a_range(sensor_data.slider, 0, 180, 51, 102);
                //Pass control to node-red
                sprintf(buff_temp, "Remote Control\r\nTemperature: %.1f\r\nAngle: %u\r\n", sensor_data.temp, sensor_data.slider);
                uart_write_bytes(UARTx, buff_temp, strlen(buff_temp));
                //Release pwm output
                ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, val_pwm_from_slider);
                ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
                break;
            case PANEL:
                //Pass control to potentiometer
                sprintf(buff_temp, "Panel Control\r\nTemperature: %.1f\r\nAngle: %u\r\n", sensor_data.temp, sensor_data.angle);
                uart_write_bytes(UARTx, buff_temp, strlen(buff_temp));
                ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, (uint32_t)sensor_data.pot);
                ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
                break;
            default:
                sprintf(buff_temp, "Invalid state machine\r\n");
                uart_write_bytes(UARTx, buff_temp, strlen(buff_temp));
                break;
        }
        
        //Wait for semaphore 
        if(xSemaphoreTake(xSemaphore_adc, pdMS_TO_TICKS(200)) == pdTRUE)
        {
            //publish data
            publish_json_data(client, &sensor_data); 
            sensor_data.ev_nr = 0;     
        }
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

/*
 * @brief ADC Task
 */

void task_adc_measure(void *pvParameters)
{
    int temp_raw = 0;
    int pot_raw = 0;
    
    //ADC
    adc_oneshot_unit_handle_t adc1_handle;
    adc_oneshot_unit_init_cfg_t adc1_init_t =   {   .unit_id = ADC_UNIT_1
                                                    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&adc1_init_t, &adc1_handle));
    
    adc_oneshot_chan_cfg_t config = {   .bitwidth = ADC_BITWIDTH_12, //Resolución
                                        .atten = ADC_ATTEN_DB_12, //
                                    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL_6, &config)); //Config channel 6 - GPIO34    
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL_7, &config)); //Config channel 7 - GPIO35

    while (1)
    {   
        //Read data constantly
        adc_oneshot_read(adc1_handle, ADC_CHANNEL_6, &temp_raw);
        adc_oneshot_read(adc1_handle, ADC_CHANNEL_7, &pot_raw);
        //Conver temp data
        sensor_data.temp = convert_data_to_a_range((float)temp_raw, 0, 4095, 0, 100);
        //Conver pot data
        sensor_data.pot = convert_data_to_a_range(pot_raw, 0, 4095, 51, 102);
        sensor_data.angle = (uint16_t) convert_data_to_a_range(sensor_data.pot, 51, 102, 0, 180);
        //Give semaphore mutex
        xSemaphoreGive(xSemaphore_adc);
        vTaskDelay(pdMS_TO_TICKS(50));
    } 
}

float convert_data_to_a_range(float val, float in_min, float in_max, float out_min, float out_max)
{
    return ((out_max-out_min)*(val-in_min)/(in_max-in_min) + out_min);
}

/*
* @brief Publicar data
*/

void publish_json_data(esp_mqtt_client_handle_t client_t, sensor_data_t *data)
{
    cJSON *root = cJSON_CreateObject();
    cJSON_AddNumberToObject(root, "temp", data->temp);
    if(sensor_data.control == PANEL)
    {
        cJSON_AddNumberToObject(root, "ang", data->angle);
    }
    else if (sensor_data.control == REMOTE)
    {
        cJSON_AddNumberToObject(root, "ang", sensor_data.slider);
    }
    if(sensor_data.ev_nr == 1)
    {
        cJSON_AddNumberToObject(root, "ev", 1);
    } 
    else
    {
        cJSON_AddNumberToObject(root, "ev", 0);
    }
    
    cJSON_AddNumberToObject(root, "control", sensor_data.control);
    
    char *my_json_string = cJSON_PrintUnformatted(root);
    
    esp_mqtt_client_publish(client, "json_topic", my_json_string, 0, 0, 0);
    
    free(my_json_string);
    cJSON_Delete(root);
}

/*
* @brief MQTT Event Data
*/
static void mqtt_event_handler(void *handler_args, esp_event_base_t base, int32_t event_id, void *event_data)
{
    esp_mqtt_event_handle_t event = event_data; //Handle del evento

    switch ((esp_mqtt_event_id_t)event_id) {
    case MQTT_EVENT_CONNECTED: //Cada vez que se conecta al broker
        ESP_LOGI(TAG, "MQTT_EVENT_CONNECTED");
        esp_mqtt_client_subscribe(client,"sld",0);
        esp_mqtt_client_subscribe(client,"ev_ret",0);
        break;
    case MQTT_EVENT_DISCONNECTED:
        ESP_LOGI(TAG, "MQTT_EVENT_DISCONNECTED");
        //Se puede conecta automaticamente
        //Se puede activar una bandera o indicador visual
        break;
    case MQTT_EVENT_DATA:
        ESP_LOGI(TAG, "MQTT_EVENT_DATA");
        ESP_LOGI(TAG, "Topic: %.*s", event->topic_len, event->topic);
        if (strncmp(event->topic, "ev_ret", event->topic_len) == 0) 
        {
            if (strncmp(event->data, "1", event->data_len) == 0) {
                sensor_data.ev_ret = 1;
                
            }
            else if (strncmp(event->data, "0", event->data_len) == 0)
            {
                sensor_data.ev_ret = 0;
            }
            ev_flag = 1;
            
        } 
        else if (strncmp(event->topic, "sld", event->topic_len) == 0) 
        {
            char destino[5]; 
            memcpy(destino, event->data, event->data_len);
            sensor_data.slider = atoi(destino);
        }
        break;
    default:
        ESP_LOGI(TAG, "Other event id:%d", event->event_id);
        break;
    //MQTT_EVENT_SUBSCRIBED solo una vez cuando se subscribe al topic
    }

}