#include "freertos/FreeRTOS.h"
#include "freertos/event_groups.h"
#include "freertos/task.h"

#include "esp_err.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_wifi.h"
#include "http_server.h"
#include "lwip/inet.h"
#include "lwip/netdb.h"
#include "rgb_led.h"
#include "task_common.h"
#include "wifi_app.h"
#include <string.h>

//Tag used for ESP log messages
static const char TAG[] = "wifi_app";

//Queue handle used to manipulate the message queue of the wifi application task
static QueueHandle_t wifi_app_queue_handle = NULL;

//netif object for the station and access point interfaces
esp_netif_t *esp_netif_sta = NULL;
esp_netif_t *esp_netif_ap = NULL;   

BaseType_t wifi_app_send_message(wifi_app_message_e msg_id);
static void wifi_app__soft_ap_config(void);
static void wifi_app_default_wifi_init(void);
static void wifi_app_task(void *pvParameters);
static void wifi_app_event_handler_init(void);
static void wifi_app_event_handler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data);



void wifi_app_start(void)
{
    ESP_LOGI(TAG, "STARTING WIFI APPLICATION");

    //Start wifi start LED

    rgb_led_wifi_app_started();

    //Disable default wifi logging to avoid cluttering the log output
    esp_log_level_set("wifi", ESP_LOG_NONE);

    //create the message queue for the wifi application task
    wifi_app_queue_handle = xQueueCreate(3, sizeof(wifi_app_queue_message_t));
    if (wifi_app_queue_handle == NULL) {
        ESP_LOGE(TAG, "Failed to create WiFi app queue");
        return;
    }

    //start the wifi application task
    xTaskCreatePinnedToCore(&wifi_app_task, "wifi_app_task", WIFI_APP_TASK_STACK_SIZE, NULL, WIFI_APP_TASK_PRIORITY, NULL, WIFI_APP_TASK_CORE_ID);
}

BaseType_t wifi_app_send_message(wifi_app_message_e msg_id)
{
    if (wifi_app_queue_handle == NULL) 
    {
        return pdFALSE;
    }

    wifi_app_queue_message_t msg;
    msg.msg_id = msg_id;
    return xQueueSend(wifi_app_queue_handle, &msg, portMAX_DELAY);
}


/**
 * Main task for the wifi application. This task handles the wifi connection and the HTTP server.
 */

static void wifi_app_task(void *pvParameters)
{
    wifi_app_queue_message_t msg;
    //Initialize the event handler for the wifi application
    wifi_app_event_handler_init();  
    //Initialize the TCP/IP stack
    wifi_app_default_wifi_init();
    //softAP configuration
    wifi_app__soft_ap_config();
    //start the wifi application task loop
    ESP_ERROR_CHECK(esp_wifi_start());
    //send first event message to start the HTTP server
    wifi_app_send_message(WIFI_APP_MSG_START_HTTP_SERVER);

    for(;;)
    {
        //wait for a message from the queue
        if(xQueueReceive(wifi_app_queue_handle, &msg, portMAX_DELAY) == pdTRUE)
        {
            switch (msg.msg_id)
            {
                case WIFI_APP_MSG_START_HTTP_SERVER:
                    ESP_LOGI(TAG, "WIFI_APP_MSG_START_HTTP_SERVER");
                    http_server_start();
                    rgb_led_http_server_started();
                    break;


                case WIFI_APP_MSG_CONNECTING_FROM_HTTP_SERVER:
                    ESP_LOGI(TAG, "WIFI_APP_MSG_CONNECTING_FROM_HTTP_SERVER");
                    break;


                case WIFI_APP_MSG_STA_CONNECTED_GOT_IP:
                    ESP_LOGI(TAG, "WIFI_APP_MSG_STA_CONNECTED_GOT_IP");
                    rgb_led_wifi_app_started();
                    break;

                default:
                    break;
            }
        }
    }
}

/*
*Initializes the wifi application event handler. This function registers the event handler for the wifi application events. 
*/
static void wifi_app_event_handler_init(void)
{
    ESP_ERROR_CHECK(esp_event_loop_create_default());
    ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_app_event_handler, NULL));
    ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, &wifi_app_event_handler, NULL));
}

/**
 * wifi_app_event_handler: Event handler for the wifi application. This function handles the wifi application events and sends messages to the wifi application task.
 * @param arg data, aside from the event handler
 * @param event_base the base of the event
 * @param event_id the id of the event
 * @param event_data the data of the event
*/

static void wifi_app_event_handler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data)
{
    if(event_base == WIFI_EVENT)
    {
        switch(event_id)
        {
            case WIFI_EVENT_AP_START:
                ESP_LOGI(TAG, "WIFI_EVENT_AP_START");
                break;

            case WIFI_EVENT_AP_STACONNECTED:
                ESP_LOGI(TAG, "WIFI_EVENT_AP_STACONNECTED");
                break;
        
            case WIFI_EVENT_AP_STADISCONNECTED:
                ESP_LOGI(TAG, "WIFI_EVENT_AP_STADISCONNECTED");
                break;

            case WIFI_EVENT_STA_START:
                ESP_LOGI(TAG, "WIFI_EVENT_STA_START");
                break;

            case WIFI_EVENT_STA_CONNECTED:
                ESP_LOGI(TAG, "WIFI_EVENT_STA_CONNECTED");
                break;

            case WIFI_EVENT_STA_DISCONNECTED:
                ESP_LOGI(TAG, "WIFI_EVENT_STA_DISCONNECTED");
                break;
        }
    }
    else if(event_base == IP_EVENT)
    {
        switch(event_id)
        {
            case IP_EVENT_STA_GOT_IP:
                ESP_LOGI(TAG, "IP_EVENT_STA_GOT_IP");
                break;
        }
    }
}

/**
 * Initailize the TCP stack and default wifi configuration. This function initializes the TCP stack and the default wifi configuration.
*/

static void wifi_app_default_wifi_init(void)
{
    ESP_ERROR_CHECK(esp_netif_init());
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT();
    ESP_ERROR_CHECK(esp_wifi_init(&cfg));
    ESP_ERROR_CHECK(esp_wifi_set_storage(WIFI_STORAGE_RAM));
    esp_netif_sta = esp_netif_create_default_wifi_sta();
    esp_netif_ap = esp_netif_create_default_wifi_ap();

}

/**
 * Configure wifi access point settings. This function configures the wifi access point settings such as SSID, password, channel, etc.
 */
static void wifi_app__soft_ap_config(void)
{
    wifi_config_t wifi_config = {
        .ap = {
            .ssid = WIFI_AP_SSID,
            .ssid_len = strlen(WIFI_AP_SSID),
            .password = WIFI_AP_PASSWORD,
            .channel = WIFI_AP_CHANNEL,
            .authmode = WIFI_AUTH_WPA2_PSK,
            .ssid_hidden = WIFI_AP_SSID_HIDDEN,
            .max_connection = WIFI_AP_MAX_CONNECTIONS,
            .beacon_interval = WIFI_AP_BEACON_INTERVAL
        },
    };

    //configure DHCP server for the access point interface
    esp_netif_ip_info_t ap_ip_info;
    memset(&ap_ip_info, 0x00, sizeof(ap_ip_info));
    esp_netif_dhcps_stop(esp_netif_ap);
    inet_pton(AF_INET, WIFI_AP_IP, &ap_ip_info.ip);
    inet_pton(AF_INET, WIFI_AP_NETMASK, &ap_ip_info.netmask);
    inet_pton(AF_INET, WIFI_AP_GATEWAY, &ap_ip_info.gw);
    ESP_ERROR_CHECK(esp_netif_set_ip_info(esp_netif_ap, &ap_ip_info));
    ESP_ERROR_CHECK(esp_netif_dhcps_start(esp_netif_ap));
    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_APSTA));
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &wifi_config));
    ESP_ERROR_CHECK(esp_wifi_set_bandwidth(WIFI_IF_AP, WIFI_AP_BANDWIDTH));
    ESP_ERROR_CHECK(esp_wifi_set_ps(WIFI_STA_POWER_SAVE));
}
